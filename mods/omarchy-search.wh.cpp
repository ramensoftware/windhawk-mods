// ==WindhawkMod==
// @id              omarchy-search
// @name            Omarchy Search
// @description     Summons an Omarchy-style search menu for apps, settings, folders, and windows
// @version         1.0.0
// @author          mokt
// @github          https://github.com/bad-benny
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdiplus -ldwmapi -lgdi32 -luser32 -lole32 -luuid -lshell32 -lshlwapi -lpowrprof -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Omarchy Search

![Omarchy Search](https://raw.githubusercontent.com/bad-benny/omarchy-search-preview/main/menu.png)

A Windows take on the Omarchy menu (Super+Space): a centered search card on a
dimmed screen. Type to filter, move with the arrow keys, and press Enter.

[Spotlight Launcher](https://windhawk.net/mods/spotlight-launcher) is one search
box. This menu opens on Apps, Settings, Folders, Windows, and Power, and a
query stays inside the section you opened. Escape steps back through those
sections. [Modern Run Dialog UI](https://windhawk.net/mods/modern-run-dialog-ui)
restyles the Run dialog.

It searches the Start menu, a set of Settings pages, your folders, and the
windows you have open. A calculation such as `12*8+15%` is answered in the
list. Enter on that row copies the result.

## Keys

- **Alt+Space** opens and closes the menu. Change it in the mod settings.
  While the mod is running, Alt+Space no longer opens a window's system menu.
- **Type** to filter. **Esc** clears the query, then steps back, then closes.
- **Up / Down** move. **Enter** or **Right** opens the selection.
- **Backspace** or **Left**, on an empty query, goes back.
- **Ctrl+1** through **Ctrl+9** open that result.
- **Ctrl+Enter** searches the web for the query.
- **Ctrl+Shift+Enter** runs the selected app as administrator.
- Click a row to open it. Click the dimmed area, or right-click, to go back
  or close.

The first items are Apps, Settings, Folders, Windows, and Power. Shut down,
restart, and sign out ask you to confirm.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: "alt+32"
  $name: Hotkey
  $description: Opens and closes the menu. Alt+Space is alt+32. Example, ctrl+alt+65 is Ctrl+Alt+A.
  #! $format: hotkey
- theme: omarchy
  $name: Theme
  $options:
  - omarchy: Omarchy (Tokyo Night)
  - windows: Match Windows light or dark
- webSearch: true
  $name: Web search
  $description: Add a web search row while a query is typed. Ctrl+Enter opens it immediately.
- webSearchUrl: "https://www.google.com/search?q={q}"
  $name: Web search address
  $description: "{q} is replaced with the query."
- cardWidth: 440
  $name: Card width
  $description: Width of the menu in pixels at 96 DPI. It scales with the screen.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <sddl.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <knownfolders.h>
#include <shlwapi.h>
#include <dwmapi.h>
#include <powrprof.h>
#include <windowsx.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cwctype>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#undef min
#undef max

#ifndef OMARCHY_SEARCH_TEST
#include <gdiplus.h>
#endif

// ---------------------------------------------------------------------------
// Small helpers shared by the menu and the logic tests.
// ---------------------------------------------------------------------------

static int ClampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static std::wstring Lower(std::wstring_view text) {
    if (text.empty()) return {};
    std::wstring src(text);
    int need = LCMapStringW(LOCALE_INVARIANT, LCMAP_LOWERCASE, src.c_str(),
                            static_cast<int>(src.size()), nullptr, 0);
    if (need <= 0) return src;
    std::wstring out(static_cast<size_t>(need), L'\0');
    int wrote = LCMapStringW(LOCALE_INVARIANT, LCMAP_LOWERCASE, src.c_str(),
                             static_cast<int>(src.size()), out.data(), need);
    if (wrote <= 0) return src;
    if (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}

static bool IsWordChar(wchar_t c) {
    return iswalnum(c) != 0;
}

static std::wstring Trim(std::wstring_view text) {
    size_t begin = 0;
    while (begin < text.size() && iswspace(text[begin])) begin++;
    size_t end = text.size();
    while (end > begin && iswspace(text[end - 1])) end--;
    return std::wstring(text.substr(begin, end - begin));
}

// Score of one token against already-lowercased text. Lower is a better
// match. -1 means it does not match. Single letters only match at a word
// start, so a query of "a" does not hit every name that contains one.
static int ScoreToken(const std::wstring& hay, const std::wstring& token) {
    if (token.empty()) return 0;
    if (hay == token) return 0;
    if (hay.size() >= token.size() && hay.compare(0, token.size(), token) == 0) {
        return 100;
    }

    bool atWord = true;
    for (size_t i = 0; i < hay.size(); i++) {
        if (IsWordChar(hay[i])) {
            if (atWord && hay.size() - i >= token.size() &&
                hay.compare(i, token.size(), token) == 0) {
                return 180;
            }
            atWord = false;
        } else {
            atWord = true;
        }
    }

    if (token.size() == 1) return -1;

    size_t found = hay.find(token);
    if (found != std::wstring::npos) return 400 + static_cast<int>(found);

    size_t matched = 0;
    atWord = true;
    for (size_t i = 0; i < hay.size() && matched < token.size(); i++) {
        if (IsWordChar(hay[i])) {
            if (atWord && hay[i] == token[matched]) matched++;
            atWord = false;
        } else {
            atWord = true;
        }
    }
    if (matched == token.size()) return 320;

    size_t hi = 0;
    int gaps = 0;
    for (wchar_t c : token) {
        while (hi < hay.size() && hay[hi] != c) {
            hi++;
            gaps++;
        }
        if (hi >= hay.size()) return -1;
        hi++;
    }
    if (gaps > static_cast<int>(token.size()) * 2) return -1;
    return 560 + gaps * 8;
}

// Every whitespace-separated word has to match the name or the extra text.
// The name wins over keywords. An empty query matches everything at score 0.
static int ScoreQuery(const std::wstring& nameLower,
                      const std::wstring& extraLower,
                      const std::wstring& queryLower) {
    if (queryLower.empty()) return 0;

    int total = 0;
    size_t i = 0;
    int words = 0;
    while (i < queryLower.size()) {
        while (i < queryLower.size() && iswspace(queryLower[i])) i++;
        if (i >= queryLower.size()) break;
        size_t start = i;
        while (i < queryLower.size() && !iswspace(queryLower[i])) i++;
        std::wstring token = queryLower.substr(start, i - start);
        int nameScore = ScoreToken(nameLower, token);
        int extraScore = -1;
        if (!extraLower.empty()) {
            extraScore = ScoreToken(extraLower, token);
            // A keyword equal to the token is an exact match. The whole extra
            // string often holds several words, so the prefix rule would
            // otherwise score "wallpaper" inside "wallpaper theme" as 100.
            size_t w = 0;
            while (w < extraLower.size()) {
                while (w < extraLower.size() && !IsWordChar(extraLower[w])) w++;
                size_t start = w;
                while (w < extraLower.size() && IsWordChar(extraLower[w])) w++;
                if (start < w && extraLower.compare(start, w - start, token) == 0) {
                    extraScore = 0;
                    break;
                }
            }
        }
        int best = -1;
        if (nameScore >= 0) best = nameScore;
        if (extraScore >= 0) {
            int keyword = extraScore + 220;
            if (best < 0 || keyword < best) best = keyword;
        }
        if (best < 0) return -1;
        total += best;
        words++;
    }
    if (words == 0) return 0;
    return total;
}

struct CalcResult {
    bool ok = false;
    double value = 0;
};

// Arithmetic used by the menu. A trailing percent on an addition or
// subtraction is that percent of the value so far: 100+15% is 115, and
// 12*8+15% is 110.4. A bare 50% is 0.5. Plain numbers are not calculations.
static CalcResult Evaluate(std::wstring_view input) {
    struct Parser {
        const wchar_t* s;
        bool ok = true;
        bool sawMath = false;

        void Skip() {
            while (*s == L' ' || *s == L'\t') s++;
        }

        double Primary() {
            Skip();
            if (*s == L'(') {
                s++;
                double v = Expr();
                Skip();
                if (*s != L')') ok = false;
                else s++;
                return v;
            }
            if (*s != L'.' && (*s < L'0' || *s > L'9')) {
                ok = false;
                return 0;
            }
            // Manual parse so a comma-decimal locale cannot change the result.
            double v = 0;
            bool any = false;
            while (*s >= L'0' && *s <= L'9') {
                any = true;
                v = v * 10.0 + static_cast<double>(*s - L'0');
                s++;
            }
            if (*s == L'.') {
                s++;
                double place = 0.1;
                while (*s >= L'0' && *s <= L'9') {
                    any = true;
                    v += static_cast<double>(*s - L'0') * place;
                    place *= 0.1;
                    s++;
                }
            }
            if (!any) ok = false;
            return v;
        }

        double Unary() {
            Skip();
            if (*s == L'+') {
                s++;
                return Unary();
            }
            if (*s == L'-') {
                s++;
                return -Unary();
            }
            return Primary();
        }

        double Term() {
            double v = Unary();
            while (ok) {
                Skip();
                if (*s != L'*' && *s != L'/') break;
                sawMath = true;
                wchar_t op = *s++;
                double r = Unary();
                if (!ok) return 0;
                if (op == L'*') v *= r;
                else if (r == 0.0) ok = false;
                else v /= r;
            }
            return v;
        }

        double Expr() {
            double v = Term();
            if (!ok) return 0;
            Skip();
            if (*s == L'%') {
                sawMath = true;
                s++;
                v /= 100.0;
            }
            while (ok) {
                Skip();
                if (*s != L'+' && *s != L'-') break;
                sawMath = true;
                wchar_t op = *s++;
                double r = Term();
                if (!ok) return 0;
                Skip();
                if (*s == L'%') {
                    s++;
                    r = v * (r / 100.0);
                }
                v = (op == L'+') ? v + r : v - r;
            }
            return v;
        }
    };

    std::wstring text(input);
    Parser p{text.c_str()};
    double value = p.Expr();
    p.Skip();
    CalcResult result;
    if (!p.ok || !p.sawMath || *p.s != L'\0' || !std::isfinite(value)) return result;
    result.ok = true;
    result.value = value;
    return result;
}

static std::wstring FormatNumber(double value) {
    if (!std::isfinite(value)) return {};
    double rounded = std::round(value);
    double scale = std::fabs(value);
    if (scale < 1.0) scale = 1.0;
    wchar_t buf[64];
    if (std::fabs(value - rounded) <= 1e-8 * scale && std::fabs(value) < 1e15) {
        swprintf(buf, 64, L"%.0f", value);
        return buf;
    }
    swprintf(buf, 64, L"%.10g", value);
    return buf;
}

static std::string WideToUtf8(std::wstring_view text) {
    if (text.empty()) return {};
    int need = WideCharToMultiByte(CP_UTF8, 0, text.data(),
                                   static_cast<int>(text.size()), nullptr, 0,
                                   nullptr, nullptr);
    if (need <= 0) return {};
    std::string out(static_cast<size_t>(need), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                        out.data(), need, nullptr, nullptr);
    return out;
}

static std::wstring UrlEncode(std::wstring_view text) {
    static const wchar_t* hex = L"0123456789ABCDEF";
    std::string utf8 = WideToUtf8(text);
    std::wstring out;
    out.reserve(utf8.size() * 3);
    for (unsigned char c : utf8) {
        bool plain = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                     (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' ||
                     c == '~';
        if (plain) {
            out.push_back(static_cast<wchar_t>(c));
        } else if (c == ' ') {
            out.push_back(L'+');
        } else {
            out.push_back(L'%');
            out.push_back(hex[c >> 4]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

static bool ParseHotkey(const std::wstring& text, UINT* mods, UINT* vk) {
    if (mods) *mods = MOD_NOREPEAT;
    if (vk) *vk = 0;
    if (text.empty()) return false;
    UINT m = MOD_NOREPEAT;
    if (text.find(L"ctrl") != std::wstring::npos) m |= MOD_CONTROL;
    if (text.find(L"alt") != std::wstring::npos) m |= MOD_ALT;
    if (text.find(L"shift") != std::wstring::npos) m |= MOD_SHIFT;
    if (text.find(L"win") != std::wstring::npos) m |= MOD_WIN;
    size_t plus = text.rfind(L'+');
    const wchar_t* number = plus == std::wstring::npos ? text.c_str()
                                                       : text.c_str() + plus + 1;
    int key = _wtoi(number);
    if (key <= 0 || key > 255) return false;
    if (mods) *mods = m;
    if (vk) *vk = static_cast<UINT>(key);
    return true;
}

#ifdef OMARCHY_SEARCH_TEST

static int g_failed = 0;

static void Expect(bool cond, const char* message) {
    if (cond) return;
    fprintf(stderr, "FAIL %s\n", message);
    g_failed++;
}

int main() {
    Expect(ScoreQuery(L"firefox", L"", L"firefox") == 0, "exact");
    Expect(ScoreQuery(L"firefox", L"", L"fire") == 100, "prefix");
    Expect(ScoreQuery(L"visual studio code", L"", L"vsc") == 320, "acronym");
    Expect(ScoreQuery(L"visual studio code", L"", L"visual st") == 280,
           "word prefixes 100+180");
    Expect(ScoreQuery(L"microsoft edge", L"", L"edge") == 180, "second word");
    Expect(ScoreQuery(L"firefox", L"", L"zzz") < 0, "miss");
    Expect(ScoreQuery(L"background", L"wallpaper theme", L"wallpaper") == 220,
           "keyword exact plus penalty");
    Expect(ScoreQuery(L"apps", L"", L"a") == 100, "single letter prefix");
    Expect(ScoreQuery(L"visual studio", L"", L"a") < 0, "single letter not inside");

    auto eq = [](const wchar_t* expr, double want) {
        CalcResult r = Evaluate(expr);
        if (!r.ok || std::fabs(r.value - want) > 1e-6) {
            fwprintf(stderr, L"FAIL calc %s\n", expr);
            g_failed++;
        }
    };
    eq(L"2+2", 4);
    eq(L"12*8+15%", 110.4);
    eq(L"50%", 0.5);
    eq(L"100-10%", 90);
    eq(L"(2+3)*4", 20);
    eq(L"2*(3+4)", 14);
    eq(L"-3+5", 2);
    eq(L"10/2", 5);
    eq(L"1.5*2", 3);
    Expect(!Evaluate(L"hello").ok, "words are not math");
    Expect(!Evaluate(L"12").ok, "bare number");
    Expect(!Evaluate(L"10/0").ok, "divide by zero");
    Expect(!Evaluate(L"2+").ok, "trailing operator");
    Expect(FormatNumber(110.4) == L"110.4", "format fraction");
    Expect(FormatNumber(42) == L"42", "format int");
    Expect(UrlEncode(L"a b") == L"a+b", "url space");
    Expect(UrlEncode(L"100%") == L"100%25", "url percent");

    UINT mods = 0, vk = 0;
    Expect(ParseHotkey(L"alt+32", &mods, &vk) && vk == VK_SPACE &&
               (mods & MOD_ALT) && !(mods & MOD_CONTROL),
           "alt space");
    Expect(ParseHotkey(L"ctrl+alt+65", &mods, &vk) && vk == 'A' &&
               (mods & MOD_CONTROL) && (mods & MOD_ALT),
           "ctrl alt a");
    Expect(!ParseHotkey(L"", &mods, &vk), "empty hotkey");

    if (g_failed) {
        fwprintf(stderr, L"%d failed\n", g_failed);
        return 1;
    }
    wprintf(L"ok\n");
    return 0;
}

#else  // the Windhawk mod

// ---------------------------------------------------------------------------
// Menu model
// ---------------------------------------------------------------------------

enum class Page { Root, Apps, Settings, Folders, Windows, Power, Confirm };

enum class Act {
    None,
    OpenPage,
    Launch,
    OpenUri,
    OpenPath,
    SwitchWindow,
    Lock,
    Sleep,
    Logoff,
    Restart,
    Shutdown,
    Copy,
    Web,
    Confirm
};

struct CatalogItem {
    Page page = Page::Root;
    Act act = Act::None;
    std::wstring label;
    std::wstring labelLower;
    std::wstring extraLower;
    std::wstring breadcrumb;
    std::wstring payload;
    const wchar_t* glyph = L"\uE71D";
    HICON icon = nullptr;
    std::wstring frecencyId;
};

struct Row {
    Act act = Act::None;
    Page page = Page::Root;
    std::wstring label;
    std::wstring detail;
    std::wstring payload;
    std::wstring frecencyId;
    const wchar_t* glyph = L"\uE71D";
    HICON icon = nullptr;
    HWND window = nullptr;
    int score = 0;
    bool inert = false;
};

struct Palette {
    Gdiplus::Color scrim;
    Gdiplus::Color background;
    Gdiplus::Color foreground;
    Gdiplus::Color placeholder;
    Gdiplus::Color detail;
    Gdiplus::Color selected;
    Gdiplus::Color border;
    Gdiplus::Color accent;
};

struct Settings {
    UINT hotkeyMods = MOD_NOREPEAT | MOD_ALT;
    UINT hotkeyVk = VK_SPACE;
    bool windowsTheme = false;
    bool webSearch = true;
    std::wstring webSearchUrl = L"https://www.google.com/search?q={q}";
    int cardWidth = 440;
};

static Settings g_settings;
static std::vector<CatalogItem> g_apps;
static std::vector<CatalogItem> g_builtin;
static std::unordered_map<std::wstring, int> g_frecency;
static std::wstring g_userSid;
static bool g_indexDone = false;
static HANDLE g_indexThread = nullptr;
static std::atomic<bool> g_stop{false};

static const int kHotkeyId = 1;
static const UINT WM_APP_QUIT = WM_APP + 1;
static const UINT WM_APP_SETTINGS = WM_APP + 2;
static const UINT WM_APP_INDEX = WM_APP + 3;
static const UINT WM_APP_ARM = WM_APP + 4;
static const int kCaretTimer = 1;

static HWND g_hwnd = nullptr;
// Published for the index thread and the Windhawk callbacks, which are not the UI thread.
static std::atomic<HWND> g_hwndPublished{nullptr};
static HANDLE g_uiThread = nullptr;
static DWORD g_uiThreadId = 0;
static ULONG_PTR g_gdiToken = 0;
static bool g_comReady = false;

static bool g_visible = false;
static bool g_armed = false;
static bool g_caretOn = true;
static Page g_page = Page::Root;
static Act g_confirmAct = Act::None;
static std::wstring g_query;
static size_t g_caret = 0;
static bool g_selectAll = false;
static std::vector<Row> g_rows;
static int g_selected = 0;
static int g_scroll = 0;
static bool g_topFrozen = false;
static int g_frozenTop = 0;

static RECT g_cardRect{};
static RECT g_backRect{};
static std::vector<RECT> g_rowRects;
static int g_dpi = 96;

static Gdiplus::Bitmap* g_bitmap = nullptr;

static int Px(int value) {
    return MulDiv(value, g_dpi, 96);
}

static std::wstring SettingString(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring copy = value ? value : L"";
    if (value) Wh_FreeStringSetting(value);
    return copy;
}

static bool SystemUsesLightTheme() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
                     &size) == ERROR_SUCCESS) {
        return value != 0;
    }
    return true;
}

static void LoadSettings() {
    Settings next;
    std::wstring hotkey = SettingString(L"hotkey");
    UINT mods = 0, vk = 0;
    if (!ParseHotkey(Lower(hotkey), &mods, &vk)) {
        mods = MOD_NOREPEAT | MOD_ALT;
        vk = VK_SPACE;
    }
    next.hotkeyMods = mods;
    next.hotkeyVk = vk;
    next.windowsTheme = SettingString(L"theme") == L"windows";
    next.webSearch = Wh_GetIntSetting(L"webSearch") != 0;
    next.webSearchUrl = SettingString(L"webSearchUrl");
    if (next.webSearchUrl.find(L"{q}") == std::wstring::npos) {
        next.webSearchUrl = L"https://www.google.com/search?q={q}";
    }
    int width = Wh_GetIntSetting(L"cardWidth");
    if (width <= 0) width = 440;
    next.cardWidth = ClampInt(width, 280, 800);
    g_settings = std::move(next);
}

static Palette CurrentPalette() {
    Palette p{};
    if (g_settings.windowsTheme && SystemUsesLightTheme()) {
        p.scrim = Gdiplus::Color(72, 0, 0, 0);
        p.background = Gdiplus::Color(255, 246, 245, 244);
        p.foreground = Gdiplus::Color(255, 26, 27, 38);
        p.placeholder = Gdiplus::Color(148, 26, 27, 38);
        p.detail = Gdiplus::Color(150, 70, 74, 88);
        p.selected = Gdiplus::Color(255, 228, 233, 247);
        p.border = Gdiplus::Color(255, 214, 214, 220);
        p.accent = Gdiplus::Color(255, 70, 90, 180);
        return p;
    }
    if (g_settings.windowsTheme) {
        p.scrim = Gdiplus::Color(120, 0, 0, 0);
        p.background = Gdiplus::Color(255, 31, 31, 31);
        p.foreground = Gdiplus::Color(255, 243, 243, 243);
        p.placeholder = Gdiplus::Color(148, 243, 243, 243);
        p.detail = Gdiplus::Color(140, 190, 190, 190);
        p.selected = Gdiplus::Color(255, 48, 48, 48);
        p.border = Gdiplus::Color(255, 68, 68, 68);
        p.accent = Gdiplus::Color(255, 76, 194, 255);
        return p;
    }
    // Tokyo Night, the palette Omarchy ships as its signature theme.
    p.scrim = Gdiplus::Color(115, 0, 0, 0);
    p.background = Gdiplus::Color(255, 26, 27, 38);
    p.foreground = Gdiplus::Color(255, 192, 202, 245);
    p.placeholder = Gdiplus::Color(148, 192, 202, 245);
    p.detail = Gdiplus::Color(140, 169, 177, 214);
    p.selected = Gdiplus::Color(255, 41, 46, 66);
    p.border = Gdiplus::Color(255, 65, 72, 104);
    p.accent = Gdiplus::Color(255, 122, 162, 247);
    return p;
}

static std::wstring CurrentUserSid() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return L"user";
    DWORD bytes = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &bytes);
    std::vector<BYTE> buffer(bytes ? bytes : 1);
    std::wstring sid = L"user";
    if (bytes && GetTokenInformation(token, TokenUser, buffer.data(), bytes, &bytes)) {
        LPWSTR text = nullptr;
        auto* user = reinterpret_cast<TOKEN_USER*>(buffer.data());
        if (ConvertSidToStringSidW(user->User.Sid, &text)) {
            sid = text;
            LocalFree(text);
        }
    }
    CloseHandle(token);
    return sid;
}

// One storage value per entry. A single string cannot hold line breaks in
// portable Windhawk, and storage is shared by every signed-in user.
static std::wstring FrecencyName(const std::wstring& suffix) {
    return L"frecency." + g_userSid + L"." + suffix;
}

static void LoadFrecency() {
    g_frecency.clear();
    if (g_userSid.empty()) g_userSid = CurrentUserSid();
    int count = Wh_GetIntValue(FrecencyName(L"count").c_str(), 0);
    if (count < 0) count = 0;
    if (count > 200) count = 200;
    for (int i = 0; i < count; i++) {
        std::wstring id(32767, L'\0');
        size_t n = Wh_GetStringValue(FrecencyName(std::to_wstring(i) + L".id").c_str(), id.data(),
                                     id.size());
        id.resize(n);
        int uses = Wh_GetIntValue(FrecencyName(std::to_wstring(i) + L".n").c_str(), 0);
        if (!id.empty() && uses > 0) g_frecency[id] = uses;
    }
}

static void SaveFrecency() {
    if (g_userSid.empty()) g_userSid = CurrentUserSid();
    std::vector<std::pair<int, std::wstring>> ranked;
    ranked.reserve(g_frecency.size());
    for (const auto& item : g_frecency) {
        if (item.second > 0) ranked.push_back({item.second, item.first});
    }
    std::sort(ranked.begin(), ranked.end(),
              [](const auto& a, const auto& b) { return a.first > b.first; });
    if (ranked.size() > 200) ranked.resize(200);
    std::wstring countName = FrecencyName(L"count");
    int previous = Wh_GetIntValue(countName.c_str(), 0);
    for (int i = 0; i < static_cast<int>(ranked.size()); i++) {
        std::wstring index = std::to_wstring(i);
        Wh_SetStringValue(FrecencyName(index + L".id").c_str(), ranked[i].second.c_str());
        Wh_SetIntValue(FrecencyName(index + L".n").c_str(), ranked[i].first);
    }
    for (int i = static_cast<int>(ranked.size()); i < previous; i++) {
        std::wstring index = std::to_wstring(i);
        Wh_DeleteValue(FrecencyName(index + L".id").c_str());
        Wh_DeleteValue(FrecencyName(index + L".n").c_str());
    }
    Wh_SetIntValue(countName.c_str(), static_cast<int>(ranked.size()));
}

static void RememberUse(const std::wstring& id) {
    if (id.empty()) return;
    g_frecency[id] += 1;
    SaveFrecency();
}

static int FrecencyOf(const std::wstring& id) {
    auto it = g_frecency.find(id);
    if (it == g_frecency.end()) return 0;
    return it->second > 36 ? 36 : it->second;
}

static CatalogItem MakeItem(Page page, Act act, const wchar_t* label,
                            const wchar_t* extra, const wchar_t* breadcrumb,
                            const wchar_t* payload, const wchar_t* glyph,
                            const wchar_t* frecencyId) {
    CatalogItem item;
    item.page = page;
    item.act = act;
    item.label = label;
    item.labelLower = Lower(label);
    item.extraLower = Lower(extra ? extra : L"");
    item.breadcrumb = breadcrumb ? breadcrumb : L"";
    item.payload = payload ? payload : L"";
    item.glyph = glyph;
    item.frecencyId = frecencyId ? frecencyId : L"";
    return item;
}

static void AddBuiltin() {
    g_builtin.clear();
    const wchar_t* apps = L"\uE71D";
    const wchar_t* settings = L"\uE713";
    const wchar_t* folder = L"\uE8B7";
    const wchar_t* window = L"\uE78B";
    const wchar_t* power = L"\uE7E8";
    g_builtin.push_back(MakeItem(Page::Root, Act::OpenPage, L"Apps", L"applications programs",
                                 L"", L"", apps, L""));
    g_builtin.back().page = Page::Apps;
    g_builtin.push_back(MakeItem(Page::Root, Act::OpenPage, L"Settings", L"preferences system",
                                 L"", L"", settings, L""));
    g_builtin.back().page = Page::Settings;
    g_builtin.push_back(MakeItem(Page::Root, Act::OpenPage, L"Folders", L"files directories",
                                 L"", L"", folder, L""));
    g_builtin.back().page = Page::Folders;
    g_builtin.push_back(MakeItem(Page::Root, Act::OpenPage, L"Windows", L"switch focus",
                                 L"", L"", window, L""));
    g_builtin.back().page = Page::Windows;
    g_builtin.push_back(MakeItem(Page::Root, Act::OpenPage, L"Power", L"lock sleep shutdown",
                                 L"", L"", power, L""));
    g_builtin.back().page = Page::Power;

    struct Setting {
        const wchar_t* label;
        const wchar_t* extra;
        const wchar_t* uri;
        const wchar_t* glyph;
    };
    const Setting pages[] = {
        {L"Settings home", L"settings control panel", L"ms-settings:", L"\uE713"},
        {L"System", L"system", L"ms-settings:system", L"\uE770"},
        {L"Display", L"display monitor screen resolution night light", L"ms-settings:display", L"\uE7F8"},
        {L"Sound", L"sound volume audio speaker microphone", L"ms-settings:sound", L"\uE767"},
        {L"Notifications", L"notifications toasts", L"ms-settings:notifications", L"\uE7E7"},
        {L"Focus", L"focus assist do not disturb", L"ms-settings:quiethours", L"\uE708"},
        {L"Power and sleep", L"power battery sleep", L"ms-settings:powersleep", L"\uE7E8"},
        {L"Storage", L"storage disk space", L"ms-settings:storagesense", L"\uE8B7"},
        {L"Multitasking", L"multitasking snap desktops", L"ms-settings:multitasking", L"\uE7C4"},
        {L"About", L"about version pc", L"ms-settings:about", L"\uE946"},
        {L"Bluetooth", L"bluetooth", L"ms-settings:bluetooth", L"\uE702"},
        {L"Printers and scanners", L"printer scanner", L"ms-settings:printers", L"\uE749"},
        {L"Mouse", L"mouse", L"ms-settings:mousetouchpad", L"\uE962"},
        {L"Touchpad", L"touchpad trackpad", L"ms-settings:devices-touchpad", L"\uE7C9"},
        {L"Camera", L"camera webcam", L"ms-settings:camera", L"\uE722"},
        {L"Network", L"network internet", L"ms-settings:network", L"\uE774"},
        {L"Wi-Fi", L"wifi wi-fi wireless", L"ms-settings:network-wifi", L"\uE701"},
        {L"Ethernet", L"ethernet lan", L"ms-settings:network-ethernet", L"\uE839"},
        {L"VPN", L"vpn", L"ms-settings:network-vpn", L"\uE705"},
        {L"Airplane mode", L"airplane flight", L"ms-settings:network-airplanemode", L"\uE709"},
        {L"Proxy", L"proxy", L"ms-settings:network-proxy", L"\uE774"},
        {L"Personalization", L"personalization theme", L"ms-settings:personalization", L"\uE771"},
        {L"Background", L"wallpaper background", L"ms-settings:personalization-background", L"\uE771"},
        {L"Colors", L"colors dark mode light mode accent", L"ms-settings:colors", L"\uE790"},
        {L"Lock screen", L"lock screen", L"ms-settings:lockscreen", L"\uE72E"},
        {L"Themes", L"themes", L"ms-settings:themes", L"\uE771"},
        {L"Fonts", L"fonts", L"ms-settings:fonts", L"\uE8D2"},
        {L"Start", L"start menu", L"ms-settings:start", L"\uE8FC"},
        {L"Taskbar", L"taskbar", L"ms-settings:taskbar", L"\uE7F4"},
        {L"Installed apps", L"apps uninstall programs remove", L"ms-settings:appsfeatures", L"\uE71D"},
        {L"Default apps", L"default browser", L"ms-settings:defaultapps", L"\uE71D"},
        {L"Startup apps", L"startup boot", L"ms-settings:startupapps", L"\uE7E8"},
        {L"Your info", L"account user", L"ms-settings:yourinfo", L"\uE77B"},
        {L"Sign-in options", L"password pin hello", L"ms-settings:signinoptions", L"\uE72E"},
        {L"Date and time", L"clock timezone time", L"ms-settings:dateandtime", L"\uE787"},
        {L"Language and region", L"language keyboard region", L"ms-settings:regionlanguage", L"\uE775"},
        {L"Gaming", L"game bar game mode", L"ms-settings:gaming-gamebar", L"\uE7FC"},
        {L"Accessibility", L"accessibility ease of access", L"ms-settings:easeofaccess", L"\uE776"},
        {L"Privacy", L"privacy permissions", L"ms-settings:privacy", L"\uE72E"},
        {L"Windows Security", L"defender virus security", L"ms-settings:windowsdefender", L"\uE83D"},
        {L"Windows Update", L"update upgrades", L"ms-settings:windowsupdate", L"\uE777"},
        {L"Recovery", L"recovery reset", L"ms-settings:recovery", L"\uE777"},
        {L"For developers", L"developer mode", L"ms-settings:developers", L"\uE70F"},
        {L"Clipboard", L"clipboard history", L"ms-settings:clipboard", L"\uE77F"},
        {L"Remote Desktop", L"remote desktop", L"ms-settings:remotedesktop", L"\uE8AF"},
    };
    for (const Setting& page : pages) {
        std::wstring id = L"set:";
        id += page.uri;
        g_builtin.push_back(MakeItem(Page::Settings, Act::OpenUri, page.label, page.extra,
                                     L"Settings", page.uri, page.glyph, id.c_str()));
    }

    g_builtin.push_back(MakeItem(Page::Power, Act::Lock, L"Lock", L"lock workstation",
                                 L"Power", L"", L"\uE72E", L"cmd:lock"));
    g_builtin.push_back(MakeItem(Page::Power, Act::Sleep, L"Sleep", L"suspend",
                                 L"Power", L"", L"\uE708", L"cmd:sleep"));
    g_builtin.push_back(MakeItem(Page::Power, Act::Confirm, L"Sign out", L"log off logout",
                                 L"Power", L"", L"\uE77B", L"cmd:logoff"));
    g_builtin.back().act = Act::Confirm;
    g_builtin.back().page = Page::Power;
    // Confirm rows carry the real action in a side channel via payload text.
    g_builtin.back().payload = L"logoff";
    g_builtin.push_back(MakeItem(Page::Power, Act::Confirm, L"Restart", L"reboot",
                                 L"Power", L"restart", L"\uE72C", L"cmd:restart"));
    g_builtin.push_back(MakeItem(Page::Power, Act::Confirm, L"Shut down", L"power off shutdown",
                                 L"Power", L"shutdown", L"\uE7E8", L"cmd:shutdown"));
}

static std::wstring KnownFolder(REFKNOWNFOLDERID id) {
    PWSTR path = nullptr;
    std::wstring result;
    if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &path)) && path) {
        result = path;
        CoTaskMemFree(path);
    }
    return result;
}

static void AddFolder(const wchar_t* label, const std::wstring& path, const wchar_t* glyph) {
    if (path.empty()) return;
    std::wstring id = L"dir:";
    id += path;
    g_builtin.push_back(MakeItem(Page::Folders, Act::OpenPath, label, label, L"Folders",
                                 path.c_str(), glyph, id.c_str()));
}

static void AddFolders() {
    AddFolder(L"Home", KnownFolder(FOLDERID_Profile), L"\uE80F");
    AddFolder(L"Desktop", KnownFolder(FOLDERID_Desktop), L"\uE8B7");
    AddFolder(L"Documents", KnownFolder(FOLDERID_Documents), L"\uE8A5");
    AddFolder(L"Downloads", KnownFolder(FOLDERID_Downloads), L"\uE896");
    AddFolder(L"Pictures", KnownFolder(FOLDERID_Pictures), L"\uE722");
    AddFolder(L"Music", KnownFolder(FOLDERID_Music), L"\uE8D6");
    AddFolder(L"Videos", KnownFolder(FOLDERID_Videos), L"\uE714");
    g_builtin.push_back(MakeItem(Page::Folders, Act::OpenPath, L"Recycle Bin", L"trash recycle",
                                 L"Folders", L"shell:RecycleBinFolder", L"\uE74D",
                                 L"dir:recycle"));
    g_builtin.push_back(MakeItem(Page::Folders, Act::OpenPath, L"This PC", L"computer drives",
                                 L"Folders", L"shell:MyComputerFolder", L"\uE977",
                                 L"dir:thispc"));
}

static void WalkShortcuts(const std::wstring& directory, std::unordered_set<std::wstring>& seen,
                          std::vector<CatalogItem>* out) {
    if (g_stop.load()) return;
    std::wstring pattern = directory + L"\\*";
    WIN32_FIND_DATAW found{};
    HANDLE handle = FindFirstFileW(pattern.c_str(), &found);
    if (handle == INVALID_HANDLE_VALUE) return;
    do {
        if (g_stop.load()) break;
        if (found.cFileName[0] == L'.') continue;
        std::wstring path = directory + L"\\" + found.cFileName;
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            WalkShortcuts(path, seen, out);
            continue;
        }
        if (found.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN) continue;
        size_t length = wcslen(found.cFileName);
        if (length < 5 || _wcsicmp(found.cFileName + length - 4, L".lnk") != 0) continue;
        std::wstring name(found.cFileName, length - 4);
        std::wstring key = Lower(name);
        if (!seen.insert(key).second) continue;
        CatalogItem item;
        item.page = Page::Apps;
        item.act = Act::Launch;
        item.label = std::move(name);
        item.labelLower = key;
        item.breadcrumb = L"Apps";
        item.payload = path;
        item.glyph = L"\uE71D";
        item.frecencyId = L"app:" + path;
        SHFILEINFOW info{};
        if (SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                           SHGFI_ICON | SHGFI_LARGEICON)) {
            item.icon = info.hIcon;
        }
        out->push_back(std::move(item));
        if (out->size() >= 2000) break;
    } while (FindNextFileW(handle, &found));
    FindClose(handle);
}

