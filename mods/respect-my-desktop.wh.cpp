// ==WindhawkMod==
// @id              respect-my-desktop
// @name            Respect My Desktop
// @description     An activated window stays on its virtual desktop, you stay on yours, and a notification says who called
// @version         1.2.8
// @author          eccs0103
// @github          https://github.com/eccs0103
// @include         explorer.exe
// @architecture    x86-64
// @license         Apache-2.0
// @compilerOptions -lcrypt32 -ldwmapi -lole32 -loleaut32 -lruntimeobject -luuid -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Respect My Desktop

A program can activate its window while that window is on another virtual desktop.
Windows then switches you to that desktop.

![On the left Windows moves you to desktop 2 in the middle of a sentence, on the right a notification offers a choice and you keep typing](https://raw.githubusercontent.com/eccs0103/respect-my-desktop/main/assets/demonstration.gif)

With this mod nothing moves: the window stays on its desktop, you stay on yours, and typing continues in the window you were using.
A silent notification names the program and its desktop.
**Go there** takes you to the window, **Bring it here** moves the window to your desktop, and clicking, closing or ignoring the notification leaves everything as it is.
It waits in the notification center until you visit the window, for 30 minutes at most, and leaves at once when the window closes.
With Do Not Disturb on it waits there without popping up, and when Do Not Disturb ends, one notification sums up the windows that still wait.
A window that keeps calling is shown once a minute.

There is nothing to set up.
If you want a click on the notification itself to do more than close it, choose that in the settings.
With its first notification the mod registers itself for your account as a sender of notifications, in the registry key `HKEY_CURRENT_USER\Software\Classes\AppUserModelId\eccs0103.RespectMyDesktop`.
Turning the mod off removes the key.
It stays when Explorer ends or crashes first, until the mod runs again and is turned off.
Windows keeps its own entry for the mod in Settings, System, Notifications.

Your own navigation (Win+Ctrl+Left/Right, Task View, touchpad gestures) works as before.
Opening a window on another desktop from its tray icon, its notification or the Start menu counts as a call: the notification lets you choose.

Use it without other mods that act on the same desktop switch, such as Don't Pull Me to Another Desktop, which brings the window to you instead.

The icon is from [Font Awesome Free](https://fontawesome.com), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), recoloured.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- click: close
  $name: Clicking the notification
  $description: What a click on the notification itself does. Its buttons always do what they say.
  $options:
  - close: Only closes it
  - go: Goes to the window
  - bring: Brings the window to your desktop
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <dwmapi.h>
#include <shobjidl.h>
#include <wincrypt.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <cwchar>
#include <filesystem>
#include <fstream>
#include <future>
#include <map>
#include <optional>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include <winrt/Windows.Data.Xml.Dom.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Notifications.h>

class Window
{
public:
	explicit Window(HWND handle) : handle(handle)
	{
	}

	static Window Foreground()
	{
		return Window(GetForegroundWindow());
	}

	// The windows of other virtual desktops are cloaked, so the first usable one is the window used last on this desktop.
	static Window LastUsed()
	{
		HWND found = GetShellWindow();
		EnumWindows(Visit, reinterpret_cast<LPARAM>(&found));
		return Window(found);
	}

	HWND Handle() const
	{
		return handle;
	}

	bool IsUsable() const
	{
		if (!IsWindowVisible(handle) || IsIconic(handle) || handle == GetShellWindow()) return false;
		LONG_PTR style = GetWindowLongPtrW(handle, GWL_EXSTYLE);
		if ((style & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0) return false;
		DWORD cloak = 0;
		return SUCCEEDED(DwmGetWindowAttribute(handle, DWMWA_CLOAKED, &cloak, sizeof(cloak))) && cloak == 0;
	}

	bool IsElsewhere() const
	{
		DWORD cloak = 0;
		if (FAILED(DwmGetWindowAttribute(handle, DWMWA_CLOAKED, &cloak, sizeof(cloak)))) return false;
		return (cloak & DWM_CLOAKED_SHELL) != 0;
	}

	bool IsWaiting() const
	{
		return IsWindow(handle) && IsWindowVisible(handle) && IsElsewhere();
	}

	bool Activate() const
	{
		if (IsIconic(handle)) ShowWindowAsync(handle, SW_RESTORE);
		if (SetForegroundWindow(handle)) return true;
		Wh_Log(L"Windows refused to activate %p", handle);
		return false;
	}

	// Only the active program may pass the focus on. SetForegroundWindow from here is refused, which flashes the other window and leaves typing in this hidden one.
	void Release(Window other) const
	{
		// Not PostMessageW: posted from Explorer, this request arrived naming a window that no longer exists.
		if (!SendNotifyMessageW(handle, WM_SYSCOMMAND, SC_HOTKEY, reinterpret_cast<LPARAM>(other.handle))) Wh_Log(L"%p cannot be asked to pass the focus on", handle);
	}

	std::wstring Path() const
	{
		DWORD id = 0;
		GetWindowThreadProcessId(handle, &id);
		HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, id);
		if (process == nullptr) return {};
		std::wstring path(32768, L'\0');
		DWORD size = static_cast<DWORD>(path.size());
		BOOL known = QueryFullProcessImageNameW(process, 0, path.data(), &size);
		CloseHandle(process);
		path.resize(known ? size : 0);
		return path;
	}

	// The program's own name, such as "Microsoft Edge". A program without one is named by its window title.
	std::wstring Name() const
	{
		std::wstring path = Path();
		std::vector<BYTE> data(GetFileVersionInfoSizeW(path.c_str(), nullptr));
		if (!data.empty() && GetFileVersionInfoW(path.c_str(), 0, static_cast<DWORD>(data.size()), data.data()))
		{
			WORD* language = nullptr;
			wchar_t* name = nullptr;
			UINT size = 0;
			if (VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation", reinterpret_cast<void**>(&language), &size) && size >= 2 * sizeof(WORD))
			{
				wchar_t key[64];
				swprintf_s(key, L"\\StringFileInfo\\%04x%04x\\FileDescription", language[0], language[1]);
				if (VerQueryValueW(data.data(), key, reinterpret_cast<void**>(&name), &size) && size > 1) return name;
			}
		}
		return Title();
	}

	std::wstring Title() const
	{
		wchar_t title[256] = {};
		// GetWindowTextW can wait for the window, which may be busy.
		InternalGetWindowText(handle, title, ARRAYSIZE(title));
		return title;
	}

	// The number Task View shows, or 0 when Windows does not tell it.
	int Desktop() const
	{
		IVirtualDesktopManager* manager = nullptr;
		if (FAILED(CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&manager)))) return 0;
		GUID id = {};
		HRESULT result = manager->GetWindowDesktopId(handle, &id);
		manager->Release();
		if (FAILED(result)) return 0;
		GUID list[128];
		DWORD size = sizeof(list);
		if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops", L"VirtualDesktopIDs", RRF_RT_REG_BINARY, nullptr, list, &size) != ERROR_SUCCESS) return 0;
		GUID* end = list + size / sizeof(GUID);
		GUID* found = std::find(list, end, id);
		return found == end ? 0 : static_cast<int>(found - list) + 1;
	}

private:
	HWND handle;

	static BOOL CALLBACK Visit(HWND handle, LPARAM state)
	{
		// Windows that stay on top come first here, used or not.
		if ((GetWindowLongPtrW(handle, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0 || !Window(handle).IsUsable()) return TRUE;
		*reinterpret_cast<HWND*>(state) = handle;
		return FALSE;
	}
};

// Windows calls this when a notification is clicked, also from the notification center.
struct INotificationActivationCallback : IUnknown
{
	struct Field
	{
		LPCWSTR key;
		LPCWSTR value;
	};

	virtual HRESULT STDMETHODCALLTYPE Activate(LPCWSTR sender, LPCWSTR arguments, const Field* fields, ULONG count) = 0;
};
__CRT_UUID_DECL(INotificationActivationCallback, 0x53E31837, 0x6600, 0x4A81, 0x93, 0x95, 0x75, 0xCF, 0xFE, 0x74, 0x6F, 0x94)

class Activator : public winrt::implements<Activator, INotificationActivationCallback>
{
public:
	using Answer = void(Window caller, bool summoned);

	// The words of the setting. A button puts its word after the window's number, a click on the notification itself puts none.
	static constexpr const wchar_t* GO = L"go";
	static constexpr const wchar_t* BRING = L"bring";

	explicit Activator(Answer* answer) : answer(answer)
	{
	}

	HRESULT STDMETHODCALLTYPE Activate(LPCWSTR, LPCWSTR arguments, const Field*, ULONG) override
	{
		if (arguments == nullptr) return E_INVALIDARG;
		wchar_t* rest = nullptr;
		HWND window = reinterpret_cast<HWND>(wcstoull(arguments, &rest, 10));
		std::wstring word = *rest == L' ' ? rest + 1 : WindhawkUtils::StringSetting::make(L"click").get();
		if (word == GO || word == BRING) answer(Window(window), word == BRING);
		return S_OK;
	}

private:
	Answer* answer;
};

class Factory : public winrt::implements<Factory, IClassFactory>
{
public:
	explicit Factory(Activator::Answer* answer) : answer(answer)
	{
	}

	HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID type, void** result) override
	{
		if (outer != nullptr) return CLASS_E_NOAGGREGATION;
		return winrt::make<Activator>(answer)->QueryInterface(type, result);
	}

	HRESULT STDMETHODCALLTYPE LockServer(BOOL) override
	{
		return S_OK;
	}

private:
	Activator::Answer* answer;
};

// The name Windows knows the mod by. Without it a click on a notification reaches nobody.
class Sender
{
public:
	static constexpr const wchar_t* NAME = L"eccs0103.RespectMyDesktop";

	explicit Sender(Activator::Answer* answer)
	{
		Write(L"DisplayName", L"Respect My Desktop");
		if (std::optional<std::wstring> picture = Draw()) Write(L"IconUri", *picture);
		Write(L"CustomActivator", L"{17EFD254-3839-492E-A443-CEEDF853F67E}");
		// Entries of an earlier run point to windows that may be gone.
		winrt::Windows::UI::Notifications::ToastNotificationManager::History().Clear(NAME);
		// Last: nothing takes it back when a later step fails.
		winrt::check_hresult(CoRegisterClassObject(ACTIVATOR, winrt::make<Factory>(answer).get(), CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE, &cookie));
	}

	Sender(const Sender&) = delete;
	Sender& operator=(const Sender&) = delete;

	~Sender()
	{
		CoRevokeClassObject(cookie);
		RegDeleteTreeW(HKEY_CURRENT_USER, PLACE);
	}

	// Explorer ended before the mod was turned off.
	static bool IsLeft()
	{
		return RegGetValueW(HKEY_CURRENT_USER, PLACE, L"DisplayName", RRF_RT_REG_SZ, nullptr, nullptr, nullptr) == ERROR_SUCCESS;
	}

private:
	static constexpr const wchar_t* PLACE = L"Software\\Classes\\AppUserModelId\\eccs0103.RespectMyDesktop";
	static constexpr GUID ACTIVATOR = { 0x17EFD254, 0x3839, 0x492E, { 0xA4, 0x43, 0xCE, 0xED, 0xF8, 0x53, 0xF6, 0x7E } };

	// "layer-group" of Font Awesome Free 6.7.2 by @fontawesome, https://fontawesome.com/license/free (CC BY 4.0), in two blues, as a PNG. Windows inverts an icon of one colour in a dark notification: blue becomes orange.
	static constexpr const char* PICTURE = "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";

	DWORD cookie = 0;

	// Windows takes the picture only from a file. Windhawk deletes the folder together with the mod.
	static std::optional<std::wstring> Draw()
	{
		wchar_t folder[MAX_PATH];
		BYTE bytes[2048];
		DWORD size = sizeof(bytes);
		if (Wh_GetModStoragePath(folder, ARRAYSIZE(folder)) == 0 || !CryptStringToBinaryA(PICTURE, 0, CRYPT_STRING_BASE64, bytes, &size, nullptr, nullptr)) return std::nullopt;
		std::filesystem::path path = std::filesystem::path(folder) / L"layer-group.png";
		std::ofstream file(path, std::ios::binary);
		file.write(reinterpret_cast<const char*>(bytes), size);
		file.close();
		if (file) return path.wstring();
		Wh_Log(L"The picture was not written: %s", path.c_str());
		return std::nullopt;
	}

	static void Write(const wchar_t* key, const std::wstring& value)
	{
		winrt::check_win32(RegSetKeyValueW(HKEY_CURRENT_USER, PLACE, key, REG_SZ, value.c_str(), static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t))));
	}
};

