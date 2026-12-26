// ==WindhawkMod==
// @id              fix-desktop-rename-box-size
// @name            Fix Desktop Rename Box Size
// @description     Dynamically resizes the desktop icon rename box using ListView spacing and font metrics to fix clipping at high DPI
// @version         0.1
// @author          Choultion-Rudas
// @github          https://github.com/Choultion-Rudas
// @include         explorer.exe
// @compilerOptions -lgdi32 -lcomctl32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Fix Desktop Rename Box Size

Fixes a Windows high-DPI issue (commonly seen at 175%+ scaling) where the
desktop icon inline rename box becomes too narrow or stays one line tall,
clipping text down to a single character.

The mod dynamically computes the rename box bounds from:
- The desktop `SysListView32` column spacing (`LVM_GETITEMSPACING`)
- The `Edit` control's font metrics, margins, and border sizes
- The actual wrapped line count (`EM_GETLINECOUNT`)

Works across DPI scaling levels and desktop icon sizes.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <commctrl.h>
#include <algorithm>
#include <atomic>
#include <vector>

std::atomic<HWND> g_desktopEditWnd{nullptr};
UINT g_uninitMsg = 0;
thread_local bool g_inSync = false;

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;

UINT GetWindowDpiSafe(HWND hWnd)
{
	using GetDpiForWindow_t = UINT(WINAPI *)(HWND);
	static auto pGetDpiForWindow = (GetDpiForWindow_t)GetProcAddress(
		GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");

	UINT dpi = pGetDpiForWindow ? pGetDpiForWindow(hWnd) : 0;
	if (dpi == 0)
	{
		HDC hdc = GetDC(hWnd);
		if (hdc)
		{
			dpi = (UINT)GetDeviceCaps(hdc, LOGPIXELSX);
			ReleaseDC(hWnd, hdc);
		}
	}
	return dpi > 0 ? dpi : 96;
}

int GetSystemMetricsForDpiSafe(int nIndex, UINT dpi)
{
	using GetSystemMetricsForDpi_t = int(WINAPI *)(int, UINT);
	static auto pGetSystemMetricsForDpi = (GetSystemMetricsForDpi_t)GetProcAddress(
		GetModuleHandleW(L"user32.dll"), "GetSystemMetricsForDpi");

	if (pGetSystemMetricsForDpi)
	{
		return pGetSystemMetricsForDpi(nIndex, dpi);
	}
	return MulDiv(GetSystemMetrics(nIndex), dpi, 96);
}

bool IsDesktopListView(HWND hWnd)
{
	if (!hWnd)
		return false;
	WCHAR cls[64];
	if (!GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) || _wcsicmp(cls, L"SysListView32") != 0)
	{
		return false;
	}
	HWND hDefView = GetParent(hWnd);
	if (!hDefView || !GetClassNameW(hDefView, cls, ARRAYSIZE(cls)) || _wcsicmp(cls, L"SHELLDLL_DefView") != 0)
	{
		return false;
	}
	HWND hShell = GetParent(hDefView);
	if (!hShell || !GetClassNameW(hShell, cls, ARRAYSIZE(cls)))
	{
		return false;
	}
	return _wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0;
}

bool GetRectInParent(HWND hWnd, HWND hParent, RECT &outRc)
{
	if (!hWnd || !hParent || !GetWindowRect(hWnd, &outRc))
		return false;
	MapWindowPoints(HWND_DESKTOP, hParent, (LPPOINT)&outRc, 2);
	return true;
}

void InvalidateUncoveredIfNeeded(HWND hWnd, HWND hParent, bool hasOld, const RECT &rcOld)
{
	if (!hasOld || !hParent)
		return;
	RECT rcNew{};
	if (!GetRectInParent(hWnd, hParent, rcNew) ||
		rcNew.left > rcOld.left || rcNew.top > rcOld.top ||
		rcNew.right < rcOld.right || rcNew.bottom < rcOld.bottom)
	{
		InvalidateRect(hParent, &rcOld, TRUE);
	}
}

