// ==WindhawkMod==
// @id              modern-pill-run-dialog
// @name            MPRD - Modern Pill Run Dialog
// @description     Replaces the Windows Run dialog (Win+R & Task Manager) with a modern floating pill bar featuring 8 themes, realtime App/Steam/web search, 9-grid positions, DirectWrite typography, and smooth animations.
// @version         1.3.0
// @author          darkostepbro
// @github          https://github.com/darkostepbro
// @license         GPL-3.0
// @include         explorer.exe
// @include         taskmgr.exe
// @compilerOptions -lgdi32 -luser32 -ladvapi32 -lgdiplus -ld2d1 -ldwrite -lshell32 -lcomdlg32 -lshlwapi -lole32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MPRD - Modern Pill Run Dialog

Replaces the legacy Windows Run dialog (`Win + R`) with a sleek, floating pill
command bar built with **DirectWrite anti-aliased typography**, **frosted Acrylic backdrop blur**,
clean vector icons, Windows `RunMRU` + mod-local command history, inline autocomplete,
quick Admin elevation, custom rounded corners, and fluid hover & launch polish animations.

## Themes & Preview

### 1. MPRD Blur
Seamless dark Acrylic frosted blur with balanced luminosity, soft tint, and subtle micro-grain.

![MPRD Blur](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MPRD/assets/mprd-blur.png)

### 2. MPRD Legacy
Classic obsidian matte floating pill with crisp rim lighting and soft diffused shadow.

![MPRD Legacy](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MPRD/assets/mprd-legacy.png)

### 3. M-11 Compact
Ultra-minimalist solid dark single expandable command bar with outline icons (`search`, folder, `( > )`), Fluent Liquid Search-to-Guard Admin toggle, and inline unified suggestions list.

![M-11 Compact](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MPRD/assets/m-11_compact.png)

### 4. M-11 Legacy
Tactile Surface UI matte charcoal (`#171717`) unified command palette with specular hairline border, warm amber (`#EAB308`) caret & Admin accents, Fluent Liquid Guard toggle, full-capsule recent-history chips (with per-command permanent `X` delete), and keycap badges.

![M-11 Legacy](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MPRD/assets/m-11_legacy.png)

### 5. Liquid Glass
Translucent convex liquid glass capsule with bright crystalline top/bottom rim reflections, soft bottom internal glow, and a circular right-arrow (`->`) icon-only action button.

![Liquid Glass](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MPRD/assets/liquid-glass.png)

### 6. Midnight Aurora
Deep smoked indigo-obsidian frosted glass with a subtle cyan-to-violet ambient rim gradient.

![Midnight Aurora](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MPRD/assets/aurora-midnight.png)

### 7. inBar Solid
Ultra-minimal borderless pure black (`#000000`) command bar with `#CCCCCC -> #FFFFFF` outline icons, Fluent Liquid Search-to-Guard Admin toggle, horizontally scrollable recent-history chips (with per-command permanent `X` delete), and search preview rows with smart `Open file location` and `>` actions.

![inBar Solid](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MPRD/assets/inbar-solid.png)

### 8. inBar Blur
Minimalist borderless frosted bar matching the Figma Uniform 50 Blur spec (`#000000` at 15% opacity with smooth uniform backdrop blur and `#FFFFFF` 15% hover tiles), paired with Fluent Liquid Guard toggle, scrollable recent-history chips, and smart search preview rows.

![inBar Blur](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MPRD/assets/inbar-blur.png)

## Key Features
- **DirectWrite Smooth Typography** - Crisp grayscale anti-aliased rendering (defaults to **Google Sans**, with graceful fallback to Segoe UI Variable / Segoe UI).
- **Custom with your Favorite Font** - Enter any installed Windows font family name in Mod Settings.
- **Realtime App, Steam & Web Search** - Instant background-indexed search across installed Start Menu apps, Desktop shortcuts, Steam libraries, Windows commands, custom domains/subdomains without `https://`, and an explicit `Search web for "..."` row (opens Google Search at `google.com` in your default browser; disabled when running elevated from Task Manager). Includes native Windows offline detection (`Sorry, You're offline now.`).
- **Rounded Window (`10% - 50%`)** - Custom border radius applied cleanly to the entire Run dialog window (minimum `10%`, never `0`).
- **Responsive Pill Window (`WIDTHxHEIGHT`)** - Customize width and height cleanly; icons, buttons, and typography auto-scale responsively.
- **9-Grid Position Presets & Remember Dragged Position** - Place MPRD across a full 9-point screen grid (including Bottom Center right above the Start menu and Bottom Left classic) and optionally remember your last dragged position per Windows user.
- **Task Manager "Run new task" Support** - Works seamlessly for both `Win + R` (`explorer.exe`) and Task Manager's *Run new task* (`taskmgr.exe`).
- **Show Run Dialog on Taskbar & Move with Cursor** - Toggle Windows Taskbar presence and cursor dragging.
- **Polished Micro-Animations** - Smooth top-to-bottom open/close glides, smooth hover transitions across all controls, gradient hover sweep on the Run button, typing glow feedback, and a luminous 360-degree in-place icon spin right before launching.

## Screen Resolution Guide (`1920x1080` and Below)
If you use a `1920x1080` display or smaller, adjust **Pill Window (px)** in Mod Settings to fit your screen comfortably:
- **`1280x720` / `1366x768`:** `500x54` or `520x56`
- **`1600x900`:** `560x58`
- **`1920x1080` (100%-125% DPI):** `580x60` or `520x64` *(default)*
- **`2560x1440` / `4K`:** `640x66` or `700x68`

## Keyboard Shortcuts
- `Enter` - Run command
- `Ctrl + Shift + Enter` - Run as Administrator
- `Tab` or `Right Arrow` - Accept inline autocomplete suggestion
- `Up` / `Down` - Navigate Run history & system commands
- `Esc` - Close dropdown or dismiss dialog
- Click the top-left status tab or left icon to toggle **Admin Mode**

## History Storage & Privacy
- Reads Windows `RunMRU` (`HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\RunMRU`) read-only for suggestions, and saves new MPRD launches per-user (keyed by the current Windows user's SID) inside Windhawk's own mod storage without modifying the Windows Registry.

## Comparison With Similar Mods
- **Modern Run Dialog UI** (`modern-run-dialog-ui`) replaces Win + R and Task Manager's Run task with a Compact Mini-Pill layout, Liquid Glass and Windows 11 blur themes, `RunMRU` history with suggestions and Tab completion, and elevation options.
- **MPRD** uses an independent `GDI+` + `Direct2D` + `DirectWrite` floating-pill architecture with 8 custom-drawn themes (`MPRD Blur`, `MPRD Legacy`, `M-11 Compact`, Surface UI `M-11 Legacy`, `Liquid Glass`, `Midnight Aurora`, `inBar Solid`, `inBar Blur`), realtime Start Menu & Steam game search, universal domain & native NCSI offline detection with 1x white border sweep, Fluent Liquid Search-to-Guard Admin transitions, inline ghost-text autocomplete, 9-grid position presets with optional per-user drag memory, and per-user Windhawk mod history storage with per-command permanent deletion.

---

# MPRD - Modern Pill Run Dialog (Bahasa Indonesia)

Mengganti dialog Run klasik Windows (`Win + R` dan Task Manager *Run new task*) menjadi *floating pill command bar*
yang modern, bersih, dan responsif dengan **render teks DirectWrite anti-pecah**,
**efek blur Acrylic live**, 8 pilihan tema (termasuk `inBar` & `M-11 Legacy` Surface UI),
pencarian aplikasi & game Steam realtime, deteksi domain universal & status offline,
autocomplete instan, mode Admin 1-klik, 9 preset posisi layar, dan animasi polish yang halus.

## Pilihan Tema
1. **MPRD Blur** - Efek blur Acrylic gelap seamless dengan luminosity seimbang, tint halus, dan micro-grain tipis.
2. **MPRD Legacy** - Permukaan gelap obsidian matte solid dengan rim highlight tipis dan bayangan lembut.
3. **M-11 Compact** - UI solid super minimalis dengan satu window menyatu, icon outline bersih, transisi Fluent Liquid Guard, dan daftar saran terintegrasi.
4. **M-11 Legacy** - Tampilan Surface UI matte charcoal (`#171717`) dengan caret kuning amber, kapsul riwayat scroll horizontal (+ hapus permanen per command), dan tombol keycap.
5. **Liquid Glass** - Kapsul liquid glass transparan dengan pantulan rim kaca putih kristal terang di atas/bawah dan tombol lingkaran panah kanan (`->`).
6. **Midnight Aurora** - Kaca gelap indigo-obsidian dengan aksen gradasi rim tipis cyan ke violet.
7. **inBar Solid** - Bar perintah hitam solid (`#000000`) tanpa border dengan icon `#CCCCCC -> #FFFFFF`, Fluent Liquid Search-to-Guard, chip riwayat scroll horizontal (+ hapus permanen `X` per command), serta tombol pintar `Open file location` & `>`.
8. **inBar Blur** - Bar kaca blur halus (Figma Uniform 50 + `#000000` 15% solid) tanpa border dengan hover `#FFFFFF` 15%, Fluent Liquid Guard, chip riwayat scroll horizontal, dan baris hasil pencarian pintar.

## Fitur Utama
- **Teks Mulus DirectWrite** - Bebas piksel/pecah dengan default font **Google Sans** (otomatis fallback ke Segoe UI Variable / Segoe UI jika belum terinstall).
- **Custom with your Favorite Font** - Ganti ke font favorit yang terinstall di PC kamu.
- **Pencarian Aplikasi, Steam & Web Realtime** - Pencarian indeks background lintas aplikasi Start Menu, game Steam di semua drive, alamat web/subdomain custom tanpa `https://`, dan baris eksplisit `Search web for "..."` (membuka Google Search di browser default; nonaktif saat elevated dari Task Manager) dengan deteksi offline bawaan Windows (`Sorry, You're offline now.`).
- **9-Grid Posisi Layar & Remember Dragged Position** - Pilih 9 titik posisi (termasuk *Bottom Center* di atas Start Menu) dan opsi simpan posisi hasil drag per akun Windows.
- **Dukungan Task Manager "Run new task"** - Berjalan mulus di `explorer.exe` maupun `taskmgr.exe`.
- **Rounded Window (`10% - 50%`) & Pill Window (px) Responsif** - Custom radius sudut dan ukuran lebar x tinggi secara responsif.
- **Animasi Polish Lengkap** - Animasi buka/tutup halus, Fluent Liquid Search-to-Guard morph, transisi warna kuning Admin, 1x white lighting sweep di border saat membuka web, dan putaran 360-degree pada icon kiri.

## Panduan Ukuran untuk Layar Resolusi `1920x1080` ke Bawah
Untuk pengguna layar resolusi **`1920x1080` ke bawah**, silakan ubah pengaturan **Pill Window (px)** di tab **Settings** agar proporsional di layar masing-masing:
- **Layar `1280x720` / `1366x768`:** gunakan `500x54` atau `520x56`
- **Layar `1600x900`:** gunakan `560x58`
- **Layar `1920x1080` (skala 100%-125%):** gunakan `580x60` atau `520x64` *(default)*
- **Layar `2560x1440` / `4K`:** gunakan `640x66` atau `700x68`

## Pintasan Keyboard
- `Enter` - Jalankan perintah
- `Ctrl + Shift + Enter` - Jalankan sebagai Administrator
- `Tab` / `Panah Kanan` - Terima saran autocomplete
- `Panah Atas` / `Bawah` - Navigasi riwayat Run & perintah sistem
- `Esc` - Tutup dropdown atau keluar dari Run dialog
- Klik tab status kiri atas atau icon kiri untuk mengaktifkan/menonaktifkan **Admin Mode**

---

## Credits
Created & maintained by **[darkostepbro](https://github.com/darkostepbro)** (`github.com/darkostepbro`).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- theme: "mprdBlur"
  $name: "Theme"
  $description: "Choose the visual theme for MPRD - Modern Pill Run Dialog."
  $options:
    - "mprdBlur": "MPRD Blur"
    - "mprdLegacy": "MPRD Legacy"
    - "m11Compact": "M-11 Compact"
    - "m11Legacy": "M-11 Legacy"
    - "liquidGlass": "Liquid Glass"
    - "midnightAurora": "Midnight Aurora"
    - "inBarSolid": "inBar Solid"
    - "inBarBlur": "inBar Blur"
- roundedWindow: 34
  $name: "Rounded Window (%)"
  $description: "Custom border radius for the entire Run dialog window (10 to 50; minimum 10% so corners are never 0). Example: 14 = Compact rounded, 34 = Smooth pill, 50 = Full capsule."
- position: "centerTop"
  $name: "Dialog Position"
  $description: "Where the floating pill appears on the active monitor (9-point grid). Changing this preset resets any remembered dragged position."
  $options:
    - "topLeft": "Top Left"
    - "centerTop": "Top Center (Command Bar)"
    - "topRight": "Top Right"
    - "centerLeft": "Middle Left"
    - "center": "Screen Center"
    - "centerRight": "Middle Right"
    - "bottomLeft": "Bottom Left (Classic)"
    - "bottomCenter": "Bottom Center (Above Start Menu)"
    - "bottomRight": "Bottom Right"
- pillWindow: "520x64"
  $name: "Pill Window (px)"
  $description: "Responsive pill size in WIDTHxHEIGHT px (e.g. 520x64, 580x60 for 1080p, 520x56 for 768p). Width: 420-920, Height: 48-88."
- customFont: "Google Sans"
  $name: "Custom with your Favorite Font"
  $description: "Write any installed font family name (default: Google Sans). Falls back to Segoe UI Variable / Segoe UI if unavailable."
- showOnTaskbar: false
  $name: "Show Run Dialog on Taskbar"
  $description: "Show MPRD as an active window icon on the Windows Taskbar while open."
- allowDragMove: true
  $name: "Move Run Dialog with Cursor"
  $description: "Allow dragging the floating pill anywhere on screen with your mouse cursor."
- rememberPosition: false
  $name: "Remember Dragged Position"
  $description: "When enabled, remembers the pill's screen position after dragging it with your mouse (per Windows user). Leave off to always open at the chosen Dialog Position preset."
- showStatusTab: true
  $name: "Show Top-Left Status Tab"
  $description: "Shows the attached top-left Switch to Admin/User tab (hidden automatically in M-11 Compact, M-11 Legacy, inBar Solid, and inBar Blur)."
- showHistoryDropdown: true
  $name: "Show History & Suggestions"
  $description: "Displays recent RunMRU history and quick command suggestions."
- closeOnFocusLoss: true
  $name: "Close When Clicking Outside"
  $description: "Automatically dismisses MPRD when it loses focus."
- enableAnimation: true
  $name: "Smooth Entrance Animation"
  $description: "Enables polished open/close glides, smooth hover transitions, typing glow, and the luminous 360-degree icon spin before launching."
*/
// ==/WindhawkModSettings==

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwctype>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

using std::max;
using std::min;

#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <d2d1.h>
#include <dwrite.h>
#include <gdiplus.h>
#include <netlistmgr.h>
#include <propsys.h>
#include <sddl.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <windhawk_utils.h>

namespace {

// Settings
enum class ThemeMode {
    MprdBlur = 0,
    MprdLegacy = 1,
    M11Compact = 2,
    LiquidGlass = 3,
    MidnightAurora = 4,
    InBarSolid = 5,
    InBarBlur = 6,
    Surface = 7,
};

enum class DialogPosition {
    CenterTop = 0,
    Center = 1,
    BottomLeft = 2,
    TopLeft = 3,
    TopRight = 4,
    CenterLeft = 5,
    CenterRight = 6,
    BottomCenter = 7,
    BottomRight = 8,
};

struct ModSettings {
    ThemeMode theme = ThemeMode::MprdBlur;
    int roundedWindow = 34;
    DialogPosition position = DialogPosition::CenterTop;
    int pillWidth = 520;
    int pillHeight = 64;
    std::wstring customFont = L"Google Sans";
    bool showOnTaskbar = false;
    bool allowDragMove = true;
    bool rememberPosition = false;
    bool showStatusTab = true;
    bool showHistoryDropdown = true;
    bool closeOnFocusLoss = true;
    bool enableAnimation = true;
};

ModSettings g_settings;
std::mutex g_settingsMutex;
std::mutex g_dialogThreadMutex;
HANDLE g_dialogThread = nullptr;
std::atomic<HWND> g_activeDialogHwnd{nullptr};
std::atomic<bool> g_modUnloading{false};

std::wstring TrimW(const std::wstring& str) {
    size_t start = str.find_first_not_of(L" \t\r\n");
    if (start == std::wstring::npos) return L"";
    size_t end = str.find_last_not_of(L" \t\r\n");
    return str.substr(start, end - start + 1);
}

void ParsePillWindowSize(const std::wstring& raw, int& outW, int& outH) {
    outW = 520;
    outH = 64;

    std::wstring s = TrimW(raw);
    if (s.empty()) return;

    std::vector<int> nums;
    int cur = 0;
    bool inNum = false;
    for (wchar_t c : s) {
        if (c >= L'0' && c <= L'9') {
            cur = cur * 10 + (c - L'0');
            inNum = true;
        } else if (inNum) {
            nums.push_back(cur);
            cur = 0;
            inNum = false;
        }
    }
    if (inNum) nums.push_back(cur);

    if (nums.size() >= 2) {
        outW = nums[0];
        outH = nums[1];
    } else if (nums.size() == 1) {
        outW = nums[0];
        outH = static_cast<int>(std::round(outW * (64.0f / 520.0f)));
    }

    if (outW < 420) outW = 420;
    if (outW > 920) outW = 920;
    if (outH < 48) outH = 48;
    if (outH > 88) outH = 88;
}

void LoadSettings() {
    ModSettings s;

    PCWSTR themeStr = Wh_GetStringSetting(L"theme");
    if (themeStr) {
        if (wcscmp(themeStr, L"mprdLegacy") == 0) {
            s.theme = ThemeMode::MprdLegacy;
        } else if (wcscmp(themeStr, L"m11Compact") == 0 || wcscmp(themeStr, L"minimal11") == 0) {
            s.theme = ThemeMode::M11Compact;
        } else if (wcscmp(themeStr, L"liquidGlass") == 0 ||
                   wcscmp(themeStr, L"frostedGlass") == 0 ||
                   wcscmp(themeStr, L"frostedLight") == 0) {
            s.theme = ThemeMode::LiquidGlass;
        } else if (wcscmp(themeStr, L"midnightAurora") == 0) {
            s.theme = ThemeMode::MidnightAurora;
        } else if (wcscmp(themeStr, L"inBarSolid") == 0) {
            s.theme = ThemeMode::InBarSolid;
        } else if (wcscmp(themeStr, L"inBarBlur") == 0) {
            s.theme = ThemeMode::InBarBlur;
        } else if (wcscmp(themeStr, L"m11Legacy") == 0 || wcscmp(themeStr, L"surface") == 0) {
            s.theme = ThemeMode::Surface;
        } else {
            s.theme = ThemeMode::MprdBlur;
        }
        Wh_FreeStringSetting(themeStr);
    }

    int rw = Wh_GetIntSetting(L"roundedWindow");
    if (rw < 10) rw = 10;
    if (rw > 50) rw = 50;
    s.roundedWindow = rw;

    PCWSTR posStr = Wh_GetStringSetting(L"position");
    if (posStr) {
        if (wcscmp(posStr, L"topLeft") == 0) {
            s.position = DialogPosition::TopLeft;
        } else if (wcscmp(posStr, L"topRight") == 0) {
            s.position = DialogPosition::TopRight;
        } else if (wcscmp(posStr, L"centerLeft") == 0) {
            s.position = DialogPosition::CenterLeft;
        } else if (wcscmp(posStr, L"center") == 0) {
            s.position = DialogPosition::Center;
        } else if (wcscmp(posStr, L"centerRight") == 0) {
            s.position = DialogPosition::CenterRight;
        } else if (wcscmp(posStr, L"bottomLeft") == 0) {
            s.position = DialogPosition::BottomLeft;
        } else if (wcscmp(posStr, L"bottomCenter") == 0) {
            s.position = DialogPosition::BottomCenter;
        } else if (wcscmp(posStr, L"bottomRight") == 0) {
            s.position = DialogPosition::BottomRight;
        } else {
            s.position = DialogPosition::CenterTop;
        }
        Wh_FreeStringSetting(posStr);
    }

    PCWSTR pillWinStr = Wh_GetStringSetting(L"pillWindow");
    if (pillWinStr) {
        ParsePillWindowSize(pillWinStr, s.pillWidth, s.pillHeight);
        Wh_FreeStringSetting(pillWinStr);
    }

    PCWSTR fontStr = Wh_GetStringSetting(L"customFont");
    if (fontStr) {
        std::wstring trimmed = TrimW(fontStr);
        if (!trimmed.empty()) {
            s.customFont = trimmed;
        }
        Wh_FreeStringSetting(fontStr);
    }

    s.showOnTaskbar = Wh_GetIntSetting(L"showOnTaskbar") != 0;
    s.allowDragMove = Wh_GetIntSetting(L"allowDragMove") != 0;
    s.rememberPosition = Wh_GetIntSetting(L"rememberPosition") != 0;
    s.showStatusTab = Wh_GetIntSetting(L"showStatusTab") != 0;
    s.showHistoryDropdown = Wh_GetIntSetting(L"showHistoryDropdown") != 0;
    s.closeOnFocusLoss = Wh_GetIntSetting(L"closeOnFocusLoss") != 0;
    s.enableAnimation = Wh_GetIntSetting(L"enableAnimation") != 0;

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = s;
}

ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// RunMRU & Built-in Commands
std::wstring ToLowerW(const std::wstring& str) {
    std::wstring res = str;
    for (wchar_t& c : res) {
        c = static_cast<wchar_t>(towlower(c));
    }
    return res;
}

enum class SuggestionKind {
    History,
    System,
    Folder,
    Web,
    App,
};

struct SuggestionItem {
    std::wstring command;
    std::wstring displayTitle;
    std::wstring description;
    std::wstring badge;
    SuggestionKind kind;
    bool canOpenLocation = false;
};

struct InstalledAppEntry {
    std::wstring name;
    std::wstring lowerName;
    std::wstring launchPath;
};

bool IsLikelyWebAddress(const std::wstring& raw) {
    std::wstring s = TrimW(raw);
    if (s.empty() || s.find(L' ') != std::wstring::npos) return false;
    if (s.size() >= 2 && s[1] == L':') return false;
    if (s[0] == L'%' || s[0] == L'\\' || s[0] == L'/') return false;

    std::wstring low = ToLowerW(s);
    if (low.rfind(L"http://", 0) == 0 || low.rfind(L"https://", 0) == 0 || low.rfind(L"www.", 0) == 0) {
        return true;
    }
    if (low.rfind(L"ms-settings:", 0) == 0 || low.rfind(L"shell:", 0) == 0 ||
        low.rfind(L"steam://", 0) == 0 || low.rfind(L"websearch:", 0) == 0) {
        return false;
    }

    size_t slash = low.find_first_of(L"/?#");
    std::wstring hostPort = (slash == std::wstring::npos) ? low : low.substr(0, slash);
    size_t colon = hostPort.find(L':');
    std::wstring host = (colon == std::wstring::npos) ? hostPort : hostPort.substr(0, colon);
    if (colon != std::wstring::npos) {
        std::wstring port = hostPort.substr(colon + 1);
        if (port.empty()) return false;
        for (wchar_t c : port) {
            if (c < L'0' || c > L'9') return false;
        }
        if (host == L"localhost") return true;
    }

    if (host.empty() || host.front() == L'.' || host.back() == L'.' || host.find(L"..") != std::wstring::npos) {
        return false;
    }

    // Check IPv4 address (e.g. 192.168.1.1)
    {
        int dots = 0;
        bool allDigitsAndDots = true;
        for (wchar_t c : host) {
            if (c == L'.') ++dots;
            else if (c < L'0' || c > L'9') { allDigitsAndDots = false; break; }
        }
        if (allDigitsAndDots && dots == 3) return true;
    }

    size_t dot = host.rfind(L'.');
    if (dot == std::wstring::npos || dot == 0 || dot + 2 > host.size()) return false;

    // Validate host label characters (letters, digits, hyphen, dot)
    for (wchar_t c : host) {
        bool ok = (c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || c == L'-' || c == L'.';
        if (!ok) return false;
    }

    std::wstring tld = host.substr(dot + 1);
    if (tld.size() < 2 || tld.size() > 12) return false;
    for (wchar_t c : tld) {
        if (c < L'a' || c > L'z') return false;
    }

    // Exclude local Windows file/executable/script/document extensions so they aren't treated as domains
    static const wchar_t* kLocalExts[] = {
        L"exe", L"bat", L"cmd", L"msc", L"cpl", L"dll", L"sys", L"lnk", L"ini", L"cfg",
        L"txt", L"log", L"pdf", L"doc", L"docx", L"xls", L"xlsx", L"ppt", L"pptx",
        L"png", L"jpg", L"jpeg", L"gif", L"webp", L"svg", L"bmp", L"ico",
        L"mp3", L"mp4", L"wav", L"mkv", L"avi", L"zip", L"rar", L"msi", L"ps1",
        L"vbs", L"reg", L"inf", L"scr", L"pif", L"url", L"json", L"xml", L"yaml",
        L"yml", L"cpp", L"hpp", L"py", L"js", L"ts", L"html", L"htm", L"css", L"md",
    };
    for (const wchar_t* ext : kLocalExts) {
        if (tld == ext) return false;
    }
    return true;
}

bool IsLocalOrLanWebAddress(const std::wstring& raw) {
    std::wstring low = ToLowerW(TrimW(raw));
    if (low.rfind(L"http://", 0) == 0) low = low.substr(7);
    else if (low.rfind(L"https://", 0) == 0) low = low.substr(8);
    size_t slash = low.find_first_of(L"/?#:");
    std::wstring host = (slash == std::wstring::npos) ? low : low.substr(0, slash);
    return host == L"localhost" ||
           host.rfind(L"127.", 0) == 0 ||
           host.rfind(L"192.168.", 0) == 0 ||
           host.rfind(L"10.", 0) == 0;
}

bool IsProcessElevated() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return false;
    TOKEN_ELEVATION elev = {};
    DWORD cb = 0;
    bool elevated = false;
    if (GetTokenInformation(token, TokenElevation, &elev, sizeof(elev), &cb)) {
        elevated = (elev.TokenIsElevated != 0);
    }
    CloseHandle(token);
    return elevated;
}

bool IsInternetConnected() {
    INetworkListManager* nlm = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_NetworkListManager, nullptr, CLSCTX_ALL,
                                  IID_INetworkListManager, reinterpret_cast<void**>(&nlm));
    if (SUCCEEDED(hr) && nlm) {
        VARIANT_BOOL connected = VARIANT_TRUE;
        HRESULT hrConn = nlm->IsConnectedToInternet(&connected);
        nlm->Release();
        if (SUCCEEDED(hrConn)) {
            return connected != VARIANT_FALSE;
        }
    }
    return true;
}

std::wstring UrlEncodeW(const std::wstring& text) {
    if (text.empty()) return L"";
    int utf8Len = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    if (utf8Len <= 0) return L"";
    std::string utf8(static_cast<size_t>(utf8Len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), &utf8[0], utf8Len, nullptr, nullptr);

    static const wchar_t kHex[] = L"0123456789ABCDEF";
    std::wstring out;
    out.reserve(utf8.size() * 2);
    for (unsigned char c : utf8) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(static_cast<wchar_t>(c));
        } else if (c == ' ') {
            out.push_back(L'+');
        } else {
            out.push_back(L'%');
            out.push_back(kHex[(c >> 4) & 0xF]);
            out.push_back(kHex[c & 0xF]);
        }
    }
    return out;
}

void ScanStartMenuDir(const std::wstring& dir,
                      int depth,
                      std::vector<InstalledAppEntry>& out,
                      std::vector<std::wstring>& seenNames) {
    if (depth > 4 || dir.empty()) return;
    std::wstring pattern = dir + L"\\*";
    WIN32_FIND_DATAW fd = {};
    HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;

    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        std::wstring fullPath = dir + L"\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            ScanStartMenuDir(fullPath, depth + 1, out, seenNames);
        } else {
            std::wstring fn = fd.cFileName;
            std::wstring low = ToLowerW(fn);
            size_t extLen = 0;
            if (low.size() > 4 && low.compare(low.size() - 4, 4, L".lnk") == 0) {
                extLen = 4;
            } else if (low.size() > 4 && low.compare(low.size() - 4, 4, L".url") == 0) {
                extLen = 4;
            } else if (low.size() > 10 && low.compare(low.size() - 10, 10, L".appref-ms") == 0) {
                extLen = 10;
            }
            if (extLen > 0) {
                std::wstring disp = fn.substr(0, fn.size() - extLen);
                std::wstring lowDisp = ToLowerW(disp);
                if (lowDisp.find(L"uninstall") != std::wstring::npos ||
                    lowDisp.find(L"readme") != std::wstring::npos) {
                    continue;
                }
                bool dup = false;
                for (const auto& s : seenNames) {
                    if (s == lowDisp) { dup = true; break; }
                }
                if (!dup) {
                    seenNames.push_back(lowDisp);
                    out.push_back({disp, lowDisp, fullPath});
                    if (out.size() >= 600) break;
                }
            }
        }
    } while (FindNextFileW(hFind, &fd) && out.size() < 600);

    FindClose(hFind);
}

void ScanAppPathsKey(HKEY rootKey,
                     std::vector<InstalledAppEntry>& out,
                     std::vector<std::wstring>& seenNames) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(rootKey, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths",
                      0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return;
    }
    wchar_t subName[256] = {};
    for (DWORD i = 0; out.size() < 650; ++i) {
        DWORD subLen = ARRAYSIZE(subName);
        if (RegEnumKeyExW(hKey, i, subName, &subLen, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) {
            break;
        }
        std::wstring keyName(subName, subLen);
        std::wstring lowKey = ToLowerW(keyName);
        if (lowKey.size() <= 4 || lowKey.compare(lowKey.size() - 4, 4, L".exe") != 0) continue;

        HKEY hSub = nullptr;
        if (RegOpenKeyExW(hKey, keyName.c_str(), 0, KEY_READ, &hSub) == ERROR_SUCCESS) {
            wchar_t valBuf[MAX_PATH * 2] = {};
            DWORD valSize = sizeof(valBuf);
            DWORD valType = 0;
            if (RegQueryValueExW(hSub, nullptr, nullptr, &valType, reinterpret_cast<LPBYTE>(valBuf), &valSize) == ERROR_SUCCESS &&
                (valType == REG_SZ || valType == REG_EXPAND_SZ)) {
                wchar_t expBuf[MAX_PATH * 2] = {};
                ExpandEnvironmentStringsW(valBuf, expBuf, ARRAYSIZE(expBuf));
                std::wstring path = TrimW(expBuf);
                if (path.size() >= 2 && path.front() == L'"' && path.back() == L'"') {
                    path = path.substr(1, path.size() - 2);
                }
                if (!path.empty() && GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) {
                    std::wstring disp = keyName.substr(0, keyName.size() - 4);
                    if (!disp.empty()) disp[0] = static_cast<wchar_t>(towupper(disp[0]));
                    std::wstring lowDisp = ToLowerW(disp);
                    bool dup = false;
                    for (const auto& s : seenNames) {
                        if (s == lowDisp) { dup = true; break; }
                    }
                    if (!dup) {
                        seenNames.push_back(lowDisp);
                        out.push_back({disp, lowDisp, path});
                    }
                }
            }
            RegCloseKey(hSub);
        }
    }
    RegCloseKey(hKey);
}

std::string ReadSmallUtf8File(const std::wstring& path) {
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return "";
    LARGE_INTEGER sz = {};
    std::string out;
    if (GetFileSizeEx(hFile, &sz) && sz.QuadPart > 0 && sz.QuadPart < 256 * 1024) {
        out.resize(static_cast<size_t>(sz.QuadPart));
        DWORD read = 0;
        if (!ReadFile(hFile, &out[0], static_cast<DWORD>(out.size()), &read, nullptr)) {
            out.clear();
        } else {
            out.resize(read);
        }
    }
    CloseHandle(hFile);
    return out;
}

std::wstring Utf8ToWide(const std::string& utf8) {
    if (utf8.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()), nullptr, 0);
    if (n <= 0) return L"";
    std::wstring w(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()), &w[0], n);
    return w;
}