// Do Not Disturb, turned on by you or by Windows.
class Silence
{
public:
	Silence(HWND listener, UINT message) : manager(winrt::Windows::UI::Notifications::ToastNotificationManager::GetDefault())
	{
		token = manager.NotificationModeChanged([listener, message](const auto&, const auto&) { PostMessageW(listener, message, 0, 0); });
	}

	Silence(const Silence&) = delete;
	Silence& operator=(const Silence&) = delete;

	~Silence()
	{
		manager.NotificationModeChanged(token);
	}

	bool IsOn() const
	{
		return manager.NotificationMode() != winrt::Windows::UI::Notifications::ToastNotificationMode::Unrestricted;
	}

private:
	winrt::Windows::UI::Notifications::ToastNotificationManagerForUser manager;
	winrt::event_token token;
};

// One entry in the notification center. It leaves together with this object.
class Notice
{
public:
	Notice(const std::wstring& name, Window target, const std::wstring& title, const std::wstring& text, std::chrono::seconds life, bool choice) : tag(name)
	{
		winrt::Windows::Data::Xml::Dom::XmlDocument document;
		std::wstring place = std::to_wstring(reinterpret_cast<uintptr_t>(target.Handle()));
		std::wstring buttons = choice ? L"<actions><action content=\"Go there\" arguments=\"" + place + L" " + Activator::GO + L"\"/><action content=\"Bring it here\" arguments=\"" + place + L" " + Activator::BRING + L"\"/></actions>" : L"";
		document.LoadXml(L"<toast launch=\"" + place + L"\"><visual><binding template=\"ToastGeneric\"><text/><text/></binding></visual><audio silent=\"true\"/>" + buttons + L"</toast>");
		auto lines = document.GetElementsByTagName(L"text");
		lines.Item(0).InnerText(title);
		lines.Item(1).InnerText(text);
		winrt::Windows::UI::Notifications::ToastNotification toast(document);
		toast.Tag(tag);
		toast.Group(GROUP);
		toast.ExpirationTime(winrt::clock::now() + life);
		toast.ExpiresOnReboot(true);
		winrt::Windows::UI::Notifications::ToastNotificationManager::CreateToastNotifier(Sender::NAME).Show(toast);
	}