static void DestroyAppIcons(std::vector<CatalogItem>& apps);

static DWORD WINAPI IndexThread(void*) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool com = SUCCEEDED(hr);
    std::vector<CatalogItem> apps;
    std::unordered_set<std::wstring> seen;
    std::wstring user = KnownFolder(FOLDERID_Programs);
    std::wstring common = KnownFolder(FOLDERID_CommonPrograms);
    if (!user.empty()) WalkShortcuts(user, seen, &apps);
    if (!common.empty()) WalkShortcuts(common, seen, &apps);
    std::sort(apps.begin(), apps.end(), [](const CatalogItem& a, const CatalogItem& b) {
        return _wcsicmp(a.label.c_str(), b.label.c_str()) < 0;
    });
    HWND target = g_hwndPublished.load();
    auto* published = new std::vector<CatalogItem>(std::move(apps));
    if (g_stop.load() || !target ||
        !PostMessageW(target, WM_APP_INDEX, 0, reinterpret_cast<LPARAM>(published))) {
        DestroyAppIcons(*published);
        delete published;
    }
    if (com) CoUninitialize();
    return 0;
}

static void DestroyAppIcons(std::vector<CatalogItem>& apps) {
    for (CatalogItem& app : apps) {
        if (app.icon) {
            DestroyIcon(app.icon);
            app.icon = nullptr;
        }
    }
}