std::string ExtractVdfField(const std::string& content, const char* key) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = 0;
    while ((pos = content.find(needle, pos)) != std::string::npos) {
        size_t q1 = content.find('"', pos + needle.size());
        if (q1 == std::string::npos) break;
        size_t q2 = content.find('"', q1 + 1);
        if (q2 == std::string::npos) break;
        return content.substr(q1 + 1, q2 - q1 - 1);
    }
    return "";
}

void ScanSteamGames(std::vector<InstalledAppEntry>& out,
                    std::vector<std::wstring>& seenNames) {
    std::vector<std::wstring> libs;
    auto addLib = [&](std::wstring p) {
        for (wchar_t& c : p) if (c == L'/') c = L'\\';
        while (!p.empty() && p.back() == L'\\') p.pop_back();
        if (p.empty()) return;
        std::wstring low = ToLowerW(p);
        for (const auto& ex : libs) {
            if (ToLowerW(ex) == low) return;
        }
        libs.push_back(p);
    };

    HKEY hSteam = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", 0, KEY_READ, &hSteam) == ERROR_SUCCESS) {
        wchar_t buf[MAX_PATH * 2] = {};
        DWORD sz = sizeof(buf);
        DWORD type = 0;
        if (RegQueryValueExW(hSteam, L"SteamPath", nullptr, &type, reinterpret_cast<LPBYTE>(buf), &sz) == ERROR_SUCCESS &&
            (type == REG_SZ || type == REG_EXPAND_SZ)) {
            addLib(buf);
        }
        RegCloseKey(hSteam);
    }
    if (libs.empty()) {
        if (GetFileAttributesW(L"C:\\Program Files (x86)\\Steam\\steamapps") != INVALID_FILE_ATTRIBUTES) {
            addLib(L"C:\\Program Files (x86)\\Steam");
        }
    }
    if (libs.empty()) return;

    // Parse libraryfolders.vdf to discover extra Steam libraries on all drives (D:\, X:\, etc.)
    std::string vdf = ReadSmallUtf8File(libs[0] + L"\\steamapps\\libraryfolders.vdf");
    if (!vdf.empty()) {
        size_t pos = 0;
        while ((pos = vdf.find("\"path\"", pos)) != std::string::npos) {
            size_t q1 = vdf.find('"', pos + 6);
            if (q1 == std::string::npos) break;
            size_t q2 = vdf.find('"', q1 + 1);
            if (q2 == std::string::npos) break;
            std::string raw = vdf.substr(q1 + 1, q2 - q1 - 1);
            std::string unescaped;
            unescaped.reserve(raw.size());
            for (size_t i = 0; i < raw.size(); ++i) {
                if (raw[i] == '\\' && i + 1 < raw.size() && raw[i + 1] == '\\') {
                    unescaped.push_back('\\');
                    ++i;
                } else {
                    unescaped.push_back(raw[i]);
                }
            }
            addLib(Utf8ToWide(unescaped));
            pos = q2 + 1;
        }
    }

    for (const auto& lib : libs) {
        std::wstring steamapps = lib + L"\\steamapps";
        std::wstring pattern = steamapps + L"\\appmanifest_*.acf";
        WIN32_FIND_DATAW fd = {};
        HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
        if (hFind == INVALID_HANDLE_VALUE) continue;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            std::string acf = ReadSmallUtf8File(steamapps + L"\\" + fd.cFileName);
            if (acf.empty()) continue;
            std::string appid = ExtractVdfField(acf, "appid");
            std::string nameUtf8 = ExtractVdfField(acf, "name");
            if (appid.empty() || nameUtf8.empty()) continue;
            std::wstring name = TrimW(Utf8ToWide(nameUtf8));
            std::wstring lowName = ToLowerW(name);
            if (lowName.empty() ||
                lowName.find(L"steamworks common redistributables") != std::wstring::npos ||
                lowName.rfind(L"proton ", 0) == 0 ||
                lowName.rfind(L"steam linux runtime", 0) == 0) {
                continue;
            }
            bool dup = false;
            for (const auto& s : seenNames) {
                if (s == lowName) { dup = true; break; }
            }
            if (!dup) {
                seenNames.push_back(lowName);
                out.push_back({name, lowName, L"steam://rungameid/" + Utf8ToWide(appid)});
                if (out.size() >= 800) break;
            }
        } while (FindNextFileW(hFind, &fd) && out.size() < 800);
        FindClose(hFind);
    }
}

std::mutex g_appCacheMutex;
std::vector<InstalledAppEntry> g_cachedApps;
ULONGLONG g_cachedAppsTick = 0;
constexpr ULONGLONG kAppCacheTtlMs = 60000;

std::vector<InstalledAppEntry> ScanInstalledApps(const std::atomic<bool>* cancelFlag = nullptr) {
    std::vector<InstalledAppEntry> apps;
    std::vector<std::wstring> seenNames;
    wchar_t pathBuf[MAX_PATH] = {};

    auto isCancelled = [&]() {
        return g_modUnloading.load() || (cancelFlag && cancelFlag->load());
    };

    if (!isCancelled() && SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_COMMON_PROGRAMS, nullptr, SHGFP_TYPE_CURRENT, pathBuf))) {
        ScanStartMenuDir(pathBuf, 0, apps, seenNames);
    }
    if (!isCancelled() && SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_PROGRAMS, nullptr, SHGFP_TYPE_CURRENT, pathBuf))) {
        ScanStartMenuDir(pathBuf, 0, apps, seenNames);
    }
    if (!isCancelled() && SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_DESKTOPDIRECTORY, nullptr, SHGFP_TYPE_CURRENT, pathBuf))) {
        ScanStartMenuDir(pathBuf, 4, apps, seenNames);
    }
    if (!isCancelled() && SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_COMMON_DESKTOPDIRECTORY, nullptr, SHGFP_TYPE_CURRENT, pathBuf))) {
        ScanStartMenuDir(pathBuf, 4, apps, seenNames);
    }
    if (!isCancelled()) ScanSteamGames(apps, seenNames);
    if (!isCancelled()) ScanAppPathsKey(HKEY_CURRENT_USER, apps, seenNames);
    if (!isCancelled()) ScanAppPathsKey(HKEY_LOCAL_MACHINE, apps, seenNames);
    return apps;
}

struct BuiltInEntry {
    const wchar_t* cmd;
    const wchar_t* title;
    const wchar_t* desc;
};

const std::vector<BuiltInEntry>& GetBuiltInCommands() {
    static const std::vector<BuiltInEntry> cmds = {
        {L"cmd", L"CMD", L"Command prompt and run shell commands"},
        {L"control", L"Control Panel", L"Control panel and utility system for Windows"},
        {L"powershell", L"PowerShell", L"Windows PowerShell command shell"},
        {L"wt", L"Windows Terminal", L"Modern tabbed terminal host"},
        {L"notepad", L"Notepad", L"Quick plain-text editor"},
        {L"explorer", L"File Explorer", L"Browse files and folders"},
        {L"taskmgr", L"Task Manager", L"Monitor processes and performance"},
        {L"regedit", L"Registry Editor", L"Edit Windows registry configuration"},
        {L"msconfig", L"System Configuration", L"Boot and startup system utility"},
        {L"services.msc", L"Services", L"Manage Windows background services"},
        {L"devmgmt.msc", L"Device Manager", L"View and manage system hardware"},
        {L"diskmgmt.msc", L"Disk Management", L"Manage storage drives and partitions"},
        {L"eventvwr.msc", L"Event Viewer", L"Inspect system and application logs"},
        {L"appwiz.cpl", L"Programs & Features", L"Uninstall or change installed apps"},
        {L"ncpa.cpl", L"Network Connections", L"Configure network adapters"},
        {L"ms-settings:", L"Windows Settings", L"Open Windows 11 Settings app"},
        {L"shell:startup", L"Startup Folder", L"Open current user startup directory"},
        {L"%appdata%", L"AppData Roaming", L"Open roaming application data folder"},
        {L"%localappdata%", L"AppData Local", L"Open local application data folder"},
        {L"%temp%", L"Temp Folder", L"Open Windows temporary files folder"},
        {L"calc", L"Calculator", L"Open Windows Calculator"},
        {L"mspaint", L"Paint", L"Open Microsoft Paint image editor"},
        {L"snippingtool", L"Snipping Tool", L"Capture screenshots and recordings"},
        {L"mstsc", L"Remote Desktop", L"Connect to a remote Windows PC"},
        {L"winver", L"About Windows", L"Display Windows version details"},
    };
    return cmds;
}

SuggestionKind ClassifyCommand(const std::wstring& cmd, bool isHistory) {
    std::wstring lower = ToLowerW(cmd);
    if (IsLikelyWebAddress(cmd) || lower.rfind(L"websearch:", 0) == 0) {
        return SuggestionKind::Web;
    }
    if ((cmd.size() >= 2 && cmd[1] == L':') ||
        cmd.rfind(L"\\\\", 0) == 0 ||
        cmd.rfind(L"%", 0) == 0 ||
        lower.rfind(L"shell:", 0) == 0) {
        return SuggestionKind::Folder;
    }
    return isHistory ? SuggestionKind::History : SuggestionKind::System;
}

std::wstring LookupKnownDescription(const std::wstring& cmd, SuggestionKind kind) {
    std::wstring lw = ToLowerW(cmd);
    for (const auto& b : GetBuiltInCommands()) {
        if (ToLowerW(b.cmd) == lw) return b.desc;
    }
    switch (kind) {
        case SuggestionKind::Web: return L"Open web address in default browser";
        case SuggestionKind::Folder: return L"Open local directory or system path";
        case SuggestionKind::App: return L"Installed Windows application";
        case SuggestionKind::System: return L"Windows system utility";
        case SuggestionKind::History:
        default: return L"Recent command from Windows Run history";
    }
}

std::vector<std::wstring> LoadRunMRU() {
    std::vector<std::wstring> history;
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\RunMRU",
            0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return history;
    }

    wchar_t mruOrder[64] = {};
    DWORD mruSize = sizeof(mruOrder);
    DWORD type = 0;
    if (RegQueryValueExW(hKey, L"MRUList", nullptr, &type,
                         reinterpret_cast<LPBYTE>(mruOrder),
                         &mruSize) == ERROR_SUCCESS &&
        type == REG_SZ) {
        for (size_t i = 0; mruOrder[i] != L'\0'; ++i) {
            wchar_t valName[2] = {mruOrder[i], L'\0'};
            wchar_t buf[1024] = {};
            DWORD bufSize = sizeof(buf);
            DWORD valType = 0;
            if (RegQueryValueExW(hKey, valName, nullptr, &valType,
                                 reinterpret_cast<LPBYTE>(buf),
                                 &bufSize) == ERROR_SUCCESS &&
                valType == REG_SZ) {
                std::wstring entry = buf;
                if (entry.size() >= 2 &&
                    entry[entry.size() - 2] == L'\\' &&
                    entry[entry.size() - 1] == L'1') {
                    entry.resize(entry.size() - 2);
                }
                entry = TrimW(entry);
                if (!entry.empty()) {
                    history.push_back(entry);
                }
            }
        }
    }

    RegCloseKey(hKey);
    return history;
}

constexpr size_t kMaxHistoryCommandLen = 2047;

std::wstring GetUserSidString() {
    std::wstring result;
    HANDLE token = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        alignas(TOKEN_USER) BYTE buf[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE] = {};
        DWORD size = 0;
        if (GetTokenInformation(token, TokenUser, buf, sizeof(buf), &size)) {
            PWSTR sid = nullptr;
            if (ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buf)->User.Sid, &sid)) {
                result = sid;
                LocalFree(sid);
            }
        }
        CloseHandle(token);
    }
    return result;
}

std::vector<std::wstring> LoadModHistory() {
    std::vector<std::wstring> history;
    std::wstring sid = GetUserSidString();
    if (sid.empty()) return history;

    std::wstring countKey = L"HistoryCount_" + sid;
    int count = Wh_GetIntValue(countKey.c_str(), 0);
    if (count < 0) count = 0;
    if (count > 26) count = 26;
    wchar_t buf[kMaxHistoryCommandLen + 1] = {};
    for (int i = 0; i < count; ++i) {
        std::wstring key = L"History_" + sid + L"_" + std::to_wstring(i);
        buf[0] = L'\0';
        size_t len = Wh_GetStringValue(key.c_str(), buf, ARRAYSIZE(buf));
        if (len > 0 && buf[0] != L'\0') {
            history.emplace_back(buf);
        }
    }
    return history;
}

std::vector<std::wstring> LoadHiddenHistory() {
    std::vector<std::wstring> hidden;
    std::wstring sid = GetUserSidString();
    if (sid.empty()) return hidden;

    int count = Wh_GetIntValue((L"HiddenHistCount_" + sid).c_str(), 0);
    if (count < 0) count = 0;
    if (count > 64) count = 64;
    wchar_t buf[kMaxHistoryCommandLen + 1] = {};
    for (int i = 0; i < count; ++i) {
        std::wstring key = L"HiddenHist_" + sid + L"_" + std::to_wstring(i);
        buf[0] = L'\0';
        size_t len = Wh_GetStringValue(key.c_str(), buf, ARRAYSIZE(buf));
        if (len > 0 && buf[0] != L'\0') {
            hidden.emplace_back(ToLowerW(buf));
        }
    }
    return hidden;
}

void SaveHiddenHistory(const std::vector<std::wstring>& hidden) {
    std::wstring sid = GetUserSidString();
    if (sid.empty()) return;
    size_t n = (min)(hidden.size(), static_cast<size_t>(64));
    Wh_SetIntValue((L"HiddenHistCount_" + sid).c_str(), static_cast<int>(n));
    for (size_t i = 0; i < n; ++i) {
        Wh_SetStringValue((L"HiddenHist_" + sid + L"_" + std::to_wstring(i)).c_str(), hidden[i].c_str());
    }
}

std::vector<std::wstring> LoadCombinedHistory() {
    std::vector<std::wstring> hidden = LoadHiddenHistory();
    auto isHidden = [&](const std::wstring& entry) {
        std::wstring lw = ToLowerW(TrimW(entry));
        for (const auto& h : hidden) {
            if (h == lw) return true;
        }
        return false;
    };

    std::vector<std::wstring> combined;
    for (const auto& entry : LoadModHistory()) {
        if (!isHidden(entry)) combined.push_back(entry);
    }
    std::vector<std::wstring> mru = LoadRunMRU();
    for (const auto& entry : mru) {
        if (isHidden(entry)) continue;
        std::wstring low = ToLowerW(entry);
        bool exists = false;
        for (const auto& existing : combined) {
            if (ToLowerW(existing) == low) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            combined.push_back(entry);
            if (combined.size() >= 26) break;
        }
    }
    return combined;
}

void RemoveHistoryEntryPermanently(const std::wstring& command) {
    std::wstring clean = TrimW(command);
    if (clean.empty()) return;
    std::wstring sid = GetUserSidString();
    if (sid.empty()) return;
    std::wstring lowerClean = ToLowerW(clean);

    // 1. Remove from mod-local history
    std::vector<std::wstring> entries = LoadModHistory();
    entries.erase(
        std::remove_if(entries.begin(), entries.end(),
                       [&](const std::wstring& s) { return ToLowerW(TrimW(s)) == lowerClean; }),
        entries.end());
    Wh_SetIntValue((L"HistoryCount_" + sid).c_str(), static_cast<int>(entries.size()));
    for (size_t i = 0; i < entries.size(); ++i) {
        Wh_SetStringValue((L"History_" + sid + L"_" + std::to_wstring(i)).c_str(), entries[i].c_str());
    }

    // 2. Record tombstone in Windhawk mod storage so read-only RunMRU entries stay hidden permanently
    std::vector<std::wstring> hidden = LoadHiddenHistory();
    bool exists = false;
    for (const auto& h : hidden) {
        if (h == lowerClean) { exists = true; break; }
    }
    if (!exists) {
        hidden.insert(hidden.begin(), lowerClean);
        if (hidden.size() > 64) hidden.resize(64);
        SaveHiddenHistory(hidden);
    }
}

void SaveToModHistory(const std::wstring& command) {
    std::wstring clean = TrimW(command);
    if (clean.empty() || clean.size() > kMaxHistoryCommandLen) return;

    std::wstring sid = GetUserSidString();
    if (sid.empty()) return;

    std::wstring lowerClean = ToLowerW(clean);

    // Un-hide if user explicitly runs this command again
    std::vector<std::wstring> hidden = LoadHiddenHistory();
    size_t oldHiddenSz = hidden.size();
    hidden.erase(
        std::remove_if(hidden.begin(), hidden.end(),
                       [&](const std::wstring& h) { return h == lowerClean; }),
        hidden.end());
    if (hidden.size() != oldHiddenSz) {
        SaveHiddenHistory(hidden);
    }

    std::vector<std::wstring> entries = LoadModHistory();
    entries.erase(
        std::remove_if(entries.begin(), entries.end(),
                       [&](const std::wstring& s) {
                           return ToLowerW(s) == lowerClean;
                       }),
        entries.end());

    entries.insert(entries.begin(), clean);
    if (entries.size() > 26) {
        entries.resize(26);
    }

    std::wstring countKey = L"HistoryCount_" + sid;
    Wh_SetIntValue(countKey.c_str(), static_cast<int>(entries.size()));
    for (size_t i = 0; i < entries.size(); ++i) {
        std::wstring key = L"History_" + sid + L"_" + std::to_wstring(i);
        Wh_SetStringValue(key.c_str(), entries[i].c_str());
    }
}

bool LoadSavedDraggedPosition(DialogPosition currentPreset, int& outX, int& outY) {
    std::wstring sid = GetUserSidString();
    if (sid.empty()) return false;
    std::wstring savedKey = L"PosSaved_" + sid;
    if (Wh_GetIntValue(savedKey.c_str(), 0) == 0) return false;
    std::wstring presetKey = L"PosPreset_" + sid;
    if (Wh_GetIntValue(presetKey.c_str(), -1) != static_cast<int>(currentPreset)) {
        return false;
    }
    std::wstring xKey = L"PosX_" + sid;
    std::wstring yKey = L"PosY_" + sid;
    outX = Wh_GetIntValue(xKey.c_str(), 0);
    outY = Wh_GetIntValue(yKey.c_str(), 0);
    return true;
}

void SaveDraggedPosition(DialogPosition currentPreset, int x, int y) {
    std::wstring sid = GetUserSidString();
    if (sid.empty()) return;
    Wh_SetIntValue((L"PosX_" + sid).c_str(), x);
    Wh_SetIntValue((L"PosY_" + sid).c_str(), y);
    Wh_SetIntValue((L"PosPreset_" + sid).c_str(), static_cast<int>(currentPreset));
    Wh_SetIntValue((L"PosSaved_" + sid).c_str(), 1);
}

std::wstring ResolveBuiltInExeAlias(const std::wstring& target) {
    std::wstring low = ToLowerW(target);
    if (low == L"control") return L"control.exe";
    if (low == L"calculator" || low == L"calc") return L"calc.exe";
    if (low == L"taskmgr") return L"taskmgr.exe";
    if (low == L"explorer") return L"explorer.exe";
    if (low == L"notepad") return L"notepad.exe";
    if (low == L"cmd") return L"cmd.exe";
    if (low == L"powershell") return L"powershell.exe";
    if (low == L"regedit") return L"regedit.exe";
    if (low == L"msconfig") return L"msconfig.exe";
    if (low == L"mstsc") return L"mstsc.exe";
    if (low == L"winver") return L"winver.exe";
    if (low == L"mspaint") return L"mspaint.exe";
    if (low == L"snippingtool") return L"SnippingTool.exe";
    if (low == L"wt") return L"wt.exe";
    return target;
}

// Command Execution
bool ExecuteRunCommand(const std::wstring& rawInput,
                       const std::wstring& workingDir,
                       bool runAsAdmin,
                       bool processElevated,
                       std::wstring& outError) {
    std::wstring trimmed = TrimW(rawInput);
    if (trimmed.empty()) {
        outError = L"Enter a command to run";
        return false;
    }

    // Explicit web search action (never auto-triggered on failed commands; disabled when elevated)
    if (trimmed.rfind(L"websearch:", 0) == 0) {
        if (processElevated) {
            outError = L"Web search disabled while elevated";
            return false;
        }
        std::wstring q = TrimW(trimmed.substr(10));
        if (q.empty()) {
            outError = L"Enter a search query";
            return false;
        }
        if (!IsInternetConnected()) {
            outError = L"Sorry, You're offline now.";
            return false;
        }
        std::wstring searchUrl = L"https://www.google.com/search?q=" + UrlEncodeW(q);
        SHELLEXECUTEINFOW sei = {};
        sei.cbSize = sizeof(sei);
        sei.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_UNICODE | SEE_MASK_NOASYNC;
        sei.lpVerb = L"open";
        sei.lpFile = searchUrl.c_str();
        sei.nShow = SW_SHOWNORMAL;
        if (ShellExecuteExW(&sei)) {
            return true;
        }
        outError = L"Failed to open default browser";
        return false;
    }

    wchar_t expandedBuf[2048] = {};
    DWORD expLen = ExpandEnvironmentStringsW(trimmed.c_str(), expandedBuf, 2048);
    std::wstring expanded = (expLen > 0 && expLen < 2048) ? expandedBuf : trimmed;

    // Direct web address (e.g. gmail.com, dc.serojalabs.sbs, https://...)
    bool isNetworkPath = PathIsNetworkPathW(expanded.c_str()) != FALSE;
    if (!isNetworkPath && GetFileAttributesW(expanded.c_str()) == INVALID_FILE_ATTRIBUTES && IsLikelyWebAddress(expanded)) {
        if (processElevated) {
            outError = L"Web links disabled while elevated";
            return false;
        }
        if (!IsLocalOrLanWebAddress(expanded) && !IsInternetConnected()) {
            outError = L"Sorry, You're offline now.";
            return false;
        }
        std::wstring url = expanded;
        std::wstring low = ToLowerW(url);
        if (low.find(L"://") == std::wstring::npos) {
            url = L"https://" + url;
        }
        SHELLEXECUTEINFOW sei = {};
        sei.cbSize = sizeof(sei);
        sei.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_UNICODE | SEE_MASK_NOASYNC;
        sei.lpVerb = L"open";
        sei.lpFile = url.c_str();
        sei.nShow = SW_SHOWNORMAL;
        if (ShellExecuteExW(&sei)) {
            SaveToModHistory(trimmed);
            return true;
        }
        outError = L"Failed to open URL in browser";
        return false;
    }

    std::wstring file;
    std::wstring params;

    if (!expanded.empty() && expanded[0] == L'"') {
        size_t closeQuote = expanded.find(L'"', 1);
        if (closeQuote != std::wstring::npos) {
            file = expanded.substr(1, closeQuote - 1);
            if (closeQuote + 1 < expanded.size()) {
                params = TrimW(expanded.substr(closeQuote + 1));
            }
        } else {
            file = expanded.substr(1);
        }
    } else {
        DWORD attrs = isNetworkPath ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(expanded.c_str());
        bool isUri = expanded.find(L"://") != std::wstring::npos ||
                     expanded.rfind(L"ms-settings:", 0) == 0 ||
                     expanded.rfind(L"shell:", 0) == 0;
        if (attrs != INVALID_FILE_ATTRIBUTES || isUri || isNetworkPath) {
            file = expanded;
        } else {
            size_t spacePos = expanded.find(L' ');
            if (spacePos != std::wstring::npos) {
                file = expanded.substr(0, spacePos);
                params = TrimW(expanded.substr(spacePos + 1));
            } else {
                file = expanded;
            }
        }
    }

    SHELLEXECUTEINFOW sei = {};
    sei.cbSize = sizeof(sei);
    sei.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_DOENVSUBST | SEE_MASK_UNICODE | SEE_MASK_NOASYNC;
    sei.hwnd = nullptr;
    sei.lpVerb = (runAsAdmin && !processElevated) ? L"runas" : nullptr;
    sei.lpFile = file.c_str();
    sei.lpParameters = params.empty() ? nullptr : params.c_str();
    sei.lpDirectory = workingDir.empty() ? nullptr : workingDir.c_str();
    sei.nShow = SW_SHOWNORMAL;

    if (ShellExecuteExW(&sei)) {
        SaveToModHistory(trimmed);
        return true;
    }

    DWORD err = GetLastError();
    if (err == ERROR_CANCELLED) {
        outError = L"Elevation cancelled";
        return false;
    }

    if (!params.empty()) {
        sei.lpFile = expanded.c_str();
        sei.lpParameters = nullptr;
        if (ShellExecuteExW(&sei)) {
            SaveToModHistory(trimmed);
            return true;
        }
    }

    outError = L"Cannot find \"" + file + L"\"";
    return false;
}

bool CanOpenFileLocation(const std::wstring& rawCmd) {
    std::wstring trimmed = TrimW(rawCmd);
    if (trimmed.empty()) return false;

    std::wstring lowTrim = ToLowerW(trimmed);
    if (lowTrim.rfind(L"websearch:", 0) == 0 ||
        lowTrim.rfind(L"steam://", 0) == 0 ||
        lowTrim.rfind(L"ms-settings:", 0) == 0 ||
        lowTrim.rfind(L"shell:", 0) == 0 ||
        IsLikelyWebAddress(trimmed)) {
        return false;
    }

    wchar_t expandedBuf[2048] = {};
    DWORD expLen = ExpandEnvironmentStringsW(trimmed.c_str(), expandedBuf, 2048);
    std::wstring expanded = (expLen > 0 && expLen < 2048) ? expandedBuf : trimmed;

    std::wstring target = expanded;
    if (!target.empty() && target[0] == L'"') {
        size_t q = target.find(L'"', 1);
        target = (q != std::wstring::npos) ? target.substr(1, q - 1) : target.substr(1);
    }

    // Never probe UNC/network paths synchronously to avoid SMB timeouts while typing
    if (PathIsNetworkPathW(target.c_str())) {
        return false;
    }

    // Direct existing file or directory path (including .lnk shortcuts)
    if (GetFileAttributesW(target.c_str()) != INVALID_FILE_ATTRIBUTES) {
        return true;
    }

    // Commands with arguments (e.g. "ping google.com") are NOT file locations
    if (target.find(L' ') != std::wstring::npos) {
        return false;
    }

    target = ResolveBuiltInExeAlias(target);

    wchar_t resolved[MAX_PATH] = {};
    DWORD found = SearchPathW(nullptr, target.c_str(), L".exe", MAX_PATH, resolved, nullptr);
    if (found == 0 || found >= MAX_PATH) {
        found = SearchPathW(nullptr, target.c_str(), nullptr, MAX_PATH, resolved, nullptr);
    }
    return (found > 0 && found < MAX_PATH && GetFileAttributesW(resolved) != INVALID_FILE_ATTRIBUTES);
}

bool OpenCommandFileLocation(const std::wstring& rawCmd) {
    std::wstring trimmed = TrimW(rawCmd);
    if (trimmed.empty()) return false;

    wchar_t expandedBuf[2048] = {};
    DWORD expLen = ExpandEnvironmentStringsW(trimmed.c_str(), expandedBuf, 2048);
    std::wstring expanded = (expLen > 0 && expLen < 2048) ? expandedBuf : trimmed;

    std::wstring target;
    if (!expanded.empty() && expanded[0] == L'"') {
        size_t q = expanded.find(L'"', 1);
        target = (q != std::wstring::npos) ? expanded.substr(1, q - 1) : expanded.substr(1);
    } else {
        DWORD directAttrs = PathIsNetworkPathW(expanded.c_str()) ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(expanded.c_str());
        if (directAttrs != INVALID_FILE_ATTRIBUTES) {
            target = expanded;
        } else {
            size_t sp = expanded.find(L' ');
            target = (sp != std::wstring::npos) ? expanded.substr(0, sp) : expanded;
        }
    }

    std::wstring low = ToLowerW(target);
    if (low.rfind(L"http://", 0) == 0 || low.rfind(L"https://", 0) == 0 || low.rfind(L"www.", 0) == 0) {
        return false;
    }

    wchar_t resolved[MAX_PATH] = {};
    DWORD attrs = GetFileAttributesW(target.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        target = ResolveBuiltInExeAlias(target);

        DWORD found = SearchPathW(nullptr, target.c_str(), L".exe", MAX_PATH, resolved, nullptr);
        if (found == 0 || found >= MAX_PATH) {
            found = SearchPathW(nullptr, target.c_str(), nullptr, MAX_PATH, resolved, nullptr);
        }
        if (found > 0 && found < MAX_PATH) {
            target = resolved;
            attrs = GetFileAttributesW(target.c_str());
        }
    }

    if (attrs == INVALID_FILE_ATTRIBUTES) {
        if (low.rfind(L"shell:", 0) == 0 || low.rfind(L"ms-settings:", 0) == 0) {
            SHELLEXECUTEINFOW sei = {};
            sei.cbSize = sizeof(sei);
            sei.lpFile = expanded.c_str();
            sei.nShow = SW_SHOWNORMAL;
            return ShellExecuteExW(&sei) != FALSE;
        }
        return false;
    }

    if (attrs & FILE_ATTRIBUTE_DIRECTORY) {
        SHELLEXECUTEINFOW sei = {};
        sei.cbSize = sizeof(sei);
        sei.lpVerb = L"open";
        sei.lpFile = target.c_str();
        sei.nShow = SW_SHOWNORMAL;
        return ShellExecuteExW(&sei) != FALSE;
    }

    PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(target.c_str());
    if (pidl) {
        HRESULT hr = SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
        ILFree(pidl);
        if (SUCCEEDED(hr)) return true;
    }
    return false;
}

// Backdrop Blur & Acrylic Shader
void BoxBlurHorizontal(const uint32_t* src, uint32_t* dst, int w, int h, int r) {
    if (r <= 0) {
        memcpy(dst, src, static_cast<size_t>(w) * h * sizeof(uint32_t));
        return;
    }
    const int div = r * 2 + 1;
    for (int y = 0; y < h; ++y) {
        const uint32_t* row = src + y * w;
        uint32_t* outRow = dst + y * w;
        uint32_t sumB = 0, sumG = 0, sumR = 0;

        for (int i = -r; i <= r; ++i) {
            int cx = (max)(0, (min)(w - 1, i));
            uint32_t px = row[cx];
            sumB += px & 0xFF;
            sumG += (px >> 8) & 0xFF;
            sumR += (px >> 16) & 0xFF;
        }

        for (int x = 0; x < w; ++x) {
            outRow[x] = 0xFF000000u |
                        ((sumR / div) << 16) |
                        ((sumG / div) << 8) |
                        (sumB / div);

            int addX = (min)(w - 1, x + r + 1);
            int remX = (max)(0, x - r);
            uint32_t addPx = row[addX];
            uint32_t remPx = row[remX];

            sumB += (addPx & 0xFF) - (remPx & 0xFF);
            sumG += ((addPx >> 8) & 0xFF) - ((remPx >> 8) & 0xFF);
            sumR += ((addPx >> 16) & 0xFF) - ((remPx >> 16) & 0xFF);
        }
    }
}

void BoxBlurVertical(const uint32_t* src, uint32_t* dst, int w, int h, int r) {
    if (r <= 0) {
        memcpy(dst, src, static_cast<size_t>(w) * h * sizeof(uint32_t));
        return;
    }
    const int div = r * 2 + 1;
    for (int x = 0; x < w; ++x) {
        uint32_t sumB = 0, sumG = 0, sumR = 0;

        for (int i = -r; i <= r; ++i) {
            int cy = (max)(0, (min)(h - 1, i));
            uint32_t px = src[cy * w + x];
            sumB += px & 0xFF;
            sumG += (px >> 8) & 0xFF;
            sumR += (px >> 16) & 0xFF;
        }

        for (int y = 0; y < h; ++y) {
            dst[y * w + x] = 0xFF000000u |
                             ((sumR / div) << 16) |
                             ((sumG / div) << 8) |
                             (sumB / div);

            int addY = (min)(h - 1, y + r + 1);
            int remY = (max)(0, y - r);
            uint32_t addPx = src[addY * w + x];
            uint32_t remPx = src[remY * w + x];

            sumB += (addPx & 0xFF) - (remPx & 0xFF);
            sumG += ((addPx >> 8) & 0xFF) - ((remPx >> 8) & 0xFF);
            sumR += ((addPx >> 16) & 0xFF) - ((remPx >> 16) & 0xFF);
        }
    }
}

