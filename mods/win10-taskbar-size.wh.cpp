// ==WindhawkMod==
// @id              win10-taskbar-size
// @name            Taskbar height and icon size for Windows 10
// @name:ru-RU      Высота панели задач и размер значков для Windows 10
// @description     Adjust the height, icon size and button width of the Windows 10 taskbar.
// @description:ru-RU Настройка высоты панели задач, размера значков и ширины кнопок Windows 10.
// @version         0.18
// @author          ruzmarii
// @github          https://github.com/ruzmarii
// @license         GPL-3.0-only
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lgdi32 -lcomctl32 -lruntimeobject -lole32 -loleaut32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar sizes for Windows 10 x64 (beta)

For the primary horizontal taskbar, with combined buttons and a single row.
Use one copy only. Disable earlier local copies before enabling this mod.

![Before and after, Windows 10 with Start11](https://raw.githubusercontent.com/ruzmarii/windhawk-mods/screenshots/win10-taskbar-size.png)

Top: mod disabled. Bottom: 66 px bar, 34 px icons, 64 px buttons, custom Start logo enabled.
Sizes are in pixels at 100% scaling. The defaults are 52, 32 and 44.
The mod overrides Explorer's small-button preference in memory without saving
a new value in Windows. Disable the mod to use the Windows preference again.

## Optional appearance changes

* **Draw a custom Start logo** replaces the Start button artwork with a
  four-pane logo scaled to fit the button. With Start11 it paints over the
  button on the bar. Leave off to preserve custom artwork.
* **Center Start and apps together** is experimental and off by default.
  This moves the primary Start button together with the task list and attempts
  to center the native menu only when this mod has actually moved Start.
  Only Explorer 10.0.19041.4522 supports this option. With Start11, use
  Start11's alignment settings instead. Keep search and other toolbars hidden.
* For per-monitor placement use [Taskbar per-monitor alignment](https://windhawk.net/mods/taskbar-per-monitor-alignment)
  instead of the centering option. Do not enable both alignment features.
  This mod skips positioning when it detects the other mod.

Tested configuration: Windows 10 build 19044 with Start11. Other Explorer
versions need matching Microsoft symbols. Mixed DPI and labeled buttons
are not tested. Inspired by [m417z's Windows 11 mod](https://windhawk.net/mods/taskbar-icon-size).

## Русский

Основная горизонтальная панель Windows 10 x64, один ряд, кнопки без подписей.
Размеры указаны в пикселях при масштабе 100%. Мод не меняет настройку
маленьких кнопок в реестре. Дополнительная отрисовка заменяет значок «Пуска»,
в том числе пользовательский. Центровка и замена значка изначально выключены.
Центровка без Start11 экспериментальная, только для Проводника 10.0.19041.4522.
При использовании Start11 или Taskbar per-monitor alignment оставьте центровку
этого мода выключенной. Перед установкой отключите локальные копии.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- TaskbarHeight: 52
  $name: Taskbar height
  $name:ru-RU: Высота панели задач
  $description: 30–120 px at 100% scaling. Standard single row is usually 40 px.
  $description:ru-RU: 30–120 пикселей при 100%. Обычно 40 пикселей в один ряд.
- IconSize: 32
  $name: Icon size
  $name:ru-RU: Размер значка
  $description: Pixels at 100% scaling. Usually 24 px.
  $description:ru-RU: Пиксели при 100%. Обычно 24.
- TaskbarButtonWidth: 44
  $name: Button width
  $name:ru-RU: Ширина кнопки
  $description: Pixels at 100% scaling. Usually 48 px.
  $description:ru-RU: Пиксели при 100%. Обычно 48.
- IconSizeSmall: 16
  $name: Small icon size
  $name:ru-RU: Размер маленького значка
  $description: Pixels at 100% scaling. Small buttons only, usually 16 px.
  $description:ru-RU: Пиксели при 100%. Только для маленьких кнопок, обычно 16.
- TaskbarButtonWidthSmall: 32
  $name: Small button width
  $name:ru-RU: Ширина маленькой кнопки
  $description: Pixels at 100% scaling. Small buttons only.
  $description:ru-RU: Пиксели при 100%. Только для маленьких кнопок.
- CustomStartLogo: false
  $name: Draw a custom Start logo
  $name:ru-RU: Заменить значок «Пуска»
  $description: Draws a four-pane logo over the original or custom Start button.
  $description:ru-RU: Заменяет обычный или пользовательский логотип на панели.
- CenterStartAndApps: false
  $name: Center Start and apps together (experimental)
  $name:ru-RU: Центрировать «Пуск» и приложения вместе (экспериментально)
  $description: Explorer 10.0.19041.4522 only. Leave off with Start11 or taskbar-per-monitor-alignment.
  $description:ru-RU: Только для Проводника 10.0.19041.4522. Отключите при использовании Start11 или taskbar-per-monitor-alignment.
- SmallIcons: false
  $name: Use small buttons
  $name:ru-RU: Использовать маленькие кнопки
  $description: Use the small profile in Explorer without changing the saved Windows setting.
  $description:ru-RU: Включает профиль маленьких кнопок без записи настройки Windows.
*/
// ==/WindhawkModSettings==

#include <windows.h>
static constexpr auto path =
    LR"(Software\Microsoft\Windows\CurrentVersion\Explorer\Advanced)";
static constexpr auto key = L"TaskbarSmallIcons";
#include <atomic>
#include <vector>
#include <tlhelp32.h>
static std::atomic<int> mode{-1};
static std::atomic<bool> customLogo{false};
using ReadBool = BOOL(WINAPI*)(PCWSTR, PCWSTR, BOOL);
static ReadBool readBool;
static BOOL WINAPI readBoolHook(PCWSTR subkey, PCWSTR value, BOOL fallback) {
    int active = mode.load();
    if (active >= 0 && value && subkey && !lstrcmpiW(value, key) &&
        !lstrcmpiW(subkey, path))
        return active;
    return readBool(subkey, value, fallback);
}
static void refreshTray(int setting) {
    mode = setting;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (tray)
        SendMessageTimeoutW(tray, WM_SETTINGCHANGE, 0,
                            reinterpret_cast<LPARAM>(L"TraySettings"),
                            SMTO_ABORTIFHUNG, 2000, nullptr);
}
static bool otherAlignment() {
    HANDLE snap =
        CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    if (snap == INVALID_HANDLE_VALUE)
        return true;
    MODULEENTRY32W e{sizeof(e)};
    bool found = false;
    if (Module32FirstW(snap, &e)) {
        do {
            if (wcsstr(e.szModule, L"taskbar-per-monitor-alignment_")) {
                found = true;
                break;
            }
        } while (Module32NextW(snap, &e));
    } else
        found = true;
    CloseHandle(snap);
    return found;
}
#include <algorithm>
static std::atomic<int> icon{32}, width{44}, height{52};
static std::atomic<bool> enabled{false};
static void (*getIcon)(bool, int, SIZE*);
static int (*getHeight)(void*, int*);
static int (*getWidth)(void*, int, int*);
static int scale(int v) {
    return MulDiv(v, GetDpiForSystem(), 96);
}
static void iconHook(bool small, int type, SIZE* size) {
    getIcon(small, type, size);
    if (enabled && type >= 0 && type <= 4 && size && size->cx > 0) {
        size->cx = size->cy = scale(icon);
        // Layout uses type 4 plus two four-pixel margins.
        if (type == 4)
            size->cy = scale(height.load() - 8);
    }
}
static int heightHook(void* self, int* gap) {
    int result = getHeight(self, gap);
    return enabled ? scale(height) : result;
}
static int widthHook(void* self, int type, int* extra) {
    int result = getWidth(self, type, extra);
    if (!enabled || result <= 0)
        return result;
    if (extra)
        *extra = 0;
    return scale(width);
}
static int (*span)(void*, int, int, int, int, int*);
static int spanHook(void* self, int a, int b, int c, int d, int* out) {
    int value = span(self, a, b, c, d, out);
    if (!enabled || value <= 0)
        return value;
    return scale(width);
}

#include <windhawk_utils.h>
static HWND startWnd;
static std::atomic<HWND> barWnd{};
static bool drawLogo(HWND wnd, HDC dc) {
    RECT r{};
    if (!GetClientRect(wnd, &r) || r.right < 10 || r.bottom < 10 ||
        r.right > 512 || r.bottom > 512)
        return false;
    int w = r.right, h = r.bottom,
        n = std::min(scale(icon), std::min(w, h) - 2);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    std::vector<DWORD> buffer(w * h);
    POINT pt{};
    GetCursorPos(&pt);
    ScreenToClient(wnd, &pt);
    bool hot = PtInRect(&r, pt);
    auto pixels = buffer.data();
    std::fill_n(pixels, w * h, hot ? 0x180f0f0fu : 0u);
    DWORD color = hot ? 0x00a4ef : 0xffffff;
    int gap = std::max(1, n / 16);
    for (int x = 0; x < n; x++)
        for (int y = 0; y < n; y++) {
            if ((x >= n * 7 / 16 && x < n * 7 / 16 + gap) ||
                (y >= (n - gap) / 2 && y < (n - gap) / 2 + gap))
                continue;
            int a = std::clamp(
                int(255 * (std::min(y, n - 1 - y) + 1 - (n - 1 - x) * 0.135)),
                0, 255);
            pixels[(y + (h - n) / 2) * w + x + (w - n) / 2] =
                (DWORD(a) << 24) | ((((color >> 16) & 255) * a / 255) << 16) |
                ((((color >> 8) & 255) * a / 255) << 8) |
                ((color & 255) * a / 255);
        }
    int result = SetDIBitsToDevice(dc, 0, 0, w, h, 0, 0, 0, h, buffer.data(),
                                   &bi, DIB_RGB_COLORS);

    return result != 0;
}
static LRESULT CALLBACK
startProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == WM_PAINT && enabled) {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(wnd, &ps);
        if (dc && !drawLogo(wnd, dc))
            DefSubclassProc(wnd, WM_PRINTCLIENT, (WPARAM)dc, PRF_CLIENT);
        EndPaint(wnd, &ps);
        return 0;
    }
    if (msg == WM_PRINTCLIENT && wp && enabled && drawLogo(wnd, (HDC)wp))
        return 0;
    if (msg == WM_MOUSEMOVE || msg == WM_MOUSELEAVE)
        InvalidateRect(wnd, nullptr, FALSE);
    return DefSubclassProc(wnd, msg, wp, lp);
}

static bool attached;
static std::atomic<int> groups{-1};
static std::atomic<bool> center{false}, syncPending{false};
static UINT syncMsg =
    RegisterWindowMessageW(L"Windhawk.Win10Taskbar.SyncCenter.18");
static constexpr auto centeredProp = L"Windhawk.win10-taskbar-size.centered";
static void queueSync(HWND wnd) {
    if (wnd && syncMsg && !syncPending.exchange(true) &&
        !PostMessageW(wnd, syncMsg, 1, 0))
        syncPending = false;
}
static int (*layoutOrig)(void*);
static int (*countGroups)(void*);
static int layoutHook(void* self) {
    int result = layoutOrig(self);
    if (enabled && center) {
        HWND list = nullptr;
        memcpy(&list, static_cast<BYTE*>(self) + 8, sizeof(list));
        HWND root = GetAncestor(list, GA_ROOT);
        if (root && root == FindWindowW(L"Shell_TrayWnd", nullptr)) {
            int n = countGroups(static_cast<BYTE*>(self) + 0x28);
            if (n >= 0 && n < 1000)
                groups = n;
            if (root == barWnd.load())
                queueSync(root);
        }
    }
    return result;
}
static void alignBar(HWND bar, bool restore) {
    HWND band = FindWindowExW(bar, nullptr, L"ReBarWindow32", nullptr);
    HWND host = band ? FindWindowExW(band, nullptr, L"MSTaskSwWClass", nullptr)
                     : nullptr;
    HWND list = host
                    ? FindWindowExW(host, nullptr, L"MSTaskListWClass", nullptr)
                    : nullptr;
    if (!list)
        return;
    RECT outer{}, button{}, row{};
    if (!band || !startWnd || !GetClientRect(bar, &outer) ||
        !GetWindowRect(startWnd, &button) || !GetWindowRect(host, &row) ||
        outer.right < outer.bottom)
        return;
    MapWindowPoints(nullptr, bar, (POINT*)&button, 2);
    MapWindowPoints(nullptr, bar, (POINT*)&row, 2);
    int bw = button.right - button.left;
    if (bw < 1 || row.right <= bw)
        return;
    int x = 0, n = groups.load();
    if (!restore && center && n >= 0) {
        int total = bw + scale(2) + n * (scale(width) + 1);
        x = std::max(0, std::min((int(outer.right) - total) / 2,
                                 int(row.right) - total - scale(6)));
    }
    constexpr UINT flags = SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER;
    RECT lr{};
    GetWindowRect(list, &lr);
    MapWindowPoints(nullptr, host, (POINT*)&lr, 2);
    int offset = std::min(x, std::max(0, int(row.right - row.left) - 100));
    bool changed = lr.left != offset || button.left != x;
    if (button.left != x)
        SetWindowPos(startWnd, HWND_TOP, x, button.top, 0, 0,
                     SWP_NOACTIVATE | SWP_NOSIZE);
    if (lr.left != offset)
        SetWindowPos(list, nullptr, offset, lr.top, 0, 0,
                     flags | SWP_NOSIZE | SWP_NOSENDCHANGING);
    RECT actual{};
    if (!restore && x > 0 && GetWindowRect(startWnd, &actual)) {
        MapWindowPoints(nullptr, bar, (POINT*)&actual, 2);
        if (actual.left == x)
            SetPropW(bar, centeredProp, (HANDLE)1);
        else
            RemovePropW(bar, centeredProp);
    } else
        RemovePropW(bar, centeredProp);
    if (changed) {
        InvalidateRect(bar, nullptr, TRUE);
        InvalidateRect(startWnd, nullptr, TRUE);
    }
}
static bool managedStart(HWND button) {
    if (!button)
        return false;
    HRGN region = CreateRectRgn(0, 0, 0, 0);
    RECT bounds{}, client{};
    bool hidden = region && GetWindowRgn(button, region) > 0 &&
                  GetRgnBox(region, &bounds) &&
                  GetClientRect(button, &client) &&
                  (bounds.left >= client.right || bounds.top >= client.bottom ||
                   bounds.right <= 0 || bounds.bottom <= 0);
    if (region)
        DeleteObject(region);
    return hidden;
}
static bool external = false, positioned = false;
static void syncMode(HWND bar, bool stop) {
    HWND current = FindWindowExW(bar, nullptr, L"Start", nullptr);
    if (current != startWnd) {
        if (attached && IsWindow(startWnd))
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(startWnd,
                                                             startProc);
        attached = false;
        positioned = false;
        startWnd = current;
    }
    if (!current)
        return;
    bool clipped = managedStart(current);
    bool thirdParty = clipped || GetModuleHandleW(L"Start10_64.dll") ||
                      GetModuleHandleW(L"Start11_64.dll") ||
                      GetModuleHandleW(L"Start10Shell64.dll");
    bool logo = !stop && customLogo && !thirdParty;
    if (!logo && attached) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(current, startProc);
        attached = false;
        InvalidateRect(current, nullptr, TRUE);
    } else if (logo && !attached) {
        attached = WindhawkUtils::SetWindowSubclassFromAnyThread(current,
                                                                 startProc, 0);
    }
    bool conflict =
        !stop && center && countGroups && !thirdParty && otherAlignment();
    bool want = !stop && center && countGroups && !thirdParty && !conflict;
    if (want || (positioned && !thirdParty && !conflict))
        alignBar(bar, !want);
    if (!want)
        RemovePropW(bar, centeredProp);
    positioned = want;
    if (external != clipped || stop)
        InvalidateRect(bar, nullptr, TRUE);
    external = clipped;
}
static LRESULT CALLBACK
barProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == syncMsg && syncMsg) {
        syncPending = false;
        if (!wp || enabled)
            syncMode(wnd, !enabled);
        if (!wp && startWnd)
            InvalidateRect(startWnd, nullptr, TRUE);
        return 0;
    }
    if (enabled && (center || customLogo) &&
        (msg == WM_SIZE || msg == WM_DISPLAYCHANGE || msg == WM_SETTINGCHANGE))
        queueSync(wnd);
    RECT pos{};
    bool paint = false;
    if (msg == WM_PAINT && enabled && customLogo && external && startWnd &&
        GetWindowRect(startWnd, &pos)) {
        MapWindowPoints(nullptr, wnd, (POINT*)&pos, 2);
        RECT dirty{}, overlap{};
        paint = GetUpdateRect(wnd, &dirty, FALSE) &&
                IntersectRect(&overlap, &dirty, &pos);
    }
    LRESULT result = DefSubclassProc(wnd, msg, wp, lp);
    if (paint && enabled) {
        HDC dc = GetDC(wnd);
        if (dc) {
            int state = SaveDC(dc);
            if (state) {
                SetViewportOrgEx(dc, pos.left, pos.top, nullptr);
                drawLogo(startWnd, dc);
                RestoreDC(dc, state);
            }
            ReleaseDC(wnd, dc);
        }
    }
    return result;
}
static void refreshStart() {
    if (!enabled) {
        if (barWnd && IsWindow(barWnd)) {
            SendMessageW(barWnd, syncMsg, 0, 0);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(barWnd, barProc);
            InvalidateRect(barWnd, nullptr, TRUE);
        }
        barWnd = nullptr;
        startWnd = nullptr;
        return;
    }
    HWND bar = FindWindowW(L"Shell_TrayWnd", nullptr);

    if (bar && bar != barWnd &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(bar, barProc, 0))
        barWnd = bar;
    if (barWnd) {
        SendMessageW(barWnd, syncMsg, 0, 0);
        InvalidateRect(barWnd, nullptr, TRUE);
    }
}