static BOOL CALLBACK EnumWindowProc(HWND hwnd, LPARAM param) {
    auto* windows = reinterpret_cast<std::vector<Row>*>(param);
    if (hwnd == g_hwnd || !IsWindowVisible(hwnd)) return TRUE;
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) return TRUE;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
        cloaked) {
        return TRUE;
    }
    wchar_t title[512];
    int titleLength = GetWindowTextW(hwnd, title, 512);
    if (titleLength <= 0) return TRUE;
    wchar_t klass[64];
    if (GetClassNameW(hwnd, klass, 64) > 0) {
        if (wcscmp(klass, L"Progman") == 0 || wcscmp(klass, L"Shell_TrayWnd") == 0 ||
            wcscmp(klass, L"Shell_SecondaryTrayWnd") == 0) {
            return TRUE;
        }
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    std::wstring exe;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
        wchar_t path[MAX_PATH];
        DWORD size = MAX_PATH;
        if (QueryFullProcessImageNameW(process, 0, path, &size) && size > 0) {
            const wchar_t* base = wcsrchr(path, L'\\');
            exe = base ? base + 1 : path;
            size_t dot = exe.rfind(L'.');
            if (dot != std::wstring::npos) exe.resize(dot);
        }
        CloseHandle(process);
    }
    Row row;
    row.act = Act::SwitchWindow;
    row.label = title;
    row.detail = exe.empty() ? L"Windows" : L"Windows  ·  " + exe;
    row.glyph = L"\uE78B";
    row.window = hwnd;
    row.frecencyId = L"win:" + Lower(exe.empty() ? title : exe);
    windows->push_back(std::move(row));
    return TRUE;
}