void ApplyAcrylicShader(std::vector<uint32_t>& pixels,
                        int w, int h, int radius,
                        ThemeMode theme) {
    if (w <= 0 || h <= 0 || pixels.size() < static_cast<size_t>(w) * h) return;

    std::vector<uint32_t> temp(static_cast<size_t>(w) * h);
    int r = (max)(3, radius);
    for (int pass = 0; pass < 3; ++pass) {
        BoxBlurHorizontal(pixels.data(), temp.data(), w, h, r);
        BoxBlurVertical(temp.data(), pixels.data(), w, h, r);
    }

    float tintR = 22.0f, tintG = 24.0f, tintB = 28.0f;
    float tintOpacity = 0.13f;
    float lumOpacity = 0.13f;
    float satBoost = 1.18f;
    float noiseAmp = 2.0f;

    if (theme == ThemeMode::MprdBlur) {
        tintR = 22.0f; tintG = 23.0f; tintB = 26.0f;
        tintOpacity = 0.14f;
        lumOpacity = 0.13f;
        satBoost = 1.18f;
        noiseAmp = 1.8f;
    } else if (theme == ThemeMode::LiquidGlass) {
        tintR = 186.0f; tintG = 198.0f; tintB = 206.0f;
        tintOpacity = 0.14f;
        lumOpacity = 0.12f;
        satBoost = 1.22f;
        noiseAmp = 1.4f;
    } else if (theme == ThemeMode::MidnightAurora) {
        tintR = 20.0f; tintG = 22.0f; tintB = 42.0f;
        tintOpacity = 0.36f;
        lumOpacity = 0.32f;
        satBoost = 1.22f;
        noiseAmp = 1.5f;
    } else if (theme == ThemeMode::InBarBlur) {
        // Fixed Figma Uniform 50 Blur + #000000 at 15% opacity.
        tintR = 0.0f; tintG = 0.0f; tintB = 0.0f;
        tintOpacity = 0.15f;
        lumOpacity = 0.0f;
        satBoost = 1.0f;
        noiseAmp = 0.0f;
    }

    for (int y = 0; y < h; ++y) {
        uint32_t* row = pixels.data() + y * w;
        for (int x = 0; x < w; ++x) {
            uint32_t px = row[x];
            float rC = static_cast<float>((px >> 16) & 0xFF);
            float gC = static_cast<float>((px >> 8) & 0xFF);
            float bC = static_cast<float>(px & 0xFF);

            // Vibrancy
            float lum = 0.299f * rC + 0.587f * gC + 0.114f * bC;
            rC = (max)(0.0f, (min)(255.0f, lum + (rC - lum) * satBoost));
            gC = (max)(0.0f, (min)(255.0f, lum + (gC - lum) * satBoost));
            bC = (max)(0.0f, (min)(255.0f, lum + (bC - lum) * satBoost));

            // Luminosity blend
            float targetLum = (theme == ThemeMode::LiquidGlass) ? 142.0f : 30.0f;
            float blendedLum = lum * (1.0f - lumOpacity) + targetLum * lumOpacity;
            float lumDelta = blendedLum - lum;
            rC = (max)(0.0f, (min)(255.0f, rC + lumDelta * 0.65f));
            gC = (max)(0.0f, (min)(255.0f, gC + lumDelta * 0.65f));
            bC = (max)(0.0f, (min)(255.0f, bC + lumDelta * 0.65f));

            // Tint blend
            rC = rC * (1.0f - tintOpacity) + tintR * tintOpacity;
            gC = gC * (1.0f - tintOpacity) + tintG * tintOpacity;
            bC = bC * (1.0f - tintOpacity) + tintB * tintOpacity;

            // Micro-grain
            uint32_t hash = static_cast<uint32_t>(x * 374761393u + y * 668265263u);
            hash = (hash ^ (hash >> 13)) * 1274126177u;
            float grain = (static_cast<float>((hash >> 24) & 0xFF) / 127.5f - 1.0f) * noiseAmp;

            uint32_t outR = static_cast<uint32_t>((max)(0.0f, (min)(255.0f, rC + grain)));
            uint32_t outG = static_cast<uint32_t>((max)(0.0f, (min)(255.0f, gC + grain)));
            uint32_t outB = static_cast<uint32_t>((max)(0.0f, (min)(255.0f, bC + grain)));

            row[x] = 0xFF000000u | (outR << 16) | (outG << 8) | outB;
        }
    }
}

// Color & Vector Icons
Gdiplus::Color LerpColor(Gdiplus::Color a, Gdiplus::Color b, float t) {
    t = (max)(0.0f, (min)(1.0f, t));
    auto lerpB = [&](BYTE x, BYTE y) -> BYTE {
        return static_cast<BYTE>(x + (y - x) * t);
    };
    return Gdiplus::Color(
        lerpB(a.GetA(), b.GetA()),
        lerpB(a.GetR(), b.GetR()),
        lerpB(a.GetG(), b.GetG()),
        lerpB(a.GetB(), b.GetB()));
}

void AddRoundedRectPath(Gdiplus::GraphicsPath& path,
                        float x, float y, float w, float h,
                        float rTL, float rTR, float rBR, float rBL) {
    float maxR = (min)(w, h) * 0.5f;
    rTL = (min)(rTL, maxR);
    rTR = (min)(rTR, maxR);
    rBR = (min)(rBR, maxR);
    rBL = (min)(rBL, maxR);

    if (rTL > 0.0f) path.AddArc(x, y, rTL * 2.0f, rTL * 2.0f, 180.0f, 90.0f);
    else path.AddLine(x, y, x, y);

    if (rTR > 0.0f) path.AddArc(x + w - rTR * 2.0f, y, rTR * 2.0f, rTR * 2.0f, 270.0f, 90.0f);
    else path.AddLine(x + w, y, x + w, y);

    if (rBR > 0.0f) path.AddArc(x + w - rBR * 2.0f, y + h - rBR * 2.0f, rBR * 2.0f, rBR * 2.0f, 0.0f, 90.0f);
    else path.AddLine(x + w, y + h, x + w, y + h);

    if (rBL > 0.0f) path.AddArc(x, y + h - rBL * 2.0f, rBL * 2.0f, rBL * 2.0f, 90.0f, 90.0f);
    else path.AddLine(x, y + h, x, y + h);

    path.CloseFigure();
}

void AddUniformRoundRect(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float r) {
    AddRoundedRectPath(path, x, y, w, h, r, r, r, r);
}

void DrawFilledBoltIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float s = size * 0.5f;
    Gdiplus::PointF pts[6] = {
        {cx + s * 0.12f, cy - s * 0.95f},
        {cx - s * 0.68f, cy + s * 0.12f},
        {cx - s * 0.04f, cy + s * 0.12f},
        {cx - s * 0.18f, cy + s * 0.95f},
        {cx + s * 0.68f, cy - s * 0.14f},
        {cx + s * 0.04f, cy - s * 0.14f},
    };
    Gdiplus::SolidBrush brush(color);
    g.FillPolygon(&brush, pts, 6);
}

void DrawFilledShieldIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float s = size * 0.5f;
    Gdiplus::GraphicsPath path;
    path.StartFigure();
    path.AddLine(cx, cy - s * 0.95f, cx + s * 0.82f, cy - s * 0.60f);
    path.AddBezier(
        cx + s * 0.82f, cy - s * 0.60f,
        cx + s * 0.82f, cy + s * 0.30f,
        cx + s * 0.42f, cy + s * 0.78f,
        cx, cy + s * 0.98f);
    path.AddBezier(
        cx, cy + s * 0.98f,
        cx - s * 0.42f, cy + s * 0.78f,
        cx - s * 0.82f, cy + s * 0.30f,
        cx - s * 0.82f, cy - s * 0.60f);
    path.CloseFigure();

    Gdiplus::SolidBrush brush(color);
    g.FillPath(&brush, &path);
}

void DrawFilledTerminalIcon(Gdiplus::Graphics& g, float cx, float cy, float size,
                            Gdiplus::Color fgColor, Gdiplus::Color cutoutColor) {
    float w = size * 0.92f;
    float h = size * 0.76f;
    float x = cx - w * 0.5f;
    float y = cy - h * 0.5f;

    Gdiplus::GraphicsPath box;
    AddUniformRoundRect(box, x, y, w, h, size * 0.20f);
    Gdiplus::SolidBrush fgBrush(fgColor);
    g.FillPath(&fgBrush, &box);

    Gdiplus::Pen cutPen(cutoutColor, (max)(1.5f, size * 0.11f));
    cutPen.SetStartCap(Gdiplus::LineCapRound);
    cutPen.SetEndCap(Gdiplus::LineCapRound);
    cutPen.SetLineJoin(Gdiplus::LineJoinRound);

    Gdiplus::PointF chev[3] = {
        {x + w * 0.24f, y + h * 0.34f},
        {x + w * 0.44f, y + h * 0.50f},
        {x + w * 0.24f, y + h * 0.66f},
    };
    g.DrawLines(&cutPen, chev, 3);
    g.DrawLine(&cutPen, x + w * 0.54f, y + h * 0.66f, x + w * 0.76f, y + h * 0.66f);
}

void DrawFilledFolderIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float w = size;
    float h = size * 0.78f;
    float x = cx - w * 0.5f;
    float y = cy - h * 0.5f;

    Gdiplus::GraphicsPath path;
    AddRoundedRectPath(path, x, y, w * 0.44f, h * 0.30f, size * 0.12f, size * 0.12f, 0.0f, 0.0f);
    Gdiplus::SolidBrush brush(color);
    g.FillPath(&brush, &path);

    Gdiplus::GraphicsPath body;
    AddRoundedRectPath(body, x, y + h * 0.18f, w, h * 0.82f,
                       size * 0.08f, size * 0.14f, size * 0.16f, size * 0.16f);
    g.FillPath(&brush, &body);
}

void DrawFilledPlayIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float r = size * 0.48f;
    Gdiplus::PointF pts[3] = {
        {cx - r * 0.58f, cy - r * 0.84f},
        {cx + r * 0.90f, cy},
        {cx - r * 0.58f, cy + r * 0.84f},
    };
    Gdiplus::SolidBrush brush(color);
    Gdiplus::Pen roundPen(color, (max)(1.3f, size * 0.14f));
    roundPen.SetLineJoin(Gdiplus::LineJoinRound);
    g.FillPolygon(&brush, pts, 3);
    g.DrawPolygon(&roundPen, pts, 3);
}

void DrawRightArrowIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float half = size * 0.46f;
    Gdiplus::Pen pen(color, (max)(1.75f, size * 0.14f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);

    g.DrawLine(&pen, cx - half, cy, cx + half * 0.86f, cy);
    Gdiplus::PointF head[3] = {
        {cx + half * 0.14f, cy - half * 0.68f},
        {cx + half * 0.90f, cy},
        {cx + half * 0.14f, cy + half * 0.68f},
    };
    g.DrawLines(&pen, head, 3);
}

void DrawOutlineSearchIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float r = size * 0.34f;
    float gx = cx - size * 0.08f;
    float gy = cy - size * 0.08f;
    Gdiplus::Pen pen(color, (max)(1.4f, size * 0.085f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    g.DrawEllipse(&pen, gx - r, gy - r, r * 2.0f, r * 2.0f);
    g.DrawLine(&pen, gx + r * 0.72f, gy + r * 0.72f, cx + size * 0.44f, cy + size * 0.44f);
}

void DrawOutlineFolderIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float w = size;
    float h = size * 0.78f;
    float x = cx - w * 0.5f;
    float y = cy - h * 0.5f;
    Gdiplus::Pen pen(color, (max)(1.3f, size * 0.08f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);

    Gdiplus::GraphicsPath p;
    p.StartFigure();
    p.AddLine(x + w * 0.08f, y, x + w * 0.38f, y);
    p.AddLine(x + w * 0.48f, y + h * 0.20f, x + w * 0.92f, y + h * 0.20f);
    p.AddArc(x + w - w * 0.16f, y + h * 0.20f, w * 0.16f, h * 0.20f, 270.0f, 90.0f);
    p.AddArc(x + w - w * 0.16f, y + h - h * 0.20f, w * 0.16f, h * 0.20f, 0.0f, 90.0f);
    p.AddArc(x, y + h - h * 0.20f, w * 0.16f, h * 0.20f, 90.0f, 90.0f);
    p.AddArc(x, y, w * 0.16f, h * 0.20f, 180.0f, 90.0f);
    p.CloseFigure();
    g.DrawPath(&pen, &p);
    g.DrawLine(&pen, x + w * 0.38f, y + h * 0.62f, x + w * 0.62f, y + h * 0.62f);
}

void DrawCircleChevronRightIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float r = size * 0.46f;
    Gdiplus::Pen pen(color, (max)(1.35f, size * 0.08f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);

    g.DrawEllipse(&pen, cx - r, cy - r, r * 2.0f, r * 2.0f);
    Gdiplus::PointF chev[3] = {
        {cx - r * 0.16f, cy - r * 0.36f},
        {cx + r * 0.24f, cy},
        {cx - r * 0.16f, cy + r * 0.36f},
    };
    g.DrawLines(&pen, chev, 3);
}

void DrawReturnSubArrowIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float s = size * 0.44f;
    Gdiplus::Pen pen(color, (max)(1.3f, size * 0.095f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);

    Gdiplus::PointF stem[3] = {
        {cx - s * 0.75f, cy - s * 0.72f},
        {cx - s * 0.75f, cy + s * 0.28f},
        {cx + s * 0.78f, cy + s * 0.28f},
    };
    g.DrawLines(&pen, stem, 3);
    Gdiplus::PointF head[3] = {
        {cx + s * 0.28f, cy - s * 0.18f},
        {cx + s * 0.80f, cy + s * 0.28f},
        {cx + s * 0.28f, cy + s * 0.74f},
    };
    g.DrawLines(&pen, head, 3);
}

void DrawFilledClockIcon(Gdiplus::Graphics& g, float cx, float cy, float size,
                         Gdiplus::Color fgColor, Gdiplus::Color handColor) {
    float r = size * 0.48f;
    Gdiplus::SolidBrush brush(fgColor);
    g.FillEllipse(&brush, cx - r, cy - r, r * 2.0f, r * 2.0f);

    Gdiplus::Pen handPen(handColor, (max)(1.25f, size * 0.11f));
    handPen.SetStartCap(Gdiplus::LineCapRound);
    handPen.SetEndCap(Gdiplus::LineCapRound);
    g.DrawLine(&handPen, cx, cy, cx, cy - r * 0.52f);
    g.DrawLine(&handPen, cx, cy, cx + r * 0.42f, cy + r * 0.22f);
}

void DrawFilledGlobeIcon(Gdiplus::Graphics& g, float cx, float cy, float size,
                         Gdiplus::Color fgColor, Gdiplus::Color lineColor) {
    float r = size * 0.48f;
    Gdiplus::SolidBrush brush(fgColor);
    g.FillEllipse(&brush, cx - r, cy - r, r * 2.0f, r * 2.0f);

    Gdiplus::Pen linePen(lineColor, (max)(1.05f, size * 0.09f));
    g.DrawEllipse(&linePen, cx - r * 0.48f, cy - r, r * 0.96f, r * 2.0f);
    g.DrawLine(&linePen, cx - r, cy, cx + r, cy);
}

void DrawFilledAlertIcon(Gdiplus::Graphics& g, float cx, float cy, float size,
                         Gdiplus::Color bgColor, Gdiplus::Color markColor) {
    float r = size * 0.48f;
    Gdiplus::SolidBrush brush(bgColor);
    g.FillEllipse(&brush, cx - r, cy - r, r * 2.0f, r * 2.0f);

    Gdiplus::Pen pen(markColor, (max)(1.35f, size * 0.14f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    g.DrawLine(&pen, cx, cy - r * 0.45f, cx, cy + r * 0.08f);

    Gdiplus::SolidBrush dotBrush(markColor);
    float dr = (max)(0.9f, size * 0.09f);
    g.FillEllipse(&dotBrush, cx - dr, cy + r * 0.36f - dr, dr * 2.0f, dr * 2.0f);
}

void DrawMinimalCloseIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float half = size * 0.45f;
    Gdiplus::Pen pen(color, (max)(1.45f, size * 0.15f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    g.DrawLine(&pen, cx - half, cy - half, cx + half, cy + half);
    g.DrawLine(&pen, cx + half, cy - half, cx - half, cy + half);
}

void DrawUpRightArrowIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float h = size * 0.44f;
    Gdiplus::Pen pen(color, (max)(1.35f, size * 0.095f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    g.DrawLine(&pen, cx - h, cy + h, cx + h, cy - h);
    Gdiplus::PointF head[3] = {
        {cx - h * 0.15f, cy - h},
        {cx + h, cy - h},
        {cx + h, cy + h * 0.15f},
    };
    g.DrawLines(&pen, head, 3);
}

void DrawSimpleChevronRightIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float h = size * 0.40f;
    Gdiplus::Pen pen(color, (max)(1.3f, size * 0.13f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    Gdiplus::PointF chev[3] = {
        {cx - h * 0.42f, cy - h},
        {cx + h * 0.48f, cy},
        {cx - h * 0.42f, cy + h},
    };
    g.DrawLines(&pen, chev, 3);
}

void DrawAsteriskIcon(Gdiplus::Graphics& g, float cx, float cy, float size, Gdiplus::Color color) {
    float r = size * 0.44f;
    Gdiplus::Pen pen(color, (max)(1.15f, size * 0.10f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    for (int i = 0; i < 4; ++i) {
        float ang = static_cast<float>(i) * 0.78539816f;
        float dx = std::cos(ang) * r;
        float dy = std::sin(ang) * r;
        g.DrawLine(&pen, cx - dx, cy - dy, cx + dx, cy + dy);
    }
}

void DrawCornerBrackets(Gdiplus::Graphics& g, float x, float y, float size, float radius,
                        float strokeW, Gdiplus::Color color) {
    Gdiplus::Pen pen(color, strokeW);
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    float d = radius * 2.0f;
    g.DrawArc(&pen, x, y, d, d, 180.0f, 90.0f);
    g.DrawArc(&pen, x + size - d, y, d, d, 270.0f, 90.0f);
    g.DrawArc(&pen, x + size - d, y + size - d, d, d, 0.0f, 90.0f);
    g.DrawArc(&pen, x, y + size - d, d, d, 90.0f, 90.0f);
}

// Liquid Glass Optical Bezel Helper
void DrawLiquidGlassOverlay(Gdiplus::Graphics& g,
                            const Gdiplus::GraphicsPath& outerPath,
                            const Gdiplus::RectF& bounds,
                            float radius,
                            float opacityMult,
                            float hoverBoost,
                            float scale) {
    Gdiplus::PointF ptTop(bounds.X, bounds.Y - 1.0f);
    Gdiplus::PointF ptBot(bounds.X, bounds.GetBottom() + 1.0f);

    // Convex internal caustics + milky bottom light bounce
    Gdiplus::Color bodyCols[5] = {
        Gdiplus::Color(static_cast<BYTE>((min)(255.0f, (66.0f + 32.0f * hoverBoost) * opacityMult)), 255, 255, 255),
        Gdiplus::Color(static_cast<BYTE>((min)(255.0f, (14.0f + 18.0f * hoverBoost) * opacityMult)), 255, 255, 255),
        Gdiplus::Color(static_cast<BYTE>(14.0f * opacityMult), 16, 26, 32),
        Gdiplus::Color(static_cast<BYTE>((min)(255.0f, (24.0f + 20.0f * hoverBoost) * opacityMult)), 255, 255, 255),
        Gdiplus::Color(static_cast<BYTE>((min)(255.0f, (118.0f + 38.0f * hoverBoost) * opacityMult)), 255, 255, 255),
    };
    Gdiplus::REAL bodyPos[5] = {0.0f, 0.16f, 0.52f, 0.80f, 1.0f};
    Gdiplus::LinearGradientBrush bodyGrad(ptTop, ptBot, bodyCols[0], bodyCols[4]);
    bodyGrad.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
    bodyGrad.SetInterpolationColors(bodyCols, bodyPos, 5);
    g.FillPath(&bodyGrad, &outerPath);

    // Inner glass thickness glow
    float inset = 1.6f * scale;
    if (bounds.Width > inset * 4.0f && bounds.Height > inset * 4.0f) {
        Gdiplus::GraphicsPath innerPath;
        AddUniformRoundRect(innerPath,
                            bounds.X + inset, bounds.Y + inset,
                            bounds.Width - inset * 2.0f, bounds.Height - inset * 2.0f,
                            (max)(2.0f, radius - inset));
        Gdiplus::Color inCols[3] = {
            Gdiplus::Color(static_cast<BYTE>(64.0f * opacityMult), 255, 255, 255),
            Gdiplus::Color(static_cast<BYTE>(6.0f * opacityMult), 255, 255, 255),
            Gdiplus::Color(static_cast<BYTE>(96.0f * opacityMult), 255, 255, 255),
        };
        Gdiplus::REAL inPos[3] = {0.0f, 0.48f, 1.0f};
        Gdiplus::LinearGradientBrush inGrad(ptTop, ptBot, inCols[0], inCols[2]);
        inGrad.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
        inGrad.SetInterpolationColors(inCols, inPos, 3);
        Gdiplus::Pen inPen(&inGrad, 2.2f * scale);
        g.DrawPath(&inPen, &innerPath);
    }

    // Outer dark refractive edge (inset inside clip for clean anti-aliasing)
    float rimInset = 0.65f * scale;
    Gdiplus::GraphicsPath rimPath;
    AddUniformRoundRect(rimPath,
                        bounds.X + rimInset, bounds.Y + rimInset,
                        (max)(2.0f, bounds.Width - rimInset * 2.0f),
                        (max)(2.0f, bounds.Height - rimInset * 2.0f),
                        (max)(1.0f, radius - rimInset));

    Gdiplus::Pen darkEdge(Gdiplus::Color(static_cast<BYTE>(78.0f * opacityMult), 0, 0, 0), 1.4f * scale);
    darkEdge.SetLineJoin(Gdiplus::LineJoinRound);
    g.DrawPath(&darkEdge, &rimPath);

    // Bright specular top & bottom crystal rim
    Gdiplus::Color rimCols[3] = {
        Gdiplus::Color(static_cast<BYTE>((min)(255.0f, (232.0f + 23.0f * hoverBoost) * opacityMult)), 255, 255, 255),
        Gdiplus::Color(static_cast<BYTE>(34.0f * opacityMult), 255, 255, 255),
        Gdiplus::Color(static_cast<BYTE>((min)(255.0f, (242.0f + 13.0f * hoverBoost) * opacityMult)), 255, 255, 255),
    };
    Gdiplus::REAL rimPos[3] = {0.0f, 0.50f, 1.0f};
    Gdiplus::LinearGradientBrush rimGrad(ptTop, ptBot, rimCols[0], rimCols[2]);
    rimGrad.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
    rimGrad.SetInterpolationColors(rimCols, rimPos, 3);
    Gdiplus::Pen rimPen(&rimGrad, 1.2f * scale);
    rimPen.SetLineJoin(Gdiplus::LineJoinRound);
    g.DrawPath(&rimPen, &rimPath);
}

// Smooth 1x white luminous lighting sweep around a rounded-rect border
Gdiplus::PointF SampleRoundRectPerimeter(const Gdiplus::RectF& rc, float r, float u) {
    const float kPi = 3.14159265358979323846f;
    r = (max)(0.5f, (min)(r, (min)(rc.Width, rc.Height) * 0.5f));
    float topLen = (max)(0.0f, rc.Width - 2.0f * r);
    float sideLen = (max)(0.0f, rc.Height - 2.0f * r);
    float arcLen = 0.5f * kPi * r;
    float total = 2.0f * topLen + 2.0f * sideLen + 4.0f * arcLen;
    if (total <= 0.001f) return Gdiplus::PointF(rc.X, rc.Y);

    u = u - std::floor(u);
    float d = u * total;

    if (d < topLen) {
        return Gdiplus::PointF(rc.X + r + d, rc.Y);
    }
    d -= topLen;
    if (d < arcLen) {
        float ang = -0.5f * kPi + (d / arcLen) * (0.5f * kPi);
        return Gdiplus::PointF(rc.GetRight() - r + std::cos(ang) * r, rc.Y + r + std::sin(ang) * r);
    }
    d -= arcLen;
    if (d < sideLen) {
        return Gdiplus::PointF(rc.GetRight(), rc.Y + r + d);
    }
    d -= sideLen;
    if (d < arcLen) {
        float ang = (d / arcLen) * (0.5f * kPi);
        return Gdiplus::PointF(rc.GetRight() - r + std::cos(ang) * r, rc.GetBottom() - r + std::sin(ang) * r);
    }
    d -= arcLen;
    if (d < topLen) {
        return Gdiplus::PointF(rc.GetRight() - r - d, rc.GetBottom());
    }
    d -= topLen;
    if (d < arcLen) {
        float ang = 0.5f * kPi + (d / arcLen) * (0.5f * kPi);
        return Gdiplus::PointF(rc.X + r + std::cos(ang) * r, rc.GetBottom() - r + std::sin(ang) * r);
    }
    d -= arcLen;
    if (d < sideLen) {
        return Gdiplus::PointF(rc.X, rc.GetBottom() - r - d);
    }
    d -= sideLen;
    float ang = kPi + (d / (max)(0.001f, arcLen)) * (0.5f * kPi);
    return Gdiplus::PointF(rc.X + r + std::cos(ang) * r, rc.Y + r + std::sin(ang) * r);
}

void DrawWhiteLightingBorderSweep(Gdiplus::Graphics& g,
                                  const Gdiplus::RectF& bounds,
                                  float radius,
                                  float progress,
                                  float scale) {
    if (progress <= 0.0f || progress >= 1.0f) return;
    float fadeIn = (min)(1.0f, progress / 0.12f);
    float fadeOut = (min)(1.0f, (1.0f - progress) / 0.16f);
    float env = fadeIn * fadeOut;
    if (env <= 0.01f) return;

    float inset = 0.7f * scale;
    Gdiplus::RectF rc(bounds.X + inset, bounds.Y + inset,
                      (max)(2.0f, bounds.Width - inset * 2.0f),
                      (max)(2.0f, bounds.Height - inset * 2.0f));
    float r = (max)(1.0f, radius - inset);

    const int segs = 36;
    const float trailLen = 0.30f;
    for (int i = 0; i < segs; ++i) {
        float f0 = static_cast<float>(i) / segs;
        float f1 = static_cast<float>(i + 1) / segs;
        float u0 = progress - trailLen * (1.0f - f0);
        float u1 = progress - trailLen * (1.0f - f1);
        Gdiplus::PointF p0 = SampleRoundRectPerimeter(rc, r, u0);
        Gdiplus::PointF p1 = SampleRoundRectPerimeter(rc, r, u1);

        float headIntensity = std::pow(f1, 1.6f) * env;
        BYTE aOuter = static_cast<BYTE>((min)(255.0f, 68.0f * headIntensity));
        BYTE aMid = static_cast<BYTE>((min)(255.0f, 165.0f * headIntensity));
        BYTE aCore = static_cast<BYTE>((min)(255.0f, 255.0f * headIntensity));

        Gdiplus::Pen penOuter(Gdiplus::Color(aOuter, 255, 255, 255), 4.8f * scale);
        penOuter.SetStartCap(Gdiplus::LineCapRound);
        penOuter.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&penOuter, p0, p1);

        Gdiplus::Pen penMid(Gdiplus::Color(aMid, 255, 255, 255), 2.3f * scale);
        penMid.SetStartCap(Gdiplus::LineCapRound);
        penMid.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&penMid, p0, p1);

        Gdiplus::Pen penCore(Gdiplus::Color(aCore, 255, 255, 255), 1.25f * scale);
        penCore.SetStartCap(Gdiplus::LineCapRound);
        penCore.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&penCore, p0, p1);
    }
}

HICON CreateTaskbarAppIcon() {
    Gdiplus::Bitmap bmp(32, 32, PixelFormat32bppARGB);
    Gdiplus::Graphics g(&bmp);
    g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));

    Gdiplus::GraphicsPath bg;
    AddUniformRoundRect(bg, 2.0f, 2.0f, 28.0f, 28.0f, 8.0f);
    Gdiplus::LinearGradientBrush fill(
        Gdiplus::PointF(2.0f, 1.0f), Gdiplus::PointF(2.0f, 31.0f),
        Gdiplus::Color(255, 30, 34, 42), Gdiplus::Color(255, 18, 20, 26));
    fill.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
    g.FillPath(&fill, &bg);

    Gdiplus::Pen rim(Gdiplus::Color(170, 56, 189, 248), 1.4f);
    g.DrawPath(&rim, &bg);

    DrawFilledTerminalIcon(g, 16.0f, 16.0f, 16.0f,
                           Gdiplus::Color(255, 56, 189, 248),
                           Gdiplus::Color(255, 18, 24, 34));

    HICON hIcon = nullptr;
    bmp.GetHICON(&hIcon);
    return hIcon;
}

template <typename T>
void SafeRelease(T*& ptr) {
    if (ptr) {
        ptr->Release();
        ptr = nullptr;
    }
}

// Run Dialog Window
constexpr UINT_PTR kTimerCaret = 1;
constexpr UINT_PTR kTimerAnim = 2;
constexpr UINT_PTR kTimerErrorClear = 3;
constexpr UINT kMsgExecuteNow = WM_APP + 101;
constexpr UINT kMsgAppsReady = WM_APP + 102;
constexpr wchar_t kWindowClassName[] = L"WindhawkMPRDPillRunDialogWnd";

class ModernRunDialog {
public:
    ModernRunDialog(const std::wstring& workingDir, const ModSettings& settings)
        : m_workingDir(workingDir), m_settings(settings) {
        m_processElevated = IsProcessElevated();
        if (m_processElevated) {
            m_adminMode = true;
            m_adminMorphAnim = 1.0f;
        }
        m_history = LoadCombinedHistory();
        {
            std::lock_guard<std::mutex> lk(g_appCacheMutex);
            m_installedApps = g_cachedApps;
            ULONGLONG now = GetTickCount64();
            m_needsAppScan = g_cachedApps.empty() || (now - g_cachedAppsTick >= kAppCacheTtlMs);
        }
        RebuildSuggestions();
    }

    ~ModernRunDialog() {
        UnregisterTaskbarTab();
        CleanupDirect2D();
        FreeBackbuffer();
        if (m_taskbarIcon) {
            DestroyIcon(m_taskbarIcon);
            m_taskbarIcon = nullptr;
        }
    }

    void RunModal() {
        HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        bool didInitCo = SUCCEEDED(hrCo);

        Gdiplus::GdiplusStartupInput gdiInput;
        ULONG_PTR gdiToken = 0;
        if (Gdiplus::GdiplusStartup(&gdiToken, &gdiInput, nullptr) != Gdiplus::Ok) {
            if (didInitCo) CoUninitialize();
            return;
        }

        HMODULE hMod = GetModModule();
        if (m_settings.showOnTaskbar) {
            m_taskbarIcon = CreateTaskbarAppIcon();
        }
        RegisterWindowClass(hMod, m_taskbarIcon);
        ComputeMonitorAndScale();
        InitDirect2DAndFonts();
        ComputeLayoutMetrics();
        CaptureMonitorSnapshotIfNeeded();
        UpdateBlurForWindowPos(m_winX, m_winY);

        if (g_modUnloading.load()) {
            CleanupDirect2D();
            UnregisterClassW(kWindowClassName, hMod);
            Gdiplus::GdiplusShutdown(gdiToken);
            if (didInitCo) CoUninitialize();
            return;
        }

        DWORD style = WS_POPUP;
        DWORD exStyle = WS_EX_LAYERED | WS_EX_TOPMOST;
        if (m_settings.showOnTaskbar) {
            style |= WS_SYSMENU | WS_MINIMIZEBOX;
            exStyle |= WS_EX_APPWINDOW;
        } else {
            exStyle |= WS_EX_TOOLWINDOW;
        }

        m_hwnd = CreateWindowExW(
            exStyle,
            kWindowClassName,
            L"MPRD - Modern Pill Run Dialog",
            style,
            m_winX,
            m_winY,
            m_canvasW,
            m_canvasH,
            nullptr,
            nullptr,
            hMod,
            this);

        if (!m_hwnd) {
            CleanupDirect2D();
            UnregisterClassW(kWindowClassName, hMod);
            Gdiplus::GdiplusShutdown(gdiToken);
            if (didInitCo) CoUninitialize();
            return;
        }

        if (m_settings.showOnTaskbar) {
            if (m_taskbarIcon) {
                SendMessageW(m_hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(m_taskbarIcon));
                SendMessageW(m_hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(m_taskbarIcon));
            }
            ApplyIndependentTaskbarAppId(true);
        }

        g_activeDialogHwnd.store(m_hwnd);

        m_lastAnimTick = GetTickCount64();
        if (m_settings.enableAnimation) {
            m_animState = AnimState::Opening;
            m_openProgress = 0.0f;
            m_animStartTick = m_lastAnimTick;
        } else {
            m_animState = AnimState::Idle;
            m_openProgress = 1.0f;
        }

        RenderAndPresent();
        ShowWindow(m_hwnd, SW_SHOW);

        if (m_settings.showOnTaskbar) {
            RegisterTaskbarTab();
        }

        ForceForeground();

        SetTimer(m_hwnd, kTimerCaret, 530, nullptr);
        if (m_settings.enableAnimation) {
            StartAnimTimer();
        }

        // Refresh installed apps & Steam libraries asynchronously so dialog opens instantaneously
        if (m_needsAppScan && !g_modUnloading.load()) {
            m_appScanCancel.store(false);
            m_appScanThread = CreateThread(nullptr, 0, AppScanThreadProc, this, 0, nullptr);
        }

        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        m_appScanCancel.store(true);
        if (m_appScanThread) {
            WaitForSingleObject(m_appScanThread, INFINITE);
            CloseHandle(m_appScanThread);
            m_appScanThread = nullptr;
        }

        UnregisterTaskbarTab();
        g_activeDialogHwnd.store(nullptr);
        CleanupDirect2D();
        UnregisterClassW(kWindowClassName, hMod);
        Gdiplus::GdiplusShutdown(gdiToken);
        if (didInitCo) CoUninitialize();
    }

private:
    enum class HoverTarget {
        None,
        StatusTab,
        LeftBadge,
        BrowseBtn,
        RunBtn,
        CloseBtn,
        InputArea,
        DropdownItem,
        HistoryChip,
        HistoryChipClose,
        RowOpenLocation,
        RowRunChevron,
    };

    enum class AnimState {
        Opening,
        Idle,
        Executing,
        LaunchPending,
        Launching,
        Closing,
    };

    HWND m_hwnd = nullptr;
    HICON m_taskbarIcon = nullptr;
    ITaskbarList* m_taskbarList = nullptr;
    std::wstring m_workingDir;
    ModSettings m_settings;

    ID2D1Factory* m_d2dFactory = nullptr;
    ID2D1DCRenderTarget* m_d2dTarget = nullptr;
    IDWriteFactory* m_dwriteFactory = nullptr;
    IDWriteTextFormat* m_fmtInput = nullptr;
    IDWriteTextFormat* m_fmtTab = nullptr;
    IDWriteTextFormat* m_fmtButton = nullptr;
    IDWriteTextFormat* m_fmtRow = nullptr;
    IDWriteTextFormat* m_fmtBadge = nullptr;
    IDWriteTextFormat* m_fmtChip = nullptr;
    IDWriteTextFormat* m_fmtRowBtn = nullptr;
    std::wstring m_resolvedFontName = L"Segoe UI";

    RECT m_monRect = {};
    std::vector<uint32_t> m_monPixels;
    int m_monW = 0;
    int m_monH = 0;

    std::vector<uint32_t> m_blurredPixels;
    int m_blurW = 0;
    int m_blurH = 0;
    int m_lastBlurX = -999999;
    int m_lastBlurY = -999999;

    float m_scale = 1.0f;
    float m_hRatio = 1.0f;
    int m_winX = 0;
    int m_winY = 0;
    int m_canvasW = 0;
    int m_canvasH = 0;
    bool m_dropUpward = false;

    float m_padX = 26.0f;
    float m_padTop = 18.0f;
    float m_padBottom = 26.0f;
    float m_tabH = 26.0f;
    float m_pillH = 64.0f;
    float m_pillW = 520.0f;
    float m_dropGap = 8.0f;
    float m_dropRowH = 38.0f;
    float m_dropPadY = 8.0f;
    float m_maxDropReserve = 0.0f;

    Gdiplus::RectF m_tabRect;
    Gdiplus::RectF m_pillRect;
    Gdiplus::RectF m_badgeRect;
    Gdiplus::RectF m_inputRect;
    Gdiplus::RectF m_browseRect;
    Gdiplus::RectF m_runBtnRect;
    Gdiplus::RectF m_closeRect;
    Gdiplus::RectF m_dropdownRect;
    Gdiplus::RectF m_chipsStripRect;
    struct HistoryChipLayout {
        std::wstring command;
        std::wstring label;
        Gdiplus::RectF rect;
        Gdiplus::RectF closeRect;
    };
    std::vector<HistoryChipLayout> m_historyChips;
    float m_chipScrollX = 0.0f;
    float m_chipsTotalW = 0.0f;
    float m_chipsH = 0.0f;
    float m_chipsGap = 6.0f;
    int m_hoverChipIdx = -1;
    Gdiplus::RectF m_rowOpenLocRects[5];
    Gdiplus::RectF m_rowRunChevRects[5];

    std::wstring m_text;
    size_t m_caret = 0;
    size_t m_selAnchor = 0;
    float m_scrollX = 0.0f;
    bool m_caretVisible = true;
    bool m_isSelectingText = false;
    bool m_isDraggingWindow = false;
    POINT m_dragStartCursor = {};
    POINT m_dragStartWin = {};

    bool m_adminMode = false;
    bool m_processElevated = false;
    bool m_needsAppScan = false;
    HANDLE m_appScanThread = nullptr;
    std::atomic<bool> m_appScanCancel{false};
    std::mutex m_appScanMutex;
    std::wstring m_errorMsg;
    bool m_dropdownOpen = false;
    int m_selectedSuggestion = -1;
    int m_hoverSuggestion = -1;
    HoverTarget m_hover = HoverTarget::None;
    bool m_mouseTracked = false;
    bool m_browseDialogOpen = false;

    std::vector<std::wstring> m_history;
    std::vector<InstalledAppEntry> m_installedApps;
    std::vector<SuggestionItem> m_suggestions;
    std::wstring m_ghostSuffix;

    AnimState m_animState = AnimState::Idle;
    float m_openProgress = 1.0f;
    float m_dropProgress = 0.0f;
    float m_typePulse = 0.0f;
    float m_execProgress = 0.0f;

    float m_hoverTabAnim = 0.0f;
    float m_hoverBadgeAnim = 0.0f;
    float m_adminMorphAnim = 0.0f;
    float m_hoverBrowseAnim = 0.0f;
    float m_hoverRunAnim = 0.0f;
    float m_hoverCloseAnim = 0.0f;
    float m_hoverDropAnim[5] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

    bool m_hasTriggeredExec = false;
    bool m_execForceAdmin = false;
    bool m_webBorderSweep = false;
    std::wstring m_pendingCommand;
    ULONGLONG m_animStartTick = 0;
    ULONGLONG m_lastAnimTick = 0;
    bool m_animTimerActive = false;

    HDC m_memDC = nullptr;
    HBITMAP m_dibBmp = nullptr;
    HGDIOBJ m_oldBmp = nullptr;
    void* m_dibBits = nullptr;
    int m_dibW = 0;
    int m_dibH = 0;

    bool IsCompact() const { return m_settings.theme == ThemeMode::M11Compact; }
    bool IsSurface() const { return m_settings.theme == ThemeMode::Surface; }
    bool IsInBar() const { return m_settings.theme == ThemeMode::InBarSolid || m_settings.theme == ThemeMode::InBarBlur; }
    bool IsInBarBlur() const { return m_settings.theme == ThemeMode::InBarBlur; }
    bool IsLiquidGlass() const { return m_settings.theme == ThemeMode::LiquidGlass; }
    bool UsesBlurBackdrop() const {
        return m_settings.theme == ThemeMode::MprdBlur ||
               m_settings.theme == ThemeMode::LiquidGlass ||
               m_settings.theme == ThemeMode::MidnightAurora ||
               m_settings.theme == ThemeMode::InBarBlur;
    }
    bool ShowsStatusTab() const {
        return m_settings.showStatusTab && !IsCompact() && !IsInBar() && !IsSurface();
    }

    float GetWindowCornerRadius(float refHeight) const {
        float pct = static_cast<float>((max)(10, (min)(50, m_settings.roundedWindow))) / 100.0f;
        return refHeight * pct;
    }

    static HMODULE GetModModule() {
        HMODULE hMod = nullptr;
        GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&StaticWndProc),
            &hMod);
        return hMod ? hMod : GetModuleHandleW(nullptr);
    }

    static void RegisterWindowClass(HMODULE hMod, HICON hIcon) {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
        wc.lpfnWndProc = StaticWndProc;
        wc.hInstance = hMod;
        wc.hIcon = hIcon;
        wc.hIconSm = hIcon;
        wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
        wc.lpszClassName = kWindowClassName;
        RegisterClassExW(&wc);
    }

    // Assigns an independent AppUserModelID so Windows 11 shows MPRD as its own taskbar icon
    void ApplyIndependentTaskbarAppId(bool enable) {
        if (!m_hwnd || !IsWindow(m_hwnd)) return;
        HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
        if (!hShell32) return;

        using SHGetPropertyStoreForWindowFn = HRESULT(WINAPI*)(HWND, REFIID, void**);
        auto fn = reinterpret_cast<SHGetPropertyStoreForWindowFn>(
            GetProcAddress(hShell32, "SHGetPropertyStoreForWindow"));
        if (!fn) return;

        IPropertyStore* pps = nullptr;
        if (FAILED(fn(m_hwnd, IID_IPropertyStore, reinterpret_cast<void**>(&pps))) || !pps) {
            return;
        }

        // PKEY_AppUserModel_ID & PKEY_AppUserModel_PreventPinning
        constexpr GUID kAppUserModelFmtId = {
            0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}};
        const PROPERTYKEY pkeyId = {kAppUserModelFmtId, 5};
        const PROPERTYKEY pkeyPreventPin = {kAppUserModelFmtId, 9};

        if (enable) {
            PROPVARIANT pvId;
            PropVariantInit(&pvId);
            if (SUCCEEDED(SHStrDupW(L"Windhawk.ModernPillRunDialog", &pvId.pwszVal))) {
                pvId.vt = VT_LPWSTR;
                pps->SetValue(pkeyId, pvId);
                PropVariantClear(&pvId);
            }

            PROPVARIANT pvPin;
            PropVariantInit(&pvPin);
            pvPin.vt = VT_BOOL;
            pvPin.boolVal = VARIANT_TRUE;
            pps->SetValue(pkeyPreventPin, pvPin);
        } else {
            PROPVARIANT pvEmpty;
            PropVariantInit(&pvEmpty);
            pps->SetValue(pkeyId, pvEmpty);
            pps->SetValue(pkeyPreventPin, pvEmpty);
        }

        pps->Commit();
        pps->Release();
    }

    void RegisterTaskbarTab() {
        if (!m_hwnd || m_taskbarList) return;
        if (SUCCEEDED(CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER,
                                       IID_ITaskbarList, reinterpret_cast<void**>(&m_taskbarList))) &&
            m_taskbarList) {
            if (SUCCEEDED(m_taskbarList->HrInit())) {
                m_taskbarList->AddTab(m_hwnd);
                m_taskbarList->ActivateTab(m_hwnd);
            }
        }
    }

    void UnregisterTaskbarTab() {
        if (m_hwnd && m_settings.showOnTaskbar) {
            ApplyIndependentTaskbarAppId(false);
        }
        if (m_taskbarList) {
            if (m_hwnd) {
                m_taskbarList->DeleteTab(m_hwnd);
            }
            SafeRelease(m_taskbarList);
        }
    }

    // Direct2D & DirectWrite
    void InitDirect2DAndFonts() {
        CleanupDirect2D();

        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &m_d2dFactory))) {
            return;
        }
        if (FAILED(DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED,
                __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown**>(&m_dwriteFactory)))) {
            return;
        }

        m_resolvedFontName = L"Segoe UI";
        IDWriteFontCollection* sysFonts = nullptr;
        if (SUCCEEDED(m_dwriteFactory->GetSystemFontCollection(&sysFonts)) && sysFonts) {
            std::vector<std::wstring> candidates;
            if (!m_settings.customFont.empty()) {
                candidates.push_back(m_settings.customFont);
            }
            candidates.push_back(L"Google Sans");
            candidates.push_back(L"Google Sans Text");
            candidates.push_back(L"Product Sans");
            candidates.push_back(L"Segoe UI Variable Text");
            candidates.push_back(L"Segoe UI");

            for (const auto& name : candidates) {
                UINT32 index = 0;
                BOOL exists = FALSE;
                if (SUCCEEDED(sysFonts->FindFamilyName(name.c_str(), &index, &exists)) && exists) {
                    m_resolvedFontName = name;
                    break;
                }
            }
            sysFonts->Release();
        }

        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f,
            D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE,
            D2D1_FEATURE_LEVEL_DEFAULT);
        m_d2dFactory->CreateDCRenderTarget(&props, &m_d2dTarget);
        if (m_d2dTarget) {
            m_d2dTarget->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        }

        float fontScale = m_scale * (max)(0.84f, (min)(1.20f, 0.55f + 0.45f * m_hRatio));

        auto makeFormat = [&](float pxSize, DWRITE_FONT_WEIGHT weight,
                              DWRITE_TEXT_ALIGNMENT hAlign,
                              DWRITE_PARAGRAPH_ALIGNMENT vAlign,
                              bool ellipsis) -> IDWriteTextFormat* {
            IDWriteTextFormat* fmt = nullptr;
            if (SUCCEEDED(m_dwriteFactory->CreateTextFormat(
                    m_resolvedFontName.c_str(),
                    nullptr,
                    weight,
                    DWRITE_FONT_STYLE_NORMAL,
                    DWRITE_FONT_STRETCH_NORMAL,
                    pxSize * fontScale,
                    L"",
                    &fmt)) && fmt) {
                fmt->SetTextAlignment(hAlign);
                fmt->SetParagraphAlignment(vAlign);
                fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                if (ellipsis) {
                    IDWriteInlineObject* trimSign = nullptr;
                    if (SUCCEEDED(m_dwriteFactory->CreateEllipsisTrimmingSign(fmt, &trimSign)) && trimSign) {
                        DWRITE_TRIMMING trim = {DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                        fmt->SetTrimming(&trim, trimSign);
                        trimSign->Release();
                    }
                }
            }
            return fmt;
        };

        m_fmtInput = makeFormat(15.0f, DWRITE_FONT_WEIGHT_NORMAL,
                                DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false);
        m_fmtTab = makeFormat(11.5f, DWRITE_FONT_WEIGHT_MEDIUM,
                              DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        m_fmtButton = makeFormat(13.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                 DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false);
        m_fmtRow = makeFormat(13.5f, DWRITE_FONT_WEIGHT_NORMAL,
                              DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        m_fmtBadge = makeFormat(IsCompact() ? 12.0f : 11.0f,
                                IsCompact() ? DWRITE_FONT_WEIGHT_NORMAL : DWRITE_FONT_WEIGHT_MEDIUM,
                                DWRITE_TEXT_ALIGNMENT_TRAILING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true);
        m_fmtChip = makeFormat(11.5f, DWRITE_FONT_WEIGHT_NORMAL,
                               DWRITE_TEXT_ALIGNMENT_CENTER, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false);
        m_fmtRowBtn = makeFormat(11.0f, DWRITE_FONT_WEIGHT_NORMAL,
                                 DWRITE_TEXT_ALIGNMENT_CENTER, DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false);
    }

    void CleanupDirect2D() {
        SafeRelease(m_fmtInput);
        SafeRelease(m_fmtTab);
        SafeRelease(m_fmtButton);
        SafeRelease(m_fmtRow);
        SafeRelease(m_fmtBadge);
        SafeRelease(m_fmtChip);
        SafeRelease(m_fmtRowBtn);
        SafeRelease(m_d2dTarget);
        SafeRelease(m_dwriteFactory);
        SafeRelease(m_d2dFactory);
    }

    void StartAnimTimer() {
        if (m_hwnd && !m_animTimerActive) {
            m_lastAnimTick = GetTickCount64();
            SetTimer(m_hwnd, kTimerAnim, 15, nullptr);
            m_animTimerActive = true;
        }
    }

    bool HasActiveHoverAnimation() const {
        auto needsStep = [](float cur, bool target) {
            return target ? (cur < 0.995f) : (cur > 0.005f);
        };
        if (needsStep(m_hoverTabAnim, m_hover == HoverTarget::StatusTab)) return true;
        if (needsStep(m_hoverBadgeAnim, m_hover == HoverTarget::LeftBadge)) return true;
        if (needsStep(m_adminMorphAnim, m_adminMode)) return true;
        if (needsStep(m_hoverBrowseAnim, m_hover == HoverTarget::BrowseBtn)) return true;
        if (needsStep(m_hoverRunAnim, m_hover == HoverTarget::RunBtn)) return true;
        if (needsStep(m_hoverCloseAnim, m_hover == HoverTarget::CloseBtn)) return true;
        for (int i = 0; i < 5; ++i) {
            bool hov = ((m_hover == HoverTarget::DropdownItem ||
                         m_hover == HoverTarget::RowOpenLocation ||
                         m_hover == HoverTarget::RowRunChevron) && m_hoverSuggestion == i);
            if (needsStep(m_hoverDropAnim[i], hov)) return true;
        }
        return false;
    }

    void StopAnimTimerIfIdle() {
        bool dropDone = (m_dropdownOpen && m_dropProgress >= 0.999f) ||
                        (!m_dropdownOpen && m_dropProgress <= 0.001f);
        if (m_animState == AnimState::Idle && dropDone && m_typePulse <= 0.001f && !HasActiveHoverAnimation()) {
            if (m_hwnd && m_animTimerActive) {
                KillTimer(m_hwnd, kTimerAnim);
                m_animTimerActive = false;
            }
        }
    }

    void RequestSmoothClose() {
        if (m_animState == AnimState::Closing) return;
        if (!m_settings.enableAnimation) {
            DestroyWindow(m_hwnd);
            return;
        }
        m_animState = AnimState::Closing;
        m_animStartTick = GetTickCount64();
        StartAnimTimer();
    }

    // Monitor & Layout
    void ComputeMonitorAndScale() {
        POINT pt = {};
        GetCursorPos(&pt);
        HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

        UINT dpi = 96;
        using GetDpiForMonitorFn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
        HMODULE hShcore = LoadLibraryW(L"shcore.dll");
        if (hShcore) {
            auto fn = reinterpret_cast<GetDpiForMonitorFn>(
                GetProcAddress(hShcore, "GetDpiForMonitor"));
            if (fn) {
                UINT dpiX = 96, dpiY = 96;
                if (SUCCEEDED(fn(hMon, 0, &dpiX, &dpiY)) && dpiX >= 96) {
                    dpi = dpiX;
                }
            }
            FreeLibrary(hShcore);
        }
        m_scale = static_cast<float>(dpi) / 96.0f;

        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(hMon, &mi);
        m_monRect = mi.rcMonitor;
        const RECT& wa = mi.rcWork;
        int waW = wa.right - wa.left;
        int waH = wa.bottom - wa.top;

        float desiredW = static_cast<float>(m_settings.pillWidth) * m_scale;
        float maxSafeW = static_cast<float>(waW) * 0.90f;
        float minSafeW = (min)(maxSafeW, 380.0f * m_scale);
        m_pillW = (max)(minSafeW, (min)(maxSafeW, desiredW));

        float rawH = static_cast<float>(m_settings.pillHeight);
        if (IsCompact() && rawH > 58.0f) rawH = (max)(52.0f, rawH * 0.88f);
        float desiredH = rawH * m_scale;
        float maxSafeH = static_cast<float>(waH) * 0.14f;
        m_pillH = (max)(46.0f * m_scale, (min)((max)(56.0f * m_scale, maxSafeH), desiredH));

        m_hRatio = (m_pillH / m_scale) / 64.0f;
        float rScale = m_scale * (max)(0.80f, (min)(1.22f, m_hRatio));

        m_padX = 26.0f * m_scale;
        m_padTop = 18.0f * m_scale;
        m_padBottom = 26.0f * m_scale;
        m_tabH = ShowsStatusTab() ? (25.0f * rScale) : 0.0f;
        m_chipsH = ((IsInBar() || IsSurface()) && m_settings.showHistoryDropdown) ? (28.0f * rScale) : 0.0f;
        m_chipsGap = (IsInBar() && m_settings.showHistoryDropdown) ? (6.0f * m_scale)
                   : (IsSurface() && m_settings.showHistoryDropdown ? (20.0f * m_scale) : 0.0f);
        m_dropGap = (IsCompact() || IsSurface()) ? 0.0f : (IsInBar() ? (6.0f * m_scale) : (8.0f * m_scale));
        m_dropRowH = IsInBar() ? (38.0f * rScale) : (IsSurface() ? (36.0f * rScale) : (36.0f * rScale));
        m_dropPadY = IsCompact() ? (10.0f * rScale) : ((IsInBar() || IsSurface()) ? (8.0f * rScale) : (7.0f * rScale));

        const int maxItems = m_settings.showHistoryDropdown ? 5 : 0;
        float chipsReserve = m_chipsH > 0.0f ? (m_chipsGap + m_chipsH) : 0.0f;
        m_maxDropReserve = chipsReserve + (maxItems > 0 ? (m_dropGap + m_dropPadY * 2.0f + m_dropRowH * maxItems) : 0.0f);
        m_dropUpward = (m_settings.position == DialogPosition::BottomLeft ||
                        m_settings.position == DialogPosition::BottomCenter ||
                        m_settings.position == DialogPosition::BottomRight);

        m_canvasW = static_cast<int>(std::ceil(m_pillW + m_padX * 2.0f));
        m_canvasH = static_cast<int>(std::ceil(m_padTop + m_tabH + m_pillH + m_maxDropReserve + m_padBottom));

        int pillVisualH = static_cast<int>(m_tabH + m_pillH);
        int marginX = static_cast<int>(18.0f * m_scale);
        int marginY = static_cast<int>(18.0f * m_scale);
        float pillBottomInsideCanvas = m_padTop + m_maxDropReserve + m_tabH + m_pillH;

        int leftX = wa.left + marginX - static_cast<int>(m_padX);
        int centerX = wa.left + (waW - m_canvasW) / 2;
        int rightX = wa.right - marginX - static_cast<int>(std::ceil(m_pillW + m_padX));

        int topY = wa.top + marginY - static_cast<int>(m_padTop);
        int centerTopY = wa.top + static_cast<int>(waH * 0.22f) - static_cast<int>(m_padTop);
        int midY = wa.top + (waH - pillVisualH) / 2 - static_cast<int>(m_padTop);
        int botY = wa.bottom - marginY - static_cast<int>(std::ceil(pillBottomInsideCanvas));

        switch (m_settings.position) {
            case DialogPosition::TopLeft:
                m_winX = leftX;
                m_winY = topY;
                break;
            case DialogPosition::TopRight:
                m_winX = rightX;
                m_winY = topY;
                break;
            case DialogPosition::CenterLeft:
                m_winX = leftX;
                m_winY = midY;
                break;
            case DialogPosition::Center:
                m_winX = centerX;
                m_winY = midY;
                break;
            case DialogPosition::CenterRight:
                m_winX = rightX;
                m_winY = midY;
                break;
            case DialogPosition::BottomLeft:
                m_winX = leftX;
                m_winY = botY;
                break;
            case DialogPosition::BottomCenter:
                m_winX = centerX;
                m_winY = botY;
                break;
            case DialogPosition::BottomRight:
                m_winX = rightX;
                m_winY = botY;
                break;
            case DialogPosition::CenterTop:
            default:
                m_winX = centerX;
                m_winY = centerTopY;
                break;
        }

        if (m_settings.allowDragMove && m_settings.rememberPosition) {
            int savedX = 0, savedY = 0;
            if (LoadSavedDraggedPosition(m_settings.position, savedX, savedY)) {
                int minX = wa.left - static_cast<int>(m_padX);
                int maxX = wa.right - static_cast<int>(std::ceil(m_pillW + m_padX));
                int minY = wa.top - static_cast<int>(m_padTop);
                int maxY = wa.bottom - static_cast<int>(std::ceil(m_padTop + m_tabH + m_pillH));
                if (m_dropUpward) {
                    minY = wa.top - static_cast<int>(std::ceil(m_padTop + m_maxDropReserve));
                    maxY = wa.bottom - static_cast<int>(std::ceil(pillBottomInsideCanvas));
                }
                if (maxX < minX) maxX = minX;
                if (maxY < minY) maxY = minY;
                m_winX = (max)(minX, (min)(maxX, savedX));
                m_winY = (max)(minY, (min)(maxY, savedY));
            }
        }
    }

    void ComputeLayoutMetrics() {
        float pillX = m_padX;
        float topOffset = m_dropUpward ? (m_padTop + m_maxDropReserve) : m_padTop;
        float pillY = topOffset + m_tabH;
        m_pillRect = Gdiplus::RectF(pillX, pillY, m_pillW, m_pillH);

        float rScale = m_scale * (max)(0.80f, (min)(1.22f, m_hRatio));

        if (ShowsStatusTab()) {
            float tabW = m_adminMode ? (184.0f * rScale) : (150.0f * rScale);
            if (m_animState == AnimState::Executing || m_animState == AnimState::LaunchPending || m_animState == AnimState::Launching) {
                tabW = 166.0f * rScale;
            } else if (!m_errorMsg.empty()) {
                tabW = (min)(m_pillW * 0.72f, (max)(206.0f * rScale,
                            (m_errorMsg.size() * 7.2f + 44.0f) * rScale));
            }
            tabW = (min)(tabW, m_pillW - 24.0f * m_scale);
            m_tabRect = Gdiplus::RectF(pillX + 10.0f * rScale, topOffset, tabW, m_tabH + 10.0f * m_scale);
        } else {
            m_tabRect = Gdiplus::RectF(0, 0, 0, 0);
        }

        float sidePad = (max)(12.0f * m_scale, m_pillH * 0.22f);

        if (IsInBar()) {
            // 3 symmetric rounded-square slots inset evenly from top, bottom, and right bar edges.
            float outerPad = (max)(3.5f * m_scale, m_pillH * 0.06f);
            float btnGap = 2.0f * m_scale;
            float btnH = (max)(34.0f * m_scale, m_pillH - outerPad * 2.0f);
            float slotW = btnH;
            float btnY = pillY + outerPad;
            m_closeRect = Gdiplus::RectF(pillX + m_pillW - outerPad - slotW, btnY, slotW, btnH);
            m_runBtnRect = Gdiplus::RectF(m_closeRect.X - btnGap - slotW, btnY, slotW, btnH);
            m_browseRect = Gdiplus::RectF(m_runBtnRect.X - btnGap - slotW, btnY, slotW, btnH);

            // Symmetric left Search/Guard slot for hover & Fluent Liquid Admin toggle
            m_badgeRect = Gdiplus::RectF(pillX + outerPad, btnY, slotW, btnH);

            float inputLeft = m_badgeRect.GetRight() + 8.0f * rScale;
            float inputRight = m_browseRect.X - 8.0f * rScale;
            m_inputRect = Gdiplus::RectF(
                inputLeft,
                pillY + m_pillH * 0.14f,
                (max)(56.0f * m_scale, inputRight - inputLeft),
                m_pillH * 0.72f);

            // Build horizontal recent-history chips strip strictly from user history (no hardcoded defaults).
            // Each chip has its own per-command 'X' button to delete that entry permanently.
            m_historyChips.clear();
            m_chipsTotalW = 0.0f;
            m_chipsStripRect = Gdiplus::RectF(0, 0, 0, 0);
            if (m_chipsH > 0.0f) {
                std::vector<std::wstring> chipSrc;
                for (const auto& h : m_history) {
                    std::wstring ch = TrimW(h);
                    if (!ch.empty()) chipSrc.push_back(ch);
                    if (chipSrc.size() >= 18) break;
                }
                if (!chipSrc.empty()) {
                    float chipGap = 6.0f * m_scale;
                    float chipsY = m_dropUpward ? (pillY - m_chipsGap - m_chipsH) : (pillY + m_pillH + m_chipsGap);
                    m_chipsStripRect = Gdiplus::RectF(pillX, chipsY, m_pillW, m_chipsH);

                    float closeW = 18.0f * rScale;
                    float curX = 0.0f;
                    for (const auto& c : chipSrc) {
                        std::wstring disp = c;
                        if (disp.size() > 24) disp = disp.substr(0, 22) + L"..";
                        float tw = MeasureDirectWriteWidth(disp, disp.size(), m_fmtChip);
                        float cw = (max)(60.0f * rScale, tw + 16.0f * rScale + closeW);
                        HistoryChipLayout item;
                        item.command = c;
                        item.label = disp;
                        item.rect = Gdiplus::RectF(curX, chipsY, cw, m_chipsH);
                        item.closeRect = Gdiplus::RectF(curX + cw - closeW - 3.0f * rScale, chipsY, closeW + 3.0f * rScale, m_chipsH);
                        m_historyChips.push_back(std::move(item));
                        curX += cw + chipGap;
                    }
                    if (!m_historyChips.empty()) m_chipsTotalW = curX - chipGap;
                    float maxScroll = (max)(0.0f, m_chipsTotalW - m_chipsStripRect.Width);
                    if (m_chipScrollX > maxScroll) m_chipScrollX = maxScroll;
                    if (m_chipScrollX < 0.0f) m_chipScrollX = 0.0f;
                }
            }
        } else if (IsSurface()) {
            // Surface (Golo-inspired matte #171717 command palette):
            // Left search/guard icon, right browse icon + compact 'Run' keycap + close 'X'.
            float iconHit = m_pillH * 0.56f;
            float ctrlY = pillY + (m_pillH - iconHit) * 0.5f;
            m_badgeRect = Gdiplus::RectF(pillX + sidePad, ctrlY, iconHit, iconHit);

            float ctrlGap = 6.0f * rScale;
            m_closeRect = Gdiplus::RectF(pillX + m_pillW - sidePad - iconHit, ctrlY, iconHit, iconHit);

            float keycapH = m_pillH * 0.48f;
            float keycapW = (m_adminMode ? 62.0f : 44.0f) * rScale;
            m_runBtnRect = Gdiplus::RectF(
                m_closeRect.X - ctrlGap - keycapW,
                pillY + (m_pillH - keycapH) * 0.5f,
                keycapW, keycapH);

            m_browseRect = Gdiplus::RectF(m_runBtnRect.X - ctrlGap - iconHit, ctrlY, iconHit, iconHit);

            float inputLeft = m_badgeRect.GetRight() + 10.0f * rScale;
            float inputRight = m_browseRect.X - 10.0f * rScale;
            m_inputRect = Gdiplus::RectF(
                inputLeft,
                pillY + m_pillH * 0.14f,
                (max)(56.0f * m_scale, inputRight - inputLeft),
                m_pillH * 0.72f);

            // Full-capsule recent chips row inside the unified Surface card below the divider
            m_historyChips.clear();
            m_chipsTotalW = 0.0f;
            m_chipsStripRect = Gdiplus::RectF(0, 0, 0, 0);
            if (m_chipsH > 0.0f) {
                std::vector<std::wstring> chipSrc;
                for (const auto& h : m_history) {
                    std::wstring ch = TrimW(h);
                    if (!ch.empty()) chipSrc.push_back(ch);
                    if (chipSrc.size() >= 18) break;
                }
                if (!chipSrc.empty()) {
                    float chipGap = 6.0f * m_scale;
                    float padIn = 12.0f * rScale;
                    float padVert = m_chipsGap * 0.5f;
                    float chipsY = m_dropUpward
                        ? (pillY - padVert - m_chipsH)
                        : (pillY + m_pillH + padVert);
                    m_chipsStripRect = Gdiplus::RectF(pillX + padIn, chipsY, m_pillW - padIn * 2.0f, m_chipsH);

                    float closeW = 18.0f * rScale;
                    float curX = 0.0f;
                    for (const auto& c : chipSrc) {
                        std::wstring disp = c;
                        if (disp.size() > 24) disp = disp.substr(0, 22) + L"..";
                        float tw = MeasureDirectWriteWidth(disp, disp.size(), m_fmtChip);
                        float cw = (max)(62.0f * rScale, tw + 18.0f * rScale + closeW);
                        HistoryChipLayout item;
                        item.command = c;
                        item.label = disp;
                        item.rect = Gdiplus::RectF(curX, chipsY, cw, m_chipsH);
                        item.closeRect = Gdiplus::RectF(curX + cw - closeW - 3.0f * rScale, chipsY, closeW + 3.0f * rScale, m_chipsH);
                        m_historyChips.push_back(std::move(item));
                        curX += cw + chipGap;
                    }
                    if (!m_historyChips.empty()) m_chipsTotalW = curX - chipGap;
                    float maxScroll = (max)(0.0f, m_chipsTotalW - m_chipsStripRect.Width);
                    if (m_chipScrollX > maxScroll) m_chipScrollX = maxScroll;
                    if (m_chipScrollX < 0.0f) m_chipScrollX = 0.0f;
                }
            }
        } else if (IsCompact()) {
            m_historyChips.clear();
            m_chipsStripRect = Gdiplus::RectF(0, 0, 0, 0);
            float iconHit = m_pillH * 0.56f;
            m_badgeRect = Gdiplus::RectF(
                pillX + sidePad,
                pillY + (m_pillH - iconHit) * 0.5f,
                iconHit, iconHit);

            m_closeRect = Gdiplus::RectF(0, 0, 0, 0);

            float ctrlGap = 6.0f * rScale;
            m_runBtnRect = Gdiplus::RectF(
                pillX + m_pillW - sidePad - iconHit,
                pillY + (m_pillH - iconHit) * 0.5f,
                iconHit, iconHit);

            m_browseRect = Gdiplus::RectF(
                m_runBtnRect.X - ctrlGap - iconHit,
                pillY + (m_pillH - iconHit) * 0.5f,
                iconHit, iconHit);

            float inputLeft = m_badgeRect.GetRight() + 10.0f * rScale;
            float inputRight = m_browseRect.X - 10.0f * rScale;
            m_inputRect = Gdiplus::RectF(
                inputLeft,
                pillY + m_pillH * 0.14f,
                (max)(56.0f * m_scale, inputRight - inputLeft),
                m_pillH * 0.72f);
        } else {
            float badgeSize = m_pillH * 0.625f;
            m_badgeRect = Gdiplus::RectF(
                pillX + sidePad,
                pillY + (m_pillH - badgeSize) * 0.5f,
                badgeSize, badgeSize);

            float closeSize = m_pillH * 0.47f;
            m_closeRect = Gdiplus::RectF(
                pillX + m_pillW - sidePad - closeSize,
                pillY + (m_pillH - closeSize) * 0.5f,
                closeSize, closeSize);

            float runH = m_pillH * 0.60f;
            float runW = 0.0f;
            if (IsLiquidGlass()) {
                // Circular icon-only Liquid Glass button
                runW = runH;
            } else {
                std::wstring btnLabel = m_adminMode ? L"Run Admin" : L"Run";
                float labelW = MeasureDirectWriteWidth(btnLabel, btnLabel.size(), m_fmtButton);
                float iconW = 10.5f * rScale;
                float iconGap = 6.5f * rScale;
                runW = (max)(m_adminMode ? (112.0f * rScale) : (86.0f * rScale),
                             iconW + iconGap + labelW + 34.0f * rScale);
            }

            float ctrlGap = (max)(6.0f * m_scale, m_pillH * 0.125f);
            m_runBtnRect = Gdiplus::RectF(
                m_closeRect.X - ctrlGap - runW,
                pillY + (m_pillH - runH) * 0.5f,
                runW, runH);

            float browseSize = m_pillH * 0.50f;
            m_browseRect = Gdiplus::RectF(
                m_runBtnRect.X - ctrlGap - browseSize,
                pillY + (m_pillH - browseSize) * 0.5f,
                browseSize, browseSize);

            float inputLeft = m_badgeRect.GetRight() + (max)(10.0f * m_scale, m_pillH * 0.21f);
            float inputRight = m_browseRect.X - (max)(8.0f * m_scale, m_pillH * 0.15f);
            m_inputRect = Gdiplus::RectF(
                inputLeft,
                pillY + m_pillH * 0.14f,
                (max)(56.0f * m_scale, inputRight - inputLeft),
                m_pillH * 0.72f);
        }

        int visibleCount = GetVisibleSuggestionCount();
        for (int i = 0; i < 5; ++i) {
            m_rowOpenLocRects[i] = Gdiplus::RectF(0, 0, 0, 0);
            m_rowRunChevRects[i] = Gdiplus::RectF(0, 0, 0, 0);
        }
        bool showDrop = m_settings.showHistoryDropdown && visibleCount > 0 &&
                        (m_dropdownOpen || m_dropProgress > 0.01f);
        if (showDrop) {
            float dh = m_dropPadY * 2.0f + visibleCount * m_dropRowH;
            float dropEase = 1.0f - std::pow(1.0f - m_dropProgress, 3.0f);
            float animShift = (m_settings.enableAnimation && !IsCompact())
                ? ((1.0f - dropEase) * 10.0f * m_scale)
                : 0.0f;

            if (IsCompact()) {
                float curH = dh * dropEase;
                if (m_dropUpward) {
                    m_dropdownRect = Gdiplus::RectF(pillX, pillY - curH, m_pillW, curH);
                } else {
                    m_dropdownRect = Gdiplus::RectF(pillX, pillY + m_pillH, m_pillW, curH);
                }
            } else if (IsSurface()) {
                float chipsOff = (m_chipsStripRect.Height > 1.0f) ? (m_chipsGap + m_chipsH) : 0.0f;
                float curH = dh * dropEase;
                if (m_dropUpward) {
                    m_dropdownRect = Gdiplus::RectF(pillX, pillY - chipsOff - curH, m_pillW, curH);
                } else {
                    m_dropdownRect = Gdiplus::RectF(pillX, pillY + m_pillH + chipsOff, m_pillW, curH);
                }
            } else if (IsInBar()) {
                float chipsOff = (m_chipsStripRect.Height > 1.0f) ? (m_chipsGap + m_chipsH) : 0.0f;
                if (m_dropUpward) {
                    float anchorTop = pillY - chipsOff - m_dropGap;
                    m_dropdownRect = Gdiplus::RectF(pillX, anchorTop - dh + animShift, m_pillW, dh);
                } else {
                    m_dropdownRect = Gdiplus::RectF(pillX, pillY + m_pillH + chipsOff + m_dropGap - animShift, m_pillW, dh);
                }
            } else if (m_dropUpward) {
                float anchorTop = (ShowsStatusTab() ? topOffset : pillY) - m_dropGap;
                m_dropdownRect = Gdiplus::RectF(pillX, anchorTop - dh + animShift, m_pillW, dh);
            } else {
                m_dropdownRect = Gdiplus::RectF(pillX, pillY + m_pillH + m_dropGap - animShift, m_pillW, dh);
            }
        } else {
            m_dropdownRect = Gdiplus::RectF(0, 0, 0, 0);
        }
        if (showDrop && IsInBar()) {
            for (int i = 0; i < visibleCount && i < 5; ++i) {
                float ry = m_dropdownRect.Y + m_dropPadY + i * m_dropRowH;
                float btnH = (max)(22.0f * rScale, m_dropRowH - 12.0f * rScale);
                float btnY = ry + (m_dropRowH - btnH) * 0.5f;
                float chevW = btnH;
                float locW = 104.0f * rScale;
                float rightEdge = m_dropdownRect.GetRight() - 12.0f * rScale;
                m_rowRunChevRects[i] = Gdiplus::RectF(rightEdge - chevW, btnY, chevW, btnH);
                if (m_suggestions[i].canOpenLocation) {
                    m_rowOpenLocRects[i] = Gdiplus::RectF(m_rowRunChevRects[i].X - 6.0f * rScale - locW, btnY, locW, btnH);
                } else {
                    m_rowOpenLocRects[i] = Gdiplus::RectF(0, 0, 0, 0);
                }
            }
        }
    }

    int GetVisibleSuggestionCount() const {
        return static_cast<int>((min)(static_cast<size_t>(5), m_suggestions.size()));
    }

    // Backdrop Capture
    void CaptureMonitorSnapshotIfNeeded() {
        m_monPixels.clear();
        m_monW = 0;
        m_monH = 0;
        if (!UsesBlurBackdrop()) return;

        int mw = m_monRect.right - m_monRect.left;
        int mh = m_monRect.bottom - m_monRect.top;
        if (mw <= 0 || mh <= 0) return;

        HDC screenDC = GetDC(nullptr);
        if (!screenDC) return;

        HDC capDC = CreateCompatibleDC(screenDC);
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = mw;
        bmi.bmiHeader.biHeight = -mh;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        HBITMAP capBmp = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (capBmp && bits) {
            HGDIOBJ old = SelectObject(capDC, capBmp);
            BitBlt(capDC, 0, 0, mw, mh, screenDC, m_monRect.left, m_monRect.top, SRCCOPY | CAPTUREBLT);
            SelectObject(capDC, old);

            m_monW = mw;
            m_monH = mh;
            m_monPixels.resize(static_cast<size_t>(mw) * mh);
            memcpy(m_monPixels.data(), bits, m_monPixels.size() * sizeof(uint32_t));
        }

        if (capBmp) DeleteObject(capBmp);
        if (capDC) DeleteDC(capDC);
        ReleaseDC(nullptr, screenDC);

        m_lastBlurX = -999999;
        m_lastBlurY = -999999;
    }

    void UpdateBlurForWindowPos(int winX, int winY) {
        if (!UsesBlurBackdrop() || m_monPixels.empty()) return;
        if (winX == m_lastBlurX && winY == m_lastBlurY &&
            m_blurW == m_canvasW && m_blurH == m_canvasH) {
            return;
        }

        m_lastBlurX = winX;
        m_lastBlurY = winY;
        m_blurW = m_canvasW;
        m_blurH = m_canvasH;

        const int blurRadius = IsInBarBlur()
            ? (max)(8, static_cast<int>(std::round(25.0f * m_scale)))
            : (max)(4, static_cast<int>(std::round(15.0f * m_scale)));
        const int pad = blurRadius * 2;
        const int pw = m_canvasW + pad * 2;
        const int ph = m_canvasH + pad * 2;
        std::vector<uint32_t> padded(static_cast<size_t>(pw) * ph);

        int relX0 = winX - m_monRect.left - pad;
        int relY0 = winY - m_monRect.top - pad;

        for (int y = 0; y < ph; ++y) {
            int sy = (max)(0, (min)(m_monH - 1, relY0 + y));
            const uint32_t* srcRow = m_monPixels.data() + static_cast<size_t>(sy) * m_monW;
            uint32_t* dstRow = padded.data() + static_cast<size_t>(y) * pw;
            for (int x = 0; x < pw; ++x) {
                int sx = (max)(0, (min)(m_monW - 1, relX0 + x));
                dstRow[x] = srcRow[sx] | 0xFF000000u;
            }
        }

        ApplyAcrylicShader(padded, pw, ph, blurRadius, m_settings.theme);

        m_blurredPixels.resize(static_cast<size_t>(m_blurW) * m_blurH);
        for (int y = 0; y < m_blurH; ++y) {
            memcpy(m_blurredPixels.data() + static_cast<size_t>(y) * m_blurW,
                   padded.data() + static_cast<size_t>(y + pad) * pw + pad,
                   static_cast<size_t>(m_blurW) * sizeof(uint32_t));
        }
    }

    void EnsureBackbuffer() {
        if (m_memDC && m_dibW == m_canvasW && m_dibH == m_canvasH) return;
        FreeBackbuffer();

        HDC screenDC = GetDC(nullptr);
        m_memDC = CreateCompatibleDC(screenDC);

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = m_canvasW;
        bmi.bmiHeader.biHeight = -m_canvasH;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        m_dibBmp = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &m_dibBits, nullptr, 0);
        if (m_dibBmp) {
            m_oldBmp = SelectObject(m_memDC, m_dibBmp);
            m_dibW = m_canvasW;
            m_dibH = m_canvasH;
        }
        ReleaseDC(nullptr, screenDC);
    }

    void FreeBackbuffer() {
        if (m_memDC) {
            if (m_oldBmp) SelectObject(m_memDC, m_oldBmp);
            if (m_dibBmp) DeleteObject(m_dibBmp);
            DeleteDC(m_memDC);
        }
        m_memDC = nullptr;
        m_dibBmp = nullptr;
        m_oldBmp = nullptr;
        m_dibBits = nullptr;
        m_dibW = 0;
        m_dibH = 0;
    }

    void ForceForeground() {
        if (!m_hwnd || !IsWindow(m_hwnd)) return;
        BringWindowToTop(m_hwnd);
        SetForegroundWindow(m_hwnd);
        SetFocus(m_hwnd);
    }

    // DirectWrite Text Helpers
    float MeasureDirectWriteWidth(const std::wstring& str, size_t count, IDWriteTextFormat* fmt) const {
        if (count == 0 || str.empty() || !m_dwriteFactory || !fmt) return 0.0f;
        count = (min)(count, str.size());

        IDWriteTextLayout* layout = nullptr;
        if (FAILED(m_dwriteFactory->CreateTextLayout(
                str.c_str(), static_cast<UINT32>(count), fmt, 10000.0f, 100.0f, &layout)) || !layout) {
            return 0.0f;
        }
        DWRITE_TEXT_METRICS metrics = {};
        layout->GetMetrics(&metrics);
        layout->Release();
        return metrics.widthIncludingTrailingWhitespace;
    }

    size_t HitTestCaretIndex(float localX) {
        if (m_text.empty() || !m_dwriteFactory || !m_fmtInput) return 0;

        float targetX = localX - m_inputRect.X + m_scrollX;
        if (targetX <= 0.0f) return 0;

        IDWriteTextLayout* layout = nullptr;
        if (FAILED(m_dwriteFactory->CreateTextLayout(
                m_text.c_str(), static_cast<UINT32>(m_text.size()),
                m_fmtInput, 10000.0f, m_inputRect.Height, &layout)) || !layout) {
            return m_text.size();
        }

        BOOL isTrailing = FALSE;
        BOOL isInside = FALSE;
        DWRITE_HIT_TEST_METRICS htm = {};
        layout->HitTestPoint(targetX, m_inputRect.Height * 0.5f, &isTrailing, &isInside, &htm);
        layout->Release();

        size_t pos = htm.textPosition + (isTrailing ? 1 : 0);
        return (min)(pos, m_text.size());
    }

    void DrawD2DText(const std::wstring& text,
                     IDWriteTextFormat* fmt,
                     const Gdiplus::RectF& rect,
                     D2D1_COLOR_F color) {
        if (!m_d2dTarget || !fmt || text.empty()) return;
        ID2D1SolidColorBrush* brush = nullptr;
        if (SUCCEEDED(m_d2dTarget->CreateSolidColorBrush(color, &brush)) && brush) {
            D2D1_RECT_F d2Rect = D2D1::RectF(rect.X, rect.Y, rect.GetRight(), rect.GetBottom());
            m_d2dTarget->DrawTextW(text.c_str(), static_cast<UINT32>(text.size()),
                                   fmt, &d2Rect, brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            brush->Release();
        }
    }

    static DWORD WINAPI AppScanThreadProc(LPVOID param) {
        auto* self = reinterpret_cast<ModernRunDialog*>(param);
        if (!self || self->m_appScanCancel.load() || g_modUnloading.load()) return 0;
        std::vector<InstalledAppEntry> scanned = ScanInstalledApps(&self->m_appScanCancel);
        if (self->m_appScanCancel.load() || g_modUnloading.load()) return 0;
        {
            std::lock_guard<std::mutex> lk(g_appCacheMutex);
            g_cachedApps = scanned;
            g_cachedAppsTick = GetTickCount64();
        }
        {
            std::lock_guard<std::mutex> lk(self->m_appScanMutex);
            self->m_installedApps = std::move(scanned);
        }
        HWND hwnd = g_activeDialogHwnd.load();
        if (hwnd && IsWindow(hwnd) && !self->m_appScanCancel.load()) {
            PostMessageW(hwnd, kMsgAppsReady, 0, 0);
        }
        return 0;
    }

    // Suggestions
    void RebuildSuggestions() {
        m_suggestions.clear();
        m_ghostSuffix.clear();

        std::wstring query = TrimW(m_text);
        std::wstring lowerQuery = ToLowerW(query);
        std::vector<std::wstring> seen;

        auto alreadySeen = [&](const std::wstring& s) {
            std::wstring lw = ToLowerW(s);
            for (const auto& x : seen) {
                if (x == lw) return true;
            }
            seen.push_back(lw);
            return false;
        };

        // 1. Real-time installed applications (Start Menu, Desktop, Steam libraries, App Paths)
        if (!lowerQuery.empty()) {
            std::lock_guard<std::mutex> lk(m_appScanMutex);
            for (const auto& app : m_installedApps) {
                if (app.lowerName.find(lowerQuery) != std::wstring::npos && !alreadySeen(app.name)) {
                    bool isSteam = (ToLowerW(app.launchPath).rfind(L"steam://", 0) == 0);
                    m_suggestions.push_back({
                        app.launchPath,
                        app.name,
                        isSteam ? L"Steam game" : L"Installed application",
                        isSteam ? L"Steam" : L"App",
                        SuggestionKind::App,
                        false
                    });
                }
            }
        }

        // 2. Recent user history
        for (const auto& h : m_history) {
            std::wstring lh = ToLowerW(h);
            if (lowerQuery.empty() || lh.find(lowerQuery) != std::wstring::npos) {
                if (!alreadySeen(h)) {
                    SuggestionKind kind = ClassifyCommand(h, true);
                    std::wstring badge = (kind == SuggestionKind::Web) ? L"Web" :
                                         (kind == SuggestionKind::Folder) ? L"Path" : L"History";
                    m_suggestions.push_back({h, h, LookupKnownDescription(h, kind), badge, kind, false});
                }
            }
        }

        // 3. Built-in Windows commands
        if (!lowerQuery.empty()) {
            for (const auto& entry : GetBuiltInCommands()) {
                std::wstring lc = ToLowerW(entry.cmd);
                std::wstring lt = ToLowerW(entry.title);
                if ((lc.find(lowerQuery) != std::wstring::npos || lt.find(lowerQuery) != std::wstring::npos) &&
                    !alreadySeen(entry.cmd) && !alreadySeen(entry.title)) {
                    SuggestionKind kind = ClassifyCommand(entry.cmd, false);
                    std::wstring badge = (kind == SuggestionKind::Folder) ? L"Folder" : L"System";
                    m_suggestions.push_back({entry.cmd, entry.title, entry.desc, badge, kind, false});
                }
            }
        }

        // Score & sort: prefix > word-boundary > substring, preferring Apps & History
        if (!lowerQuery.empty()) {
            auto scoreItem = [&](const SuggestionItem& it) -> int {
                std::wstring lt = ToLowerW(it.displayTitle);
                std::wstring lc = ToLowerW(it.command);
                int score = 0;
                if (lt == lowerQuery || lc == lowerQuery) score += 100;
                else if (lt.rfind(lowerQuery, 0) == 0 || lc.rfind(lowerQuery, 0) == 0) score += 60;
                else {
                    size_t pos = lt.find(lowerQuery);
                    if (pos != std::wstring::npos && pos > 0 && lt[pos - 1] == L' ') score += 40;
                    else score += 15;
                }
                if (it.kind == SuggestionKind::App) score += 12;
                else if (it.kind == SuggestionKind::History) score += 6;
                return score;
            };
            std::stable_sort(m_suggestions.begin(), m_suggestions.end(),
                             [&](const SuggestionItem& a, const SuggestionItem& b) {
                                 return scoreItem(a) > scoreItem(b);
                             });

            // 4. Direct web address or explicit Google web search option (disabled when elevated)
            if (!m_processElevated) {
                if (IsLikelyWebAddress(query)) {
                    m_suggestions.insert(m_suggestions.begin(), {
                        query,
                        L"Open " + query,
                        L"Open web address in default browser",
                        L"Web",
                        SuggestionKind::Web,
                        false
                    });
                } else {
                    std::wstring searchLabel = L"Search web for \"" + query + L"\"";
                    if (m_suggestions.size() > 4) m_suggestions.resize(4);
                    m_suggestions.push_back({
                        L"websearch:" + query,
                        searchLabel,
                        L"Search Google in default browser",
                        L"Web",
                        SuggestionKind::Web,
                        false
                    });
                }
            }
        }

        // Evaluate canOpenLocation lazily ONLY for the visible rows (max 5) in inBar
        if (IsInBar()) {
            size_t vis = (min)(m_suggestions.size(), static_cast<size_t>(5));
            for (size_t i = 0; i < vis; ++i) {
                m_suggestions[i].canOpenLocation = CanOpenFileLocation(m_suggestions[i].command);
            }
        }

        if (!m_text.empty() && m_caret == m_text.size() && !HasSelection()) {
            std::wstring lt = ToLowerW(m_text);
            for (const auto& item : m_suggestions) {
                if (item.kind == SuggestionKind::Web && item.command.rfind(L"websearch:", 0) == 0) continue;
                const std::wstring& candidate = (item.kind == SuggestionKind::App) ? item.displayTitle : item.command;
                if (candidate.size() > m_text.size() &&
                    ToLowerW(candidate).rfind(lt, 0) == 0) {
                    m_ghostSuffix = candidate.substr(m_text.size());
                    break;
                }
            }
        }

        if (m_selectedSuggestion >= GetVisibleSuggestionCount()) {
            m_selectedSuggestion = -1;
        }
    }

    // Text Editing
    bool IsBusyState() const {
        return m_animState == AnimState::Executing ||
               m_animState == AnimState::LaunchPending ||
               m_animState == AnimState::Launching ||
               m_animState == AnimState::Closing;
    }

    bool HasSelection() const { return m_caret != m_selAnchor; }
    size_t SelStart() const { return (min)(m_caret, m_selAnchor); }
    size_t SelEnd() const { return (max)(m_caret, m_selAnchor); }

    void DeleteSelection() {
        if (!HasSelection()) return;
        size_t s = SelStart();
        size_t e = SelEnd();
        m_text.erase(s, e - s);
        m_caret = s;
        m_selAnchor = s;
    }

    void InsertText(const std::wstring& str) {
        if (str.empty() || IsBusyState()) return;
        DeleteSelection();
        m_text.insert(m_caret, str);
        m_caret += str.size();
        m_selAnchor = m_caret;
        OnTextChanged();
    }

    void OnTextChanged() {
        ClearError();
        m_caretVisible = true;
        ResetCaretTimer();
        RebuildSuggestions();
        bool wantOpen = m_settings.showHistoryDropdown && !m_text.empty() && !m_suggestions.empty();
        m_dropdownOpen = wantOpen;
        if (!m_settings.enableAnimation) {
            m_dropProgress = wantOpen ? 1.0f : 0.0f;
        } else {
            m_typePulse = 1.0f;
            StartAnimTimer();
        }
        m_selectedSuggestion = -1;
        ComputeLayoutMetrics();
        RenderAndPresent();
    }

    void ResetCaretTimer() {
        if (m_hwnd) {
            SetTimer(m_hwnd, kTimerCaret, 530, nullptr);
        }
    }

    void ShowError(const std::wstring& msg) {
        m_errorMsg = msg;
        ComputeLayoutMetrics();
        RenderAndPresent();
        if (m_hwnd) {
            SetTimer(m_hwnd, kTimerErrorClear, 3200, nullptr);
        }
    }

    void ClearError() {
        if (!m_errorMsg.empty()) {
            m_errorMsg.clear();
            if (m_hwnd) KillTimer(m_hwnd, kTimerErrorClear);
        }
    }

    void CopyToClipboard() {
        if (!HasSelection()) return;
        std::wstring sel = m_text.substr(SelStart(), SelEnd() - SelStart());
        if (!OpenClipboard(m_hwnd)) return;
        EmptyClipboard();
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, (sel.size() + 1) * sizeof(wchar_t));
        if (hMem) {
            void* ptr = GlobalLock(hMem);
            if (ptr) {
                memcpy(ptr, sel.c_str(), (sel.size() + 1) * sizeof(wchar_t));
                GlobalUnlock(hMem);
                SetClipboardData(CF_UNICODETEXT, hMem);
            } else {
                GlobalFree(hMem);
            }
        }
        CloseClipboard();
    }

    void PasteFromClipboard() {
        if (!OpenClipboard(m_hwnd)) return;
        HANDLE hData = GetClipboardData(CF_UNICODETEXT);
        if (hData) {
            const wchar_t* psz = static_cast<const wchar_t*>(GlobalLock(hData));
            if (psz) {
                std::wstring pasted = psz;
                GlobalUnlock(hData);
                pasted.erase(std::remove(pasted.begin(), pasted.end(), L'\r'), pasted.end());
                pasted.erase(std::remove(pasted.begin(), pasted.end(), L'\n'), pasted.end());
                InsertText(pasted);
            }
        }
        CloseClipboard();
    }

    void OpenBrowseDialog() {
        if (IsBusyState()) return;
        m_browseDialogOpen = true;
        wchar_t fileBuf[MAX_PATH] = {};
        OPENFILENAMEW ofn = {};
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = m_hwnd;
        ofn.lpstrFilter = L"Programs (*.exe;*.bat;*.cmd;*.msc;*.lnk)\0*.exe;*.bat;*.cmd;*.msc;*.lnk\0All Files (*.*)\0*.*\0";
        ofn.lpstrFile = fileBuf;
        ofn.nMaxFile = MAX_PATH;
        ofn.lpstrTitle = L"Browse";
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY;

        if (GetOpenFileNameW(&ofn)) {
            std::wstring picked = fileBuf;
            if (picked.find(L' ') != std::wstring::npos) {
                picked = L"\"" + picked + L"\"";
            }
            m_text = picked;
            m_caret = m_text.size();
            m_selAnchor = m_caret;
            m_dropdownOpen = false;
            m_dropProgress = 0.0f;
            ClearError();
            RebuildSuggestions();
            ComputeLayoutMetrics();
        }
        m_browseDialogOpen = false;
        ForceForeground();
        RenderAndPresent();
    }

    void TriggerExecute(bool forceAdmin) {
        if (m_hasTriggeredExec || IsBusyState()) return;

        std::wstring cmdToRun = m_text;
        if (m_dropdownOpen && m_selectedSuggestion >= 0 &&
            m_selectedSuggestion < GetVisibleSuggestionCount()) {
            const auto& chosen = m_suggestions[m_selectedSuggestion];
            cmdToRun = chosen.command;
            if (chosen.command.rfind(L"websearch:", 0) != 0) {
                m_text = (chosen.kind == SuggestionKind::App) ? chosen.displayTitle : chosen.command;
                m_caret = m_text.size();
                m_selAnchor = m_caret;
            }
        }

        if (TrimW(cmdToRun).empty()) {
            ShowError(L"Enter a command to run");
            return;
        }

        m_hasTriggeredExec = true;
        m_pendingCommand = cmdToRun;
        m_execForceAdmin = forceAdmin;
        m_webBorderSweep = (cmdToRun.rfind(L"websearch:", 0) == 0 || IsLikelyWebAddress(cmdToRun));
        m_dropdownOpen = false;
        ClearError();

        if (!m_settings.enableAnimation) {
            m_animState = AnimState::LaunchPending;
            PostMessageW(m_hwnd, kMsgExecuteNow, 0, 0);
            return;
        }

        m_execProgress = 0.0f;
        m_animState = AnimState::Executing;
        m_animStartTick = GetTickCount64();
        ComputeLayoutMetrics();
        StartAnimTimer();
        RenderAndPresent();
    }

    // Rendering
    void DrawSoftShadow(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius, float alphaScale) {
        const int layers = 6;
        for (int i = layers; i >= 1; --i) {
            float expand = i * 2.3f * m_scale;
            float offsetY = (i * 1.4f + 2.0f) * m_scale;
            BYTE a = static_cast<BYTE>((min)(255.0f, (22.0f / i) * alphaScale));
            Gdiplus::GraphicsPath sp;
            AddUniformRoundRect(sp,
                                rect.X - expand,
                                rect.Y - expand * 0.4f + offsetY,
                                rect.Width + expand * 2.0f,
                                rect.Height + expand * 1.5f,
                                radius + expand * 0.65f);
            Gdiplus::SolidBrush sb(Gdiplus::Color(a, 0, 0, 0));
            g.FillPath(&sb, &sp);
        }
    }

    void FillSurfaceWithTheme(Gdiplus::Graphics& g,
                              const Gdiplus::GraphicsPath& path,
                              const Gdiplus::RectF& bounds,
                              float cornerRadius,
                              bool isElevatedTab,
                              float opacityMult,
                              Gdiplus::Bitmap* blurredBmp) {
        Gdiplus::PointF ptTop(bounds.X, bounds.Y - 1.0f);
        Gdiplus::PointF ptBot(bounds.X, bounds.GetBottom() + 1.0f);

        auto drawBlurLayer = [&]() {
            if (!blurredBmp) return;
            if (opacityMult >= 0.99f) {
                Gdiplus::TextureBrush blurBrush(blurredBmp, Gdiplus::WrapModeClamp);
                g.FillPath(&blurBrush, &path);
            } else if (opacityMult > 0.01f) {
                Gdiplus::GraphicsState st = g.Save();
                g.SetClip(&path);
                Gdiplus::ColorMatrix cm = {{
                    {1, 0, 0, 0, 0},
                    {0, 1, 0, 0, 0},
                    {0, 0, 1, 0, 0},
                    {0, 0, 0, opacityMult, 0},
                    {0, 0, 0, 0, 1},
                }};
                Gdiplus::ImageAttributes ia;
                ia.SetColorMatrix(&cm, Gdiplus::ColorMatrixFlagsDefault, Gdiplus::ColorAdjustTypeBitmap);
                Gdiplus::Rect dstRc(0, 0, m_canvasW, m_canvasH);
                g.DrawImage(blurredBmp, dstRc, 0, 0, m_blurW, m_blurH, Gdiplus::UnitPixel, &ia);
                g.Restore(st);
            }
        };

        auto drawCleanInsetRim = [&](Gdiplus::Pen& pen) {
            pen.SetLineJoin(Gdiplus::LineJoinRound);
            float inset = 0.55f * m_scale;
            if (bounds.Width > inset * 4.0f && bounds.Height > inset * 4.0f) {
                Gdiplus::GraphicsPath rimPath;
                if (isElevatedTab) {
                    AddRoundedRectPath(rimPath,
                                       bounds.X + inset, bounds.Y + inset,
                                       bounds.Width - inset * 2.0f, bounds.Height - inset,
                                       (max)(1.0f, cornerRadius - inset),
                                       (max)(1.0f, cornerRadius - inset),
                                       0.0f, 0.0f);
                } else {
                    AddUniformRoundRect(rimPath,
                                        bounds.X + inset, bounds.Y + inset,
                                        bounds.Width - inset * 2.0f, bounds.Height - inset * 2.0f,
                                        (max)(1.0f, cornerRadius - inset));
                }
                g.DrawPath(&pen, &rimPath);
            } else {
                g.DrawPath(&pen, &path);
            }
        };

        if (m_settings.theme == ThemeMode::MprdBlur) {
            drawBlurLayer();

            if (isElevatedTab) {
                Gdiplus::SolidBrush tabTint(Gdiplus::Color(static_cast<BYTE>(28.0f * opacityMult), 255, 255, 255));
                g.FillPath(&tabTint, &path);
            }

            Gdiplus::LinearGradientBrush rimGrad(
                ptTop, ptBot,
                Gdiplus::Color(static_cast<BYTE>(46.0f * opacityMult), 255, 255, 255),
                Gdiplus::Color(static_cast<BYTE>(18.0f * opacityMult), 255, 255, 255));
            rimGrad.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            Gdiplus::Pen rimPen(&rimGrad, 1.0f * m_scale);
            drawCleanInsetRim(rimPen);
        } else if (m_settings.theme == ThemeMode::LiquidGlass) {
            drawBlurLayer();
            DrawLiquidGlassOverlay(g, path, bounds, cornerRadius, opacityMult, 0.0f, m_scale);
        } else if (m_settings.theme == ThemeMode::M11Compact) {
            // M-11 Compact: always solid obsidian (#121214), ignores transparentBackground
            BYTE a = static_cast<BYTE>((max)(0.0f, (min)(255.0f, 255.0f * opacityMult)));
            Gdiplus::SolidBrush fill(Gdiplus::Color(a, 18, 18, 20));
            g.FillPath(&fill, &path);

            Gdiplus::Pen border(Gdiplus::Color(static_cast<BYTE>(220.0f * opacityMult), 50, 50, 56), 1.05f * m_scale);
            drawCleanInsetRim(border);
        } else if (m_settings.theme == ThemeMode::Surface) {
            // M-11 Legacy (Surface UI): tactile matte elevated charcoal surface with soft top ambient light
            BYTE a = static_cast<BYTE>((max)(0.0f, (min)(255.0f, 255.0f * opacityMult)));
            Gdiplus::LinearGradientBrush bgBrush(
                ptTop, ptBot,
                Gdiplus::Color(a, 29, 29, 31),
                Gdiplus::Color(a, 21, 21, 23));
            bgBrush.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            g.FillPath(&bgBrush, &path);

            // Subtle top-to-bottom specular rim (tactile raised surface feel)
            Gdiplus::LinearGradientBrush rimGrad(
                ptTop, ptBot,
                Gdiplus::Color(static_cast<BYTE>(255.0f * opacityMult), 62, 62, 66),
                Gdiplus::Color(static_cast<BYTE>(255.0f * opacityMult), 38, 38, 42));
            rimGrad.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            Gdiplus::Pen rimPen(&rimGrad, 1.05f * m_scale);
            drawCleanInsetRim(rimPen);
        } else if (m_settings.theme == ThemeMode::InBarSolid) {
            // inBar Solid: pure black (#000000), fixed opacity, borderless
            BYTE a = static_cast<BYTE>((max)(0.0f, (min)(255.0f, 255.0f * opacityMult)));
            Gdiplus::SolidBrush fill(Gdiplus::Color(a, 0, 0, 0));
            g.FillPath(&fill, &path);
        } else if (m_settings.theme == ThemeMode::InBarBlur) {
            // inBar Blur: Figma Uniform 50 blur + fixed #000000 15% tint, borderless
            drawBlurLayer();
        } else if (m_settings.theme == ThemeMode::MidnightAurora) {
            drawBlurLayer();

            Gdiplus::LinearGradientBrush auroraVeil(
                Gdiplus::PointF(bounds.X, bounds.Y),
                Gdiplus::PointF(bounds.GetRight(), bounds.GetBottom()),
                Gdiplus::Color(static_cast<BYTE>(28.0f * opacityMult), 56, 189, 248),
                Gdiplus::Color(static_cast<BYTE>(28.0f * opacityMult), 139, 92, 246));
            auroraVeil.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            g.FillPath(&auroraVeil, &path);

            Gdiplus::LinearGradientBrush rimGrad(
                Gdiplus::PointF(bounds.X, bounds.Y),
                Gdiplus::PointF(bounds.GetRight(), bounds.GetBottom()),
                Gdiplus::Color(static_cast<BYTE>(140.0f * opacityMult), 56, 189, 248),
                Gdiplus::Color(static_cast<BYTE>(130.0f * opacityMult), 167, 139, 250));
            rimGrad.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            Gdiplus::Pen rimPen(&rimGrad, 1.15f * m_scale);
            drawCleanInsetRim(rimPen);
        } else {
            // MPRD Legacy: rich solid obsidian matte with subtle vertical tone & clean rim
            BYTE aTop = static_cast<BYTE>((max)(0.0f, (min)(255.0f, 248.0f * opacityMult)));
            BYTE aBot = static_cast<BYTE>((max)(0.0f, (min)(255.0f, 252.0f * opacityMult)));

            Gdiplus::Color topCol = isElevatedTab
                ? Gdiplus::Color(aTop, 40, 41, 46)
                : Gdiplus::Color(aTop, 28, 29, 34);
            Gdiplus::Color botCol = isElevatedTab
                ? Gdiplus::Color(aBot, 30, 31, 36)
                : Gdiplus::Color(aBot, 20, 21, 25);

            Gdiplus::LinearGradientBrush bgBrush(ptTop, ptBot, topCol, botCol);
            bgBrush.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            g.FillPath(&bgBrush, &path);

            Gdiplus::LinearGradientBrush rimGrad(
                ptTop, ptBot,
                Gdiplus::Color(static_cast<BYTE>(54.0f * opacityMult), 255, 255, 255),
                Gdiplus::Color(static_cast<BYTE>(20.0f * opacityMult), 255, 255, 255));
            rimGrad.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            Gdiplus::Pen rimPen(&rimGrad, 1.0f * m_scale);
            drawCleanInsetRim(rimPen);
        }
    }

    void RenderAndPresent() {
        if (!m_hwnd) return;
        EnsureBackbuffer();
        if (!m_dibBits) return;

        float ease = 1.0f - std::pow(1.0f - m_openProgress, 3.0f);
        BYTE masterAlpha = static_cast<BYTE>((max)(0.0f, (min)(255.0f, ease * 255.0f)));

        int slideOffsetY = 0;
        if (m_settings.enableAnimation) {
            if (m_animState == AnimState::Opening) {
                slideOffsetY = static_cast<int>(-(1.0f - ease) * 16.0f * m_scale);
            } else if (m_animState == AnimState::Closing) {
                slideOffsetY = static_cast<int>((1.0f - ease) * 12.0f * m_scale);
            }
        }
        int presentX = m_winX;
        int presentY = m_winY + slideOffsetY;

        UpdateBlurForWindowPos(presentX, presentY);

        memset(m_dibBits, 0, static_cast<size_t>(m_canvasW) * m_canvasH * 4);

        Gdiplus::Bitmap canvas(m_canvasW, m_canvasH, m_canvasW * 4,
                               PixelFormat32bppPARGB, static_cast<BYTE*>(m_dibBits));
        Gdiplus::Graphics g(&canvas);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetCompositingQuality(Gdiplus::CompositingQualityDefault);

        std::unique_ptr<Gdiplus::Bitmap> blurredBmp;
        if (UsesBlurBackdrop() &&
            !m_blurredPixels.empty() && m_blurW == m_canvasW && m_blurH == m_canvasH) {
            blurredBmp = std::make_unique<Gdiplus::Bitmap>(
                m_blurW, m_blurH, m_blurW * 4, PixelFormat32bppPARGB,
                reinterpret_cast<BYTE*>(m_blurredPixels.data()));
        }

        const bool isCompact = IsCompact();
        const bool isSurface = IsSurface();
        const bool isLiquid = IsLiquidGlass();
        const bool isInBar = IsInBar();
        const bool isExec = (m_animState == AnimState::Executing || m_animState == AnimState::LaunchPending);
        const float rScale = m_scale * (max)(0.80f, (min)(1.22f, m_hRatio));
        const float pillRadius = isInBar
            ? (min)(15.0f * rScale, m_pillH * 0.27f)
            : (isSurface ? (min)(14.0f * rScale, m_pillH * 0.26f) : GetWindowCornerRadius(m_pillH));
        const float shadowStrength = isInBar ? 0.45f : ((isCompact || isSurface) ? 0.68f : (UsesBlurBackdrop() ? 0.78f : 1.0f));

        float execEase = m_execProgress < 0.5f
            ? (4.0f * m_execProgress * m_execProgress * m_execProgress)
            : (1.0f - std::pow(-2.0f * m_execProgress + 2.0f, 3.0f) * 0.5f);
        float execGlow = isExec ? std::sin(m_execProgress * 3.14159265f) : 0.0f;
        float glowBoost = (max)(execGlow, (max)(m_typePulse * 0.42f, m_hoverBadgeAnim * 0.38f));

        std::wstring tabLabel;
        D2D1_COLOR_F tabTextColor = D2D1::ColorF(0.90f, 0.91f, 0.94f, 0.92f);

        float dropAlpha = m_settings.enableAnimation
            ? (1.0f - std::pow(1.0f - m_dropProgress, 3.0f))
            : (m_dropdownOpen ? 1.0f : 0.0f);
        int dropCount = GetVisibleSuggestionCount();
        bool drawDropdown = (m_dropdownRect.Height > 1.0f && dropAlpha > 0.01f && dropCount > 0);

        // Surfaces & Shadows
        if (isCompact || isSurface) {
            Gdiplus::RectF unifiedRect = m_pillRect;
            bool hasSurfaceChips = isSurface && !m_historyChips.empty() && m_chipsStripRect.Height > 1.0f;
            float chipsExtraH = hasSurfaceChips ? (m_chipsGap + m_chipsH) : 0.0f;

            if (drawDropdown) {
                if (m_dropUpward) {
                    unifiedRect = Gdiplus::RectF(
                        m_pillRect.X, m_dropdownRect.Y,
                        m_pillRect.Width, m_pillRect.GetBottom() - m_dropdownRect.Y);
                } else {
                    unifiedRect = Gdiplus::RectF(
                        m_pillRect.X, m_pillRect.Y,
                        m_pillRect.Width, m_dropdownRect.GetBottom() - m_pillRect.Y);
                }
            } else if (hasSurfaceChips) {
                if (m_dropUpward) {
                    unifiedRect = Gdiplus::RectF(
                        m_pillRect.X, m_pillRect.Y - chipsExtraH,
                        m_pillRect.Width, m_pillRect.Height + chipsExtraH);
                } else {
                    unifiedRect = Gdiplus::RectF(
                        m_pillRect.X, m_pillRect.Y,
                        m_pillRect.Width, m_pillRect.Height + chipsExtraH);
                }
            }

            float minRadius = (min)(pillRadius, unifiedRect.Height * 0.45f);
            DrawSoftShadow(g, unifiedRect, minRadius, shadowStrength);

            Gdiplus::GraphicsPath unifiedPath;
            AddUniformRoundRect(unifiedPath, unifiedRect.X, unifiedRect.Y,
                                unifiedRect.Width, unifiedRect.Height, minRadius);
            FillSurfaceWithTheme(g, unifiedPath, unifiedRect, minRadius, false, 1.0f, nullptr);

            if (isExec && m_webBorderSweep) {
                DrawWhiteLightingBorderSweep(g, unifiedRect, minRadius, m_execProgress, m_scale);
            }

            if (drawDropdown || hasSurfaceChips) {
                float divY = m_dropUpward ? m_pillRect.Y : m_pillRect.GetBottom();
                BYTE divA = static_cast<BYTE>(isSurface ? 255 : static_cast<int>(200.0f * dropAlpha));
                Gdiplus::Pen divPen(isSurface ? Gdiplus::Color(divA, 40, 40, 44) : Gdiplus::Color(divA, 42, 42, 48), 1.0f * m_scale);
                g.DrawLine(&divPen, unifiedRect.X + 1.0f, divY, unifiedRect.GetRight() - 1.0f, divY);
            }

            if (hasSurfaceChips) {
                float chipR = m_chipsH * 0.5f;
                Gdiplus::GraphicsState cClip = g.Save();
                // Expand clip vertically by 2px so top & bottom 1px capsule borders are never clipped
                Gdiplus::RectF safeChipClip(
                    m_chipsStripRect.X,
                    m_chipsStripRect.Y - 2.0f * m_scale,
                    m_chipsStripRect.Width,
                    m_chipsStripRect.Height + 4.0f * m_scale);
                g.SetClip(safeChipClip);
                for (size_t i = 0; i < m_historyChips.size(); ++i) {
                    const auto& chip = m_historyChips[i];
                    Gdiplus::RectF cr(
                        m_chipsStripRect.X + chip.rect.X - m_chipScrollX,
                        chip.rect.Y,
                        chip.rect.Width,
                        chip.rect.Height);
                    if (cr.GetRight() < m_chipsStripRect.X || cr.X > m_chipsStripRect.GetRight()) {
                        continue;
                    }
                    bool chipHov = ((m_hover == HoverTarget::HistoryChip || m_hover == HoverTarget::HistoryChipClose) &&
                                    m_hoverChipIdx == static_cast<int>(i));
                    bool closeHov = (m_hover == HoverTarget::HistoryChipClose && m_hoverChipIdx == static_cast<int>(i));

                    Gdiplus::GraphicsPath cp;
                    AddUniformRoundRect(cp, cr.X, cr.Y, cr.Width, cr.Height, chipR);
                    Gdiplus::LinearGradientBrush fill(
                        Gdiplus::PointF(cr.X, cr.Y),
                        Gdiplus::PointF(cr.X, cr.GetBottom()),
                        chipHov ? Gdiplus::Color(255, 52, 52, 56) : Gdiplus::Color(255, 40, 40, 44),
                        chipHov ? Gdiplus::Color(255, 42, 42, 46) : Gdiplus::Color(255, 32, 32, 36));
                    fill.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                    g.FillPath(&fill, &cp);

                    Gdiplus::LinearGradientBrush rimGrad(
                        Gdiplus::PointF(cr.X, cr.Y),
                        Gdiplus::PointF(cr.X, cr.GetBottom()),
                        chipHov ? Gdiplus::Color(255, 86, 86, 92) : Gdiplus::Color(255, 66, 66, 72),
                        chipHov ? Gdiplus::Color(255, 60, 60, 66) : Gdiplus::Color(255, 46, 46, 52));
                    rimGrad.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                    Gdiplus::Pen rim(&rimGrad, 1.0f * m_scale);
                    g.DrawPath(&rim, &cp);

                    Gdiplus::RectF xRc(
                        m_chipsStripRect.X + chip.closeRect.X - m_chipScrollX,
                        chip.closeRect.Y,
                        chip.closeRect.Width,
                        chip.closeRect.Height);
                    float xCx = xRc.X + xRc.Width * 0.48f;
                    float xCy = xRc.Y + xRc.Height * 0.50f;
                    if (closeHov) {
                        float dotR = 7.0f * rScale;
                        Gdiplus::SolidBrush xBg(Gdiplus::Color(255, 72, 72, 78));
                        g.FillEllipse(&xBg, xCx - dotR, xCy - dotR, dotR * 2.0f, dotR * 2.0f);
                    }
                    Gdiplus::Color xCol = closeHov
                        ? Gdiplus::Color(255, 244, 244, 246)
                        : (chipHov ? Gdiplus::Color(255, 200, 200, 206) : Gdiplus::Color(255, 132, 132, 140));
                    DrawMinimalCloseIcon(g, xCx, xCy, 7.0f * rScale, xCol);
                }
                g.Restore(cClip);
            }
        } else {
            if (ShowsStatusTab() && m_tabRect.Width > 0) {
                float tabR = (max)(6.0f * rScale, (min)(13.0f * rScale, m_tabH * (m_settings.roundedWindow / 100.0f) * 1.15f));
                DrawSoftShadow(g, Gdiplus::RectF(m_tabRect.X, m_tabRect.Y, m_tabRect.Width, m_tabH),
                               tabR, shadowStrength * 0.55f);

                Gdiplus::GraphicsPath tabPath;
                AddRoundedRectPath(tabPath, m_tabRect.X, m_tabRect.Y,
                                   m_tabRect.Width, m_tabRect.Height,
                                   tabR, tabR, 0.0f, 0.0f);
                FillSurfaceWithTheme(g, tabPath, m_tabRect, tabR, true, 1.0f, blurredBmp.get());

                if (m_hoverTabAnim > 0.01f) {
                    Gdiplus::SolidBrush hov(Gdiplus::Color(static_cast<BYTE>(28.0f * m_hoverTabAnim), 255, 255, 255));
                    g.FillPath(&hov, &tabPath);
                }

                float iconCx = m_tabRect.X + 16.0f * rScale;
                float iconCy = m_tabRect.Y + m_tabH * 0.52f;

                if (!m_errorMsg.empty()) {
                    DrawFilledAlertIcon(g, iconCx, iconCy, 12.0f * rScale,
                                        Gdiplus::Color(255, 239, 68, 68),
                                        Gdiplus::Color(255, 255, 255, 255));
                    tabLabel = m_errorMsg;
                    tabTextColor = D2D1::ColorF(0.99f, 0.65f, 0.65f, 1.0f);
                } else if (isExec) {
                    DrawFilledBoltIcon(g, iconCx, iconCy, 11.5f * rScale,
                                       m_adminMode ? Gdiplus::Color(255, 245, 158, 11)
                                                   : Gdiplus::Color(255, 56, 189, 248));
                    tabLabel = L"Launching command..";
                    tabTextColor = m_adminMode
                        ? D2D1::ColorF(0.99f, 0.88f, 0.36f, 1.0f)
                        : D2D1::ColorF(0.56f, 0.87f, 0.99f, 1.0f);
                } else if (m_processElevated) {
                    DrawFilledShieldIcon(g, iconCx, iconCy, 11.5f * rScale,
                                         Gdiplus::Color(255, 245, 158, 11));
                    tabLabel = L"Elevated (Admin)";
                    tabTextColor = D2D1::ColorF(0.99f, 0.83f, 0.30f, 1.0f);
                } else if (m_adminMode) {
                    DrawFilledShieldIcon(g, iconCx, iconCy, 11.5f * rScale,
                                         Gdiplus::Color(255, 245, 158, 11));
                    tabLabel = L"Switch to User";
                    tabTextColor = D2D1::ColorF(0.99f, 0.83f, 0.30f, 1.0f);
                } else {
                    DrawFilledBoltIcon(g, iconCx, iconCy, 11.5f * rScale,
                                       isLiquid ? Gdiplus::Color(240, 255, 255, 255)
                                                : Gdiplus::Color(255, 56, 189, 248));
                    tabLabel = L"Switch to Admin";
                }
            }

            DrawSoftShadow(g, m_pillRect, pillRadius, shadowStrength);
            Gdiplus::GraphicsPath pillPath;
            AddUniformRoundRect(pillPath, m_pillRect.X, m_pillRect.Y,
                                m_pillRect.Width, m_pillRect.Height, pillRadius);
            FillSurfaceWithTheme(g, pillPath, m_pillRect, pillRadius, false, 1.0f, blurredBmp.get());

            if (isExec && m_webBorderSweep) {
                DrawWhiteLightingBorderSweep(g, m_pillRect, pillRadius, m_execProgress, m_scale);
            }

            if (isInBar && !m_historyChips.empty() && m_chipsStripRect.Height > 1.0f) {
                float chipR = (min)(8.0f * rScale, m_chipsH * 0.42f);
                Gdiplus::GraphicsState cClip = g.Save();
                g.SetClip(m_chipsStripRect);
                for (size_t i = 0; i < m_historyChips.size(); ++i) {
                    const auto& chip = m_historyChips[i];
                    Gdiplus::RectF cr(
                        m_chipsStripRect.X + chip.rect.X - m_chipScrollX,
                        chip.rect.Y,
                        chip.rect.Width,
                        chip.rect.Height);
                    if (cr.GetRight() < m_chipsStripRect.X || cr.X > m_chipsStripRect.GetRight()) {
                        continue;
                    }
                    Gdiplus::GraphicsPath cp;
                    AddUniformRoundRect(cp, cr.X, cr.Y, cr.Width, cr.Height, chipR);
                    FillSurfaceWithTheme(g, cp, cr, chipR, false, 1.0f, blurredBmp.get());
                    bool chipHov = ((m_hover == HoverTarget::HistoryChip || m_hover == HoverTarget::HistoryChipClose) &&
                                    m_hoverChipIdx == static_cast<int>(i));
                    bool closeHov = (m_hover == HoverTarget::HistoryChipClose && m_hoverChipIdx == static_cast<int>(i));
                    if (chipHov) {
                        Gdiplus::SolidBrush hov(Gdiplus::Color(38, 255, 255, 255));
                        g.FillPath(&hov, &cp);
                    }

                    Gdiplus::RectF xRc(
                        m_chipsStripRect.X + chip.closeRect.X - m_chipScrollX,
                        chip.closeRect.Y,
                        chip.closeRect.Width,
                        chip.closeRect.Height);
                    float xCx = xRc.X + xRc.Width * 0.48f;
                    float xCy = xRc.Y + xRc.Height * 0.50f;
                    if (closeHov) {
                        float dotR = 7.5f * rScale;
                        Gdiplus::SolidBrush xBg(Gdiplus::Color(52, 255, 255, 255));
                        g.FillEllipse(&xBg, xCx - dotR, xCy - dotR, dotR * 2.0f, dotR * 2.0f);
                    }
                    Gdiplus::Color xCol = closeHov
                        ? Gdiplus::Color(255, 255, 255, 255)
                        : (chipHov ? Gdiplus::Color(220, 235, 238, 244)
                                   : (IsInBarBlur() ? Gdiplus::Color(170, 220, 224, 232) : Gdiplus::Color(135, 155, 160, 170)));
                    DrawMinimalCloseIcon(g, xCx, xCy, 7.2f * rScale, xCol);
                }
                g.Restore(cClip);
            }

            if (drawDropdown) {
                float dropRadius = isInBar
                    ? (min)(15.0f * rScale, m_dropdownRect.Height * 0.35f)
                    : (min)(pillRadius, m_dropdownRect.Height * 0.42f);
                DrawSoftShadow(g, m_dropdownRect, dropRadius, shadowStrength * 0.85f * dropAlpha);
                Gdiplus::GraphicsPath dropPath;
                AddUniformRoundRect(dropPath, m_dropdownRect.X, m_dropdownRect.Y,
                                    m_dropdownRect.Width, m_dropdownRect.Height, dropRadius);
                FillSurfaceWithTheme(g, dropPath, m_dropdownRect, dropRadius, false, dropAlpha, blurredBmp.get());
            }
        }

        // Left Icon & Launch Spin
        {
            float cx = m_badgeRect.X + m_badgeRect.Width * 0.5f;
            float cy = m_badgeRect.Y + m_badgeRect.Height * 0.5f;

            Gdiplus::GraphicsState iconState = g.Save();
            if (isExec) {
                float angleDeg = execEase * 360.0f;
                g.TranslateTransform(cx, cy);
                g.RotateTransform(angleDeg);
                g.TranslateTransform(-cx, -cy);
            }

            if (isInBar || isCompact || isSurface) {
                // Hover background tile on left Search/Guard slot
                if (m_hoverBadgeAnim > 0.01f) {
                    if (isInBar) {
                        float outerPad = (max)(3.5f * m_scale, m_pillH * 0.06f);
                        float hr = (max)(8.0f * rScale, pillRadius - outerPad);
                        Gdiplus::GraphicsPath sp;
                        AddUniformRoundRect(sp, m_badgeRect.X, m_badgeRect.Y,
                                            m_badgeRect.Width, m_badgeRect.Height, hr);
                        Gdiplus::SolidBrush hov(Gdiplus::Color(static_cast<BYTE>(38.0f * m_hoverBadgeAnim), 255, 255, 255));
                        g.FillPath(&hov, &sp);
                    } else if (isSurface) {
                        Gdiplus::GraphicsPath hp;
                        AddUniformRoundRect(hp, m_badgeRect.X, m_badgeRect.Y,
                                            m_badgeRect.Width, m_badgeRect.Height, 7.0f * rScale);
                        Gdiplus::SolidBrush hb(Gdiplus::Color(static_cast<BYTE>(255.0f * m_hoverBadgeAnim), 42, 42, 46));
                        g.FillPath(&hb, &hp);
                    } else {
                        Gdiplus::SolidBrush hb(Gdiplus::Color(static_cast<BYTE>(32.0f * m_hoverBadgeAnim), 255, 255, 255));
                        g.FillEllipse(&hb, m_badgeRect);
                    }
                }

                // Fluent Liquid morph between Search icon and Guard (Shield) Admin icon
                float adminEase = m_adminMorphAnim * m_adminMorphAnim * (3.0f - 2.0f * m_adminMorphAnim);
                float morphT = (max)(m_adminMorphAnim, m_hoverBadgeAnim);
                float smoothT = morphT * morphT * (3.0f - 2.0f * morphT);
                float liquidPulse = std::sin(smoothT * 3.14159265f);
                float adminPulse = std::sin(adminEase * 3.14159265f);

                if (liquidPulse > 0.02f || adminEase > 0.02f) {
                    float haloR = (isInBar ? m_pillH * 0.24f : m_badgeRect.Width * 0.42f) *
                                  (1.0f + 0.30f * (max)(liquidPulse, adminPulse));
                    BYTE haloA = static_cast<BYTE>((min)(255.0f, 34.0f * liquidPulse + 42.0f * adminPulse + 24.0f * adminEase));
                    Gdiplus::Color haloCol = LerpColor(
                        Gdiplus::Color(haloA, 255, 255, 255),
                        Gdiplus::Color(haloA, 245, 158, 11),
                        adminEase);
                    Gdiplus::SolidBrush hb(haloCol);
                    g.FillEllipse(&hb, cx - haloR, cy - haloR, haloR * 2.0f, haloR * 2.0f);
                }

                float searchAlpha = 1.0f - smoothT;
                if (searchAlpha > 0.02f) {
                    Gdiplus::GraphicsState sSt = g.Save();
                    float sc = 1.0f - 0.35f * smoothT;
                    g.TranslateTransform(cx, cy);
                    g.ScaleTransform(sc * (1.0f + 0.14f * liquidPulse), sc * (1.0f - 0.12f * liquidPulse));
                    g.RotateTransform(-22.0f * smoothT);
                    g.TranslateTransform(-cx, -cy);
                    Gdiplus::Color sBase = isInBar ? Gdiplus::Color(255, 204, 204, 204)
                                                   : (isSurface ? Gdiplus::Color(255, 138, 138, 138)
                                                                : Gdiplus::Color(210, 156, 158, 166));
                    Gdiplus::Color sCol(static_cast<BYTE>(sBase.GetA() * searchAlpha),
                                        sBase.GetR(), sBase.GetG(), sBase.GetB());
                    float sSz = isInBar ? (m_pillH * 0.33f) : (m_badgeRect.Width * 0.60f);
                    DrawOutlineSearchIcon(g, cx, cy, sSz, sCol);
                    g.Restore(sSt);
                }

                if (smoothT > 0.02f) {
                    Gdiplus::GraphicsState gSt = g.Save();
                    float overshoot = 0.62f + 0.38f * smoothT + 0.12f * (max)(liquidPulse, adminPulse);
                    g.TranslateTransform(cx, cy);
                    g.ScaleTransform(overshoot * (1.0f - 0.08f * liquidPulse), overshoot * (1.0f + 0.10f * liquidPulse));
                    g.TranslateTransform(-cx, -cy);
                    Gdiplus::Color gDef = isInBar ? Gdiplus::Color(255, 255, 255, 255)
                                                  : Gdiplus::Color(255, 236, 236, 236);
                    Gdiplus::Color gAdm = Gdiplus::Color(255, 245, 158, 11);
                    Gdiplus::Color gCol = LerpColor(gDef, gAdm, adminEase);
                    gCol = Gdiplus::Color(static_cast<BYTE>(gCol.GetA() * smoothT), gCol.GetR(), gCol.GetG(), gCol.GetB());
                    float gSz = isInBar ? (m_pillH * 0.30f) : (m_badgeRect.Width * 0.54f);
                    DrawFilledShieldIcon(g, cx, cy, gSz, gCol);
                    g.Restore(gSt);
                }
            } else {
                if (glowBoost > 0.01f) {
                    for (int r = 3; r >= 1; --r) {
                        float exp = r * 3.6f * rScale * (0.6f + 0.5f * glowBoost);
                        BYTE ga = static_cast<BYTE>((min)(255.0f, (42.0f / r) * glowBoost));
                        Gdiplus::GraphicsPath gp;
                        AddUniformRoundRect(gp,
                                            m_badgeRect.X - exp, m_badgeRect.Y - exp,
                                            m_badgeRect.Width + exp * 2.0f,
                                            m_badgeRect.Height + exp * 2.0f,
                                            11.0f * rScale + exp * 0.5f);
                        Gdiplus::SolidBrush gb(m_adminMode
                            ? Gdiplus::Color(ga, 253, 210, 60)
                            : (isLiquid ? Gdiplus::Color(ga, 240, 248, 255) : Gdiplus::Color(ga, 96, 224, 255)));
                        g.FillPath(&gb, &gp);
                    }
                }

                g.Restore(iconState);

                Gdiplus::Color baseBracket = m_adminMode
                    ? Gdiplus::Color(220, 245, 158, 11)
                    : (isLiquid ? Gdiplus::Color(185, 255, 255, 255) : Gdiplus::Color(215, 56, 189, 248));
                Gdiplus::Color brightBracket = m_adminMode
                    ? Gdiplus::Color(255, 254, 232, 128)
                    : (isLiquid ? Gdiplus::Color(255, 255, 255, 255) : Gdiplus::Color(255, 186, 238, 255));
                DrawCornerBrackets(g, m_badgeRect.X, m_badgeRect.Y, m_badgeRect.Width,
                                   m_badgeRect.Width * 0.21f, (1.45f + 0.35f * execGlow) * m_scale,
                                   LerpColor(baseBracket, brightBracket, glowBoost));

                float inset = m_badgeRect.Width * 0.09f;
                Gdiplus::RectF inner(
                    m_badgeRect.X + inset, m_badgeRect.Y + inset,
                    m_badgeRect.Width - inset * 2.0f, m_badgeRect.Height - inset * 2.0f);
                Gdiplus::GraphicsPath badgePath;
                AddUniformRoundRect(badgePath, inner.X, inner.Y, inner.Width, inner.Height, inner.Width * 0.26f);

                BYTE topA = static_cast<BYTE>((min)(255.0f, (isLiquid ? 54.0f : 74.0f) + 140.0f * execGlow + 34.0f * (max)(m_typePulse, m_hoverBadgeAnim)));
                BYTE botA = static_cast<BYTE>((min)(255.0f, (isLiquid ? 24.0f : 36.0f) + 115.0f * execGlow + 20.0f * (max)(m_typePulse, m_hoverBadgeAnim)));
                Gdiplus::Color gradTop = m_adminMode
                    ? Gdiplus::Color(topA, 250, 185, 32)
                    : (isLiquid ? Gdiplus::Color(topA, 255, 255, 255) : Gdiplus::Color(topA, 56, 204, 255));
                Gdiplus::Color gradBot = m_adminMode
                    ? Gdiplus::Color(botA, 202, 102, 12)
                    : (isLiquid ? Gdiplus::Color(botA, 186, 212, 230) : Gdiplus::Color(botA, 14, 152, 233));

                Gdiplus::LinearGradientBrush badgeFill(
                    Gdiplus::PointF(inner.X, inner.Y - 1.0f),
                    Gdiplus::PointF(inner.X, inner.GetBottom() + 1.0f),
                    gradTop, gradBot);
                badgeFill.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillPath(&badgeFill, &badgePath);

                iconState = g.Save();
                if (isExec) {
                    float angleDeg = execEase * 360.0f;
                    g.TranslateTransform(cx, cy);
                    g.RotateTransform(angleDeg);
                    g.TranslateTransform(-cx, -cy);
                }

                float badgeIconSz = inner.Width * 0.54f;
                if (m_adminMode) {
                    Gdiplus::Color shieldCol = LerpColor(
                        Gdiplus::Color(255, 245, 158, 11),
                        Gdiplus::Color(255, 254, 240, 138), execGlow);
                    DrawFilledShieldIcon(g, cx, cy, badgeIconSz, shieldCol);
                } else {
                    Gdiplus::Color termCol = LerpColor(
                        isLiquid ? Gdiplus::Color(245, 255, 255, 255) : Gdiplus::Color(255, 56, 189, 248),
                        Gdiplus::Color(255, 236, 250, 255), execGlow);
                    Gdiplus::Color cutCol = isLiquid
                        ? Gdiplus::Color(255, 34, 48, 60)
                        : Gdiplus::Color(255, 12, 32, 48);
                    DrawFilledTerminalIcon(g, cx, cy, badgeIconSz, termCol, cutCol);
                }
            }
            g.Restore(iconState);
        }

        // Selection & Caret
        float caretTextX = MeasureDirectWriteWidth(m_text, m_caret, m_fmtInput);
        float viewW = m_inputRect.Width - 4.0f * m_scale;
        if (caretTextX - m_scrollX > viewW) {
            m_scrollX = caretTextX - viewW;
        } else if (caretTextX - m_scrollX < 0.0f) {
            m_scrollX = caretTextX;
        }
        if (m_text.empty()) m_scrollX = 0.0f;

        {
            Gdiplus::GraphicsState saved = g.Save();
            g.SetClip(m_inputRect);

            float caretH = 19.0f * rScale;
            float caretY = m_inputRect.Y + (m_inputRect.Height - caretH) * 0.5f;

            if (!m_text.empty() && HasSelection()) {
                float x1 = m_inputRect.X + MeasureDirectWriteWidth(m_text, SelStart(), m_fmtInput) - m_scrollX;
                float x2 = m_inputRect.X + MeasureDirectWriteWidth(m_text, SelEnd(), m_fmtInput) - m_scrollX;
                Gdiplus::Color selCol = m_adminMode
                    ? Gdiplus::Color(92, 245, 158, 11)
                    : (isCompact ? Gdiplus::Color(70, 255, 255, 255) : Gdiplus::Color(92, 56, 189, 248));
                Gdiplus::SolidBrush selBrush(selCol);
                Gdiplus::GraphicsPath selPath;
                AddUniformRoundRect(selPath, x1, caretY - 1.5f * m_scale,
                                    (max)(2.0f, x2 - x1), caretH + 3.0f * m_scale, 4.0f * m_scale);
                g.FillPath(&selBrush, &selPath);
            }

            if (m_caretVisible && !isExec && !(!m_errorMsg.empty() && (isCompact || isInBar || isSurface))) {
                float cx = m_inputRect.X + caretTextX - m_scrollX;
                Gdiplus::Color caretCol = (m_adminMode || isSurface)
                    ? Gdiplus::Color(255, 234, 179, 8)
                    : Gdiplus::Color(255, 244, 244, 247);
                Gdiplus::SolidBrush caretBrush(caretCol);
                Gdiplus::GraphicsPath cp;
                AddUniformRoundRect(cp, cx, caretY, 1.7f * m_scale, caretH, 0.85f * m_scale);
                g.FillPath(&caretBrush, &cp);
            }
            g.Restore(saved);
        }

        // Browse Button
        {
            float fcx = m_browseRect.X + m_browseRect.Width * 0.5f;
            float fcy = m_browseRect.Y + m_browseRect.Height * 0.5f;
            if (isInBar) {
                if (m_hoverBrowseAnim > 0.01f) {
                    float outerPad = (max)(3.5f * m_scale, m_pillH * 0.06f);
                    float hr = (max)(8.0f * rScale, pillRadius - outerPad);
                    Gdiplus::GraphicsPath bp;
                    AddUniformRoundRect(bp, m_browseRect.X, m_browseRect.Y,
                                        m_browseRect.Width, m_browseRect.Height, hr);
                    Gdiplus::SolidBrush hovBrush(Gdiplus::Color(static_cast<BYTE>(38.0f * m_hoverBrowseAnim), 255, 255, 255));
                    g.FillPath(&hovBrush, &bp);
                }
                Gdiplus::Color col = LerpColor(Gdiplus::Color(255, 204, 204, 204), Gdiplus::Color(255, 255, 255, 255), m_hoverBrowseAnim);
                DrawOutlineFolderIcon(g, fcx, fcy, m_pillH * 0.32f, col);
            } else if (isSurface) {
                if (m_hoverBrowseAnim > 0.01f) {
                    Gdiplus::GraphicsPath bp;
                    AddUniformRoundRect(bp, m_browseRect.X, m_browseRect.Y,
                                        m_browseRect.Width, m_browseRect.Height, 7.0f * rScale);
                    Gdiplus::SolidBrush hovBrush(Gdiplus::Color(static_cast<BYTE>(255.0f * m_hoverBrowseAnim), 40, 40, 40));
                    g.FillPath(&hovBrush, &bp);
                }
                Gdiplus::Color col = LerpColor(Gdiplus::Color(255, 138, 138, 138), Gdiplus::Color(255, 236, 236, 236), m_hoverBrowseAnim);
                DrawOutlineFolderIcon(g, fcx, fcy, m_browseRect.Width * 0.56f, col);
            } else {
                if (m_hoverBrowseAnim > 0.01f) {
                    Gdiplus::SolidBrush hovBrush(Gdiplus::Color(static_cast<BYTE>(30.0f * m_hoverBrowseAnim), 255, 255, 255));
                    g.FillEllipse(&hovBrush, m_browseRect);
                }
                if (isCompact) {
                    Gdiplus::Color col = LerpColor(Gdiplus::Color(180, 148, 150, 158), Gdiplus::Color(255, 255, 255, 255), m_hoverBrowseAnim);
                    DrawOutlineFolderIcon(g, fcx, fcy, m_browseRect.Width * 0.56f, col);
                } else {
                    Gdiplus::Color col = LerpColor(Gdiplus::Color(186, 198, 202, 212), Gdiplus::Color(255, 255, 255, 255), m_hoverBrowseAnim);
                    DrawFilledFolderIcon(g, fcx, fcy, m_browseRect.Width * 0.48f, col);
                }
            }
        }

        // Run Button
        std::wstring runBtnText = m_adminMode ? L"Run Admin" : L"Run";
        float runIconSz = (m_adminMode ? 11.5f : 10.5f) * rScale;
        float runIconGap = 6.5f * rScale;
        float runTextW = MeasureDirectWriteWidth(runBtnText, runBtnText.size(), m_fmtButton);
        float runTotalW = runIconSz + runIconGap + runTextW;
        float runContentStartX = m_runBtnRect.X + (m_runBtnRect.Width - runTotalW) * 0.5f;

        {
            float h = m_hoverRunAnim;
            float adminEase = m_adminMorphAnim * m_adminMorphAnim * (3.0f - 2.0f * m_adminMorphAnim);
            float rcx = m_runBtnRect.X + m_runBtnRect.Width * 0.5f;
            float rcy = m_runBtnRect.Y + m_runBtnRect.Height * 0.5f;

            if (isInBar) {
                if (h > 0.01f) {
                    float outerPad = (max)(3.5f * m_scale, m_pillH * 0.06f);
                    float hr = (max)(8.0f * rScale, pillRadius - outerPad);
                    Gdiplus::GraphicsPath rp;
                    AddUniformRoundRect(rp, m_runBtnRect.X, m_runBtnRect.Y,
                                        m_runBtnRect.Width, m_runBtnRect.Height, hr);
                    Gdiplus::SolidBrush hov(Gdiplus::Color(static_cast<BYTE>(38.0f * h), 255, 255, 255));
                    g.FillPath(&hov, &rp);
                }
                Gdiplus::Color baseCol = LerpColor(Gdiplus::Color(255, 204, 204, 204), Gdiplus::Color(255, 245, 158, 11), adminEase);
                Gdiplus::Color litCol = LerpColor(Gdiplus::Color(255, 255, 255, 255), Gdiplus::Color(255, 254, 240, 138), adminEase);
                DrawUpRightArrowIcon(g, rcx, rcy, m_pillH * 0.28f, LerpColor(baseCol, litCol, h));
            } else if (isSurface) {
                // M-11 Legacy (Surface UI) tactile keycap button with smooth color transition to amber on Admin
                Gdiplus::GraphicsPath kp;
                AddUniformRoundRect(kp, m_runBtnRect.X, m_runBtnRect.Y,
                                    m_runBtnRect.Width, m_runBtnRect.Height, 6.0f * rScale);
                Gdiplus::Color defBg = LerpColor(Gdiplus::Color(255, 36, 36, 40), Gdiplus::Color(255, 50, 50, 54), h);
                Gdiplus::Color admBg = LerpColor(Gdiplus::Color(255, 54, 42, 16), Gdiplus::Color(255, 76, 58, 20), h);
                Gdiplus::Color bgCol = LerpColor(defBg, admBg, adminEase);
                Gdiplus::Color defRim = LerpColor(Gdiplus::Color(255, 58, 58, 64), Gdiplus::Color(255, 82, 82, 88), h);
                Gdiplus::Color admRim = Gdiplus::Color(255, 214, 158, 22);
                Gdiplus::Color rimCol = LerpColor(defRim, admRim, adminEase);
                Gdiplus::SolidBrush kb(bgCol);
                g.FillPath(&kb, &kp);
                Gdiplus::Pen kr(rimCol, 1.0f * m_scale);
                g.DrawPath(&kr, &kp);
            } else if (isCompact) {
                if (h > 0.01f) {
                    Gdiplus::SolidBrush hov(Gdiplus::Color(static_cast<BYTE>(34.0f * h), 255, 255, 255));
                    g.FillEllipse(&hov, m_runBtnRect);
                }
                Gdiplus::Color baseCol = LerpColor(Gdiplus::Color(195, 156, 158, 166), Gdiplus::Color(245, 245, 158, 11), adminEase);
                Gdiplus::Color litCol = LerpColor(Gdiplus::Color(255, 255, 255, 255), Gdiplus::Color(255, 254, 240, 138), adminEase);
                DrawCircleChevronRightIcon(g, rcx, rcy, m_runBtnRect.Width * 0.60f, LerpColor(baseCol, litCol, h));
            } else if (isLiquid) {
                float btnR = m_runBtnRect.Height * 0.5f;
                Gdiplus::GraphicsPath btnPath;
                AddUniformRoundRect(btnPath, m_runBtnRect.X, m_runBtnRect.Y,
                                    m_runBtnRect.Width, m_runBtnRect.Height, btnR);

                if (m_adminMode) {
                    Gdiplus::PointF gStart(m_runBtnRect.X, m_runBtnRect.Y);
                    Gdiplus::PointF gEnd(m_runBtnRect.GetRight(), m_runBtnRect.GetBottom());
                    Gdiplus::LinearGradientBrush fill(gStart, gEnd,
                        LerpColor(Gdiplus::Color(115, 245, 158, 11), Gdiplus::Color(195, 251, 191, 36), h),
                        LerpColor(Gdiplus::Color(75, 180, 83, 9), Gdiplus::Color(155, 217, 119, 6), h));
                    fill.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                    g.FillPath(&fill, &btnPath);
                }

                DrawLiquidGlassOverlay(g, btnPath, m_runBtnRect, btnR, 1.0f, h, m_scale);

                Gdiplus::Color arrowCol = m_adminMode
                    ? Gdiplus::Color(255, 254, 240, 138)
                    : Gdiplus::Color(255, 255, 255, 255);
                DrawRightArrowIcon(g, rcx, rcy, m_runBtnRect.Height * 0.44f, arrowCol);
            } else {
                Gdiplus::GraphicsPath btnPath;
                AddUniformRoundRect(btnPath, m_runBtnRect.X, m_runBtnRect.Y,
                                    m_runBtnRect.Width, m_runBtnRect.Height, m_runBtnRect.Height * 0.5f);

                Gdiplus::PointF gStart(m_runBtnRect.X, m_runBtnRect.Y);
                Gdiplus::PointF gEnd(m_runBtnRect.GetRight(), m_runBtnRect.GetBottom());

                if (m_adminMode) {
                    Gdiplus::Color c1 = LerpColor(Gdiplus::Color(132, 202, 112, 8), Gdiplus::Color(210, 245, 158, 11), h);
                    Gdiplus::Color c2 = LerpColor(Gdiplus::Color(104, 134, 58, 12), Gdiplus::Color(185, 217, 119, 6), h);
                    Gdiplus::LinearGradientBrush fill(gStart, gEnd, c1, c2);
                    fill.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                    g.FillPath(&fill, &btnPath);

                    Gdiplus::Pen border(LerpColor(Gdiplus::Color(200, 245, 158, 11), Gdiplus::Color(255, 253, 224, 71), h), 1.15f * m_scale);
                    g.DrawPath(&border, &btnPath);
                } else {
                    Gdiplus::Color baseTop = UsesBlurBackdrop() ? Gdiplus::Color(72, 255, 255, 255) : Gdiplus::Color(235, 78, 80, 88);
                    Gdiplus::Color baseBot = UsesBlurBackdrop() ? Gdiplus::Color(36, 255, 255, 255) : Gdiplus::Color(235, 54, 56, 62);
                    Gdiplus::Color hovLeft = (m_settings.theme == ThemeMode::MidnightAurora)
                        ? Gdiplus::Color(228, 56, 189, 248)
                        : Gdiplus::Color(215, 56, 176, 240);
                    Gdiplus::Color hovRight = (m_settings.theme == ThemeMode::MidnightAurora)
                        ? Gdiplus::Color(228, 139, 92, 246)
                        : Gdiplus::Color(215, 59, 130, 246);

                    Gdiplus::LinearGradientBrush fill(gStart, gEnd, LerpColor(baseTop, hovLeft, h), LerpColor(baseBot, hovRight, h));
                    fill.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                    g.FillPath(&fill, &btnPath);

                    Gdiplus::LinearGradientBrush rim(gStart, gEnd,
                        LerpColor(Gdiplus::Color(100, 255, 255, 255), Gdiplus::Color(215, 186, 238, 255), h),
                        LerpColor(Gdiplus::Color(34, 255, 255, 255), Gdiplus::Color(145, 196, 181, 253), h));
                    rim.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                    Gdiplus::Pen border(&rim, 1.15f * m_scale);
                    g.DrawPath(&border, &btnPath);
                }

                Gdiplus::Color iconCol = m_adminMode
                    ? Gdiplus::Color(255, 254, 240, 138)
                    : Gdiplus::Color(255, 252, 252, 255);
                float iconCx = runContentStartX + runIconSz * 0.5f;
                float iconCy = rcy;
                if (m_adminMode) DrawFilledShieldIcon(g, iconCx, iconCy, runIconSz, iconCol);
                else DrawFilledPlayIcon(g, iconCx, iconCy, runIconSz, iconCol);
            }
        }

        // Close Button
        if (!isCompact && m_closeRect.Width > 0) {
            if (isInBar) {
                if (m_hoverCloseAnim > 0.01f) {
                    float outerPad = (max)(3.5f * m_scale, m_pillH * 0.06f);
                    float hr = (max)(8.0f * rScale, pillRadius - outerPad);
                    Gdiplus::GraphicsPath cp;
                    AddUniformRoundRect(cp, m_closeRect.X, m_closeRect.Y,
                                        m_closeRect.Width, m_closeRect.Height, hr);
                    Gdiplus::SolidBrush hov(Gdiplus::Color(static_cast<BYTE>(38.0f * m_hoverCloseAnim), 255, 255, 255));
                    g.FillPath(&hov, &cp);
                }
                Gdiplus::Color xCol = LerpColor(
                    Gdiplus::Color(255, 204, 204, 204),
                    Gdiplus::Color(255, 255, 255, 255), m_hoverCloseAnim);
                DrawMinimalCloseIcon(g,
                                     m_closeRect.X + m_closeRect.Width * 0.5f,
                                     m_closeRect.Y + m_closeRect.Height * 0.5f,
                                     m_pillH * 0.21f, xCol);
            } else if (isSurface) {
                if (m_hoverCloseAnim > 0.01f) {
                    Gdiplus::GraphicsPath cp;
                    AddUniformRoundRect(cp, m_closeRect.X, m_closeRect.Y,
                                        m_closeRect.Width, m_closeRect.Height, 7.0f * rScale);
                    Gdiplus::SolidBrush hov(Gdiplus::Color(static_cast<BYTE>(255.0f * m_hoverCloseAnim), 40, 40, 40));
                    g.FillPath(&hov, &cp);
                }
                Gdiplus::Color xCol = LerpColor(
                    Gdiplus::Color(255, 138, 138, 138),
                    Gdiplus::Color(255, 236, 236, 236), m_hoverCloseAnim);
                DrawMinimalCloseIcon(g,
                                     m_closeRect.X + m_closeRect.Width * 0.5f,
                                     m_closeRect.Y + m_closeRect.Height * 0.5f,
                                     m_closeRect.Width * 0.34f, xCol);
            } else {
                if (m_hoverCloseAnim > 0.01f) {
                    Gdiplus::SolidBrush hov(Gdiplus::Color(static_cast<BYTE>(40.0f * m_hoverCloseAnim), 255, 255, 255));
                    g.FillEllipse(&hov, m_closeRect);
                }
                Gdiplus::Color xCol = LerpColor(
                    Gdiplus::Color(186, 200, 202, 210),
                    Gdiplus::Color(255, 255, 255, 255), m_hoverCloseAnim);
                DrawMinimalCloseIcon(g,
                                     m_closeRect.X + m_closeRect.Width * 0.5f,
                                     m_closeRect.Y + m_closeRect.Height * 0.5f,
                                     m_closeRect.Width * 0.35f, xCol);
            }
        }

        // Dropdown Rows & Icons
        if (drawDropdown) {
            Gdiplus::GraphicsState dClip = g.Save();
            g.SetClip(m_dropdownRect);

            for (int i = 0; i < dropCount; ++i) {
                const auto& item = m_suggestions[i];
                Gdiplus::RectF rowRect(
                    m_dropdownRect.X + 8.0f * rScale,
                    m_dropdownRect.Y + m_dropPadY + i * m_dropRowH,
                    m_dropdownRect.Width - 16.0f * rScale,
                    m_dropRowH);

                bool isSelected = (i == m_selectedSuggestion);
                float rowHov = m_hoverDropAnim[i];
                if (!isInBar && (isSelected || rowHov > 0.01f)) {
                    Gdiplus::GraphicsPath rp;
                    AddUniformRoundRect(rp, rowRect.X, rowRect.Y + 1.0f * m_scale,
                                        rowRect.Width, rowRect.Height - 2.0f * m_scale,
                                        isSurface ? (8.0f * rScale) : (min)(10.0f * rScale, pillRadius * 0.65f));
                    Gdiplus::Color hlCol;
                    if (isSurface) {
                        BYTE hlA = static_cast<BYTE>((isSelected ? 255.0f : 230.0f * rowHov) * dropAlpha);
                        hlCol = Gdiplus::Color(hlA, 42, 42, 42);
                    } else if (isSelected) {
                        BYTE hlA = static_cast<BYTE>((isCompact ? 34.0f : 54.0f) * dropAlpha);
                        hlCol = m_adminMode ? Gdiplus::Color(hlA, 245, 158, 11)
                                            : (isCompact ? Gdiplus::Color(hlA, 255, 255, 255)
                                                         : Gdiplus::Color(hlA, 56, 189, 248));
                    } else {
                        BYTE hlA = static_cast<BYTE>(26.0f * rowHov * dropAlpha);
                        hlCol = Gdiplus::Color(hlA, 255, 255, 255);
                    }
                    Gdiplus::SolidBrush hlBrush(hlCol);
                    g.FillPath(&hlBrush, &rp);
                }

                float icx = rowRect.X + (isCompact ? 18.0f : 20.0f) * rScale;
                float icy = rowRect.Y + rowRect.Height * 0.5f;
                BYTE icA = static_cast<BYTE>((isSelected ? 255.0f : (195.0f + 60.0f * rowHov)) * dropAlpha);

                if (isInBar) {
                    bool rowLit = isSelected || rowHov > 0.05f;
                    Gdiplus::Color astCol = m_adminMode
                        ? Gdiplus::Color(static_cast<BYTE>((rowLit ? 255.0f : 175.0f) * dropAlpha), 245, 158, 11)
                        : (rowLit
                            ? Gdiplus::Color(static_cast<BYTE>(255.0f * dropAlpha), 255, 255, 255)
                            : Gdiplus::Color(static_cast<BYTE>((IsInBarBlur() ? 165.0f : 130.0f) * dropAlpha), 120, 124, 134));
                    DrawAsteriskIcon(g, icx, icy, 12.5f * rScale, astCol);

                    if (m_rowOpenLocRects[i].Width > 1.0f) {
                        bool locHov = (m_hover == HoverTarget::RowOpenLocation && m_hoverSuggestion == i);
                        if (locHov) {
                            float br = (min)(7.0f * rScale, m_rowOpenLocRects[i].Height * 0.45f);
                            Gdiplus::GraphicsPath lp;
                            AddUniformRoundRect(lp, m_rowOpenLocRects[i].X, m_rowOpenLocRects[i].Y,
                                                m_rowOpenLocRects[i].Width, m_rowOpenLocRects[i].Height, br);
                            Gdiplus::SolidBrush lb(Gdiplus::Color(static_cast<BYTE>(38.0f * dropAlpha), 255, 255, 255));
                            g.FillPath(&lb, &lp);
                        }
                    }
                    if (m_rowRunChevRects[i].Width > 1.0f) {
                        bool chevHov = (m_hover == HoverTarget::RowRunChevron && m_hoverSuggestion == i);
                        if (chevHov) {
                            float br = (min)(7.0f * rScale, m_rowRunChevRects[i].Height * 0.45f);
                            Gdiplus::GraphicsPath cp;
                            AddUniformRoundRect(cp, m_rowRunChevRects[i].X, m_rowRunChevRects[i].Y,
                                                m_rowRunChevRects[i].Width, m_rowRunChevRects[i].Height, br);
                            Gdiplus::SolidBrush cb(Gdiplus::Color(static_cast<BYTE>(38.0f * dropAlpha), 255, 255, 255));
                            g.FillPath(&cb, &cp);
                        }

                        Gdiplus::Color chCol(static_cast<BYTE>((chevHov ? 255.0f : 215.0f) * dropAlpha), 255, 255, 255);
                        DrawSimpleChevronRightIcon(g,
                                                   m_rowRunChevRects[i].X + m_rowRunChevRects[i].Width * 0.5f,
                                                   m_rowRunChevRects[i].Y + m_rowRunChevRects[i].Height * 0.5f,
                                                   m_rowRunChevRects[i].Height * 0.46f, chCol);
                    }
                } else if (isSurface) {
                    Gdiplus::Color arrCol = (isSelected || rowHov > 0.1f)
                        ? Gdiplus::Color(icA, 234, 179, 8)
                        : Gdiplus::Color(icA, 138, 138, 138);
                    DrawReturnSubArrowIcon(g, icx, icy, 13.0f * rScale, arrCol);

                    // Keycap badge on right of Surface row
                    float kbH = 20.0f * rScale;
                    float kbW = 48.0f * rScale;
                    Gdiplus::RectF kbRc(rowRect.GetRight() - kbW - 8.0f * rScale,
                                        rowRect.Y + (rowRect.Height - kbH) * 0.5f,
                                        kbW, kbH);
                    Gdiplus::GraphicsPath kbp;
                    AddUniformRoundRect(kbp, kbRc.X, kbRc.Y, kbRc.Width, kbRc.Height, 5.0f * rScale);
                    Gdiplus::SolidBrush kbb(Gdiplus::Color(static_cast<BYTE>(255.0f * dropAlpha), 36, 36, 36));
                    g.FillPath(&kbb, &kbp);
                    Gdiplus::Pen kbr(Gdiplus::Color(static_cast<BYTE>(255.0f * dropAlpha), 54, 54, 54), 1.0f * m_scale);
                    g.DrawPath(&kbr, &kbp);
                } else if (isCompact) {
                    Gdiplus::Color arrCol = isSelected
                        ? Gdiplus::Color(icA, 255, 255, 255)
                        : Gdiplus::Color(icA, 138, 140, 148);
                    DrawReturnSubArrowIcon(g, icx, icy, 13.5f * rScale, arrCol);
                } else {
                    Gdiplus::Color iconCol = isSelected
                        ? (m_adminMode ? Gdiplus::Color(icA, 245, 158, 11) : Gdiplus::Color(icA, 56, 189, 248))
                        : Gdiplus::Color(icA, 196, 200, 210);
                    Gdiplus::Color cutCol(static_cast<BYTE>(255.0f * dropAlpha), 22, 24, 30);

                    switch (item.kind) {
                        case SuggestionKind::Folder:
                            DrawFilledFolderIcon(g, icx, icy, 13.5f * rScale, iconCol);
                            break;
                        case SuggestionKind::Web:
                            DrawFilledGlobeIcon(g, icx, icy, 13.5f * rScale, iconCol, cutCol);
                            break;
                        case SuggestionKind::App:
                            DrawFilledPlayIcon(g, icx, icy, 12.0f * rScale, iconCol);
                            break;
                        case SuggestionKind::System:
                            DrawFilledTerminalIcon(g, icx, icy, 14.0f * rScale, iconCol, cutCol);
                            break;
                        case SuggestionKind::History:
                        default:
                            DrawFilledClockIcon(g, icx, icy, 13.5f * rScale, iconCol, cutCol);
                            break;
                    }
                }
            }
            g.Restore(dClip);
        }

        g.Flush(Gdiplus::FlushIntentionSync);

        // DirectWrite Typography Pass
        if (m_d2dTarget) {
            RECT bindRc = {0, 0, m_canvasW, m_canvasH};
            if (SUCCEEDED(m_d2dTarget->BindDC(m_memDC, &bindRc))) {
                m_d2dTarget->BeginDraw();
                m_d2dTarget->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

                if (ShowsStatusTab() && m_tabRect.Width > 0 && !tabLabel.empty()) {
                    Gdiplus::RectF tabTextRect(
                        m_tabRect.X + 27.0f * rScale,
                        m_tabRect.Y,
                        m_tabRect.Width - 36.0f * rScale,
                        m_tabH);
                    DrawD2DText(tabLabel, m_fmtTab, tabTextRect, tabTextColor);
                }

                {
                    D2D1_RECT_F clipRc = D2D1::RectF(
                        m_inputRect.X, m_inputRect.Y,
                        m_inputRect.GetRight(), m_inputRect.GetBottom());
                    m_d2dTarget->PushAxisAlignedClip(clipRc, D2D1_ANTIALIAS_MODE_ALIASED);

                    bool showInlineErr = !m_errorMsg.empty() && (isCompact || isInBar || isSurface);
                    if (showInlineErr) {
                        DrawD2DText(m_errorMsg, m_fmtInput, m_inputRect, D2D1::ColorF(0.98f, 0.56f, 0.56f, 0.96f));
                    } else if (m_text.empty()) {
                        std::wstring placeholder = m_adminMode
                            ? L"Run a command as Administrator.."
                            : (isSurface ? L"Search for commands, apps, or web..."
                                         : (isInBar ? L"Type a command or app"
                                                    : (isCompact ? L"Type command, app, or path.." : L"Type a command, app, or path..")));
                        D2D1_COLOR_F phCol = isSurface
                            ? D2D1::ColorF(0.49f, 0.49f, 0.49f, 1.0f)
                            : (isInBar
                                ? (IsInBarBlur() ? D2D1::ColorF(0.82f, 0.85f, 0.90f, 0.92f)
                                                 : D2D1::ColorF(0.62f, 0.65f, 0.70f, 0.85f))
                                : (isCompact ? D2D1::ColorF(0.50f, 0.51f, 0.55f, 0.85f)
                                             : D2D1::ColorF(0.86f, 0.88f, 0.92f, 0.76f)));
                        DrawD2DText(placeholder, m_fmtInput, m_inputRect, phCol);
                    } else {
                        Gdiplus::RectF scrolledRect(
                            m_inputRect.X - m_scrollX, m_inputRect.Y, 10000.0f, m_inputRect.Height);
                        DrawD2DText(m_text, m_fmtInput, scrolledRect, D2D1::ColorF(0.98f, 0.98f, 1.0f, 1.0f));

                        if (!m_ghostSuffix.empty()) {
                            float fullW = MeasureDirectWriteWidth(m_text, m_text.size(), m_fmtInput);
                            Gdiplus::RectF ghostRect(
                                m_inputRect.X + fullW - m_scrollX, m_inputRect.Y, 10000.0f, m_inputRect.Height);
                            DrawD2DText(m_ghostSuffix, m_fmtInput, ghostRect, D2D1::ColorF(0.76f, 0.78f, 0.82f, 0.54f));
                        }
                    }

                    m_d2dTarget->PopAxisAlignedClip();
                }

                if (isSurface && m_fmtRowBtn) {
                    float aT = m_adminMorphAnim * m_adminMorphAnim * (3.0f - 2.0f * m_adminMorphAnim);
                    D2D1_COLOR_F kCol = D2D1::ColorF(
                        0.84f + (0.97f - 0.84f) * aT,
                        0.84f + (0.76f - 0.84f) * aT,
                        0.84f + (0.18f - 0.84f) * aT,
                        1.0f);
                    DrawD2DText(m_adminMode ? L"Admin" : L"Run", m_fmtRowBtn, m_runBtnRect, kCol);
                } else if (!isCompact && !isLiquid && !isInBar) {
                    D2D1_COLOR_F btnCol = m_adminMode
                        ? D2D1::ColorF(0.99f, 0.93f, 0.46f, 1.0f)
                        : D2D1::ColorF(0.98f, 0.98f, 1.0f, 1.0f);
                    Gdiplus::RectF lblRect(
                        runContentStartX + runIconSz + runIconGap,
                        m_runBtnRect.Y,
                        runTextW + 6.0f * m_scale,
                        m_runBtnRect.Height);
                    DrawD2DText(runBtnText, m_fmtButton, lblRect, btnCol);
                }

                if ((isInBar || isSurface) && !m_historyChips.empty() && m_chipsStripRect.Height > 1.0f && m_fmtChip) {
                    D2D1_RECT_F chipClip = D2D1::RectF(
                        m_chipsStripRect.X, m_chipsStripRect.Y,
                        m_chipsStripRect.GetRight(), m_chipsStripRect.GetBottom());
                    m_d2dTarget->PushAxisAlignedClip(chipClip, D2D1_ANTIALIAS_MODE_ALIASED);
                    for (size_t i = 0; i < m_historyChips.size(); ++i) {
                        const auto& chip = m_historyChips[i];
                        Gdiplus::RectF cr(
                            m_chipsStripRect.X + chip.rect.X - m_chipScrollX + 6.0f * rScale,
                            chip.rect.Y,
                            (max)(16.0f * rScale, chip.rect.Width - chip.closeRect.Width - 6.0f * rScale),
                            chip.rect.Height);
                        if (cr.GetRight() < m_chipsStripRect.X || cr.X > m_chipsStripRect.GetRight()) {
                            continue;
                        }
                        bool isHov = ((m_hover == HoverTarget::HistoryChip || m_hover == HoverTarget::HistoryChipClose) &&
                                      m_hoverChipIdx == static_cast<int>(i));
                        D2D1_COLOR_F chipCol = isHov
                            ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f)
                            : (IsInBarBlur() ? D2D1::ColorF(0.88f, 0.90f, 0.94f, 0.96f)
                                             : D2D1::ColorF(0.62f, 0.65f, 0.70f, 0.92f));
                        DrawD2DText(chip.label, m_fmtChip, cr, chipCol);
                    }
                    m_d2dTarget->PopAxisAlignedClip();
                }

                if (drawDropdown) {
                    D2D1_RECT_F dropClip = D2D1::RectF(
                        m_dropdownRect.X, m_dropdownRect.Y,
                        m_dropdownRect.GetRight(), m_dropdownRect.GetBottom());
                    m_d2dTarget->PushAxisAlignedClip(dropClip, D2D1_ANTIALIAS_MODE_ALIASED);

                    for (int i = 0; i < dropCount; ++i) {
                        const auto& item = m_suggestions[i];
                        Gdiplus::RectF rowRect(
                            m_dropdownRect.X + 8.0f * rScale,
                            m_dropdownRect.Y + m_dropPadY + i * m_dropRowH,
                            m_dropdownRect.Width - 16.0f * rScale,
                            m_dropRowH);

                        bool isSelected = (i == m_selectedSuggestion);

                        if (isInBar) {
                            float titleLeft = rowRect.X + 36.0f * rScale;
                            float titleRight = (m_rowOpenLocRects[i].Width > 1.0f)
                                ? (m_rowOpenLocRects[i].X - 8.0f * rScale)
                                : ((m_rowRunChevRects[i].Width > 1.0f)
                                    ? (m_rowRunChevRects[i].X - 8.0f * rScale)
                                    : (rowRect.GetRight() - 12.0f * rScale));
                            Gdiplus::RectF titleRect(
                                titleLeft,
                                rowRect.Y,
                                (max)(60.0f * rScale, titleRight - titleLeft),
                                rowRect.Height);
                            DrawD2DText(item.displayTitle, m_fmtRow, titleRect,
                                        isSelected ? D2D1::ColorF(1.0f, 1.0f, 1.0f, dropAlpha)
                                                   : D2D1::ColorF(0.92f, 0.93f, 0.96f, 0.96f * dropAlpha));

                            if (m_rowOpenLocRects[i].Width > 1.0f && m_fmtRowBtn) {
                                bool locHov = (m_hover == HoverTarget::RowOpenLocation && m_hoverSuggestion == i);
                                DrawD2DText(L"Open file location", m_fmtRowBtn, m_rowOpenLocRects[i],
                                            locHov ? D2D1::ColorF(1.0f, 1.0f, 1.0f, dropAlpha)
                                                   : D2D1::ColorF(0.80f, 0.82f, 0.86f, 0.90f * dropAlpha));
                            }
                        } else if (isSurface) {
                            float kbW = 56.0f * rScale;
                            float titleLeft = rowRect.X + 36.0f * rScale;
                            Gdiplus::RectF titleRect(
                                titleLeft,
                                rowRect.Y,
                                (max)(80.0f * rScale, rowRect.Width - kbW - 46.0f * rScale),
                                rowRect.Height);
                            DrawD2DText(item.displayTitle, m_fmtRow, titleRect,
                                        isSelected ? D2D1::ColorF(1.0f, 1.0f, 1.0f, dropAlpha)
                                                   : D2D1::ColorF(0.92f, 0.92f, 0.92f, 0.96f * dropAlpha));

                            if (m_fmtRowBtn) {
                                float kbH = 20.0f * rScale;
                                Gdiplus::RectF kbRc(rowRect.GetRight() - 48.0f * rScale - 8.0f * rScale,
                                                    rowRect.Y + (rowRect.Height - kbH) * 0.5f,
                                                    48.0f * rScale, kbH);
                                DrawD2DText(item.badge, m_fmtRowBtn, kbRc,
                                            D2D1::ColorF(0.68f, 0.68f, 0.68f, 0.95f * dropAlpha));
                            }
                        } else if (isCompact) {
                            float descW = rowRect.Width * 0.56f;
                            Gdiplus::RectF titleRect(
                                rowRect.X + 36.0f * rScale,
                                rowRect.Y,
                                (max)(80.0f * rScale, rowRect.Width - descW - 46.0f * rScale),
                                rowRect.Height);
                            DrawD2DText(item.displayTitle, m_fmtRow, titleRect,
                                        isSelected ? D2D1::ColorF(1.0f, 1.0f, 1.0f, dropAlpha)
                                                   : D2D1::ColorF(0.82f, 0.83f, 0.86f, 0.92f * dropAlpha));

                            Gdiplus::RectF descRect(
                                rowRect.GetRight() - descW - 10.0f * rScale,
                                rowRect.Y,
                                descW,
                                rowRect.Height);
                            DrawD2DText(item.description, m_fmtBadge, descRect,
                                        D2D1::ColorF(0.50f, 0.51f, 0.56f, 0.85f * dropAlpha));
                        } else {
                            Gdiplus::RectF cmdRect(
                                rowRect.X + 38.0f * rScale,
                                rowRect.Y,
                                rowRect.Width - 116.0f * rScale,
                                rowRect.Height);
                            const std::wstring& rowLabel = (item.kind == SuggestionKind::App || item.kind == SuggestionKind::Web)
                                ? item.displayTitle
                                : item.command;
                            DrawD2DText(rowLabel, m_fmtRow, cmdRect,
                                        isSelected ? D2D1::ColorF(1.0f, 1.0f, 1.0f, dropAlpha)
                                                   : D2D1::ColorF(0.94f, 0.95f, 0.97f, 0.94f * dropAlpha));

                            Gdiplus::RectF badgeTxtRect(
                                rowRect.GetRight() - 74.0f * rScale,
                                rowRect.Y,
                                62.0f * rScale,
                                rowRect.Height);
                            DrawD2DText(item.badge, m_fmtBadge, badgeTxtRect,
                                        D2D1::ColorF(0.78f, 0.80f, 0.86f, 0.74f * dropAlpha));
                        }
                    }
                    m_d2dTarget->PopAxisAlignedClip();
                }

                m_d2dTarget->EndDraw();
            }
        }

        // Present Layered Window
        POINT ptSrc = {0, 0};
        POINT ptDst = {presentX, presentY};
        SIZE szWnd = {m_canvasW, m_canvasH};
        BLENDFUNCTION blend = {};
        blend.BlendOp = AC_SRC_OVER;
        blend.BlendFlags = 0;
        blend.SourceConstantAlpha = masterAlpha;
        blend.AlphaFormat = AC_SRC_ALPHA;

        HDC screenDC = GetDC(nullptr);
        UpdateLayeredWindow(m_hwnd, screenDC, &ptDst, &szWnd, m_memDC, &ptSrc, 0, &blend, ULW_ALPHA);
        ReleaseDC(nullptr, screenDC);
    }

    // Input & Window Messages
    HoverTarget HitTestPoint(float x, float y, int& outDropIndex) const {
        outDropIndex = -1;
        if (!IsCompact() && m_closeRect.Contains(x, y)) return HoverTarget::CloseBtn;
        if (m_runBtnRect.Contains(x, y)) return HoverTarget::RunBtn;
        if (m_browseRect.Contains(x, y)) return HoverTarget::BrowseBtn;
        if (m_badgeRect.Contains(x, y)) return HoverTarget::LeftBadge;
        if (ShowsStatusTab() &&
            Gdiplus::RectF(m_tabRect.X, m_tabRect.Y, m_tabRect.Width, m_tabH).Contains(x, y)) {
            return HoverTarget::StatusTab;
        }
        if (m_inputRect.Contains(x, y)) return HoverTarget::InputArea;

        if ((IsInBar() || IsSurface()) && !m_historyChips.empty() && m_chipsStripRect.Contains(x, y)) {
            for (size_t i = 0; i < m_historyChips.size(); ++i) {
                const auto& chip = m_historyChips[i];
                Gdiplus::RectF cr(
                    m_chipsStripRect.X + chip.rect.X - m_chipScrollX,
                    chip.rect.Y,
                    chip.rect.Width,
                    chip.rect.Height);
                if (cr.Contains(x, y)) {
                    outDropIndex = static_cast<int>(i);
                    Gdiplus::RectF xRc(
                        m_chipsStripRect.X + chip.closeRect.X - m_chipScrollX,
                        chip.closeRect.Y,
                        chip.closeRect.Width,
                        chip.closeRect.Height);
                    if (xRc.Contains(x, y)) {
                        return HoverTarget::HistoryChipClose;
                    }
                    return HoverTarget::HistoryChip;
                }
            }
        }

        if (m_dropdownOpen && m_dropdownRect.Height > 0 && m_dropdownRect.Contains(x, y)) {
            float relY = y - (m_dropdownRect.Y + m_dropPadY);
            if (relY >= 0.0f) {
                int idx = static_cast<int>(relY / m_dropRowH);
                if (idx >= 0 && idx < GetVisibleSuggestionCount()) {
                    outDropIndex = idx;
                    if (IsInBar()) {
                        if (m_rowOpenLocRects[idx].Contains(x, y)) return HoverTarget::RowOpenLocation;
                        if (m_rowRunChevRects[idx].Contains(x, y)) return HoverTarget::RowRunChevron;
                    }
                    return HoverTarget::DropdownItem;
                }
            }
        }
        return HoverTarget::None;
    }

    void UpdateHoverCursor(HoverTarget target) {
        switch (target) {
            case HoverTarget::InputArea:
                SetCursor(LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_IBEAM)));
                break;
            case HoverTarget::StatusTab:
            case HoverTarget::LeftBadge:
            case HoverTarget::BrowseBtn:
            case HoverTarget::RunBtn:
            case HoverTarget::CloseBtn:
            case HoverTarget::DropdownItem:
            case HoverTarget::HistoryChip:
            case HoverTarget::HistoryChipClose:
            case HoverTarget::RowOpenLocation:
            case HoverTarget::RowRunChevron:
                SetCursor(LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_HAND)));
                break;
            default:
                SetCursor(LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW)));
                break;
        }
    }

    static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        ModernRunDialog* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = static_cast<ModernRunDialog*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        } else {
            self = reinterpret_cast<ModernRunDialog*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        }
        if (self) {
            return self->HandleMessage(hwnd, msg, wParam, lParam);
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    LRESULT HandleMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case kMsgAppsReady: {
                if (!m_text.empty() && !IsBusyState()) {
                    RebuildSuggestions();
                    bool wantOpen = m_settings.showHistoryDropdown && !m_suggestions.empty();
                    m_dropdownOpen = wantOpen;
                    if (!m_settings.enableAnimation) m_dropProgress = wantOpen ? 1.0f : 0.0f;
                    else StartAnimTimer();
                    ComputeLayoutMetrics();
                    RenderAndPresent();
                }
                return 0;
            }

            case kMsgExecuteNow: {
                if (m_animState != AnimState::LaunchPending) {
                    return 0;
                }
                m_animState = AnimState::Launching;
                std::wstring err;
                bool ok = ExecuteRunCommand(m_pendingCommand, m_workingDir,
                                            m_adminMode || m_execForceAdmin, m_processElevated, err);
                if (ok) {
                    RequestSmoothClose();
                } else {
                    m_hasTriggeredExec = false;
                    m_animState = AnimState::Idle;
                    m_execProgress = 0.0f;
                    ShowError(err);
                }
                return 0;
            }

            case WM_TIMER: {
                if (wParam == kTimerCaret) {
                    m_caretVisible = !m_caretVisible;
                    RenderAndPresent();
                } else if (wParam == kTimerAnim) {
                    ULONGLONG now = GetTickCount64();
                    float dt = (min)(0.05f, static_cast<float>(now - m_lastAnimTick) / 1000.0f);
                    m_lastAnimTick = now;

                    auto stepHover = [&](float& val, bool active) {
                        float speed = active ? 8.5f : 7.0f;
                        if (active) val = (min)(1.0f, val + dt * speed);
                        else val = (max)(0.0f, val - dt * speed);
                    };
                    stepHover(m_hoverTabAnim, m_hover == HoverTarget::StatusTab);
                    stepHover(m_hoverBadgeAnim, m_hover == HoverTarget::LeftBadge);
                    stepHover(m_adminMorphAnim, m_adminMode);
                    stepHover(m_hoverBrowseAnim, m_hover == HoverTarget::BrowseBtn);
                    stepHover(m_hoverRunAnim, m_hover == HoverTarget::RunBtn);
                    stepHover(m_hoverCloseAnim, m_hover == HoverTarget::CloseBtn);
                    for (int i = 0; i < 5; ++i) {
                        bool rowHov = ((m_hover == HoverTarget::DropdownItem ||
                                        m_hover == HoverTarget::RowOpenLocation ||
                                        m_hover == HoverTarget::RowRunChevron) && m_hoverSuggestion == i);
                        stepHover(m_hoverDropAnim[i], rowHov);
                    }

                    if (m_typePulse > 0.0f) {
                        m_typePulse = (max)(0.0f, m_typePulse - dt * 5.2f);
                    }

                    float targetDrop = m_dropdownOpen ? 1.0f : 0.0f;
                    if (m_dropProgress < targetDrop) {
                        m_dropProgress = (min)(1.0f, m_dropProgress + dt * 5.8f);
                    } else if (m_dropProgress > targetDrop) {
                        m_dropProgress = (max)(0.0f, m_dropProgress - dt * 6.8f);
                    }

                    if (m_animState == AnimState::Opening) {
                        ULONGLONG elapsed = now - m_animStartTick;
                        m_openProgress = (min)(1.0f, static_cast<float>(elapsed) / 260.0f);
                        if (m_openProgress >= 1.0f) {
                            m_animState = AnimState::Idle;
                        }
                    } else if (m_animState == AnimState::Executing) {
                        ULONGLONG elapsed = now - m_animStartTick;
                        float execDur = m_webBorderSweep ? 420.0f : 380.0f;
                        m_execProgress = (min)(1.0f, static_cast<float>(elapsed) / execDur);
                        if (m_execProgress >= 1.0f) {
                            m_animState = AnimState::LaunchPending;
                            KillTimer(hwnd, kTimerAnim);
                            m_animTimerActive = false;
                            ComputeLayoutMetrics();
                            RenderAndPresent();
                            PostMessageW(hwnd, kMsgExecuteNow, 0, 0);
                            return 0;
                        }
                    } else if (m_animState == AnimState::Closing) {
                        ULONGLONG elapsed = now - m_animStartTick;
                        float t = (min)(1.0f, static_cast<float>(elapsed) / 170.0f);
                        m_openProgress = 1.0f - t;
                        if (t >= 1.0f) {
                            DestroyWindow(hwnd);
                            return 0;
                        }
                    }

                    ComputeLayoutMetrics();
                    RenderAndPresent();
                    StopAnimTimerIfIdle();
                } else if (wParam == kTimerErrorClear) {
                    ClearError();
                    ComputeLayoutMetrics();
                    RenderAndPresent();
                }
                return 0;
            }

            case WM_ACTIVATE: {
                if (LOWORD(wParam) == WA_INACTIVE) {
                    if (m_settings.closeOnFocusLoss && !m_browseDialogOpen && !IsBusyState()) {
                        RequestSmoothClose();
                    }
                } else {
                    SetFocus(hwnd);
                }
                return 0;
            }

            case WM_SETCURSOR: {
                if (LOWORD(lParam) == HTCLIENT) {
                    UpdateHoverCursor(m_hover);
                    return TRUE;
                }
                break;
            }

            case WM_MOUSEMOVE: {
                float mx = static_cast<float>(GET_X_LPARAM(lParam));
                float my = static_cast<float>(GET_Y_LPARAM(lParam));

                if (!m_mouseTracked) {
                    TRACKMOUSEEVENT tme = {};
                    tme.cbSize = sizeof(tme);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    TrackMouseEvent(&tme);
                    m_mouseTracked = true;
                }

                if (m_isDraggingWindow) {
                    POINT cur = {};
                    GetCursorPos(&cur);
                    m_winX = m_dragStartWin.x + (cur.x - m_dragStartCursor.x);
                    m_winY = m_dragStartWin.y + (cur.y - m_dragStartCursor.y);
                    RenderAndPresent();
                    return 0;
                }

                if (m_isSelectingText) {
                    m_caret = HitTestCaretIndex(mx);
                    m_caretVisible = true;
                    RenderAndPresent();
                    return 0;
                }

                int hitIdx = -1;
                HoverTarget nextHover = HitTestPoint(mx, my, hitIdx);
                int nextDropIdx = (nextHover == HoverTarget::DropdownItem ||
                                   nextHover == HoverTarget::RowOpenLocation ||
                                   nextHover == HoverTarget::RowRunChevron) ? hitIdx : -1;
                int nextChipIdx = (nextHover == HoverTarget::HistoryChip ||
                                   nextHover == HoverTarget::HistoryChipClose) ? hitIdx : -1;
                if (nextHover != m_hover || nextDropIdx != m_hoverSuggestion || nextChipIdx != m_hoverChipIdx) {
                    bool needInstantRedraw =
                        (m_hover == HoverTarget::HistoryChip || m_hover == HoverTarget::HistoryChipClose ||
                         m_hover == HoverTarget::RowOpenLocation || m_hover == HoverTarget::RowRunChevron ||
                         nextHover == HoverTarget::HistoryChip || nextHover == HoverTarget::HistoryChipClose ||
                         nextHover == HoverTarget::RowOpenLocation || nextHover == HoverTarget::RowRunChevron);
                    m_hover = nextHover;
                    m_hoverSuggestion = nextDropIdx;
                    m_hoverChipIdx = nextChipIdx;
                    UpdateHoverCursor(m_hover);
                    if (m_settings.enableAnimation) {
                        StartAnimTimer();
                        if (needInstantRedraw) {
                            RenderAndPresent();
                        }
                    } else {
                        m_hoverTabAnim = (m_hover == HoverTarget::StatusTab) ? 1.0f : 0.0f;
                        m_hoverBadgeAnim = (m_hover == HoverTarget::LeftBadge) ? 1.0f : 0.0f;
                        m_hoverBrowseAnim = (m_hover == HoverTarget::BrowseBtn) ? 1.0f : 0.0f;
                        m_hoverRunAnim = (m_hover == HoverTarget::RunBtn) ? 1.0f : 0.0f;
                        m_hoverCloseAnim = (m_hover == HoverTarget::CloseBtn) ? 1.0f : 0.0f;
                        for (int i = 0; i < 5; ++i) {
                            bool rowHov = ((m_hover == HoverTarget::DropdownItem ||
                                            m_hover == HoverTarget::RowOpenLocation ||
                                            m_hover == HoverTarget::RowRunChevron) && m_hoverSuggestion == i);
                            m_hoverDropAnim[i] = rowHov ? 1.0f : 0.0f;
                        }
                        RenderAndPresent();
                    }
                }
                return 0;
            }

            case WM_MOUSEWHEEL: {
                if ((IsInBar() || IsSurface()) && m_chipsStripRect.Width > 1.0f && m_chipsTotalW > m_chipsStripRect.Width) {
                    short delta = GET_WHEEL_DELTA_WPARAM(wParam);
                    float step = 56.0f * m_scale;
                    m_chipScrollX -= (static_cast<float>(delta) / 120.0f) * step;
                    float maxScroll = (max)(0.0f, m_chipsTotalW - m_chipsStripRect.Width);
                    if (m_chipScrollX < 0.0f) m_chipScrollX = 0.0f;
                    if (m_chipScrollX > maxScroll) m_chipScrollX = maxScroll;
                    RenderAndPresent();
                    return 0;
                }
                break;
            }

            case WM_MOUSELEAVE: {
                m_mouseTracked = false;
                if (m_hover != HoverTarget::None || m_hoverChipIdx != -1) {
                    m_hover = HoverTarget::None;
                    m_hoverSuggestion = -1;
                    m_hoverChipIdx = -1;
                    if (m_settings.enableAnimation) {
                        StartAnimTimer();
                        RenderAndPresent();
                    } else {
                        m_hoverTabAnim = m_hoverBadgeAnim = m_hoverBrowseAnim = m_hoverRunAnim = m_hoverCloseAnim = 0.0f;
                        for (int i = 0; i < 5; ++i) m_hoverDropAnim[i] = 0.0f;
                        RenderAndPresent();
                    }
                }
                return 0;
            }

            case WM_LBUTTONDOWN: {
                if (IsBusyState()) return 0;

                float mx = static_cast<float>(GET_X_LPARAM(lParam));
                float my = static_cast<float>(GET_Y_LPARAM(lParam));
                int dropIdx = -1;
                HoverTarget hit = HitTestPoint(mx, my, dropIdx);

                if (hit == HoverTarget::CloseBtn) {
                    RequestSmoothClose();
                    return 0;
                }
                if (hit == HoverTarget::RunBtn) {
                    TriggerExecute(false);
                    return 0;
                }
                if (hit == HoverTarget::BrowseBtn) {
                    OpenBrowseDialog();
                    return 0;
                }
                if (hit == HoverTarget::StatusTab || hit == HoverTarget::LeftBadge) {
                    if (m_processElevated) {
                        return 0;
                    }
                    m_adminMode = !m_adminMode;
                    ClearError();
                    ComputeLayoutMetrics();
                    if (m_settings.enableAnimation) {
                        StartAnimTimer();
                    } else {
                        m_adminMorphAnim = m_adminMode ? 1.0f : 0.0f;
                    }
                    RenderAndPresent();
                    return 0;
                }
                if (hit == HoverTarget::HistoryChipClose && dropIdx >= 0 &&
                    static_cast<size_t>(dropIdx) < m_historyChips.size()) {
                    std::wstring toRemove = m_historyChips[dropIdx].command;
                    RemoveHistoryEntryPermanently(toRemove);
                    std::wstring lowRem = ToLowerW(TrimW(toRemove));
                    m_history.erase(
                        std::remove_if(m_history.begin(), m_history.end(),
                                       [&](const std::wstring& s) { return ToLowerW(TrimW(s)) == lowRem; }),
                        m_history.end());
                    m_hover = HoverTarget::None;
                    m_hoverChipIdx = -1;
                    RebuildSuggestions();
                    ComputeLayoutMetrics();
                    RenderAndPresent();
                    return 0;
                }
                if (hit == HoverTarget::HistoryChip && dropIdx >= 0 &&
                    static_cast<size_t>(dropIdx) < m_historyChips.size()) {
                    m_text = m_historyChips[dropIdx].command;
                    m_caret = m_text.size();
                    m_selAnchor = m_caret;
                    m_selectedSuggestion = -1;
                    TriggerExecute(false);
                    return 0;
                }
                if (hit == HoverTarget::RowOpenLocation && dropIdx >= 0 &&
                    dropIdx < GetVisibleSuggestionCount()) {
                    if (OpenCommandFileLocation(m_suggestions[dropIdx].command)) {
                        RequestSmoothClose();
                    } else {
                        ShowError(L"File location not found");
                    }
                    return 0;
                }
                if ((hit == HoverTarget::DropdownItem || hit == HoverTarget::RowRunChevron) && dropIdx >= 0 &&
                    dropIdx < GetVisibleSuggestionCount()) {
                    m_selectedSuggestion = dropIdx;
                    TriggerExecute(false);
                    return 0;
                }
                if (hit == HoverTarget::InputArea) {
                    size_t idx = HitTestCaretIndex(mx);
                    m_caret = idx;
                    if (!(GetKeyState(VK_SHIFT) & 0x8000)) {
                        m_selAnchor = idx;
                    }
                    m_isSelectingText = true;
                    m_caretVisible = true;
                    ResetCaretTimer();
                    SetCapture(hwnd);
                    RenderAndPresent();
                    return 0;
                }

                if (m_pillRect.Contains(mx, my)) {
                    if (m_settings.allowDragMove) {
                        m_isDraggingWindow = true;
                        GetCursorPos(&m_dragStartCursor);
                        m_dragStartWin = {m_winX, m_winY};
                        SetCapture(hwnd);
                    }
                    return 0;
                }

                if (m_settings.closeOnFocusLoss) {
                    RequestSmoothClose();
                }
                return 0;
            }

            case WM_LBUTTONDBLCLK: {
                float mx = static_cast<float>(GET_X_LPARAM(lParam));
                float my = static_cast<float>(GET_Y_LPARAM(lParam));
                if (m_inputRect.Contains(mx, my)) {
                    m_selAnchor = 0;
                    m_caret = m_text.size();
                    RenderAndPresent();
                }
                return 0;
            }

            case WM_LBUTTONUP: {
                if (m_isSelectingText || m_isDraggingWindow) {
                    bool finishedDrag = m_isDraggingWindow;
                    m_isSelectingText = false;
                    m_isDraggingWindow = false;
                    ReleaseCapture();
                    if (finishedDrag && m_settings.allowDragMove && m_settings.rememberPosition) {
                        SaveDraggedPosition(m_settings.position, m_winX, m_winY);
                    }
                }
                return 0;
            }

            case WM_KEYDOWN: {
                if (IsBusyState()) return 0;

                const bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
                const bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;

                switch (wParam) {
                    case VK_ESCAPE:
                        if (m_dropdownOpen) {
                            m_dropdownOpen = false;
                            m_selectedSuggestion = -1;
                            if (!m_settings.enableAnimation) m_dropProgress = 0.0f;
                            else StartAnimTimer();
                            ComputeLayoutMetrics();
                            RenderAndPresent();
                        } else {
                            RequestSmoothClose();
                        }
                        return 0;

                    case VK_RETURN:
                        TriggerExecute(ctrl && shift);
                        return 0;

                    case VK_TAB:
                        if (!m_ghostSuffix.empty()) {
                            m_text += m_ghostSuffix;
                            m_caret = m_text.size();
                            m_selAnchor = m_caret;
                            OnTextChanged();
                        } else if (m_dropdownOpen && m_selectedSuggestion >= 0 &&
                                   m_selectedSuggestion < GetVisibleSuggestionCount()) {
                            const auto& chosen = m_suggestions[m_selectedSuggestion];
                            if (chosen.command.rfind(L"websearch:", 0) != 0) {
                                m_text = (chosen.kind == SuggestionKind::App) ? chosen.displayTitle : chosen.command;
                                m_caret = m_text.size();
                                m_selAnchor = m_caret;
                                OnTextChanged();
                            }
                        } else if (!m_suggestions.empty() && m_suggestions[0].command.rfind(L"websearch:", 0) != 0) {
                            m_text = (m_suggestions[0].kind == SuggestionKind::App) ? m_suggestions[0].displayTitle : m_suggestions[0].command;
                            m_caret = m_text.size();
                            m_selAnchor = m_caret;
                            OnTextChanged();
                        }
                        return 0;

                    case VK_DOWN:
                        if (m_settings.showHistoryDropdown && !m_suggestions.empty()) {
                            if (!m_dropdownOpen) {
                                m_dropdownOpen = true;
                                m_selectedSuggestion = 0;
                                if (!m_settings.enableAnimation) m_dropProgress = 1.0f;
                                else StartAnimTimer();
                            } else {
                                int cnt = GetVisibleSuggestionCount();
                                m_selectedSuggestion = (m_selectedSuggestion + 1) % cnt;
                            }
                            ComputeLayoutMetrics();
                            RenderAndPresent();
                        }
                        return 0;

                    case VK_UP:
                        if (m_settings.showHistoryDropdown && !m_suggestions.empty()) {
                            if (!m_dropdownOpen && m_dropUpward) {
                                m_dropdownOpen = true;
                                m_selectedSuggestion = GetVisibleSuggestionCount() - 1;
                                if (!m_settings.enableAnimation) m_dropProgress = 1.0f;
                                else StartAnimTimer();
                                ComputeLayoutMetrics();
                            } else if (m_dropdownOpen) {
                                int cnt = GetVisibleSuggestionCount();
                                m_selectedSuggestion = (m_selectedSuggestion <= 0) ? (cnt - 1) : (m_selectedSuggestion - 1);
                            }
                            RenderAndPresent();
                        }
                        return 0;

                    case VK_LEFT:
                        if (!shift && HasSelection()) {
                            m_caret = SelStart();
                            m_selAnchor = m_caret;
                        } else if (m_caret > 0) {
                            if (ctrl) {
                                while (m_caret > 0 && m_text[m_caret - 1] == L' ') --m_caret;
                                while (m_caret > 0 && m_text[m_caret - 1] != L' ') --m_caret;
                            } else {
                                --m_caret;
                            }
                            if (!shift) m_selAnchor = m_caret;
                        }
                        m_caretVisible = true;
                        ResetCaretTimer();
                        RebuildSuggestions();
                        RenderAndPresent();
                        return 0;

                    case VK_RIGHT:
                        if (!shift && !ctrl && !m_ghostSuffix.empty() && m_caret == m_text.size()) {
                            m_text += m_ghostSuffix;
                            m_caret = m_text.size();
                            m_selAnchor = m_caret;
                            OnTextChanged();
                            return 0;
                        }
                        if (!shift && HasSelection()) {
                            m_caret = SelEnd();
                            m_selAnchor = m_caret;
                        } else if (m_caret < m_text.size()) {
                            if (ctrl) {
                                while (m_caret < m_text.size() && m_text[m_caret] != L' ') ++m_caret;
                                while (m_caret < m_text.size() && m_text[m_caret] == L' ') ++m_caret;
                            } else {
                                ++m_caret;
                            }
                            if (!shift) m_selAnchor = m_caret;
                        }
                        m_caretVisible = true;
                        ResetCaretTimer();
                        RebuildSuggestions();
                        RenderAndPresent();
                        return 0;

                    case VK_HOME:
                        m_caret = 0;
                        if (!shift) m_selAnchor = m_caret;
                        m_caretVisible = true;
                        ResetCaretTimer();
                        RenderAndPresent();
                        return 0;

                    case VK_END:
                        m_caret = m_text.size();
                        if (!shift) m_selAnchor = m_caret;
                        m_caretVisible = true;
                        ResetCaretTimer();
                        RebuildSuggestions();
                        RenderAndPresent();
                        return 0;

                    case VK_BACK:
                        if (HasSelection()) {
                            DeleteSelection();
                            OnTextChanged();
                        } else if (m_caret > 0) {
                            if (ctrl) {
                                size_t endPos = m_caret;
                                while (m_caret > 0 && m_text[m_caret - 1] == L' ') --m_caret;
                                while (m_caret > 0 && m_text[m_caret - 1] != L' ') --m_caret;
                                m_text.erase(m_caret, endPos - m_caret);
                            } else {
                                m_text.erase(m_caret - 1, 1);
                                --m_caret;
                            }
                            m_selAnchor = m_caret;
                            OnTextChanged();
                        }
                        return 0;

                    case VK_DELETE:
                        if (HasSelection()) {
                            DeleteSelection();
                            OnTextChanged();
                        } else if (m_caret < m_text.size()) {
                            m_text.erase(m_caret, 1);
                            OnTextChanged();
                        }
                        return 0;

                    case 'A':
                        if (ctrl) {
                            m_selAnchor = 0;
                            m_caret = m_text.size();
                            RenderAndPresent();
                            return 0;
                        }
                        break;

                    case 'C':
                        if (ctrl) {
                            CopyToClipboard();
                            return 0;
                        }
                        break;

                    case 'X':
                        if (ctrl) {
                            CopyToClipboard();
                            DeleteSelection();
                            OnTextChanged();
                            return 0;
                        }
                        break;

                    case 'V':
                        if (ctrl) {
                            PasteFromClipboard();
                            return 0;
                        }
                        break;
                }
                return 0;
            }

            case WM_CHAR: {
                wchar_t ch = static_cast<wchar_t>(wParam);
                if (ch < 0x20 || ch == 0x7F) return 0;
                InsertText(std::wstring(1, ch));
                return 0;
            }

            case WM_DESTROY: {
                KillTimer(hwnd, kTimerCaret);
                KillTimer(hwnd, kTimerAnim);
                KillTimer(hwnd, kTimerErrorClear);
                m_animTimerActive = false;
                UnregisterTaskbarTab();
                m_hwnd = nullptr;
                PostQuitMessage(0);
                return 0;
            }
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
};