	Notice(const Notice&) = delete;
	Notice& operator=(const Notice&) = delete;

	~Notice()
	{
		try
		{
			winrt::Windows::UI::Notifications::ToastNotificationManager::History().Remove(tag, GROUP, Sender::NAME);
		}
		catch (const winrt::hresult_error& error)
		{
			Wh_Log(L"Windows did not remove the notification: %08X", static_cast<unsigned>(error.code()));
		}
	}

private:
	static constexpr const wchar_t* GROUP = L"calls";

	winrt::hstring tag;
};

// A window that waits for you: its notification, and the watch that reports when the window closes or hides.
class Call
{
public:
	Call(Window caller, WINEVENTPROC watcher) : notice(std::to_wstring(reinterpret_cast<uintptr_t>(caller.Handle())), caller, caller.Name() + L" is calling", Place(caller) + L": " + caller.Title(), std::chrono::minutes(30), true)
	{
		DWORD process = 0;
		DWORD thread = GetWindowThreadProcessId(caller.Handle(), &process);
		watch = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, watcher, process, thread, WINEVENT_OUTOFCONTEXT);
		if (watch == nullptr) Wh_Log(L"%p cannot be watched", caller.Handle());
	}

	Call(const Call&) = delete;
	Call& operator=(const Call&) = delete;

	~Call()
	{
		if (watch != nullptr) UnhookWinEvent(watch);
	}