static std::vector<Row> CollectWindows() {
    std::vector<Row> windows;
    EnumWindows(EnumWindowProc, reinterpret_cast<LPARAM>(&windows));
    return windows;
}

static const wchar_t* PageTitle(Page page) {
    switch (page) {
        case Page::Apps: return L"Apps";
        case Page::Settings: return L"Settings";
        case Page::Folders: return L"Folders";
        case Page::Windows: return L"Windows";
        case Page::Power: return L"Power";
        case Page::Confirm: return L"Confirm";
        case Page::Root: break;
    }
    return L"Go";
}

static Row RowFromItem(const CatalogItem& item, int score) {
    Row row;
    row.act = item.act;
    row.page = item.page;
    row.label = item.label;
    row.detail = item.breadcrumb;
    row.payload = item.payload;
    row.frecencyId = item.frecencyId;
    row.glyph = item.glyph;
    row.icon = item.icon;
    row.score = score - FrecencyOf(item.frecencyId);
    return row;
}

static int KindPenalty(Act act, Page page) {
    if (act == Act::OpenPage) return 30;
    if (page == Page::Apps || act == Act::Launch) return 0;
    if (act == Act::SwitchWindow) return 15;
    if (page == Page::Folders || act == Act::OpenPath) return 20;
    return 25;
}

