// ==WindhawkMod==
// @id              notepad-hide-menu-bar
// @name            Notepad Hide Menu Bar
// @name:ru-RU      Скрытие панели меню в Блокноте
// @description     Hides the menu bar in classic Notepad and allows toggling it with a customizable hotkey
// @description:ru-RU Скрывает строку меню в классическом Блокноте и позволяет переключать её настраиваемой клавишей
// @version         1.0.0
// @author          Badger
// @github          https://github.com/Bager-git
// @include         notepad.exe
// @compilerOptions -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notepad Hide Menu Bar
Hides the top menu bar (`File`, `Edit`, `Format`, `View`, `Help`) in classic Windows Notepad (`notepad.exe`).

- Automatically hides the menu bar on launch.
- Toggle with `Alt` by default, or configure a custom key/combination (`Ctrl+W`, `Ctrl+Shift+M`, `F10`, etc.) in settings.
- Pressing `Alt+<letter>` (such as `Alt+F`) while the menu is hidden automatically reveals and opens that menu.
*/
// ==/WindhawkModReadme==

// ==WindhawkModReadme:ru-RU==
/*
# Скрытие панели меню в Блокноте
Скрывает верхнюю строку меню (`Файл`, `Правка`, `Формат`, `Вид`, `Справка`) в классическом Блокноте Windows (`notepad.exe`).

- Автоматически скрывает панель меню при запуске.
- Переключается по `Alt` по умолчанию, либо любой клавишей/комбинацией (`Ctrl+W`, `Ctrl+Shift+M`, `F10` и др.) из настроек.
- Нажатие `Alt+<буква>` (например, `Alt+F`) при скрытом меню автоматически показывает и открывает нужный пункт.
*/
// ==/WindhawkModReadme:ru-RU==

