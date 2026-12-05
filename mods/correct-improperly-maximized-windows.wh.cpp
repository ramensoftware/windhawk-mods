// ==WindhawkMod==
// @id              correct-improperly-maximized-windows
// @name            Correct Improperly Maximized Windows
// @description     Detects and corrects windows that have been improperly maximized after a display change
// @version         1.0
// @author          grable
// @github          https://github.com/grable0
// @include         windhawk.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Correct Improperly Maximized Windows
Listens to display resolution change events and detects and corrects any windows that have been improperly maximized.

These windows usually manifest when some windows fail to restore their maximized
size after a display change using an older API, usually older games and such.

It also only considers windows SMALLER than the desktop to be improperly sized.

---
### Notes
This mod uses windhawk in tool mode, its the only way to catch display change events without interfering with windhawk itself

## Compatibility
- Only corrects windows on the primary monitor
- Caches resolution and desktop work area **once**, disable and re-enable the mod if changed externally

*/
// ==/WindhawkModReadme==

#include <stdio.h>
#include <wchar.h>

#define HIDDEN_WINDOW_TITLE L"Windhawk-ToolMod: Correct Improperly Maximized Windows"
#define HIDDEN_WINDOW_CLASS L"Windhawk-ToolMod:CorrectImproperlyMaximizedWindows"

enum {
	CORRECT_WINDOWS = 1 << 0,
};

struct hidden_window {
	int flags;
	int resw;
	int resh;
	int deskw;
	int deskh;
	HWND wnd;
	HANDLE quit;
};

// log each corrected window, potentially expensive
static int logging_enabled = 0;

static HANDLE g_thread = NULL;

static int detect_improperly_maximized_window( HWND hwnd, int deskw, int deskh, int flags);

static BOOL CALLBACK detect_improperly_maximized_windows_enumfn( HWND hwnd, LPARAM lparam) {
	struct hidden_window* hidden_window = (struct hidden_window*)lparam;
	detect_improperly_maximized_window( hwnd, hidden_window->deskw, hidden_window->deskh, hidden_window->flags);
	return 1;
}

static LRESULT CALLBACK hidden_window_proc( HWND hwnd, UINT msgid, WPARAM wparam, LPARAM lparam) {
    switch (msgid) {
        case WM_DISPLAYCHANGE: {            
            struct hidden_window* hidden_window = (struct hidden_window*)GetWindowLongPtr( hwnd, 0);
            int w = lparam & 0xFFFF;
            int h = lparam >> 16;

            if (w == hidden_window->resw && h == hidden_window->resh) {
                Wh_Log(L"Display restored: %dx%d, running detection + correction", w, h);
                EnumWindows( detect_improperly_maximized_windows_enumfn, (LPARAM)hidden_window);
            } else {
                Wh_Log(L"Display changed: %dx%d", w, h);
            }
            return 0;
        }

        case WM_KILLFOCUS:
        case WM_SETFOCUS:
            return 0;

				case WM_GETTEXTLENGTH:
						return sizeof(HIDDEN_WINDOW_TITLE) - 1;
				
				case WM_GETTEXT:
						return snprintf( (char*)lparam, wparam, "%S", HIDDEN_WINDOW_TITLE);        

        case WM_CREATE:
            SetWindowLongPtrW( hwnd, 0, (LONG_PTR)((LPCREATESTRUCT)lparam)->lpCreateParams);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
    }

	return DefWindowProc( hwnd, msgid, wparam, lparam);
}

static int detect_improperly_maximized_window( HWND hwnd, int deskw, int deskh, int flags) {
	// Only the primary monitor is supported; leave windows on other monitors alone.
	HMONITOR primary = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
	if (MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) != primary)
    return 0;
	
	if (!IsWindowVisible(hwnd))
		return 0;

	WINDOWPLACEMENT wp = { sizeof wp };
	if (!GetWindowPlacement( hwnd, &wp))
		return 0;

	if (wp.showCmd != SW_MAXIMIZE && wp.showCmd != SW_SHOWMAXIMIZED)
		return 0;

	RECT rect;
	GetWindowRect(hwnd, &rect);
	int w = rect.right - rect.left;
	int h = rect.bottom - rect.top;

	if (w == 0 && h == 0)
		return 0;

	// this accounts for maximized windows below 0,0
	w += wp.ptMaxPosition.x;
	h += wp.ptMaxPosition.y;

	if (w < deskw || h < deskh) {

		if (flags & CORRECT_WINDOWS) {
			// restore+maximize puts the window back to its original size again
			wp.flags = 0;
			wp.showCmd = SW_RESTORE;
			SetWindowPlacement( hwnd, &wp);
			Sleep(10); // try to be nice
			wp.showCmd = SW_MAXIMIZE;
			SetWindowPlacement( hwnd, &wp);
		}

		if (logging_enabled) {
			wchar_t text[256] = L"\0";
			wchar_t file[256] = L"\0";
			DWORD pid;
			GetWindowThreadProcessId( hwnd, &pid);
			GetWindowTextW( hwnd, text, sizeof text / 2);
			//GetModuleFileNameW( (HMODULE)GetClassLongPtr(hwnd, GCLP_HMODULE), file, sizeof file / 2);
			Wh_Log( L"%c[%d, %d] %d %s \"%s\"\n", (flags & CORRECT_WINDOWS) ? '*' : ' ', w, h, pid, file, text);
		}
		
		return 1;
	}

	return 0;
}