static void RebuildRows() {
    g_rows.clear();
    std::wstring query = Lower(Trim(g_query));
    if (g_page == Page::Confirm) {
        Row row;
        row.frecencyId = L"cmd:confirm";
        if (g_confirmAct == Act::Shutdown) {
            row.act = Act::Shutdown;
            row.label = L"Shut down now";
            row.detail = L"Closes your apps and turns the PC off";
            row.glyph = L"\uE7E8";
        } else if (g_confirmAct == Act::Restart) {
            row.act = Act::Restart;
            row.label = L"Restart now";
            row.detail = L"Closes your apps and restarts the PC";
            row.glyph = L"\uE72C";
        } else {
            row.act = Act::Logoff;
            row.label = L"Sign out now";
            row.detail = L"Closes your apps and signs out";
            row.glyph = L"\uE77B";
        }
        g_rows.push_back(std::move(row));
        g_selected = 0;
        g_scroll = 0;
        return;
    }

    auto consider = [&](const CatalogItem& item, int penalty) {
        if (!query.empty() && g_page == Page::Root && item.act == Act::OpenPage) {
            // The five root headings stay searchable from the top.
        } else if (g_page != Page::Root && item.page != g_page) {
            return;
        }
        if (g_page == Page::Root && query.empty() && item.act != Act::OpenPage) return;
        int score = ScoreQuery(item.labelLower, item.extraLower, query);
        if (score < 0) return;
        Row row = RowFromItem(item, score + penalty);
        if (!query.empty()) {
            if (row.detail.empty() && item.act == Act::OpenPage) row.detail = L"Menu";
        } else {
            row.detail.clear();
        }
        g_rows.push_back(std::move(row));
    };

    if (g_page == Page::Root || g_page == Page::Apps || !query.empty()) {
        if (g_page == Page::Root || g_page == Page::Apps) {
            for (const CatalogItem& app : g_apps) consider(app, 0);
        }
    }
    for (const CatalogItem& item : g_builtin) {
        bool rootHeading = item.act == Act::OpenPage;
        if (query.empty()) {
            if (g_page == Page::Root && !rootHeading) continue;
            if (g_page != Page::Root && item.page != g_page) continue;
            if (g_page != Page::Root && rootHeading) continue;
        } else if (!rootHeading && g_page != Page::Root && item.page != g_page) {
            continue;
        } else if (!rootHeading && g_page == Page::Root && item.page == Page::Root) {
            continue;
        }
        int penalty = rootHeading ? 30 : KindPenalty(item.act, item.page);
        int score = ScoreQuery(item.labelLower, item.extraLower, query);
        if (score < 0) continue;
        if (query.empty() && g_page == Page::Root && !rootHeading) continue;
        Row row = RowFromItem(item, score + penalty);
        if (query.empty()) row.detail.clear();
        else if (row.detail.empty() && rootHeading) row.detail = L"Menu";
        g_rows.push_back(std::move(row));
    }

    if ((g_page == Page::Root || g_page == Page::Windows) &&
        (query.empty() ? g_page == Page::Windows : true)) {
        for (Row window : CollectWindows()) {
            std::wstring name = Lower(window.label);
            std::wstring extra = Lower(window.detail);
            int score = ScoreQuery(name, extra, query);
            if (score < 0) continue;
            window.score = score + 15 - FrecencyOf(window.frecencyId);
            if (query.empty()) window.detail = window.detail;
            g_rows.push_back(std::move(window));
        }
    }

    std::stable_sort(g_rows.begin(), g_rows.end(), [](const Row& a, const Row& b) {
        if (a.score != b.score) return a.score < b.score;
        return _wcsicmp(a.label.c_str(), b.label.c_str()) < 0;
    });
    // Browsing a section keeps the whole list. A query keeps the best matches.
    if (!query.empty() && g_rows.size() > 40) g_rows.resize(40);

    CalcResult calc = Evaluate(Trim(g_query));
    if (calc.ok) {
        Row row;
        row.act = Act::Copy;
        row.label = L"= " + FormatNumber(calc.value);
        row.detail = L"Enter copies";
        row.payload = FormatNumber(calc.value);
        row.glyph = L"\uE8EF";
        row.score = -1000;
        g_rows.insert(g_rows.begin(), std::move(row));
    }

    std::wstring trimmed = Trim(g_query);
    if (!trimmed.empty()) {
        bool url = trimmed.rfind(L"http://", 0) == 0 || trimmed.rfind(L"https://", 0) == 0;
        bool path = !url && trimmed.size() > 2 &&
                    GetFileAttributesW(trimmed.c_str()) != INVALID_FILE_ATTRIBUTES;
        if (url || path) {
            Row row;
            row.act = Act::OpenPath;
            row.label = url ? L"Open link" : L"Open";
            row.detail = trimmed;
            row.payload = trimmed;
            row.glyph = url ? L"\uE774" : L"\uE8B7";
            row.score = 8;
            g_rows.insert(g_rows.begin(), std::move(row));
        }
        if (g_settings.webSearch) {
            Row row;
            row.act = Act::Web;
            row.label = L"Search the web for \u201C" + trimmed + L"\u201D";
            row.detail = L"Ctrl+Enter";
            row.payload = trimmed;
            row.glyph = L"\uE774";
            g_rows.push_back(std::move(row));
        }
    }

    if (g_rows.empty() && !g_indexDone && (g_page == Page::Apps || g_page == Page::Root)) {
        Row row;
        row.inert = true;
        row.label = L"Indexing apps\u2026";
        row.glyph = L"\uE721";
        g_rows.push_back(std::move(row));
    }

    if (g_selected >= static_cast<int>(g_rows.size())) {
        g_selected = g_rows.empty() ? 0 : static_cast<int>(g_rows.size()) - 1;
    }
    if (g_selected < 0) g_selected = 0;
}

static const wchar_t* ConfirmTitle() {
    if (g_confirmAct == Act::Restart) return L"Restart";
    if (g_confirmAct == Act::Logoff) return L"Sign out";
    return L"Shut down";
}

// ---------------------------------------------------------------------------
// Painting
// ---------------------------------------------------------------------------

static void AddRoundRect(Gdiplus::GraphicsPath* path, const Gdiplus::RectF& rect, float radius) {
    float d = radius * 2.0f;
    if (radius <= 0.0f || d >= rect.Width || d >= rect.Height) {
        path->AddRectangle(rect);
        return;
    }
    path->AddArc(rect.X, rect.Y, d, d, 180.0f, 90.0f);
    path->AddArc(rect.X + rect.Width - d, rect.Y, d, d, 270.0f, 90.0f);
    path->AddArc(rect.X + rect.Width - d, rect.Y + rect.Height - d, d, d, 0.0f, 90.0f);
    path->AddArc(rect.X, rect.Y + rect.Height - d, d, d, 90.0f, 90.0f);
    path->CloseFigure();
}

static float MeasureText(Gdiplus::Graphics* g, const Gdiplus::Font* font, const std::wstring& text) {
    Gdiplus::StringFormat format(Gdiplus::StringFormat::GenericTypographic());
    format.SetFormatFlags(Gdiplus::StringFormatFlagsMeasureTrailingSpaces |
                          Gdiplus::StringFormatFlagsNoWrap);
    Gdiplus::RectF bounds;
    g->MeasureString(text.empty() ? L" " : text.c_str(), -1, font, Gdiplus::PointF(0, 0),
                     &format, &bounds);
    return bounds.Width;
}

struct Layout {
    int cardX = 0;
    int cardY = 0;
    int cardW = 0;
    int cardH = 0;
    int headerX = 0;
    int headerY = 0;
    int headerW = 0;
    int headerH = 0;
    int listX = 0;
    int listY = 0;
    int listW = 0;
    int listH = 0;
    int rowH = 0;
    int rowGap = 0;
    int visible = 0;
    bool empty = false;
};

static Layout BuildLayout(int monitorX, int monitorY, int workW, int workH) {
    Layout layout;
    int pad = Px(12);
    layout.headerH = Px(40);
    layout.rowGap = Px(2);
    bool detailed = false;
    for (const Row& row : g_rows) {
        if (!row.detail.empty()) detailed = true;
    }
    bool searching = !Trim(g_query).empty();
    layout.rowH = (searching || g_page == Page::Windows || g_page == Page::Confirm) && detailed
                      ? Px(56)
                      : Px(44);
    // An empty page still reserves a body so the "no matches" line has a home.
    layout.empty = g_rows.empty();
    int stride = layout.rowH + layout.rowGap;
    int chrome = pad * 2 + layout.headerH + Px(8);
    int maxBody = static_cast<int>(workH * 0.62) - chrome;
    int fit = maxBody > stride ? maxBody / stride : 1;
    fit = ClampInt(fit, 1, 9);
    int count = layout.empty ? 3 : static_cast<int>(g_rows.size());
    layout.visible = layout.empty ? 3 : ClampInt(count, 1, fit);
    if (g_scroll > count - layout.visible) g_scroll = count - layout.visible;
    if (g_scroll < 0) g_scroll = 0;
    if (!layout.empty && g_selected < g_scroll) g_scroll = g_selected;
    if (!layout.empty && g_selected >= g_scroll + layout.visible) {
        g_scroll = g_selected - layout.visible + 1;
    }

    int body = layout.empty ? layout.rowH * 3 : layout.visible * stride - layout.rowGap;
    layout.cardW = ClampInt(Px(g_settings.cardWidth), Px(280), workW - Px(24));
    layout.cardH = chrome + body;
    layout.cardX = monitorX + (workW - layout.cardW) / 2;
    if (!g_topFrozen) {
        layout.cardY = monitorY + (workH - layout.cardH) / 2;
    } else {
        layout.cardY = g_frozenTop;
        if (layout.cardY + layout.cardH > monitorY + workH - Px(12)) {
            layout.cardY = monitorY + workH - Px(12) - layout.cardH;
        }
    }
    if (layout.cardY < monitorY + Px(12)) layout.cardY = monitorY + Px(12);

    layout.headerX = layout.cardX + pad;
    layout.headerY = layout.cardY + pad;
    layout.headerW = layout.cardW - pad * 2;
    layout.listX = layout.headerX;
    layout.listY = layout.headerY + layout.headerH + Px(8);
    layout.listW = layout.headerW;
    layout.listH = body;
    return layout;
}

static void FillSolid(Gdiplus::Graphics& g, const Gdiplus::Color& color, float x, float y,
                      float w, float h) {
    Gdiplus::SolidBrush brush(color);
    g.FillRectangle(&brush, x, y, w, h);
}

static void FillSolid(Gdiplus::Graphics& g, const Gdiplus::Color& color,
                      const Gdiplus::GraphicsPath* path) {
    Gdiplus::SolidBrush brush(color);
    g.FillPath(&brush, path);
}

static void Stroke(Gdiplus::Graphics& g, const Gdiplus::Color& color, float width,
                   const Gdiplus::GraphicsPath* path) {
    Gdiplus::Pen pen(color, width);
    g.DrawPath(&pen, path);
}

static void DrawText(Gdiplus::Graphics& g, const wchar_t* text, const Gdiplus::Font* font,
                     const Gdiplus::RectF& box, const Gdiplus::StringFormat* format,
                     const Gdiplus::Color& color) {
    Gdiplus::SolidBrush brush(color);
    g.DrawString(text, -1, font, box, format, &brush);
}

