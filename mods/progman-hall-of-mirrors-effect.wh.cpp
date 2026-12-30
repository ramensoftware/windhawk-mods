// ==WindhawkMod==
// @id              progman-hall-of-mirrors-effect
// @name            Desktop hall of mirrors effect
// @description     Adjusts the transparency of the desktop (Progman) window, which in turn can produce a hall of mirrors effect.
// @version         1.0.1
// @author          gloomy
// @github          https://github.com/0gloomy
// @include         explorer.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Experimental Windhawk mod that adjusts the transparency of the desktop (`Progman`) window inside `explorer.exe`.

> **Note:** Desktop window composition differs across Windows builds (including Windows 11 24H2+), so results may vary depending on your OS version.

### Optional visual tweak
Disabling window shadows can make the effect more pronounced:
1. Press `Win + R`, type `SystemPropertiesPerformance`, and press `Enter`.
2. Uncheck **Show shadows under windows**.
3. Click **Apply** and close the dialog. *(You can re-enable it afterward if you prefer.)*

### Capturing the effect
Standard screen capture / screenshot tools generally do not capture this compositing effect—recording with an external camera or phone is typically required.

### Effect previews
At transparency 50%:
![50% transparency](https://i.imgur.com/ddwSwxD.gif)

At transparency 100%:
![100% transparency](https://i.imgur.com/unONE1n.gif)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- transparency: 50
  $name: Transparency (%)
  $description: 0 = no transparency from this mod (restores original state), 100 = fully transparent (alpha 0; clicks pass through at 100%).
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <atomic>

namespace {

std::atomic<int> g_transparency{50};
std::atomic<HWND> g_lastTarget{nullptr};
std::atomic<bool> g_hadLayeredStyle{false};
std::atomic<COLORREF> g_prevKey{0};
std::atomic<BYTE> g_prevAlpha{255};
std::atomic<DWORD> g_prevFlags{0};

BYTE PctToAlpha(int pct) {
    return static_cast<BYTE>(((100 - pct) * 255 + 50) / 100);
}

bool IsCurrentProcessWindow(HWND hwnd) {
    if (!hwnd) {
        return false;
    }
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(hwnd, &pid) || pid == 0) {
        return false;
    }
    return pid == GetCurrentProcessId();
}

HWND FindCurrentProcessProgman() {
    HWND hwnd = FindWindowW(L"Progman", L"Program Manager");
    if (!hwnd) {
        hwnd = FindWindowW(L"Progman", nullptr);
    }
    if (!IsCurrentProcessWindow(hwnd)) {
        return nullptr;
    }
    return hwnd;
}

void SetLayeredStyle(HWND hwnd, bool enable, LONG_PTR currentExStyle) {
    LONG_PTR nextExStyle = enable
        ? (currentExStyle | WS_EX_LAYERED)
        : (currentExStyle & ~WS_EX_LAYERED);

    if (nextExStyle == currentExStyle) {
        return;
    }

    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, nextExStyle);
    SetWindowPos(
        hwnd,
        nullptr,
        0,
        0,
        0,
        0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED
    );

    if (!enable) {
        RedrawWindow(
            hwnd,
            nullptr,
            nullptr,
            RDW_ERASE | RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN
        );
    }
}

void RestoreWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsCurrentProcessWindow(hwnd)) {
        return;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    bool hadLayered = g_hadLayeredStyle.load();

    if (hadLayered) {
        SetLayeredWindowAttributes(
            hwnd,
            g_prevKey.load(),
            g_prevAlpha.load(),
            g_prevFlags.load()
        );
    } else if (exStyle & WS_EX_LAYERED) {
        SetLayeredStyle(hwnd, false, exStyle);
    }

    g_hadLayeredStyle.store(false);
    g_prevKey.store(0);
    g_prevAlpha.store(255);
    g_prevFlags.store(0);
}

void ApplyToWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsCurrentProcessWindow(hwnd)) {
        return;
    }

    HWND prevTarget = g_lastTarget.load();
    if (prevTarget && prevTarget != hwnd) {
        RestoreWindow(prevTarget);
        g_lastTarget.store(nullptr);
    }

    int pct = g_transparency.load();
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    bool alreadyLayered = (exStyle & WS_EX_LAYERED) != 0;

    if (g_lastTarget.load() != hwnd) {
        g_hadLayeredStyle.store(alreadyLayered);
        if (alreadyLayered) {
            COLORREF key = 0;
            BYTE alpha = 255;
            DWORD flags = 0;
            if (!GetLayeredWindowAttributes(hwnd, &key, &alpha, &flags)) {
                // Likely drawn with UpdateLayeredWindow by another component; leave it alone.
                Wh_Log(L"ApplyToWindow: skipping layered Progman 0x%p (GetLayeredWindowAttributes failed)", hwnd);
                return;
            }
            g_prevKey.store(key);
            g_prevAlpha.store(alpha);
            g_prevFlags.store(flags);
        } else {
            g_prevKey.store(0);
            g_prevAlpha.store(255);
            g_prevFlags.store(0);
        }
    }

    bool hadLayered = g_hadLayeredStyle.load();

    if (pct == 0) {
        if (hadLayered) {
            SetLayeredWindowAttributes(
                hwnd,
                g_prevKey.load(),
                g_prevAlpha.load(),
                g_prevFlags.load()
            );
        } else if (alreadyLayered) {
            SetLayeredStyle(hwnd, false, exStyle);
        }
        g_lastTarget.store(hwnd);
        return;
    }

    if (!alreadyLayered) {
        SetLayeredStyle(hwnd, true, exStyle);
    }

    BYTE alpha = PctToAlpha(pct);
    DWORD applyFlags = (g_prevFlags.load() & LWA_COLORKEY) | LWA_ALPHA;
    SetLayeredWindowAttributes(hwnd, g_prevKey.load(), alpha, applyFlags);
    g_lastTarget.store(hwnd);
}

void ApplyTargetState() {
    HWND progman = FindCurrentProcessProgman();
    if (!progman) {
        Wh_Log(L"ApplyTargetState: current-process Progman not found");
        return;
    }
    ApplyToWindow(progman);
}

void LoadSettings() {
    g_transparency.store(Wh_GetIntSetting(L"transparency"));
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(
    DWORD dwExStyle,
    LPCWSTR lpClassName,
    LPCWSTR lpWindowName,
    DWORD dwStyle,
    int X,
    int Y,
    int nWidth,
    int nHeight,
    HWND hWndParent,
    HMENU hMenu,
    HINSTANCE hInstance,
    LPVOID lpParam
) {
    HWND hWnd = CreateWindowExW_Original(
        dwExStyle,
        lpClassName,
        lpWindowName,
        dwStyle,
        X,
        Y,
        nWidth,
        nHeight,
        hWndParent,
        hMenu,
        hInstance,
        lpParam
    );

    if (hWnd && lpClassName && !IS_INTRESOURCE(lpClassName) &&
        _wcsicmp(lpClassName, L"Progman") == 0) {
        ApplyToWindow(hWnd);
    }

    return hWnd;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Wh_ModInit: pid=%lu", GetCurrentProcessId());
    LoadSettings();
    WindhawkUtils::SetFunctionHook(
        CreateWindowExW,
        CreateWindowExW_Hook,
        &CreateWindowExW_Original
    );
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Wh_ModAfterInit");
    ApplyTargetState();
}

void Wh_ModUninit() {
    Wh_Log(L"Wh_ModUninit");
    HWND target = g_lastTarget.exchange(nullptr);
    if (target) {
        RestoreWindow(target);
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Wh_ModSettingsChanged");
    LoadSettings();
    ApplyTargetState();
}