// ==WindhawkModSettings==
/*
- toggleEnabled: true
  $name: Enable hotkey to toggle menu bar
  $name:ru-RU: Включить клавишу переключения панели меню
  $description: If disabled, the menu bar remains hidden while the mod is active.
  $description:ru-RU: Если отключено, панель меню остаётся скрытой всё время работы мода.
- toggleKey: Alt
  $name: Toggle key or combination (e.g. Alt, Ctrl+W, F10)
  $name:ru-RU: Клавиша или комбинация (напр. Alt, Ctrl+W, F10)
  $description: "Modifiers: Ctrl, Alt, Shift, Win. Keys: A-Z, 0-9, F1-F24, Tab, Esc, Space, Enter, Backspace, Insert, Delete, Home, End, PgUp, PgDn, Arrows."
  $description:ru-RU: "Модификаторы: Ctrl, Alt, Shift, Win. Клавиши: A-Z, 0-9, F1-F24, Tab, Esc, Space, Enter, Backspace, Insert, Delete, Home, End, PgUp, PgDn, стрелки."
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <atomic>
#include <cwctype>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>

struct Hotkey {
    bool valid = false, ctrl = false, alt = false, shift = false, win = false, modOnly = false;
    UINT vk = 0;
};

struct WindowState {
    HMENU savedMenu = NULL;
};

std::atomic<bool> g_enabled{true};
std::mutex g_cfgMutex;
Hotkey g_hotkey;
std::unordered_set<HWND> g_windows;
std::unordered_map<DWORD, HHOOK> g_hooks;
UINT g_uninitMsg = 0, g_toggleMsg = 0, g_pendingMod = 0;
bool g_comboUsed = false, g_swallowNextSysMenu = false;

UINT ParseVk(const std::wstring& s) {
    if (s.size() == 1) {
        wchar_t c = s[0];
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) return c;
        const wchar_t* syms = L"`-=[]\\;',./";
        const UINT vks[] = {VK_OEM_3, VK_OEM_MINUS, VK_OEM_PLUS, VK_OEM_4, VK_OEM_6, VK_OEM_5, VK_OEM_1, VK_OEM_7, VK_OEM_COMMA, VK_OEM_PERIOD, VK_OEM_2};
        for (int i = 0; syms[i]; i++) if (c == syms[i]) return vks[i];
    }
    if (s[0] == L'F' && s.size() > 1 && s.size() <= 3 && iswdigit(s[1])) {
        int n = std::stoi(s.substr(1));
        if (n >= 1 && n <= 24) return VK_F1 + n - 1;
    }
    static const std::unordered_map<std::wstring, UINT> map = {
        {L"ALT", VK_MENU}, {L"CTRL", VK_CONTROL}, {L"SHIFT", VK_SHIFT},
        {L"WIN", VK_LWIN}, {L"LWIN", VK_LWIN}, {L"RWIN", VK_RWIN},
        {L"CAPSLOCK", VK_CAPITAL}, {L"CAPS", VK_CAPITAL}, {L"TAB", VK_TAB},
        {L"ESC", VK_ESCAPE}, {L"SPACE", VK_SPACE}, {L"ENTER", VK_RETURN},
        {L"BACKSPACE", VK_BACK}, {L"INS", VK_INSERT}, {L"INSERT", VK_INSERT},
        {L"DEL", VK_DELETE}, {L"DELETE", VK_DELETE}, {L"HOME", VK_HOME},
        {L"END", VK_END}, {L"PGUP", VK_PRIOR}, {L"PGDN", VK_NEXT},
        {L"UP", VK_UP}, {L"DOWN", VK_DOWN}, {L"LEFT", VK_LEFT}, {L"RIGHT", VK_RIGHT}
    };
    auto it = map.find(s);
    return it != map.end() ? it->second : 0;
}

UINT NormMod(UINT vk) {
    if (vk == VK_LMENU || vk == VK_RMENU) return VK_MENU;
    if (vk == VK_LCONTROL || vk == VK_RCONTROL) return VK_CONTROL;
    if (vk == VK_LSHIFT || vk == VK_RSHIFT) return VK_SHIFT;
    return vk;
}

bool IsMod(UINT vk) {
    vk = NormMod(vk);
    return vk == VK_MENU || vk == VK_CONTROL || vk == VK_SHIFT || vk == VK_LWIN || vk == VK_RWIN;
}

void LoadSettings() {
    g_enabled = Wh_GetIntSetting(L"toggleEnabled") != 0;
    auto str = WindhawkUtils::StringSetting::make(L"toggleKey");
    std::wstring s(str.get());

    Hotkey hk;
    size_t pos = 0;
    while (pos <= s.size()) {
        size_t next = s.find(L'+', pos);
        std::wstring tok;
        for (wchar_t c : s.substr(pos, next - pos))
            if (!iswspace(c)) tok.push_back(towupper(c));
        pos = (next == std::wstring::npos) ? s.size() + 1 : next + 1;
        if (tok.empty()) continue;

        if (pos <= s.size()) {
            if (tok == L"CTRL") hk.ctrl = true;
            else if (tok == L"ALT") hk.alt = true;
            else if (tok == L"SHIFT") hk.shift = true;
            else if (tok == L"WIN") hk.win = true;
            else { hk.vk = 0; break; }
        } else {
            hk.vk = ParseVk(tok);
            hk.modOnly = !hk.ctrl && !hk.alt && !hk.shift && !hk.win && IsMod(hk.vk);
            hk.valid = (hk.vk != 0);
        }
    }
    if (!hk.valid && !s.empty()) {
        Wh_Log(L"Unrecognized toggleKey: %s", s.c_str());
    }
    std::lock_guard<std::mutex> lock(g_cfgMutex);
    g_hotkey = hk;
}

LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && g_enabled) {
        Hotkey hk;
        {
            std::lock_guard<std::mutex> lock(g_cfgMutex);
            hk = g_hotkey;
        }
        bool useSystemAlt = hk.valid && hk.modOnly && NormMod(hk.vk) == VK_MENU;
        if (hk.valid && !useSystemAlt) {
            UINT vk = NormMod((UINT)wParam);
            bool up = (lParam & (1LL << 31)) != 0, down = !up && !(lParam & (1LL << 30));
            HWND hRoot = GetAncestor(GetForegroundWindow(), GA_ROOT);
            wchar_t cls[32] = {};
            bool isNotepad = hRoot && GetClassNameW(hRoot, cls, 32) && wcscmp(cls, L"Notepad") == 0;

            if (hk.modOnly) {
                UINT target = NormMod(hk.vk);
                if (down) {
                    if (vk == target) { g_pendingMod = vk; g_comboUsed = false; }
                    else if (g_pendingMod) g_comboUsed = true;
                } else if (up && vk == target && g_pendingMod == vk) {
                    g_pendingMod = 0;
                    if (!g_comboUsed && isNotepad) { PostMessageW(hRoot, g_toggleMsg, 0, 0); return 1; }
                }
            } else if (down && vk == hk.vk && isNotepad) {
                bool c = GetKeyState(VK_CONTROL) < 0, a = GetKeyState(VK_MENU) < 0;
                bool s = GetKeyState(VK_SHIFT) < 0, w = (GetKeyState(VK_LWIN) < 0) || (GetKeyState(VK_RWIN) < 0);
                if (c == hk.ctrl && a == hk.alt && s == hk.shift && w == hk.win) {
                    if (hk.alt) g_swallowNextSysMenu = true;
                    PostMessageW(hRoot, g_toggleMsg, 0, 0);
                    return 1;
                }
            }
        }
    }
    return CallNextHookEx(NULL, code, wParam, lParam);
}

LRESULT CALLBACK NotepadSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR dwRefData) {
    auto* st = reinterpret_cast<WindowState*>(dwRefData);

    if (uMsg == WM_ACTIVATE && LOWORD(wParam) == WA_INACTIVE) {
        g_pendingMod = 0;
        g_swallowNextSysMenu = false;
    }

    if (uMsg == WM_SYSCOMMAND && (wParam & 0xFFF0) == SC_KEYMENU) {
        if (g_swallowNextSysMenu && lParam == 0) {
            g_swallowNextSysMenu = false;
            return 0;
        }
        Hotkey hk;
        {
            std::lock_guard<std::mutex> lock(g_cfgMutex);
            hk = g_hotkey;
        }
        bool useSystemAlt = g_enabled && hk.valid && hk.modOnly && NormMod(hk.vk) == VK_MENU;
        if (lParam == 0 && useSystemAlt) {
            PostMessageW(hWnd, g_toggleMsg, 0, 0);
            return 0;
        }
        if (lParam != 0 && !GetMenu(hWnd) && st && st->savedMenu) {
            SetMenu(hWnd, st->savedMenu);
            DrawMenuBar(hWnd);
        }
    }

    if (uMsg == g_toggleMsg && st && g_enabled) {
        HMENU cur = GetMenu(hWnd);
        if (!cur && st->savedMenu) SetMenu(hWnd, st->savedMenu);
        else if (cur) { st->savedMenu = cur; SetMenu(hWnd, NULL); }
        DrawMenuBar(hWnd);
        return 0;
    }

    if (uMsg == g_uninitMsg && st) {
        if (st->savedMenu && !GetMenu(hWnd)) { SetMenu(hWnd, st->savedMenu); DrawMenuBar(hWnd); }
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, NotepadSubclassProc);
        delete st;
        return 0;
    }

    LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
    if (uMsg == WM_NCDESTROY) delete st;
    return res;
}

void SetupNotepadWindow(HWND hWnd) {
    wchar_t cls[32] = {};
    HMENU hMenu = hWnd ? GetMenu(hWnd) : NULL;
    if (!hMenu || !GetClassNameW(hWnd, cls, 32) || wcscmp(cls, L"Notepad") != 0) return;

    DWORD tid = GetWindowThreadProcessId(hWnd, NULL);
    if (tid && !g_hooks.count(tid))
        if (HHOOK h = SetWindowsHookExW(WH_KEYBOARD, KeyboardProc, NULL, tid)) g_hooks[tid] = h;

    auto* st = new WindowState{hMenu};
    SetMenu(hWnd, NULL);
    DrawMenuBar(hWnd);
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, NotepadSubclassProc, (DWORD_PTR)st))
        g_windows.insert(hWnd);
    else { delete st; SetMenu(hWnd, hMenu); DrawMenuBar(hWnd); }
}

BOOL CALLBACK EnumWindowsProc(HWND hWnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId()) SetupNotepadWindow(hWnd);
    return TRUE;
}

decltype(&CreateWindowExW) CreateWindowExW_orig;
HWND WINAPI CreateWindowExW_hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD st, int x, int y, int w, int h, HWND p, HMENU m, HINSTANCE i, LPVOID lp) {
    HWND hWnd = CreateWindowExW_orig(ex, cls, name, st, x, y, w, h, p, m, i, lp);
    if (hWnd) SetupNotepadWindow(hWnd);
    return hWnd;
}

BOOL Wh_ModInit() {
    wchar_t path[MAX_PATH];
    DWORD len = GetModuleFileNameW(NULL, path, MAX_PATH);
    if (len && len < MAX_PATH && std::wstring(path, len).find(L"\\WindowsApps\\") != std::wstring::npos) return FALSE;

    LoadSettings();
    g_uninitMsg = RegisterWindowMessageW(L"Windhawk_Uninit_notepad-hide-menu-bar");
    g_toggleMsg = RegisterWindowMessageW(L"Windhawk_ToggleMenu_notepad-hide-menu-bar");
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_hook, &CreateWindowExW_orig);
    EnumWindows(EnumWindowsProc, 0);
    return TRUE;
}

void Wh_ModSettingsChanged() { LoadSettings(); }

void Wh_ModUninit() {
    for (auto& p : g_hooks) UnhookWindowsHookEx(p.second);
    g_hooks.clear();
    for (HWND h : g_windows) {
        if (IsWindow(h)) {
            SendMessageW(h, g_uninitMsg, 0, 0);
        }
    }
    g_windows.clear();
}