static void PaintMenu(const RECT& monitor, const RECT& work) {
    int width = monitor.right - monitor.left;
    int height = monitor.bottom - monitor.top;
    if (width <= 0 || height <= 0) return;
    if (!g_bitmap || g_bitmap->GetWidth() != static_cast<UINT>(width) ||
        g_bitmap->GetHeight() != static_cast<UINT>(height)) {
        delete g_bitmap;
        g_bitmap = new Gdiplus::Bitmap(width, height, PixelFormat32bppPARGB);
    }

    Palette palette = CurrentPalette();
    Gdiplus::Graphics g(g_bitmap);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));
    FillSolid(g, palette.scrim, 0, 0, static_cast<float>(width), static_cast<float>(height));

    Layout layout = BuildLayout(work.left - monitor.left, work.top - monitor.top,
                                work.right - work.left, work.bottom - work.top);
    g_cardRect = RECT{monitor.left + layout.cardX, monitor.top + layout.cardY,
                      monitor.left + layout.cardX + layout.cardW,
                      monitor.top + layout.cardY + layout.cardH};
    g_rowRects.clear();
    g_backRect = RECT{};

    float radius = static_cast<float>(Px(14));
    Gdiplus::RectF card(static_cast<float>(layout.cardX), static_cast<float>(layout.cardY),
                        static_cast<float>(layout.cardW), static_cast<float>(layout.cardH));
    for (int i = 3; i >= 1; --i) {
        float grow = static_cast<float>(Px(4) * i);
        Gdiplus::RectF shadow(card.X - grow, card.Y - grow * 0.4f + Px(2), card.Width + grow * 2,
                              card.Height + grow * 2);
        Gdiplus::GraphicsPath shadowPath;
        AddRoundRect(&shadowPath, shadow, radius + grow);
        Gdiplus::SolidBrush brush(Gdiplus::Color(static_cast<BYTE>(18 * i), 0, 0, 0));
        g.FillPath(&brush, &shadowPath);
    }
    Gdiplus::GraphicsPath cardPath;
    AddRoundRect(&cardPath, card, radius);
    FillSolid(g, palette.background, &cardPath);
    Stroke(g, palette.border, 1.0f, &cardPath);

    Gdiplus::FontFamily uiFamily(L"Segoe UI");
    Gdiplus::FontFamily iconFamily(L"Segoe MDL2 Assets");
    const Gdiplus::FontFamily* ui = uiFamily.IsAvailable() ? &uiFamily : Gdiplus::FontFamily::GenericSansSerif();
    const Gdiplus::FontFamily* icons = iconFamily.IsAvailable() ? &iconFamily : ui;
    Gdiplus::Font queryFont(ui, static_cast<float>(Px(16)), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::Font labelFont(ui, static_cast<float>(Px(15)), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::Font detailFont(ui, static_cast<float>(Px(12)), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::Font glyphFont(icons, static_cast<float>(Px(16)), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);

    bool nested = g_page != Page::Root;
    float textX = static_cast<float>(layout.headerX);
    if (nested) {
        float back = static_cast<float>(Px(28));
        g_backRect = RECT{monitor.left + layout.headerX, monitor.top + layout.headerY,
                          monitor.left + layout.headerX + Px(28),
                          monitor.top + layout.headerY + layout.headerH};
        Gdiplus::RectF backBox(textX, static_cast<float>(layout.headerY), back,
                               static_cast<float>(layout.headerH));
        Gdiplus::StringFormat center;
        center.SetAlignment(Gdiplus::StringAlignmentCenter);
        center.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        DrawText(g, L"\u2190", &queryFont, backBox, &center, palette.placeholder);
        textX += back;
    }

    float fieldW = static_cast<float>(layout.headerX + layout.headerW) - textX;
    const wchar_t* title = g_page == Page::Confirm ? ConfirmTitle() : PageTitle(g_page);
    std::wstring placeholder = std::wstring(title) + L"\u2026";
    Gdiplus::StringFormat left(Gdiplus::StringFormat::GenericTypographic());
    left.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap | Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
    left.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    left.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);

    Gdiplus::RectF field(textX, static_cast<float>(layout.headerY), fieldW,
                         static_cast<float>(layout.headerH));
    g.SetClip(field);
    if (g_query.empty()) {
        DrawText(g, placeholder.c_str(), &queryFont, field, &left, palette.placeholder);
        if (g_caretOn) {
            FillSolid(g, palette.accent, textX, field.Y + Px(10), 1.5f, field.Height - Px(20));
        }
    } else {
        std::wstring before = g_query.substr(0, g_caret);
        float caretX = MeasureText(&g, &queryFont, before);
        float shift = 0;
        if (caretX > fieldW - Px(8)) shift = caretX - (fieldW - Px(8));
        Gdiplus::RectF shifted(field.X - shift, field.Y, field.Width + shift, field.Height);
        DrawText(g, g_query.c_str(), &queryFont, shifted, &left, palette.foreground);
        if (g_caretOn) {
            FillSolid(g, palette.accent, textX + caretX - shift, field.Y + Px(10), 1.5f,
                      field.Height - Px(20));
        }
    }
    g.ResetClip();

    if (layout.empty) {
        std::wstring message = Trim(g_query).empty()
                                   ? L"Nothing here yet"
                                   : L"No matches for \u201C" + Trim(g_query) + L"\u201D";
        Gdiplus::RectF body(static_cast<float>(layout.listX), static_cast<float>(layout.listY),
                            static_cast<float>(layout.listW), static_cast<float>(layout.listH));
        Gdiplus::StringFormat center;
        center.SetAlignment(Gdiplus::StringAlignmentCenter);
        center.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        center.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        center.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
        DrawText(g, message.c_str(), &labelFont, body, &center, palette.detail);
    } else {
        Gdiplus::RectF listClip(static_cast<float>(layout.listX), static_cast<float>(layout.listY),
                                static_cast<float>(layout.listW), static_cast<float>(layout.listH));
        g.SetClip(listClip);
        int y = layout.listY;
        for (int i = g_scroll; i < g_scroll + layout.visible && i < static_cast<int>(g_rows.size());
             i++) {
            const Row& row = g_rows[static_cast<size_t>(i)];
            bool selected = i == g_selected && !row.inert;
            Gdiplus::RectF rowRect(static_cast<float>(layout.listX), static_cast<float>(y),
                                   static_cast<float>(layout.listW),
                                   static_cast<float>(layout.rowH));
            if (selected) {
                Gdiplus::GraphicsPath rowPath;
                AddRoundRect(&rowPath, rowRect, static_cast<float>(Px(8)));
                FillSolid(g, palette.selected, &rowPath);
            }
            float iconX = rowRect.X + Px(8);
            float iconSize = static_cast<float>(Px(20));
            float iconY = rowRect.Y + (rowRect.Height - iconSize) / 2.0f;
            if (row.icon) {
                Gdiplus::Bitmap* icon = Gdiplus::Bitmap::FromHICON(row.icon);
                if (icon) {
                    g.DrawImage(icon, iconX, iconY, iconSize, iconSize);
                    delete icon;
                }
            } else if (row.glyph && row.glyph[0]) {
                Gdiplus::RectF glyphBox(iconX - Px(4), rowRect.Y, iconSize + Px(8), rowRect.Height);
                Gdiplus::StringFormat center;
                center.SetAlignment(Gdiplus::StringAlignmentCenter);
                center.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                DrawText(g, row.glyph, &glyphFont, glyphBox, &center,
                         selected ? palette.foreground : palette.detail);
            }
            float labelX = iconX + iconSize + Px(10);
            bool submenu = row.act == Act::OpenPage || row.act == Act::Confirm;
            float trail = submenu ? static_cast<float>(Px(18)) : 0;
            float labelW = rowRect.GetRight() - labelX - Px(10) - trail;
            bool showDetail = !row.detail.empty() &&
                              (!Trim(g_query).empty() || g_page == Page::Windows ||
                               g_page == Page::Confirm || row.act == Act::Copy ||
                               row.act == Act::Web || row.act == Act::OpenPath);
            if (showDetail) {
                float labelH = static_cast<float>(Px(20));
                float detailH = static_cast<float>(Px(16));
                float block = labelH + detailH;
                float top = rowRect.Y + (rowRect.Height - block) / 2.0f;
                Gdiplus::RectF labelBox(labelX, top, labelW, labelH);
                Gdiplus::RectF detailBox(labelX, top + labelH, labelW, detailH);
                Gdiplus::StringFormat line(Gdiplus::StringFormat::GenericTypographic());
                line.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
                line.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                line.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
                DrawText(g, row.label.c_str(), &labelFont, labelBox, &line, palette.foreground);
                DrawText(g, row.detail.c_str(), &detailFont, detailBox, &line, palette.detail);
            } else {
                Gdiplus::RectF labelBox(labelX, rowRect.Y, labelW, rowRect.Height);
                Gdiplus::StringFormat line(Gdiplus::StringFormat::GenericTypographic());
                line.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
                line.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                line.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
                DrawText(g, row.label.c_str(), &labelFont, labelBox, &line, palette.foreground);
            }
            if (submenu) {
                Gdiplus::RectF chevron(rowRect.GetRight() - Px(24), rowRect.Y, static_cast<float>(Px(16)),
                                       rowRect.Height);
                Gdiplus::StringFormat center;
                center.SetAlignment(Gdiplus::StringAlignmentCenter);
                center.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                DrawText(g, L"\u203A", &queryFont, chevron, &center, palette.detail);
            }
            g_rowRects.push_back(RECT{monitor.left + layout.listX, monitor.top + y,
                                      monitor.left + layout.listX + layout.listW,
                                      monitor.top + y + layout.rowH});
            y += layout.rowH + layout.rowGap;
        }
        g.ResetClip();
        if (g_scroll > 0 || g_scroll + layout.visible < static_cast<int>(g_rows.size())) {
            int fade = Px(22);
            if (g_scroll > 0) {
                Gdiplus::RectF top(static_cast<float>(layout.listX), static_cast<float>(layout.listY),
                                   static_cast<float>(layout.listW), static_cast<float>(fade));
                Gdiplus::LinearGradientBrush brush(
                    top, palette.background, Gdiplus::Color(0, palette.background.GetR(),
                                                           palette.background.GetG(),
                                                           palette.background.GetB()),
                    Gdiplus::LinearGradientModeVertical);
                g.FillRectangle(&brush, top);
            }
            if (g_scroll + layout.visible < static_cast<int>(g_rows.size())) {
                Gdiplus::RectF bottom(static_cast<float>(layout.listX),
                                      static_cast<float>(layout.listY + layout.listH - fade),
                                      static_cast<float>(layout.listW), static_cast<float>(fade));
                Gdiplus::LinearGradientBrush brush(
                    bottom,
                    Gdiplus::Color(0, palette.background.GetR(), palette.background.GetG(),
                                   palette.background.GetB()),
                    palette.background, Gdiplus::LinearGradientModeVertical);
                g.FillRectangle(&brush, bottom);
            }
        }
    }

    Gdiplus::Rect lockRect(0, 0, width, height);
    Gdiplus::BitmapData data{};
    if (g_bitmap->LockBits(&lockRect, Gdiplus::ImageLockModeRead, PixelFormat32bppPARGB, &data) !=
        Gdiplus::Ok) {
        return;
    }
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib && bits) {
        int dstStride = width * 4;
        int srcStride = data.Stride;
        const BYTE* srcBase = static_cast<const BYTE*>(data.Scan0);
        if (srcStride < 0) {
            srcBase += srcStride * static_cast<ptrdiff_t>(height - 1);
            srcStride = -srcStride;
        }
        for (int y = 0; y < height; y++) {
            memcpy(reinterpret_cast<BYTE*>(bits) + static_cast<size_t>(y) * dstStride,
                   srcBase + static_cast<size_t>(y) * static_cast<size_t>(srcStride),
                   static_cast<size_t>(dstStride));
        }
        HDC screen = GetDC(nullptr);
        HDC memory = CreateCompatibleDC(screen);
        HGDIOBJ previous = SelectObject(memory, dib);
        POINT origin{monitor.left, monitor.top};
        SIZE size{width, height};
        POINT source{0, 0};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_hwnd, screen, &origin, &size, memory, &source, 0, &blend, ULW_ALPHA);
        SelectObject(memory, previous);
        DeleteDC(memory);
        ReleaseDC(nullptr, screen);
    }
    if (dib) DeleteObject(dib);
    g_bitmap->UnlockBits(&data);
}