#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Media.h>
namespace X = winrt::Windows::UI::Xaml;
using Tree = X::Media::VisualTreeHelper;
static bool menuHost = false;
static std::atomic<HWND> menuWnd{};
static winrt::weak_ref<X::FrameworkElement> frame;
static X::HorizontalAlignment prior{};
static bool moved = false;
static X::FrameworkElement findFrame(X::DependencyObject const& root,
                                     int depth,
                                     int& budget) {
    if (!root || depth > 18 || --budget <= 0)
        return nullptr;
    auto cls = winrt::get_class_name(root);
    if (std::wstring_view(cls).ends_with(L".StartSizingFrame"))
        return root.try_as<X::FrameworkElement>();
    int n = Tree::GetChildrenCount(root);
    for (int i = 0; i < n && budget > 0; i++) {
        auto child = findFrame(Tree::GetChild(root, i), depth + 1, budget);
        if (child)
            return child;
    }
    return nullptr;
}
static bool actuallyCentered(HWND tray) {
    if (!tray || !GetPropW(tray, centeredProp))
        return false;
    HWND start = FindWindowExW(tray, nullptr, L"Start", nullptr);
    RECT a{}, b{};
    return start && !managedStart(start) && GetWindowRect(tray, &a) &&
           GetWindowRect(start, &b) && b.left > a.left && b.right <= a.right &&
           b.top >= a.top && b.bottom <= a.bottom;
}
static void centerMenu(bool reset) noexcept {
    try {
        auto f = frame.get();
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (reset || !center || !actuallyCentered(tray)) {
            if (moved && f &&
                f.HorizontalAlignment() == X::HorizontalAlignment::Center)
                f.HorizontalAlignment(prior);
            moved = false;
            if (reset)
                frame = {};
            return;
        }
        auto window = X::Window::Current();
        if (!window || !window.Visible())
            return;
        if (!f || !Tree::GetParent(f)) {
            int budget = 320;
            f = findFrame(window.Content(), 0, budget);
            if (!f)
                return;
            frame = winrt::make_weak(f);
            moved = false;
        }
        if (f.ActualWidth() < 100 ||
            f.ActualWidth() >= window.Bounds().Width - 2)
            return;
        if (f.HorizontalAlignment() != X::HorizontalAlignment::Center) {
            if (!moved)
                prior = f.HorizontalAlignment();
            f.HorizontalAlignment(X::HorizontalAlignment::Center);
            moved = true;
        }
    } catch (...) {
    }
}
static LRESULT CALLBACK
menuProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (syncMsg && msg == syncMsg) {
        centerMenu(!enabled);
        return 0;
    }
    LRESULT result = DefSubclassProc(wnd, msg, wp, lp);
    if (enabled && center &&
        (msg == WM_ACTIVATE || msg == WM_WINDOWPOSCHANGED || msg == WM_SIZE ||
         msg == WM_SHOWWINDOW))
        PostMessageW(wnd, syncMsg, 0, 0);
    return result;
}
static HANDLE stopEvent, initThread;
static DWORD WINAPI attachWindows(void*) {
    for (int i = 0;
         i < 120 && WaitForSingleObject(stopEvent, 125) == WAIT_TIMEOUT; i++) {
        if (!menuHost) {
            if (FindWindowW(L"Shell_TrayWnd", nullptr)) {
                refreshStart();
                if (barWnd)
                    break;
            }
        } else {
            HWND w = nullptr;
            while ((w = FindWindowExW(nullptr, w, L"Windows.UI.Core.CoreWindow",
                                      nullptr))) {
                DWORD pid = 0;
                GetWindowThreadProcessId(w, &pid);
                if (pid == GetCurrentProcessId() &&
                    WindhawkUtils::SetWindowSubclassFromAnyThread(w, menuProc,
                                                                  0)) {
                    menuWnd = w;
                    SendMessageW(w, syncMsg, 0, 0);
                    return 0;
                }
            }
        }
    }
    return 0;
}
BOOL Wh_ModInit() {
    using Version = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto fn = reinterpret_cast<Version>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    OSVERSIONINFOW os{};
    os.dwOSVersionInfoSize = sizeof(os);
    if (!fn || fn(&os) || os.dwMajorVersion != 10 || os.dwBuildNumber >= 22000)
        return FALSE;
    menuHost = GetModuleHandleW(L"StartMenuExperienceHost.exe") != nullptr;
    if (menuHost)
        return TRUE;
    DWORD pid = 0;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (tray && GetWindowThreadProcessId(tray, &pid) &&
        pid != GetCurrentProcessId())
        return FALSE;
    // TrayUI::_LoadIconModeSetting calls SHRegGetBoolValueFromHKCUHKLM.
    HMODULE shcore = GetModuleHandleW(L"shcore.dll");
    if (!shcore)
        return FALSE;
    auto readSetting = GetProcAddress(shcore, "SHRegGetBoolValueFromHKCUHKLM");
    if (!readSetting)
        readSetting = GetProcAddress(shcore, MAKEINTRESOURCEA(123));
    if (!readSetting ||
        !Wh_SetFunctionHook((void*)readSetting, (void*)readBoolHook,
                            (void**)&readBool))
        return FALSE;
    auto base = reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr));
    auto nt = reinterpret_cast<IMAGE_NT_HEADERS*>(
        base + reinterpret_cast<IMAGE_DOS_HEADER*>(base)->e_lfanew);
    // The layout hook relies on the CTaskListWnd subobject layout verified
    // on this build. The four size hooks only rely on typed function signatures.
    const bool knownLayout = nt->FileHeader.TimeDateStamp == 0x5f9b1374 &&
                             nt->OptionalHeader.SizeOfImage == 0x5ca000;
    WindhawkUtils::SYMBOL_HOOK explorerExeHooks[] = {
        {{L"public: virtual int __cdecl CTaskBtnGroup::GetIdealSpan(int,int,int,int,int *)"},
         &span,
         spanHook},
        {{L"void __cdecl IconUtils::GetIconSize(bool,enum IconUtils::IconType,struct tagSIZE *)"},
         &getIcon,
         iconHook},
        {{L"public: virtual int __cdecl CTaskListWnd::GetButtonHeight(int *)"},
         &getHeight,
         heightHook},
        {{L"protected: int __cdecl CTaskListWnd::_ComputeSingleButtonWidth(enum eTBGROUPTYPE,int *)"},
         &getWidth,
         widthHook},
        {{L"public: virtual int __cdecl CTaskListWnd::GetButtonGroupCount(void)"},
         &countGroups},
        {{L"protected: int __cdecl CTaskListWnd::_RecomputeLayout(void)"},
         &layoutOrig,
         layoutHook}};
    return WindhawkUtils::HookSymbols(
        GetModuleHandleW(nullptr), explorerExeHooks,
        knownLayout ? ARRAYSIZE(explorerExeHooks) : 4);
}
static int setting(PCWSTR name, int fallback, int low, int high) {
    int v = Wh_GetIntSetting(name);
    return std::clamp(v ? v : fallback, low, high);
}
static void applySize() {
    int small = !!Wh_GetIntSetting(L"SmallIcons");
    height = setting(L"TaskbarHeight", 52, 30, 120);
    icon = setting(small ? L"IconSizeSmall" : L"IconSize", small ? 16 : 32, 12,
                   height.load() - 2);
    width = setting(small ? L"TaskbarButtonWidthSmall" : L"TaskbarButtonWidth",
                    small ? 32 : 44, icon.load() + 2, 180);
    center = !!Wh_GetIntSetting(L"CenterStartAndApps");
    enabled = true;
    customLogo = !!Wh_GetIntSetting(L"CustomStartLogo");
    refreshTray(!small);
    refreshTray(small);
    refreshStart();
}
void Wh_ModAfterInit() {
    if (!menuHost)
        applySize();
    else {
        center = !!Wh_GetIntSetting(L"CenterStartAndApps");
        enabled = true;
    }
    if (menuHost || !barWnd) {
        stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (stopEvent)
            initThread =
                CreateThread(nullptr, 0, attachWindows, nullptr, 0, nullptr);
    }
}
void Wh_ModSettingsChanged() {
    center = !!Wh_GetIntSetting(L"CenterStartAndApps");
    if (menuHost) {
        if (menuWnd)
            SendMessageW(menuWnd, syncMsg, 0, 0);
    } else
        applySize();
}
void Wh_ModBeforeUninit() {
    if (initThread) {
        SetEvent(stopEvent);
        WaitForSingleObject(initThread, INFINITE);
        CloseHandle(initThread);
    }
    if (stopEvent)
        CloseHandle(stopEvent);
    enabled = false;
    if (menuHost) {
        if (menuWnd && IsWindow(menuWnd)) {
            SendMessageW(menuWnd, syncMsg, 0, 0);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(menuWnd, menuProc);
        }
        return;
    }
    refreshStart();
    int last = mode.load();
    if (last >= 0)
        refreshTray(!last);
    refreshTray(-1);
}