private:
	Notice notice;
	HWINEVENTHOOK watch = nullptr;

	static std::wstring Place(Window caller)
	{
		int desktop = caller.Desktop();
		return desktop == 0 ? L"Another desktop" : L"Desktop " + std::to_wstring(desktop);
	}
};

class Keeper
{
public:
	static bool Start()
	{
		// Windows also starts Explorer for single folder windows. Only the one that shows the desktop switches desktops.
		DWORD process = GetCurrentProcessId();
		if (HWND desktop = GetShellWindow(); desktop != nullptr) GetWindowThreadProcessId(desktop, &process);
		if (process != GetCurrentProcessId()) return false;
		HMODULE shell = LoadLibraryExW(L"twinui.pcshell.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
		if (shell == nullptr) return false;
		std::promise<HWND> ready;
		std::future<HWND> created = ready.get_future();
		worker = std::thread(Run, std::move(ready));
		desk = created.get();
		// twinui.pcshell.dll
		WindhawkUtils::SYMBOL_HOOK hooks[] = {
			{ { L"public: virtual long __cdecl CVirtualDesktopForegroundPolicy::ForegroundViewChanged(struct IVirtualDesktopManagerPrivate *,struct IVirtualDesktopSwitchAnimator *,struct IApplicationView *)" }, &changeOriginal, Change },
			{ { L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktopInternal(struct IVirtualDesktop *)" }, &switchOriginal, Switch },
			{ { L"public: virtual long __cdecl CVirtualDesktopManager::GetCurrentDesktopInternal(struct IVirtualDesktop * *)" }, &currentOriginal },
			{ { L"public: virtual long __cdecl CVirtualDesktopManager::MoveViewToDesktopInternal(struct IApplicationView *,struct IVirtualDesktop *)" }, &moveOriginal },
		};
		if (desk != nullptr && WindhawkUtils::HookSymbols(shell, hooks, ARRAYSIZE(hooks))) return true;
		Stop();
		return false;
	}

	static void Stop()
	{
		if (desk != nullptr) PostMessageW(desk, WM_CLOSE, 0, 0);
		worker->join();
		worker.reset();
	}

private:
	using ChangeFunction = HRESULT(void* policy, void* manager, void* animator, void* view);
	using SwitchFunction = HRESULT(void* manager, void* desktop);
	using CurrentFunction = HRESULT(void* manager, IUnknown** desktop);
	using MoveFunction = HRESULT(void* manager, void* view, void* desktop);

	static constexpr UINT CALL = WM_APP;
	static constexpr UINT VISIT = WM_APP + 1;
	static constexpr UINT GONE = WM_APP + 2;
	static constexpr UINT MODE = WM_APP + 3;
	static constexpr UINT ANSWER = WM_APP + 4;
	static constexpr ULONGLONG PAUSE = 60000;

	inline static ChangeFunction* changeOriginal = nullptr;
	inline static SwitchFunction* switchOriginal = nullptr;
	inline static CurrentFunction* currentOriginal = nullptr;
	inline static MoveFunction* moveOriginal = nullptr;
	inline static HWND recent = nullptr;
	// What belongs to the worker ends with it. When Explorer ends, the worker is already gone, and cleaning up from another thread could hang or crash.
	[[clang::no_destroy]] inline static std::optional<std::thread> worker;
	inline static HWND desk = nullptr;
	inline static std::atomic<HWND> chosen = nullptr;
	inline static std::atomic<HWND> summoned = nullptr;
	inline static thread_local void* active = nullptr;
	[[clang::no_destroy]] inline static std::optional<Sender> sender;
	[[clang::no_destroy]] inline static std::optional<Silence> silence;
	[[clang::no_destroy]] inline static std::optional<std::map<HWND, Call>> waiting;
	inline static std::map<HWND, ULONGLONG> calls;
	inline static std::vector<HWND> missed;
	[[clang::no_destroy]] inline static std::optional<Notice> summary;

	// Runs when any window becomes active. A desktop switch inside it was caused by a program, never by your navigation.
	static HRESULT Change(void* policy, void* manager, void* animator, void* view)
	{
		void* outer = std::exchange(active, view);
		HRESULT result = changeOriginal(policy, manager, animator, view);
		active = outer;
		PostMessageW(desk, VISIT, 0, reinterpret_cast<LPARAM>(Window::Foreground().Handle()));
		return result;
	}

	// The call is handled on the worker: changing the focus inside the shell's own call would enter it again.
	static HRESULT Switch(void* manager, void* desktop)
	{
		HWND handle = Window::Foreground().Handle();
		if (active == nullptr || Take(chosen, handle)) return switchOriginal(manager, desktop);
		if (Take(summoned, handle) && Bring(manager)) return S_OK;
		PostMessageW(desk, CALL, 0, reinterpret_cast<LPARAM>(handle));
		return S_OK;
	}

	static bool Take(std::atomic<HWND>& choice, HWND handle)
	{
		return handle != nullptr && choice.compare_exchange_strong(handle, nullptr);
	}

	// Runs where the shell was about to switch, so the shell already holds the lock that a move needs.
	static bool Bring(void* manager)
	{
		IUnknown* desktop = nullptr;
		if (FAILED(currentOriginal(manager, &desktop)) || desktop == nullptr) return false;
		HRESULT result = moveOriginal(manager, active, desktop);
		desktop->Release();
		if (FAILED(result)) Wh_Log(L"Windows did not move the window: %08X", static_cast<unsigned>(result));
		return SUCCEEDED(result);
	}

	static void Run(std::promise<HWND> ready)
	{
		HRESULT result = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
		HMODULE module = nullptr;
		GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(Receive), &module);
		WNDCLASSW type = {};
		type.lpfnWndProc = Receive;
		type.hInstance = module;
		type.lpszClassName = L"RespectMyDesktop";
		RegisterClassW(&type);
		HWND window = CreateWindowExW(0, type.lpszClassName, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, module, nullptr);
		waiting.emplace();
		ready.set_value(window);
		MSG message;
		while (window != nullptr && GetMessageW(&message, nullptr, 0, 0) > 0) DispatchMessageW(&message);
		summary.reset();
		waiting.reset();
		silence.reset();
		sender.reset();
		UnregisterClassW(type.lpszClassName, module);
		if (SUCCEEDED(result)) CoUninitialize();
	}

	static LRESULT CALLBACK Receive(HWND window, UINT message, WPARAM first, LPARAM second)
	{
		Window caller(reinterpret_cast<HWND>(second));
		switch (message)
		{
		case CALL:
			Hold(caller);
			return 0;
		case VISIT:
			// After a crash of Explorer the old notifications must go.
			if (!sender && Sender::IsLeft()) Prepare();
			if (Window now = Window::Foreground(); now.IsUsable()) recent = now.Handle();
			if (std::erase_if(*waiting, [](const auto& call) { return !Window(call.first).IsWaiting(); }) > 0) summary.reset();
			return 0;
		case GONE:
			if (waiting->erase(caller.Handle()) > 0) summary.reset();
			return 0;
		case MODE:
			Remind();
			return 0;
		case ANSWER:
			Accept(caller, first != 0);
			return 0;
		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
		default:
			return DefWindowProcW(window, message, first, second);
		}
	}

	// Explorer can run several processes. Only the one with the taskbar ever gets here, so only it registers the sender.
	static bool Prepare()
	{
		try
		{
			if (!sender) sender.emplace(Reply);
			if (!silence) silence.emplace(desk, MODE);
			return true;
		}
		catch (const winrt::hresult_error& error)
		{
			Wh_Log(L"Windows refused the sender: %08X", static_cast<unsigned>(error.code()));
			return false;
		}
	}

	// A window reports its end before it is gone, so IsWindow cannot be asked here.
	static void CALLBACK Watch(HWINEVENTHOOK, DWORD event, HWND window, LONG object, LONG child, DWORD, DWORD)
	{
		if (object != OBJID_WINDOW || child != CHILDID_SELF || event == EVENT_OBJECT_SHOW) return;
		PostMessageW(desk, event == EVENT_OBJECT_DESTROY ? GONE : VISIT, 0, reinterpret_cast<LPARAM>(window));
	}

	static void Hold(Window caller)
	{
		if (!caller.IsElsewhere()) return;
		if (Window::Foreground().Handle() == caller.Handle()) caller.Release(Window(recent).IsUsable() ? Window(recent) : Window::LastUsed());
		ULONGLONG now = GetTickCount64();
		std::erase_if(calls, [now](const auto& call) { return now - call.second >= PAUSE; });
		if (!Prepare() || !calls.try_emplace(caller.Handle(), now).second) return;
		waiting->erase(caller.Handle());
		try
		{
			waiting->try_emplace(caller.Handle(), caller, Watch);
			std::erase(missed, caller.Handle());
			if (silence->IsOn()) missed.push_back(caller.Handle());
		}
		catch (const winrt::hresult_error& error)
		{
			Wh_Log(L"Windows refused the notification: %08X", static_cast<unsigned>(error.code()));
		}
	}

	static void Remind()
	{
		try
		{
			if (silence->IsOn()) return;
			std::erase_if(missed, [](HWND handle) { return !waiting->contains(handle) || !Window(handle).IsWaiting(); });
			if (missed.empty()) return;
			std::wstring names;
			for (HWND handle : missed) names = Window(handle).Name() + (names.empty() ? L"" : L", ") + names;
			std::wstring title = missed.size() == 1 ? L"A window waits for you" : std::to_wstring(missed.size()) + L" windows wait for you";
			summary.reset();
			summary.emplace(L"summary", Window(missed.back()), title, names, std::chrono::seconds(15), missed.size() == 1);
			missed.clear();
		}
		catch (const winrt::hresult_error& error)
		{
			Wh_Log(L"Windows refused the summary: %08X", static_cast<unsigned>(error.code()));
		}
	}

	// A click can arrive in the middle of other work of the worker, so the answer waits for its turn.
	static void Reply(Window caller, bool summon)
	{
		PostMessageW(desk, ANSWER, summon, reinterpret_cast<LPARAM>(caller.Handle()));
	}

	static void Accept(Window caller, bool summon)
	{
		summary.reset();
		if (waiting->erase(caller.Handle()) == 0 || !IsWindow(caller.Handle()))
		{
			try
			{
				summary.emplace(L"summary", caller, L"This window no longer waits", L"It was closed, or you already visited it.", std::chrono::seconds(15), false);
			}
			catch (const winrt::hresult_error& error)
			{
				Wh_Log(L"Windows refused the late answer: %08X", static_cast<unsigned>(error.code()));
			}
			return;
		}
		calls.erase(caller.Handle());
		std::atomic<HWND>& choice = summon ? summoned : chosen;
		choice = caller.Handle();
		if (!caller.Activate()) choice = nullptr;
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