// ---------------------------------------------------------------------------
// Actions
// ---------------------------------------------------------------------------

static void CopyText(const std::wstring& text) {
    if (!OpenClipboard(g_hwnd)) return;
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (memory) {
        void* dest = GlobalLock(memory);
        if (dest) {
            memcpy(dest, text.c_str(), bytes);
            GlobalUnlock(memory);
            if (!SetClipboardData(CF_UNICODETEXT, memory)) GlobalFree(memory);
            else memory = nullptr;
        }
        if (memory) GlobalFree(memory);
    }
    CloseClipboard();
}

static void SwitchToWindow(HWND target) {
    if (!IsWindow(target)) return;
    if (IsIconic(target)) ShowWindow(target, SW_RESTORE);
    SetForegroundWindow(target);
}

static bool RunningUnderWow64() {
    BOOL wow64 = FALSE;
    if (!IsWow64Process(GetCurrentProcess(), &wow64)) return false;
    return wow64 == TRUE;
}

// A 32-bit tool process redirects System32 to SysWOW64. Sysnative is the
// 64-bit System32 directory, and it exists only for a WOW64 caller.
static std::wstring AvoidWow64System32(std::wstring path) {
    if (!RunningUnderWow64()) return path;
    wchar_t windir[MAX_PATH];
    UINT n = GetWindowsDirectoryW(windir, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return path;
    std::wstring prefix = std::wstring(windir) + L"\\System32";
    if (path.size() < prefix.size() || _wcsnicmp(path.c_str(), prefix.c_str(), prefix.size()) != 0) {
        return path;
    }
    if (path.size() > prefix.size() && path[prefix.size()] != L'\\') return path;
    path.replace(0, prefix.size(), std::wstring(windir) + L"\\Sysnative");
    return path;
}

struct LaunchTarget {
    std::wstring file;
    std::wstring args;
    std::wstring directory;
};

static LaunchTarget ResolveLaunch(const std::wstring& payload) {
    LaunchTarget result;
    result.file = payload;
    if (payload.size() < 4 || _wcsicmp(payload.c_str() + payload.size() - 4, L".lnk") != 0) {
        result.file = AvoidWow64System32(std::move(result.file));
        return result;
    }
    IShellLinkW* link = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW,
                                  reinterpret_cast<void**>(&link));
    if (FAILED(hr) || !link) return result;
    IPersistFile* file = nullptr;
    hr = link->QueryInterface(IID_IPersistFile, reinterpret_cast<void**>(&file));
    if (SUCCEEDED(hr) && file && SUCCEEDED(file->Load(payload.c_str(), STGM_READ))) {
        wchar_t path[MAX_PATH] = {};
        WIN32_FIND_DATAW found{};
        if (SUCCEEDED(link->GetPath(path, MAX_PATH, &found, SLGP_RAWPATH)) && path[0]) {
            wchar_t expanded[MAX_PATH] = {};
            ExpandEnvironmentStringsW(path, expanded, MAX_PATH);
            if (expanded[0]) result.file = AvoidWow64System32(expanded);
            wchar_t args[2048] = {};
            if (SUCCEEDED(link->GetArguments(args, 2048))) result.args = args;
            wchar_t directory[MAX_PATH] = {};
            if (SUCCEEDED(link->GetWorkingDirectory(directory, MAX_PATH)) && directory[0]) {
                wchar_t expandedDir[MAX_PATH] = {};
                ExpandEnvironmentStringsW(directory, expandedDir, MAX_PATH);
                result.directory = expandedDir;
            }
        }
    }
    if (file) file->Release();
    link->Release();
    return result;
}

static void RunPayload(Act act, const std::wstring& payload, HWND window, bool admin) {
    switch (act) {
        case Act::Launch: {
            LaunchTarget target = ResolveLaunch(payload);
            SHELLEXECUTEINFOW info{};
            info.cbSize = sizeof(info);
            info.fMask = SEE_MASK_FLAG_NO_UI;
            info.lpVerb = admin ? L"runas" : L"open";
            info.lpFile = target.file.c_str();
            info.lpParameters = target.args.empty() ? nullptr : target.args.c_str();
            info.lpDirectory = target.directory.empty() ? nullptr : target.directory.c_str();
            info.nShow = SW_SHOWNORMAL;
            ShellExecuteExW(&info);
            break;
        }
        case Act::OpenUri:
        case Act::OpenPath:
            ShellExecuteW(nullptr, L"open", payload.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            break;
        case Act::SwitchWindow:
            SwitchToWindow(window);
            break;
        case Act::Lock:
            LockWorkStation();
            break;
        case Act::Sleep:
            SetSuspendState(FALSE, TRUE, FALSE);
            break;
        case Act::Logoff:
            ExitWindowsEx(EWX_LOGOFF, 0);
            break;
        case Act::Restart:
            ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/r /t 0", nullptr, SW_HIDE);
            break;
        case Act::Shutdown:
            ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/s /t 0", nullptr, SW_HIDE);
            break;
        case Act::Copy:
            CopyText(payload);
            break;
        case Act::Web: {
            std::wstring url = g_settings.webSearchUrl;
            std::wstring encoded = UrlEncode(payload);
            size_t at = url.find(L"{q}");
            if (at != std::wstring::npos) url.replace(at, 3, encoded);
            ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            break;
        }
        case Act::None:
        case Act::OpenPage:
        case Act::Confirm:
            break;
    }
}

static void RegisterMenuHotkey() {
    UnregisterHotKey(g_hwnd, kHotkeyId);
    if (!RegisterHotKey(g_hwnd, kHotkeyId, g_settings.hotkeyMods, g_settings.hotkeyVk)) {
        Wh_Log(L"RegisterHotKey failed (%lu). Change the hotkey in settings.", GetLastError());
    }
}

static int DpiForMonitor(HMONITOR monitor) {
    UINT x = 96, y = 96;
    HMODULE shcore = LoadLibraryW(L"shcore.dll");
    if (shcore) {
        using GetDpiForMonitorFn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
        auto fn = reinterpret_cast<GetDpiForMonitorFn>(GetProcAddress(shcore, "GetDpiForMonitor"));
        if (fn) fn(monitor, 0, &x, &y);
        FreeLibrary(shcore);
    }
    return x > 0 ? static_cast<int>(x) : 96;
}

static void ShowMenu() {
    HWND foreground = GetForegroundWindow();
    POINT cursor{};
    GetCursorPos(&cursor);
    HMONITOR monitor = foreground ? MonitorFromWindow(foreground, MONITOR_DEFAULTTONEAREST)
                                  : MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info)) return;
    g_dpi = DpiForMonitor(monitor);
    g_query.clear();
    g_caret = 0;
    g_selectAll = false;
    g_page = Page::Root;
    g_confirmAct = Act::None;
    g_selected = 0;
    g_scroll = 0;
    g_topFrozen = false;
    g_caretOn = true;
    RebuildRows();
    g_visible = true;
    g_armed = false;
    int width = info.rcMonitor.right - info.rcMonitor.left;
    int height = info.rcMonitor.bottom - info.rcMonitor.top;
    SetWindowPos(g_hwnd, HWND_TOPMOST, info.rcMonitor.left, info.rcMonitor.top, width, height,
                 SWP_SHOWWINDOW);
    PaintMenu(info.rcMonitor, info.rcWork);
    SetForegroundWindow(g_hwnd);
    SetFocus(g_hwnd);
    SetTimer(g_hwnd, kCaretTimer, 530, nullptr);
    PostMessageW(g_hwnd, WM_APP_ARM, 0, 0);
}

static void HideMenu() {
    if (!g_visible) return;
    g_visible = false;
    g_armed = false;
    KillTimer(g_hwnd, kCaretTimer);
    ShowWindow(g_hwnd, SW_HIDE);
}

static void FreezeTop() {
    if (g_topFrozen) return;
    g_topFrozen = true;
    g_frozenTop = g_cardRect.top;
    RECT monitor{};
    GetWindowRect(g_hwnd, &monitor);
    // cardRect is in screen coordinates. Frozen top is stored relative to the
    // window, which is the monitor origin.
    g_frozenTop -= monitor.top;
}

static void RefreshPaint() {
    if (!g_visible) return;
    RECT monitor{};
    GetWindowRect(g_hwnd, &monitor);
    HMONITOR which = MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    RECT work = monitor;
    if (GetMonitorInfoW(which, &info)) work = info.rcWork;
    PaintMenu(monitor, work);
}

static void OpenSelection(bool admin, bool forceWeb) {
    if (forceWeb) {
        std::wstring query = Trim(g_query);
        if (query.empty() || !g_settings.webSearch) return;
        HideMenu();
        RunPayload(Act::Web, query, nullptr, false);
        return;
    }
    if (g_rows.empty() || g_selected < 0 || g_selected >= static_cast<int>(g_rows.size())) return;
    const Row row = g_rows[static_cast<size_t>(g_selected)];
    if (row.inert) return;
    if (row.act == Act::OpenPage) {
        FreezeTop();
        g_page = row.page;
        g_query.clear();
        g_caret = 0;
        g_selectAll = false;
        g_selected = 0;
        g_scroll = 0;
        RebuildRows();
        RefreshPaint();
        return;
    }
    if (row.act == Act::Confirm) {
        FreezeTop();
        if (row.payload == L"restart") g_confirmAct = Act::Restart;
        else if (row.payload == L"logoff") g_confirmAct = Act::Logoff;
        else g_confirmAct = Act::Shutdown;
        g_page = Page::Confirm;
        g_query.clear();
        g_caret = 0;
        g_selected = 0;
        g_scroll = 0;
        RebuildRows();
        RefreshPaint();
        return;
    }
    RememberUse(row.frecencyId);
    Act act = row.act;
    std::wstring payload = row.payload;
    HWND window = row.window;
    HideMenu();
    RunPayload(act, payload, window, admin);
}