static int create_hidden_window( struct hidden_window* hidden_window) {
	WNDCLASSW wc = {};
	wc.lpfnWndProc = hidden_window_proc;
    wc.cbWndExtra = sizeof(hidden_window);
	wc.hInstance = GetModuleHandle(NULL);
	wc.lpszClassName = HIDDEN_WINDOW_CLASS;
	if (!RegisterClassW(&wc))
		return 0;

	// create the most hidden window possible
	HWND wnd = CreateWindowExW( WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, HIDDEN_WINDOW_CLASS,
															HIDDEN_WINDOW_TITLE, WS_OVERLAPPED | WS_DISABLED,
															0, 0, 0, 0,
															NULL, NULL, wc.hInstance, hidden_window);
	if (!wnd)
		goto fail;

	hidden_window->wnd = wnd;
	return 1;
	
fail:
	UnregisterClassW( wc.lpszClassName, wc.hInstance);
	return 0;
}	

static void pump_hidden_window(struct hidden_window* hidden_window) {
    MSG msg;
    for (;;) {
        DWORD result = MsgWaitForMultipleObjects(1, &hidden_window->quit, FALSE,
                                                 INFINITE, QS_ALLINPUT);
        if (result == WAIT_OBJECT_0) {
            DestroyWindow(hidden_window->wnd);  // WM_DESTROY posts WM_QUIT
        } else if (result != WAIT_OBJECT_0 + 1) {
            return;
        }

        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT)
                return;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
}

static void free_hidden_window(struct hidden_window* hidden_window) {
    UnregisterClassW(HIDDEN_WINDOW_CLASS, GetModuleHandleW(NULL));
}

static int get_configured_resolution( int* w, int* h) {
	DEVMODE devmode = { .dmSize = sizeof devmode };
	if (EnumDisplaySettings( NULL, ENUM_REGISTRY_SETTINGS, &devmode)) {
        *w = devmode.dmPelsWidth;
        *h = devmode.dmPelsHeight;
	} else {
		*w = GetSystemMetrics(SM_CXSCREEN);
		*h = GetSystemMetrics(SM_CYSCREEN);
	}
    return 1;
}

static int get_desktop_resolution( int* w, int* h) {
	RECT desktoprect;
	if (!SystemParametersInfo( SPI_GETWORKAREA, 0, &desktoprect, 0))
        return 0;
	*w = desktoprect.right - desktoprect.left;
	*h = desktoprect.bottom - desktoprect.top;
    return 1;
}

static DWORD WINAPI hidden_window_thread( LPVOID ptr) {
	struct hidden_window* hidden_window = (struct hidden_window*)ptr;

	if (!create_hidden_window(hidden_window)) {
        Wh_Log(L"Failed to create hidden window");
	    return 1;
	}

	Wh_Log(L"Listening for display change messages...");

	pump_hidden_window(hidden_window);

	Wh_Log(L"Stopped listening for display change messages");

	free_hidden_window(hidden_window);
	return 0;
}


static struct hidden_window ctx = { .flags = CORRECT_WINDOWS };

BOOL WhTool_ModInit() {
    Wh_Log(L"Init");

    if (!get_configured_resolution( &ctx.resw, &ctx.resh)) {
        Wh_Log(L"Failed to get configured resolution");
        return FALSE;
    }

    if (!get_desktop_resolution( &ctx.deskw, &ctx.deskh)) {
        Wh_Log(L"Failed to get desktop resolution");
        return FALSE;
    }

    Wh_Log(L"configured: %dx%d", ctx.resw, ctx.resh);
    Wh_Log(L"desktop:    %dx%d", ctx.deskw, ctx.deskh);

    ctx.quit = CreateEventW( NULL, 0, 0, NULL);

    g_thread = CreateThread( NULL, 0, hidden_window_thread, &ctx, 0, NULL);
    if (!g_thread) {
				CloseHandle(ctx.quit);
        Wh_Log(L"Failed to create thread");
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninit");

    SetEvent(ctx.quit);
    WaitForSingleObject( g_thread, INFINITE);
    CloseHandle(g_thread);
    CloseHandle(ctx.quit);
}

void WhTool_ModSettingsChanged() {
    // none...
}



////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