// RunFileDlg Hook (shell32.dll ordinal 61)
using RunFileDlg_t = void(WINAPI*)(
    HWND hwndOwner,
    HICON hIcon,
    LPCWSTR lpstrDirectory,
    LPCWSTR lpstrTitle,
    LPCWSTR lpstrDescription,
    UINT uFlags);

RunFileDlg_t RunFileDlg_Original = nullptr;

struct DialogThreadArg {
    std::wstring workDir;
    ModSettings snapshot;
};

DWORD WINAPI DialogThreadProc(LPVOID param) {
    std::unique_ptr<DialogThreadArg> arg(reinterpret_cast<DialogThreadArg*>(param));
    if (g_modUnloading.load()) return 0;
    ModernRunDialog dlg(arg->workDir, arg->snapshot);
    dlg.RunModal();
    return 0;
}

void WINAPI RunFileDlg_Hook(
    HWND hwndOwner,
    HICON hIcon,
    LPCWSTR lpstrDirectory,
    LPCWSTR lpstrTitle,
    LPCWSTR lpstrDescription,
    UINT uFlags) {
    if (g_modUnloading.load()) {
        return;
    }

    std::lock_guard<std::mutex> lk(g_dialogThreadMutex);
    if (g_dialogThread) {
        if (WaitForSingleObject(g_dialogThread, 0) == WAIT_OBJECT_0) {
            CloseHandle(g_dialogThread);
            g_dialogThread = nullptr;
        } else {
            HWND existing = g_activeDialogHwnd.load();
            if (existing && IsWindow(existing)) {
                SetForegroundWindow(existing);
            }
            return;
        }
    }

    auto* arg = new DialogThreadArg{
        lpstrDirectory ? lpstrDirectory : L"",
        GetSettingsSnapshot(),
    };
    g_dialogThread = CreateThread(nullptr, 0, DialogThreadProc, arg, 0, nullptr);
    if (!g_dialogThread) {
        delete arg;
        if (RunFileDlg_Original) {
            RunFileDlg_Original(hwndOwner, hIcon, lpstrDirectory, lpstrTitle, lpstrDescription, uFlags);
        }
    }
}

} // namespace

// Windhawk Callbacks
BOOL Wh_ModInit() {
    LoadSettings();
    g_modUnloading.store(false);

    HMODULE hShell32 = LoadLibraryW(L"shell32.dll");
    if (!hShell32) {
        return FALSE;
    }

    auto pRunFileDlg = reinterpret_cast<RunFileDlg_t>(GetProcAddress(hShell32, MAKEINTRESOURCEA(61)));
    if (!pRunFileDlg) {
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(pRunFileDlg, RunFileDlg_Hook, &RunFileDlg_Original)) {
        return FALSE;
    }

    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_modUnloading.store(true);
}

void Wh_ModUninit() {
    g_modUnloading.store(true);
    HANDLE thread = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_dialogThreadMutex);
        thread = g_dialogThread;
        g_dialogThread = nullptr;
    }
    if (thread) {
        while (WaitForSingleObject(thread, 100) == WAIT_TIMEOUT) {
            HWND active = g_activeDialogHwnd.load();
            if (active && IsWindow(active)) {
                PostMessageW(active, WM_CLOSE, 0, 0);
            }
        }
        CloseHandle(thread);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