static void GoBack() {
    if (!Trim(g_query).empty()) {
        g_query.clear();
        g_caret = 0;
        g_selectAll = false;
        g_selected = 0;
        g_scroll = 0;
        RebuildRows();
        RefreshPaint();
        return;
    }
    if (g_page == Page::Confirm) {
        g_page = Page::Power;
        g_confirmAct = Act::None;
        g_selected = 0;
        g_scroll = 0;
        RebuildRows();
        RefreshPaint();
        return;
    }
    if (g_page == Page::Root) {
        HideMenu();
        return;
    }
    g_page = Page::Root;
    g_confirmAct = Act::None;
    g_selected = 0;
    g_scroll = 0;
    RebuildRows();
    RefreshPaint();
}

static void MoveSelection(int delta) {
    if (g_rows.empty()) return;
    int count = static_cast<int>(g_rows.size());
    int index = g_selected;
    for (int step = 0; step < count; step++) {
        index = (index + delta) % count;
        if (index < 0) index += count;
        if (!g_rows[static_cast<size_t>(index)].inert) {
            g_selected = index;
            RefreshPaint();
            return;
        }
    }
}

static void InsertText(std::wstring_view text) {
    if (text.empty()) return;
    FreezeTop();
    if (g_selectAll) {
        g_query.clear();
        g_caret = 0;
        g_selectAll = false;
    }
    std::wstring clean;
    clean.reserve(text.size());
    for (wchar_t c : text) {
        if (c == L'\r' || c == L'\n' || c == L'\t') clean.push_back(L' ');
        else if (c >= 32) clean.push_back(c);
    }
    if (g_query.size() + clean.size() > 200) {
        if (g_query.size() >= 200) return;
        clean.resize(200 - g_query.size());
    }
    g_query.insert(g_caret, clean);
    g_caret += clean.size();
    g_selected = 0;
    g_scroll = 0;
    RebuildRows();
    RefreshPaint();
}

static void PasteClipboard() {
    if (!OpenClipboard(g_hwnd)) return;
    HANDLE data = GetClipboardData(CF_UNICODETEXT);
    if (data) {
        const wchar_t* text = static_cast<const wchar_t*>(GlobalLock(data));
        if (text) {
            InsertText(text);
            GlobalUnlock(data);
        }
    }
    CloseClipboard();
}

static void DeleteBackward(bool word) {
    if (g_selectAll) {
        g_query.clear();
        g_caret = 0;
        g_selectAll = false;
    } else if (g_caret == 0) {
        if (g_query.empty()) {
            GoBack();
            return;
        }
        return;
    } else if (word) {
        size_t i = g_caret;
        while (i > 0 && iswspace(g_query[i - 1])) i--;
        while (i > 0 && !iswspace(g_query[i - 1])) i--;
        g_query.erase(i, g_caret - i);
        g_caret = i;
    } else {
        g_query.erase(g_caret - 1, 1);
        g_caret--;
    }
    g_selected = 0;
    g_scroll = 0;
    RebuildRows();
    RefreshPaint();
}

static int RowAt(POINT screen) {
    for (size_t i = 0; i < g_rowRects.size(); i++) {
        if (PtInRect(&g_rowRects[i], screen)) return g_scroll + static_cast<int>(i);
    }
    return -1;
}

static LRESULT CALLBACK MenuProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_HOTKEY:
            if (g_visible) HideMenu();
            else ShowMenu();
            return 0;
        case WM_APP_ARM:
            g_armed = g_visible;
            return 0;
        case WM_APP_SETTINGS:
            LoadSettings();
            RegisterMenuHotkey();
            if (g_visible) {
                RebuildRows();
                RefreshPaint();
            }
            return 0;
        case WM_APP_INDEX: {
            auto* apps = reinterpret_cast<std::vector<CatalogItem>*>(lParam);
            if (apps) {
                DestroyAppIcons(g_apps);
                g_apps = std::move(*apps);
                delete apps;
            }
            g_indexDone = true;
            if (g_visible) {
                RebuildRows();
                RefreshPaint();
            }
            return 0;
        }
        case WM_APP_QUIT:
            DestroyWindow(hwnd);
            return 0;
        case WM_TIMER:
            if (wParam == kCaretTimer && g_visible) {
                g_caretOn = !g_caretOn;
                RefreshPaint();
            }
            return 0;
        case WM_ACTIVATE:
            if (g_armed && LOWORD(wParam) == WA_INACTIVE) HideMenu();
            return 0;
        case WM_CLOSE:
            HideMenu();
            return 0;
        case WM_LBUTTONDOWN: {
            POINT screen{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hwnd, &screen);
            if (g_page != Page::Root && PtInRect(&g_backRect, screen)) {
                g_query.clear();
                g_caret = 0;
                GoBack();
                return 0;
            }
            int row = RowAt(screen);
            if (row >= 0) {
                g_selected = row;
                OpenSelection(false, false);
                return 0;
            }
            if (!PtInRect(&g_cardRect, screen)) HideMenu();
            return 0;
        }
        case WM_RBUTTONDOWN:
            GoBack();
            return 0;
        case WM_MOUSEMOVE: {
            POINT screen{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hwnd, &screen);
            int row = RowAt(screen);
            if (row >= 0 && row != g_selected && !g_rows[static_cast<size_t>(row)].inert) {
                g_selected = row;
                RefreshPaint();
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            MoveSelection(delta > 0 ? -1 : 1);
            return 0;
        }
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN: {
            bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            if (wParam == VK_ESCAPE) {
                GoBack();
                return 0;
            }
            if (wParam == VK_RETURN) {
                OpenSelection(ctrl && shift, ctrl && !shift);
                return 0;
            }
            if (wParam == VK_DOWN) {
                MoveSelection(1);
                return 0;
            }
            if (wParam == VK_UP) {
                MoveSelection(-1);
                return 0;
            }
            if (wParam == VK_NEXT) {
                MoveSelection(6);
                return 0;
            }
            if (wParam == VK_PRIOR) {
                MoveSelection(-6);
                return 0;
            }
            if (wParam == VK_RIGHT) {
                if (g_caret < g_query.size()) {
                    g_selectAll = false;
                    g_caret++;
                    g_caretOn = true;
                    RefreshPaint();
                } else {
                    OpenSelection(false, false);
                }
                return 0;
            }
            if (wParam == VK_LEFT) {
                if (g_caret > 0) {
                    g_selectAll = false;
                    g_caret--;
                    g_caretOn = true;
                    RefreshPaint();
                } else if (g_query.empty()) {
                    GoBack();
                }
                return 0;
            }
            if (wParam == VK_HOME) {
                g_caret = 0;
                g_selectAll = false;
                g_caretOn = true;
                RefreshPaint();
                return 0;
            }
            if (wParam == VK_END) {
                g_caret = g_query.size();
                g_selectAll = false;
                g_caretOn = true;
                RefreshPaint();
                return 0;
            }
            if (wParam == VK_BACK) {
                DeleteBackward(ctrl);
                return 0;
            }
            if (wParam == VK_DELETE) {
                if (g_selectAll) {
                    g_query.clear();
                    g_caret = 0;
                    g_selectAll = false;
                    RebuildRows();
                    RefreshPaint();
                } else if (g_caret < g_query.size()) {
                    g_query.erase(g_caret, 1);
                    g_selected = 0;
                    RebuildRows();
                    RefreshPaint();
                }
                return 0;
            }
            if (ctrl && wParam == 'V') {
                PasteClipboard();
                return 0;
            }
            if (ctrl && wParam == 'A') {
                g_selectAll = !g_query.empty();
                g_caret = g_query.size();
                g_caretOn = true;
                RefreshPaint();
                return 0;
            }
            if (ctrl && wParam >= '1' && wParam <= '9') {
                int index = static_cast<int>(wParam - '1');
                if (index < static_cast<int>(g_rows.size()) && !g_rows[static_cast<size_t>(index)].inert) {
                    g_selected = index;
                    OpenSelection(false, false);
                }
                return 0;
            }
            return 0;
        }
        case WM_CHAR:
        case WM_IME_CHAR: {
            wchar_t ch = static_cast<wchar_t>(wParam);
            if (ch < 32) return 0;
            if ((GetKeyState(VK_CONTROL) & 0x8000) && ch != 0) {
                // Ctrl combinations are handled in WM_KEYDOWN. Ctrl+letter still
                // produces a control character, which is dropped above.
            }
            InsertText(std::wstring(1, ch));
            return 0;
        }
        case WM_SYSCHAR:
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static DWORD WINAPI UiThread(void*) {
    using SetDpiFn = BOOL(WINAPI*)(HANDLE);
    if (auto setDpi = reinterpret_cast<SetDpiFn>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetProcessDpiAwarenessContext"))) {
        setDpi(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    }
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_comReady = SUCCEEDED(hr);
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&g_gdiToken, &input, nullptr) != Gdiplus::Ok) {
        if (g_comReady) CoUninitialize();
        return 0;
    }

    LoadSettings();
    LoadFrecency();
    AddBuiltin();
    AddFolders();

    WNDCLASSW klass{};
    klass.lpfnWndProc = MenuProc;
    klass.hInstance = GetModuleHandleW(nullptr);
    klass.lpszClassName = L"OmarchySearchMenu";
    klass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&klass);
    g_hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED, klass.lpszClassName,
                             L"Omarchy Search", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                             klass.hInstance, nullptr);
    g_hwndPublished.store(g_hwnd);
    if (!g_hwnd) {
        Wh_Log(L"CreateWindowEx failed");
        Gdiplus::GdiplusShutdown(g_gdiToken);
        g_gdiToken = 0;
        if (g_comReady) CoUninitialize();
        return 0;
    }
    RegisterMenuHotkey();
    g_indexThread = CreateThread(nullptr, 0, IndexThread, nullptr, 0, nullptr);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_indexThread) {
        WaitForSingleObject(g_indexThread, 5000);
        CloseHandle(g_indexThread);
        g_indexThread = nullptr;
    }
    DestroyAppIcons(g_apps);
    g_apps.clear();
    delete g_bitmap;
    g_bitmap = nullptr;
    Gdiplus::GdiplusShutdown(g_gdiToken);
    g_gdiToken = 0;
    if (g_comReady) CoUninitialize();
    g_hwnd = nullptr;
    g_hwndPublished.store(nullptr);
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    g_stop.store(false);
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, &g_uiThreadId);
    return g_uiThread != nullptr;
}

void WhTool_ModSettingsChanged() {
    HWND hwnd = g_hwndPublished.load();
    if (hwnd) PostMessageW(hwnd, WM_APP_SETTINGS, 0, 0);
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    g_stop.store(true);
    HWND hwnd = g_hwndPublished.load();
    if (hwnd) PostMessageW(hwnd, WM_APP_QUIT, 0, 0);
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 8000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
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
#endif