int GetDesktopCellWidth(HWND hListView, UINT dpi)
{
	if (hListView)
	{
		DWORD spacing = (DWORD)SendMessageW(hListView, LVM_GETITEMSPACING, FALSE, 0);
		int cellW = LOWORD(spacing);
		if (cellW > 0)
		{
			return cellW;
		}
	}
	using SystemParametersInfoForDpi_t = BOOL(WINAPI *)(UINT, UINT, PVOID, UINT, UINT);
	static auto pSpiForDpi = (SystemParametersInfoForDpi_t)GetProcAddress(
		GetModuleHandleW(L"user32.dll"), "SystemParametersInfoForDpi");
	int spiW = 0;
	if (pSpiForDpi && pSpiForDpi(SPI_ICONHORIZONTALSPACING, 0, &spiW, 0, dpi) && spiW > 0)
	{
		return spiW;
	}
	return MulDiv(75, dpi, 96);
}

int CalculateNeededWidth(HWND hWnd, HWND hParent, UINT dpi)
{
	int maxW = GetDesktopCellWidth(hParent, dpi);

	RECT rcWin{}, rcCli{};
	int ncW = 0;
	if (GetWindowRect(hWnd, &rcWin) && GetClientRect(hWnd, &rcCli))
	{
		ncW = (rcWin.right - rcWin.left) - (rcCli.right - rcCli.left);
	}
	LRESULT margins = SendMessageW(hWnd, EM_GETMARGINS, 0, 0);
	int editMargins = LOWORD(margins) + HIWORD(margins);
	int borderX = GetSystemMetricsForDpiSafe(SM_CXBORDER, dpi);

	HDC hdc = GetDC(hWnd);
	if (!hdc)
		return maxW;

	HFONT hFont = (HFONT)SendMessageW(hWnd, WM_GETFONT, 0, 0);
	HGDIOBJ oldFont = SelectObject(hdc, hFont ? hFont : GetStockObject(DEFAULT_GUI_FONT));

	TEXTMETRICW tm{};
	GetTextMetricsW(hdc, &tm);
	int aveCharW = std::max(1, (int)tm.tmAveCharWidth);

	int padX = ncW + editMargins + borderX + aveCharW;
	int minW = std::min(maxW, 4 * aveCharW + padX);

	int textLen = GetWindowTextLengthW(hWnd);
	int textW = 0;
	if (textLen > 0)
	{
		std::vector<WCHAR> buf(textLen + 1, L'\0');
		GetWindowTextW(hWnd, buf.data(), textLen + 1);
		RECT rcSingle{0, 0, 0, 0};
		DrawTextW(hdc, buf.data(), textLen, &rcSingle,
				  DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
		textW = (int)(rcSingle.right - rcSingle.left);
	}

	SelectObject(hdc, oldFont);
	ReleaseDC(hWnd, hdc);

	return std::clamp(textW + padX, minW, maxW);
}

int CalculateExactHeight(HWND hWnd, UINT dpi)
{
	int lines = (int)SendMessageW(hWnd, EM_GETLINECOUNT, 0, 0);
	if (lines < 1)
		lines = 1;

	int lineH = 0;
	HDC hdc = GetDC(hWnd);
	if (hdc)
	{
		HFONT hFont = (HFONT)SendMessageW(hWnd, WM_GETFONT, 0, 0);
		HGDIOBJ oldFont = SelectObject(hdc, hFont ? hFont : GetStockObject(DEFAULT_GUI_FONT));
		TEXTMETRICW tm{};
		if (GetTextMetricsW(hdc, &tm) && tm.tmHeight > 0)
		{
			lineH = tm.tmHeight + tm.tmExternalLeading;
		}
		SelectObject(hdc, oldFont);
		ReleaseDC(hWnd, hdc);
	}
	if (lineH <= 0)
	{
		lineH = MulDiv(16, dpi, 96);
	}

	RECT rcWin{}, rcCli{}, rcFmt{};
	int ncH = 0;
	if (GetWindowRect(hWnd, &rcWin) && GetClientRect(hWnd, &rcCli))
	{
		ncH = (rcWin.bottom - rcWin.top) - (rcCli.bottom - rcCli.top);
	}
	SendMessageW(hWnd, EM_GETRECT, 0, (LPARAM)&rcFmt);
	long topMargin = std::max(0L, rcFmt.top);
	int borderY = GetSystemMetricsForDpiSafe(SM_CYBORDER, dpi);

	int padY = ncH + (int)topMargin * 2 + borderY;
	return lines * lineH + padY;
}

void AdjustEditBounds(HWND hWnd, HWND hParent, int &x, int &y, int &cx, int &cy, bool hasValidXY, bool *outForceMove)
{
	UINT dpi = GetWindowDpiSafe(hWnd);
	int neededW = CalculateNeededWidth(hWnd, hParent, dpi);
	int newCx = std::max(cx, neededW);

	RECT rcWin{};
	int curWinW = 0, curWinH = 0;
	if (GetWindowRect(hWnd, &rcWin))
	{
		curWinW = rcWin.right - rcWin.left;
		curWinH = rcWin.bottom - rcWin.top;
		if (curWinW != newCx && SetWindowPos_Original)
		{
			SetWindowPos_Original(
				hWnd, nullptr, 0, 0, newCx, curWinH,
				SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
		}
	}

	int newCy = CalculateExactHeight(hWnd, dpi);

	RECT rcParent{};
	bool hasParentRect = hParent && GetClientRect(hParent, &rcParent);

	if (hasValidXY)
	{
		if (newCx != cx)
		{
			x -= (newCx - cx) / 2;
			if (hasParentRect && x + newCx > rcParent.right)
				x = rcParent.right - newCx;
			if (x < 0)
				x = 0;
		}
	}
	else if (hParent && GetWindowRect(hWnd, &rcWin))
	{
		MapWindowPoints(HWND_DESKTOP, hParent, (LPPOINT)&rcWin, 2);
		if (newCx != curWinW)
		{
			int curX = rcWin.left - (newCx - curWinW) / 2;
			if (hasParentRect && curX + newCx > rcParent.right)
				curX = rcParent.right - newCx;
			if (curX < 0)
				curX = 0;
			x = curX;
			y = rcWin.top;
			if (outForceMove)
				*outForceMove = true;
		}
	}

	cx = newCx;
	cy = newCy;
}

void SyncDesktopEditSize(HWND hWnd)
{
	if (g_inSync || !hWnd || !IsWindow(hWnd))
		return;
	HWND hParent = GetParent(hWnd);
	if (!IsDesktopListView(hParent))
		return;

	g_inSync = true;
	RECT rcOld{};
	if (GetRectInParent(hWnd, hParent, rcOld))
	{
		int curW = rcOld.right - rcOld.left;
		int curH = rcOld.bottom - rcOld.top;
		int x = rcOld.left;
		int y = rcOld.top;
		int cx = curW;
		int cy = curH;
		bool forceMove = false;
		AdjustEditBounds(hWnd, hParent, x, y, cx, cy, false, &forceMove);
		if (cx != curW || cy != curH || forceMove)
		{
			UINT flags = SWP_NOZORDER | SWP_NOACTIVATE | (forceMove ? 0 : SWP_NOMOVE);
			SetWindowPos_Original(hWnd, nullptr, x, y, cx, cy, flags);
			InvalidateUncoveredIfNeeded(hWnd, hParent, true, rcOld);
		}
	}
	g_inSync = false;
}

LRESULT CALLBACK EditSubclassProc(
	HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
	UINT_PTR uIdSubclass, DWORD_PTR dwRefData)
{
	if (g_uninitMsg && uMsg == g_uninitMsg)
	{
		RemoveWindowSubclass(hWnd, EditSubclassProc, uIdSubclass);
		if (g_desktopEditWnd.load() == hWnd)
		{
			g_desktopEditWnd = nullptr;
		}
		return 0;
	}

	if (uMsg == WM_NCDESTROY)
	{
		RemoveWindowSubclass(hWnd, EditSubclassProc, uIdSubclass);
		if (g_desktopEditWnd.load() == hWnd)
		{
			g_desktopEditWnd = nullptr;
		}
		return DefSubclassProc(hWnd, uMsg, wParam, lParam);
	}

	LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);

	if (uMsg == WM_SETTEXT || uMsg == WM_SETFONT ||
		(uMsg == WM_SHOWWINDOW && wParam == TRUE) ||
		uMsg == WM_CHAR || uMsg == WM_PASTE || uMsg == WM_CUT || uMsg == WM_CLEAR)
	{
		SyncDesktopEditSize(hWnd);
	}
	return res;
}

void EnsureSubclassed(HWND hWnd)
{
	if (!hWnd)
		return;
	DWORD_PTR dummy = 0;
	if (!GetWindowSubclass(hWnd, EditSubclassProc, 1, &dummy))
	{
		SetWindowSubclass(hWnd, EditSubclassProc, 1, 0);
	}
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

HWND WINAPI CreateWindowExW_Hook(
	DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle,
	int X, int Y, int nWidth, int nHeight,
	HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam)
{
	bool isTargetParent = hWndParent && IsDesktopListView(hWndParent);
	HWND hWnd = CreateWindowExW_Original(
		dwExStyle, lpClassName, lpWindowName, dwStyle,
		X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);

	if (hWnd && isTargetParent)
	{
		WCHAR cls[32];
		if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) && _wcsicmp(cls, L"Edit") == 0)
		{
			g_desktopEditWnd = hWnd;
			if (nWidth > 0 && nHeight > 0)
			{
				int x = X, y = Y, w = nWidth, h = nHeight;
				AdjustEditBounds(hWnd, hWndParent, x, y, w, h, true, nullptr);
				if (w != nWidth || h != nHeight || x != X)
				{
					SetWindowPos(hWnd, nullptr, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
				}
			}
		}
	}
	return hWnd;
}

BOOL WINAPI SetWindowPos_Hook(
	HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags)
{
	HWND hParent = hWnd ? GetParent(hWnd) : nullptr;
	if (!g_inSync && hWnd && hWnd == g_desktopEditWnd.load() && IsDesktopListView(hParent))
	{
		EnsureSubclassed(hWnd);
		if (!(uFlags & SWP_NOSIZE))
		{
			RECT rcOld{};
			bool hasOld = GetRectInParent(hWnd, hParent, rcOld);

			bool forceMove = false;
			AdjustEditBounds(hWnd, hParent, X, Y, cx, cy, !(uFlags & SWP_NOMOVE), &forceMove);
			if (forceMove)
			{
				uFlags &= ~SWP_NOMOVE;
			}

			BOOL res = SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
			InvalidateUncoveredIfNeeded(hWnd, hParent, hasOld, rcOld);
			return res;
		}
	}
	return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

using MoveWindow_t = decltype(&MoveWindow);
MoveWindow_t MoveWindow_Original;

BOOL WINAPI MoveWindow_Hook(
	HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL bRepaint)
{
	HWND hParent = hWnd ? GetParent(hWnd) : nullptr;
	if (!g_inSync && hWnd && hWnd == g_desktopEditWnd.load() && IsDesktopListView(hParent))
	{
		EnsureSubclassed(hWnd);
		RECT rcOld{};
		bool hasOld = GetRectInParent(hWnd, hParent, rcOld);

		AdjustEditBounds(hWnd, hParent, X, Y, nWidth, nHeight, true, nullptr);
		BOOL res = MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
		InvalidateUncoveredIfNeeded(hWnd, hParent, hasOld, rcOld);
		return res;
	}
	return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
}

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_Original;

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow)
{
	if (!g_inSync && hWnd && hWnd == g_desktopEditWnd.load() && nCmdShow != SW_HIDE)
	{
		EnsureSubclassed(hWnd);
		SyncDesktopEditSize(hWnd);
	}
	return ShowWindow_Original(hWnd, nCmdShow);
}

BOOL Wh_ModInit()
{
	g_uninitMsg = RegisterWindowMessageW(L"Windhawk_Uninit_fix-desktop-rename-box-size");
	WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
	WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
	WindhawkUtils::SetFunctionHook(MoveWindow, MoveWindow_Hook, &MoveWindow_Original);
	WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Original);
	return TRUE;
}

void Wh_ModUninit()
{
	HWND hWnd = g_desktopEditWnd.exchange(nullptr);
	if (hWnd && IsWindow(hWnd) && g_uninitMsg)
	{
		SendMessageTimeoutW(hWnd, g_uninitMsg, 0, 0, SMTO_ABORTIFHUNG, 500, nullptr);
	}
}