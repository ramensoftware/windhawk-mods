// ==WindhawkMod==
// @id              tray-icon-toggle
// @name            Tray Icon Toggle
// @description     Right-click the hidden icons arrow (^) to choose which tray icons its menu shows
// @description:es   Haz clic derecho en la flecha de iconos ocultos (^) para elegir qué iconos de la bandeja muestra su menú
// @description:pt-BR Clique com o botão direito na seta dos ícones ocultos (^) para escolher quais ícones da bandeja aparecem no menu
// @description:fr   Faites un clic droit sur la flèche des icônes cachées (^) pour choisir les icônes de la zone de notification affichées dans son menu
// @description:de   Rechtsklick auf den Pfeil für ausgeblendete Symbole (^), um auszuwählen, welche Infobereichssymbole das Menü zeigt
// @description:it   Fai clic destro sulla freccia delle icone nascoste (^) per scegliere quali icone dell’area di notifica mostrare nel menu
// @description:nl   Klik met de rechtermuisknop op het pijltje voor verborgen pictogrammen (^) om te kiezen welke systeemvakpictogrammen het menu toont
// @description:pl   Kliknij prawym przyciskiem strzałkę ukrytych ikon (^), aby wybrać, które ikony zasobnika pokazuje jej menu
// @description:ru   Щёлкните правой кнопкой по стрелке скрытых значков (^), чтобы выбрать, какие значки области уведомлений показывать в меню
// @description:uk   Клацніть правою кнопкою стрілку прихованих значків (^), щоб вибрати, які значки області сповіщень показувати в меню
// @description:tr   Gizli simgeler okuna (^) sağ tıklayarak menüde hangi bildirim alanı simgelerinin görüneceğini seçin
// @description:zh-CN 右键单击隐藏图标箭头 (^)，选择菜单中显示哪些托盘图标
// @description:zh-TW 以滑鼠右鍵按一下隱藏圖示箭頭 (^)，選擇選單中要顯示哪些系統匣圖示
// @description:ja   隠れているアイコンの矢印 (^) を右クリックして、メニューに表示するトレイ アイコンを選べます
// @description:ko   숨겨진 아이콘 화살표(^)를 마우스 오른쪽 버튼으로 클릭해 메뉴에 표시할 트레이 아이콘을 선택하세요
// @version         1.1
// @author          Leandro Ribeiro
// @homepage        https://leandroribeiro.dev/
// @github          https://github.com/leandroribeir0
// @include         explorer.exe
// @architecture    x86-64
// @license         GPL-3.0-only
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion -lgdi32 -lgdiplus -ldwmapi -lshlwapi -lshell32 -lcomctl32 -luxtheme -lshcore
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.

// ==WindhawkModReadme==
/*
# Tray Icon Toggle

My hidden icons menu (the `^` next to the clock) kept filling up with icons I
never click. Windows lets you move them between the taskbar and that menu, but
not get rid of them, and the Windhawk mod I'd been using for this wanted each
app's executable name typed into its settings. So I made this: right-click the
arrow, flip a switch, and the icon is gone.

![Demo](https://raw.githubusercontent.com/LeandroRibeir0/tray-icon-toggle/main/docs/demo-1.1.gif)

## How it works

Right-click the `^` and the hidden icons menu opens along with a list of your
apps. If the menu is already open, you can also right-click any empty spot in it. Turn an app off and its icon leaves the menu right
away; turn it back on and it returns. Click anywhere else to close the list.

The apps you see in the menu at that moment come first, under "Running". Hidden
ones stay in that group too, so you can always bring them back. Below them is
every other app that has ever put an icon in the tray and is still installed,
taken from the history Windows keeps. You can hide one of those before it even
starts.

Each app shows up with its real name and icon instead of the tooltip text,
since tooltips change all the time ("Connected", "Syncing", and so on). If a
name is too long to fit, hover it to read the whole thing.

The "Safely Remove Hardware" and Bluetooth icons are in the list too, on Windows
11 24H2 and newer.

## A few details

When an icon is hidden, the others move over to fill its place, so the menu
doesn't end up with gaps. The app itself keeps running normally.

The list matches your Windows theme (light or dark) and accent color. It also
uses your Windows display language if it's one of these: English, Spanish,
Portuguese, French, German, Italian, Dutch, Polish, Russian, Ukrainian,
Turkish, Chinese, Japanese or Korean. Anything else falls back to English.

This only touches the hidden icons menu. Icons that sit directly on the taskbar
stay where they are, and you can still drag icons between the two places as
usual.

If you disable or uninstall the mod, every hidden icon comes back immediately.

I've tested it on Windows 11 26H2 (build 26300). It hooks into internal parts
of the taskbar, so a big Windows update could break it. If that happens, please
open an issue on
[GitHub](https://github.com/LeandroRibeir0/tray-icon-toggle/issues).

## Similar mods

[Disable Tray Icons](https://windhawk.net/mods/disable-tray-icons) stops the
listed apps from creating tray icons at all, so they're gone from the taskbar
too, and you type each executable name in its settings. Tray Icon Toggle only
touches the hidden icons menu, and you pick apps from a list.

[System Tray Folders](https://windhawk.net/mods/system-tray-folders) sorts the
icons in the same menu into folders, and [Nested Tray
Drawer](https://windhawk.net/mods/nested-tray-drawer) moves the ones you drag
onto its arrow into a second drawer. Both keep every icon reachable; this mod
is for the ones you never want to see.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <dwmapi.h>
#include <shlobj.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <uxtheme.h>
#include <windowsx.h>

#include <algorithm>
#include <atomic>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using std::max;
using std::min;
#include <gdiplus.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;
namespace wf = winrt::Windows::Foundation;
namespace wfc = winrt::Windows::Foundation::Collections;

std::atomic<bool> g_unloading;

////////////////////////////////////////////////////////////////////////////////
// Strings

std::wstring Trim(std::wstring const& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) {
        return L"";
    }
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

std::wstring FirstLine(std::wstring const& s) {
    return Trim(s.substr(0, s.find_first_of(L"\r\n")));
}

// No-break and other fixed-width spaces that apps put in tooltips.
bool IsOddSpace(WCHAR c) {
    return c == 0xA0 || c == 0x2007 || c == 0x202F;
}

WCHAR FoldChar(WCHAR c) {
    return IsOddSpace(c) ? L' ' : towlower(c);
}

bool ContainsI(std::wstring_view haystack, std::wstring_view needle) {
    if (needle.empty() || haystack.size() < needle.size()) {
        return false;
    }
    for (size_t i = 0; i + needle.size() <= haystack.size(); i++) {
        size_t j = 0;
        while (j < needle.size() &&
               FoldChar(haystack[i + j]) == FoldChar(needle[j])) {
            j++;
        }
        if (j == needle.size()) {
            return true;
        }
    }
    return false;
}

// Longest name the list shows from a tooltip or a Store package.
constexpr size_t kMaxDisplayName = 32;

std::wstring NormalizeSpaces(std::wstring const& raw) {
    std::wstring text;
    for (WCHAR c : FirstLine(raw)) {
        if (IsOddSpace(c) || c == L'\t') {
            c = L' ';
        }
        if (c != L' ' || text.empty() || text.back() != L' ') {
            text.push_back(c);
        }
    }
    return Trim(text);
}

// Drops a status suffix ("Steam - Sincronizando", "AltSnap (Off)") and a name
// said twice ("PowerToys Awake PowerToys Awake").
std::wstring DropStatus(std::wstring text) {
    for (PCWSTR dash : {L" - ", L" \u2013 ", L" \u2014 "}) {
        if (size_t pos = text.find(dash); pos != std::wstring::npos) {
            text = Trim(text.substr(0, pos));
        }
    }
    if (text.size() % 2 == 1) {
        size_t half = text.size() / 2;
        if (text[half] == L' ' &&
            text.compare(0, half, text, half + 1, half) == 0) {
            text.resize(half);
        }
    }
    if (!text.empty() && text.back() == L')') {
        if (size_t open = text.rfind(L" ("); open != std::wstring::npos) {
            text = Trim(text.substr(0, open));
        }
    }
    return text;
}

bool IsVersionWord(std::wstring const& word) {
    if (_wcsicmp(word.c_str(), L"version") == 0 ||
        _wcsicmp(word.c_str(), L"vers\u00e3o") == 0) {
        return true;
    }
    // A bare number isn't a version: "Office 365" and "Windows 11" keep it.
    size_t start = word.size() > 1 && towlower(word[0]) == L'v' ? 1 : 0;
    if (word.size() <= start || !iswdigit(word[start]) ||
        (start == 0 && word.find(L'.') == std::wstring::npos)) {
        return false;
    }
    return std::all_of(word.begin() + start, word.end(),
                       [](WCHAR c) { return iswdigit(c) || c == L'.'; });
}

// "Handy v0.9.8" -> "Handy", "Core Temp version 1.18" -> "Core Temp".
std::wstring DropVersion(std::wstring text) {
    for (int pass = 0; pass < 2; pass++) {
        size_t space = text.find_last_of(L' ');
        if (space == std::wstring::npos || !IsVersionWord(text.substr(space + 1))) {
            break;
        }
        text = Trim(text.substr(0, space));
    }
    return text;
}

// A script or document ("Untitled.ahk") names a file, not the app; names
// like "Paint.NET" or "Node.js" aren't files.
bool IsFileName(std::wstring const& text) {
    size_t dot = text.find_last_of(L'.');
    if (dot == std::wstring::npos) {
        return false;
    }
    std::wstring ext = text.substr(dot + 1);
    for (PCWSTR fileExt : {L"ahk", L"ah2", L"txt", L"log", L"ini", L"ps1", L"bat",
                           L"cmd", L"py", L"pyw", L"vbs", L"exe", L"lnk", L"json",
                           L"xml", L"md"}) {
        if (_wcsicmp(ext.c_str(), fileExt) == 0) {
            return true;
        }
    }
    return false;
}

// A display name from tooltip text ("Definições da NVIDIA", "Handy v0.9.8"),
// or empty if it doesn't read as a name ("Clique esquerdo: Laragon...").
std::wstring CleanDisplayName(std::wstring const& raw) {
    std::wstring text = DropVersion(DropStatus(NormalizeSpaces(raw)));
    if (IsFileName(text) || text.size() < 2 || text.size() > kMaxDisplayName ||
        text.find_first_of(L":\\/") != std::wstring::npos) {
        return L"";
    }
    return text;
}

// "PowerToys.Awake" -> "PowerToys Awake" for names that are really IDs.
std::wstring UndotName(std::wstring name) {
    if (name.find(L' ') == std::wstring::npos) {
        std::replace_if(
            name.begin(), name.end(),
            [](WCHAR c) { return c == L'.' || c == L'_'; }, L' ');
    }
    return name;
}

////////////////////////////////////////////////////////////////////////////////
// Tray history: apps that ever had a tray icon, from
// HKCU\Control Panel\NotifyIconSettings

struct TrayApp {
    std::wstring key;                  // lowercase file name, "discord.exe"
    std::wstring id;                   // tells apart programs with that name
    std::vector<std::wstring> paths;   // lowercase, as the history keeps them
    bool hosted = false;               // an icon of Windows itself
    std::wstring name;
    std::vector<std::wstring> names;     // exact names the app goes by
    std::vector<std::wstring> products;  // its product name, often shared
    std::vector<std::wstring> tokens;  // matched against tray icon labels
    std::vector<BYTE> png;             // icon snapshot
    std::wstring path;
};

std::wstring ResolveKnownFolderPath(std::wstring const& path) {
    // Paths start with a known folder ID: "{6D809377-...}\Discord\...".
    size_t close = path.find(L'}');
    if (path.empty() || path[0] != L'{' || close == std::wstring::npos) {
        return path;
    }
    GUID id;
    PWSTR folder = nullptr;
    if (FAILED(CLSIDFromString(path.substr(0, close + 1).c_str(), &id)) ||
        FAILED(SHGetKnownFolderPath(id, 0, nullptr, &folder))) {
        return path;
    }
    std::wstring result = folder + path.substr(close + 1);
    CoTaskMemFree(folder);
    return result;
}

std::wstring VersionString(std::vector<BYTE>& info, PCWSTR field) {
    struct LangCp {
        WORD lang, cp;
    }* trans = nullptr;
    UINT len = 0;
    if (info.empty() ||
        !VerQueryValue(info.data(), L"\\VarFileInfo\\Translation",
                       (void**)&trans, &len) ||
        len < sizeof(LangCp)) {
        return L"";
    }
    WCHAR query[96];
    swprintf_s(query, L"\\StringFileInfo\\%04x%04x\\%s", trans->lang,
               trans->cp, field);
    WCHAR* value = nullptr;
    if (!VerQueryValue(info.data(), query, (void**)&value, &len) || !len) {
        return L"";
    }
    return Trim(value);
}

std::string ReadTextFile(std::wstring const& path) {
    HANDLE file = CreateFile(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                             OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return "";
    }
    std::string text;
    LARGE_INTEGER size;
    if (GetFileSizeEx(file, &size) && size.QuadPart < 4 * 1024 * 1024) {
        text.resize((size_t)size.QuadPart);
        DWORD read = 0;
        ReadFile(file, text.data(), (DWORD)text.size(), &read, nullptr);
        text.resize(read);
    }
    CloseHandle(file);
    return text;
}

// Value of the first attr="..." at or after pos, within the same element.
std::string XmlAttr(std::string const& xml, size_t pos, char const* attr) {
    size_t end = xml.find('>', pos);
    std::string key = std::string(attr) + "=\"";
    for (size_t at = xml.find(key, pos); at != std::string::npos && at < end;
         at = xml.find(key, at + 1)) {
        // A whole attribute name: after a space, tab or line break.
        if (at > 0 && isspace((unsigned char)xml[at - 1])) {
            at += key.size();
            return xml.substr(at, xml.find('"', at) - at);
        }
    }
    return "";
}

// The DisplayName a package manifest gives the app that runs rel (a path
// inside the package), else the package's own; may be an "ms-resource:".
std::string ManifestDisplayName(std::string const& xml, std::string const& rel) {
    for (size_t pos = 0; (pos = xml.find("<Application ", pos)) != std::string::npos;
         pos++) {
        if (_stricmp(XmlAttr(xml, pos, "Executable").c_str(), rel.c_str()) == 0) {
            size_t visual = xml.find("VisualElements", pos);
            std::string value =
                visual == std::string::npos ? "" : XmlAttr(xml, visual, "DisplayName");
            if (!value.empty()) {
                return value;
            }
            break;
        }
    }
    size_t open = xml.find("<DisplayName>");
    if (open == std::string::npos) {
        return "";
    }
    open += 13;
    return xml.substr(open, xml.find('<', open) - open);
}

// Text of an "ms-resource:AppName" reference, from the package's resources.
std::wstring LoadPackageString(std::wstring const& fullName,
                               std::wstring const& packageName,
                               std::wstring const& reference) {
    std::wstring res = reference.substr(12);  // after "ms-resource:"
    std::vector<std::wstring> uris;
    if (res.rfind(L"//", 0) == 0) {
        uris.push_back(reference);
    } else {
        res.erase(0, res.find_first_not_of(L'/'));
        uris.push_back(L"ms-resource://" + packageName + L"/Resources/" + res);
        uris.push_back(L"ms-resource://" + packageName + L"/" + res);
    }
    for (auto& uri : uris) {
        std::wstring indirect = L"@{" + fullName + L"?" + uri + L"}";
        WCHAR out[256];
        if (SUCCEEDED(SHLoadIndirectString(indirect.c_str(), out,
                                           ARRAYSIZE(out), nullptr))) {
            return Trim(out);
        }
    }
    return L"";
}

std::wstring Utf8ToWide(std::string const& text) {
    int len = MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(),
                                  nullptr, 0);
    std::wstring wide(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), wide.data(),
                        len);
    return wide;
}

// Where the package folder ("SpotifyAB.SpotifyMusic_1.2.3.0_x64__zpdnekdrzrea0")
// starts and ends in a Store app's path. An empty range for other apps.
std::pair<size_t, size_t> PackageFolder(std::wstring const& exePath) {
    constexpr std::wstring_view kAppsFolder = L"\\windowsapps\\";
    for (size_t i = 0; i + kAppsFolder.size() < exePath.size(); i++) {
        if (_wcsnicmp(exePath.c_str() + i, kAppsFolder.data(),
                      kAppsFolder.size()) == 0) {
            size_t start = i + kAppsFolder.size();
            size_t slash = exePath.find(L'\\', start);
            return {start, slash == std::wstring::npos ? start : slash};
        }
    }
    return {};
}

// The package name in a Store app's path, the same in every version, or empty.
std::wstring PackageName(std::wstring const& exePath) {
    auto [start, end] = PackageFolder(exePath);
    std::wstring folder = exePath.substr(start, end - start);
    return folder.substr(0, folder.find(L'_'));
}

// The display name of a Store app ("Vincular ao Celular" for
// PhoneExperienceHost.exe), as the Start menu shows it.
std::wstring PackagedAppName(std::wstring const& exePath) {
    auto [start, slash] = PackageFolder(exePath);
    if (start == slash) {
        return L"";
    }
    std::wstring fullName = exePath.substr(start, slash - start);
    std::wstring packageName = PackageName(exePath);
    std::string xml =
        ReadTextFile(exePath.substr(0, slash + 1) + L"AppxManifest.xml");
    if (xml.empty()) {
        return L"";
    }

    std::wstring relW = exePath.substr(slash + 1);
    std::string rel(relW.begin(), relW.end());  // package paths are ASCII
    std::wstring value = Utf8ToWide(ManifestDisplayName(xml, rel));
    if (value.rfind(L"ms-resource:", 0) == 0) {
        return LoadPackageString(fullName, packageName, value);
    }
    return Trim(value);
}

std::vector<BYTE> ReadVersionInfo(std::wstring const& path) {
    DWORD size = GetFileVersionInfoSize(path.c_str(), nullptr);
    std::vector<BYTE> info(size);
    if (!size || !GetFileVersionInfo(path.c_str(), 0, size, info.data())) {
        info.clear();
    }
    return info;
}

void AddToken(std::vector<std::wstring>& tokens, std::wstring const& raw) {
    std::wstring t = Trim(raw);
    if (t.size() < 3) {
        return;
    }
    for (auto& existing : tokens) {
        if (_wcsicmp(existing.c_str(), t.c_str()) == 0) {
            return;
        }
    }
    tokens.push_back(t);
}

std::wstring RegString(HKEY key, PCWSTR sub, PCWSTR value) {
    DWORD size = 0;
    if (RegGetValue(key, sub, value, RRF_RT_REG_SZ, nullptr, nullptr, &size) !=
        ERROR_SUCCESS) {
        return L"";
    }
    std::wstring text(size / sizeof(WCHAR) + 1, L'\0');
    size = (DWORD)(text.size() * sizeof(WCHAR));
    if (RegGetValue(key, sub, value, RRF_RT_REG_SZ, nullptr, text.data(),
                    &size) != ERROR_SUCCESS) {
        return L"";
    }
    text.resize(wcslen(text.c_str()));
    return text;
}

std::vector<BYTE> RegBinary(HKEY key, PCWSTR sub, PCWSTR value) {
    DWORD size = 0;
    if (RegGetValue(key, sub, value, RRF_RT_REG_BINARY, nullptr, nullptr,
                    &size) != ERROR_SUCCESS) {
        return {};
    }
    std::vector<BYTE> data(size);
    if (RegGetValue(key, sub, value, RRF_RT_REG_BINARY, nullptr, data.data(),
                    &size) != ERROR_SUCCESS) {
        return {};
    }
    data.resize(size);
    return data;
}

std::wstring FileName(std::wstring const& path) {
    return path.substr(path.find_last_of(L"\\/") + 1);
}

// The file name in an app's key.
std::wstring KeyFile(std::wstring const& key) {
    return key.substr(0, key.find(L'|'));
}

// Everything the history knows about one executable, merged across its
// entries (old versions, moved installs).
struct HistoryEntry {
    TrayApp app;
    std::wstring path;
    std::wstring tooltipName;
};

std::wstring Lowercase(std::wstring text) {
    std::transform(text.begin(), text.end(), text.begin(), towlower);
    return text;
}

// Windows' own icons live in processes shared by unrelated icons, so each icon
// is an app of its own, told apart by its GUID or number (its slot).
bool IsSharedHost(std::wstring const& file) {
    return file == L"rundll32.exe" || file == L"explorer.exe";
}

constexpr WCHAR kEjectKey[] = L"explorer.exe|eject";
constexpr WCHAR kBluetoothKey[] =
    L"explorer.exe|{6da68f06-00f1-4e6e-8158-7f1ffd4f9db9}";

// Empty for an icon that can't be told apart from others.
std::wstring HostedKey(std::wstring const& file, std::wstring const& slot) {
    // "Safely Remove Hardware": the GUID is recent, the number is older.
    if (slot == L"{7820ae78-23e3-4229-82c1-e41cb67d5b9c}" || slot == L"#1124") {
        return kEjectKey;
    }
    // Numbers are the app's choice: unrelated DLLs run by rundll32 repeat them.
    if (file == L"rundll32.exe" && slot[0] == L'#') {
        return L"";
    }
    return file + L"|" + slot;
}

// Windows saves no tooltip for the best known ones.
std::wstring HostedName(std::wstring const& key, std::wstring const& tooltipName) {
    if (key == kBluetoothKey) {
        return L"Bluetooth";
    }
    if (key == kEjectKey) {
        WCHAR name[128];
        bool loaded = SUCCEEDED(SHLoadIndirectString(
            L"@%SystemRoot%\\System32\\stobject.dll,-211", name, ARRAYSIZE(name),
            nullptr));
        return loaded && name[0] ? name : L"Safely Remove Hardware";
    }
    return tooltipName;
}

std::wstring IconSlot(std::wstring const& guid, DWORD uid) {
    return guid.empty() ? L"#" + std::to_wstring(uid) : Lowercase(guid);
}

struct HistoryItem {
    std::wstring rawPath;  // as Windows writes it, known folder ID included
    std::wstring slot;
    std::wstring path;
    bool exists = false;
    std::wstring tooltip;
    std::vector<BYTE> png;
};

std::vector<HistoryItem> ReadHistoryItems(bool withIcons) {
    std::vector<HistoryItem> items;
    HKEY root;
    if (RegOpenKeyEx(HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings", 0,
                     KEY_READ, &root) != ERROR_SUCCESS) {
        return items;
    }
    WCHAR sub[256];
    for (DWORD i = 0;; i++) {
        DWORD subLen = ARRAYSIZE(sub);
        if (RegEnumKeyEx(root, i, sub, &subLen, nullptr, nullptr, nullptr,
                         nullptr) != ERROR_SUCCESS) {
            break;
        }
        HistoryItem item;
        item.rawPath = RegString(root, sub, L"ExecutablePath");
        item.path = ResolveKnownFolderPath(item.rawPath);
        if (FileName(item.path).empty()) {
            continue;
        }
        item.exists = GetFileAttributes(item.path.c_str()) != INVALID_FILE_ATTRIBUTES;
        item.tooltip = RegString(root, sub, L"InitialTooltip");
        DWORD uid = 0, uidSize = sizeof(uid);
        RegGetValue(root, sub, L"UID", RRF_RT_REG_DWORD, nullptr, &uid, &uidSize);
        item.slot = IconSlot(RegString(root, sub, L"IconGuid"), uid);
        if (withIcons) {
            item.png = RegBinary(root, sub, L"IconSnapshot");
        }
        items.push_back(std::move(item));
    }
    RegCloseKey(root);
    return items;
}

// What tells apart programs that share a file name: the package name of a
// Store app, else the product name. By executable path, and per file name.
struct HistoryPrograms {
    std::map<std::wstring, std::wstring> byPath;
    std::map<std::wstring, std::vector<std::wstring>> byFile;
};

HistoryPrograms ReadPrograms(std::vector<HistoryItem> const& items) {
    HistoryPrograms result;
    for (auto& item : items) {
        std::wstring lowerPath = Lowercase(item.path);
        std::wstring file = FileName(lowerPath);
        if (!item.exists || IsSharedHost(file) || result.byPath.count(lowerPath)) {
            continue;
        }
        std::wstring id = PackageName(lowerPath);
        if (id.empty()) {
            auto info = ReadVersionInfo(item.path);
            id = Lowercase(VersionString(info, L"ProductName"));
        }
        result.byPath[lowerPath] = id;
        auto& ids = result.byFile[file];
        if (std::find(ids.begin(), ids.end(), id) == ids.end()) {
            ids.push_back(id);
        }
    }
    return result;
}

// The installed program an entry belongs to, or nothing when it's gone or
// there's no telling which one it was.
std::optional<std::wstring> ProgramOf(HistoryItem const& item,
                                      HistoryPrograms const& programs) {
    std::wstring lowerPath = Lowercase(item.path);
    if (item.exists) {
        return programs.byPath.at(lowerPath);
    }
    auto it = programs.byFile.find(FileName(lowerPath));
    if (it == programs.byFile.end()) {
        return std::nullopt;
    }
    auto& ids = it->second;
    std::wstring package = PackageName(lowerPath);
    if (!package.empty()) {
        // An old version of an installed Store app.
        bool installed = std::find(ids.begin(), ids.end(), package) != ids.end();
        return installed ? std::optional(package) : std::nullopt;
    }
    return ids.size() == 1 ? std::optional(ids[0]) : std::nullopt;
}

// The key is the file name, so old versions and moved installs stay one app.
// Programs sharing a file name add what tells them apart ("update.exe|acme
// updater"), only then because product names change with updates and the
// display language.
std::map<std::wstring, HistoryEntry> ReadTrayHistory(bool withIcons) {
    auto items = ReadHistoryItems(withIcons);
    auto programs = ReadPrograms(items);

    std::map<std::wstring, HistoryEntry> byKey;
    for (auto& item : items) {
        std::wstring file = Lowercase(FileName(item.path));
        bool hosted = IsSharedHost(file);
        std::wstring key, id;
        if (hosted) {
            key = HostedKey(file, item.slot);
            if (key.empty()) {
                continue;
            }
        } else if (auto program = ProgramOf(item, programs)) {
            id = *program;
            key = programs.byFile[file].size() > 1 ? file + L"|" + id : file;
        } else {
            continue;
        }

        auto& e = byKey[key];
        e.app.key = key;
        e.app.id = id;
        e.app.hosted = hosted;
        e.app.paths.push_back(Lowercase(item.rawPath));
        if (item.exists && e.path.empty()) {
            e.path = item.path;
        }
        // Prefer what belongs to the existing executable.
        AddToken(e.app.tokens, FirstLine(item.tooltip));
        if (auto clean = CleanDisplayName(item.tooltip);
            !clean.empty() && (e.tooltipName.empty() || item.exists)) {
            e.tooltipName = clean;
        }
        if (!item.png.empty() && (e.app.png.empty() || item.exists)) {
            e.app.png = std::move(item.png);
        }
    }
    return byKey;
}

// Longer descriptions read as sentences rather than names.
constexpr size_t kMaxShortName = 24;

struct ProgramIdentity {
    std::wstring name;
    std::vector<std::wstring> names;
    std::vector<std::wstring> products;
    std::vector<std::wstring> tokens;
};

// Stable name for the program, unlike the tooltip, which changes with its
// state ("Vincular ao Celular - Conectado"). Also collects the texts that
// identify the program.
ProgramIdentity IdentifyProgram(std::wstring const& path,
                                std::wstring const& stem,
                                std::wstring const& tooltipName) {
    ProgramIdentity id;
    auto& names = id.names;
    auto& products = id.products;
    auto& tokens = id.tokens;
    auto info = ReadVersionInfo(path);
    std::wstring desc = VersionString(info, L"FileDescription");
    std::wstring product = VersionString(info, L"ProductName");
    // What Windows may call the app in the flyout (its AppFriendlyName). The
    // product name is often shared by a vendor's programs ("PowerToys"), so
    // it's kept apart and only used when nothing else matches.
    for (auto const& name : {desc, stem, FileName(path)}) {
        AddToken(names, name);
    }
    AddToken(products, product);

    std::wstring name = desc.substr(0, desc.find(L" - "));
    // The product name instead, when the description is a sentence or a
    // tagline unrelated to it ("Freedom to Stream" for Stremio).
    if (_wcsicmp(product.c_str(), stem.c_str()) == 0) {
        product.clear();  // just the file name
    }
    if (!product.empty() && product.size() <= kMaxShortName &&
        (name.empty() || name.size() > kMaxShortName ||
         (!ContainsI(name, product) && !ContainsI(product, name)))) {
        name = product;
    }
    // A saved tooltip that names the file ("Stremio" for stremio-shell-ng.exe)
    // beats an unrelated description.
    if (!tooltipName.empty() && !ContainsI(name, tooltipName) &&
        (ContainsI(stem, tooltipName) || ContainsI(product, tooltipName))) {
        name = tooltipName;
    }
    if (name.empty()) {
        name = tooltipName;
    }
    if (name.empty()) {
        name = stem;
    }
    AddToken(tokens, desc);
    AddToken(tokens, name);
    AddToken(tokens, stem);
    name = UndotName(Trim(name));

    std::wstring packaged = PackagedAppName(path);
    AddToken(names, packaged);
    AddToken(tokens, packaged);
    if (!packaged.empty() && packaged.size() <= kMaxDisplayName) {
        name = packaged;
    }
    id.name = name;
    return id;
}

// Different executables with the same name get their file stem appended, or
// their product name when the stems are the same too (two Update.exe).
void TellApartSameNames(std::vector<TrayApp>& apps,
                        std::vector<std::wstring> const& stems) {
    std::vector<bool> dup(apps.size()), sameStem(apps.size());
    for (size_t i = 0; i < apps.size(); i++) {
        for (size_t j = i + 1; j < apps.size(); j++) {
            if (_wcsicmp(apps[i].name.c_str(), apps[j].name.c_str()) == 0) {
                dup[i] = dup[j] = true;
                if (_wcsicmp(stems[i].c_str(), stems[j].c_str()) == 0) {
                    sameStem[i] = sameStem[j] = true;
                }
            }
        }
    }
    for (size_t i = 0; i < apps.size(); i++) {
        if (!dup[i]) {
            continue;
        }
        bool useProduct = sameStem[i] && !apps[i].products.empty();
        apps[i].name +=
            L" (" + (useProduct ? apps[i].products[0] : stems[i]) + L")";
    }
}

// Whether an icon's executable was read. Known once the flyout has opened, and
// the list only opens from it.
std::atomic<bool> g_iconPathsWork;

std::vector<TrayApp> ScanTrayApps(bool withIcons) {
    std::vector<TrayApp> apps;
    std::vector<std::wstring> stems;
    for (auto& [key, e] : ReadTrayHistory(withIcons)) {
        if (e.path.empty()) {
            continue;  // uninstalled
        }
        if (e.app.hosted) {
            // Without its path and slot, such an icon can't be recognized.
            e.app.name = HostedName(key, e.tooltipName);
            if (g_iconPathsWork && !e.app.name.empty()) {
                e.app.tokens.clear();
                stems.push_back(KeyFile(key));
                apps.push_back(std::move(e.app));
            }
            continue;
        }
        std::wstring stem = FileName(e.path);
        stem = stem.substr(0, stem.find_last_of(L'.'));
        auto id = IdentifyProgram(e.path, stem, e.tooltipName);
        e.app.name = id.name;
        e.app.names = id.names;
        e.app.products = id.products;
        for (auto& token : id.tokens) {
            AddToken(e.app.tokens, token);
        }
        e.app.path = e.path;
        apps.push_back(std::move(e.app));
        stems.push_back(stem);
    }
    TellApartSameNames(apps, stems);
    return apps;
}

// COM for the current thread, which the shell APIs used by the worker
// threads want (SHDefExtractIcon, SHLoadIndirectString).
class ComApartment {
   public:
    ComApartment() : hr_(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)) {}
    ~ComApartment() {
        if (SUCCEEDED(hr_)) {
            CoUninitialize();
        }
    }
    ComApartment(ComApartment const&) = delete;
    ComApartment& operator=(ComApartment const&) = delete;

   private:
    HRESULT hr_;
};

////////////////////////////////////////////////////////////////////////////////
// Hidden apps, by executable key, and the label tokens of every known app

class ExclusiveLock {
   public:
    explicit ExclusiveLock(SRWLOCK& lock) : lock_(lock) {
        AcquireSRWLockExclusive(&lock_);
    }
    ~ExclusiveLock() { ReleaseSRWLockExclusive(&lock_); }
    ExclusiveLock(ExclusiveLock const&) = delete;
    ExclusiveLock& operator=(ExclusiveLock const&) = delete;

   private:
    SRWLOCK& lock_;
};

class SharedLock {
   public:
    explicit SharedLock(SRWLOCK& lock) : lock_(lock) {
        AcquireSRWLockShared(&lock_);
    }
    ~SharedLock() { ReleaseSRWLockShared(&lock_); }
    SharedLock(SharedLock const&) = delete;
    SharedLock& operator=(SharedLock const&) = delete;

   private:
    SRWLOCK& lock_;
};

struct IconIdentity {
    // The executable, lowercase, written as the history writes it, and the
    // icon's slot. Empty when this Windows version doesn't let them be read.
    std::wstring path;
    std::wstring slot;
    std::wstring appName;  // the name Windows keeps for the icon's app
    std::wstring labels;   // accessible names and tooltips: "|Discord|tip:..."

    bool empty() const { return path.empty() && appName.empty() && labels.empty(); }
};

// An app hidden by the user. The program id says which one it is if another
// program with its file name shows up; empty in lists saved by version 1.0.
struct HiddenApp {
    std::wstring key;
    std::wstring id;
};

struct AppMatch {
    std::vector<std::wstring> names;
    std::vector<std::wstring> products;
    std::vector<std::wstring> tokens;
    std::wstring id;
};

SRWLOCK g_lock = SRWLOCK_INIT;
std::vector<HiddenApp> g_hidden;
std::map<std::wstring, AppMatch> g_apps;
std::map<std::wstring, std::wstring> g_keyByPath;
// The icons in the flyout at the last check, hidden ones included.
std::vector<IconIdentity> g_currentIcons;

void SaveHidden(std::vector<HiddenApp> const& hidden);

// Held from taking a snapshot of g_hidden until it's written, so two saves
// (the startup scan and a switch flipped at the same time) can't interleave
// and leave the older list in storage. Taken before g_lock, never after.
SRWLOCK g_saveLock = SRWLOCK_INIT;

// Caller holds g_lock.
bool DedupeHiddenLocked() {
    std::vector<HiddenApp> unique;
    for (auto& hidden : g_hidden) {
        auto sameKey = [&](HiddenApp const& other) { return other.key == hidden.key; };
        if (std::none_of(unique.begin(), unique.end(), sameKey)) {
            unique.push_back(hidden);
        }
    }
    bool changed = unique.size() != g_hidden.size();
    g_hidden = std::move(unique);
    return changed;
}

// A hidden key that no app has anymore (another program with its file name
// came or went, or it's from an earlier version) moves to the program it stands
// for, and every app's program id is brought up to date. Returns whether
// anything changed. Caller holds g_lock.
bool RetargetHiddenLocked(std::vector<TrayApp> const& apps) {
    bool changed = false;
    std::vector<HiddenApp> next;
    for (auto& hidden : g_hidden) {
        auto same = std::find_if(apps.begin(), apps.end(), [&](TrayApp const& app) {
            return app.key == hidden.key;
        });
        if (same != apps.end()) {
            changed = changed || hidden.id != same->id;
            next.push_back({hidden.key, same->id});
            continue;
        }
        size_t bar = hidden.key.find(L'|');
        std::wstring program =
            bar == std::wstring::npos ? hidden.id : hidden.key.substr(bar + 1);
        bool moved = false;
        for (auto& app : apps) {
            if (app.hosted || KeyFile(app.key) != KeyFile(hidden.key)) {
                continue;
            }
            // Version 1.0 had one row for all the programs with a file name, so
            // without an id they all stay hidden. It also used the product name
            // for Store apps.
            if (program.empty() || app.id == program ||
                (!app.products.empty() && Lowercase(app.products[0]) == program)) {
                next.push_back({app.key, app.id});
                moved = true;
            }
        }
        if (moved) {
            changed = true;
        } else {
            next.push_back(hidden);
        }
    }
    g_hidden = std::move(next);
    return DedupeHiddenLocked() || changed;
}

void UpdateApps(std::vector<TrayApp> const& apps) {
    ExclusiveLock saving(g_saveLock);
    std::vector<HiddenApp> toSave;
    {
        ExclusiveLock lock(g_lock);
        // From scratch: a key an app no longer has would still match icons.
        g_apps.clear();
        g_keyByPath.clear();
        for (auto& app : apps) {
            g_apps[app.key] = {app.names, app.products, app.tokens, app.id};
            for (auto& path : app.paths) {
                if (!app.hosted) {
                    g_keyByPath[path] = app.key;
                }
            }
        }
        if (RetargetHiddenLocked(apps)) {
            toSave = g_hidden;
        }
    }
    if (!toSave.empty()) {
        SaveHidden(toSave);
    }
}

bool EqualsI(std::wstring_view a, std::wstring_view b) {
    return a.size() == b.size() && ContainsI(a, b);
}

// The app an icon belongs to, by the longest of its tokens found in the
// icon's labels, so "PowerToys Awake" goes to Awake, not to PowerToys.
// Caller holds g_lock.
std::wstring AppForLabelsLocked(std::wstring const& labels) {
    std::wstring best;
    size_t bestLen = 0;
    for (auto& [key, match] : g_apps) {
        for (auto& token : match.tokens) {
            if (token.size() > bestLen && ContainsI(labels, token)) {
                best = key;
                bestLen = token.size();
            }
        }
    }
    return best;
}

// The only app with a name equal to appName in the given list, or empty
// when none or several have one. Caller holds g_lock.
std::wstring UniqueAppNamedLocked(std::wstring const& appName,
                                  std::vector<std::wstring> AppMatch::*list) {
    std::wstring found;
    for (auto& [key, match] : g_apps) {
        for (auto& name : match.*list) {
            if (EqualsI(name, appName)) {
                if (!found.empty()) {
                    return L"";
                }
                found = key;
                break;
            }
        }
    }
    return found;
}

// The app an icon belongs to going by the name Windows has for it (by
// description, file or Store name, then by product name), else by a guess from
// the icon's tooltip. Caller holds g_lock.
std::wstring AppForNamesLocked(IconIdentity const& icon) {
    if (!icon.appName.empty()) {
        for (auto list : {&AppMatch::names, &AppMatch::products}) {
            if (auto key = UniqueAppNamedLocked(icon.appName, list); !key.empty()) {
                return key;
            }
        }
    }
    return AppForLabelsLocked(icon.labels);
}

// The app an icon belongs to by its executable, or empty when several share
// the file name and there's no telling which. Caller holds g_lock.
std::wstring AppForPathLocked(IconIdentity const& icon) {
    std::wstring file = FileName(icon.path);
    if (IsSharedHost(file)) {
        std::wstring key = HostedKey(file, icon.slot);
        return key.empty() ? file : key;  // a key no app has
    }
    if (auto it = g_keyByPath.find(icon.path); it != g_keyByPath.end()) {
        return it->second;
    }
    // Not in the history when it was last read: an update that changed the
    // folder, or the first scan isn't done.
    std::vector<std::wstring> sameFile;
    for (auto& [key, match] : g_apps) {
        if (KeyFile(key) == file) {
            sameFile.push_back(key);
        }
    }
    if (sameFile.size() <= 1) {
        return sameFile.empty() ? file : sameFile[0];
    }
    std::wstring packaged = file + L"|" + PackageName(icon.path);
    return g_apps.count(packaged) ? packaged : L"";
}

// Caller holds g_lock.
std::wstring AppForIconLocked(IconIdentity const& icon) {
    if (!icon.path.empty()) {
        if (auto key = AppForPathLocked(icon); !key.empty()) {
            return key;
        }
    }
    return AppForNamesLocked(icon);
}

bool IsHiddenLocked(std::wstring const& key) {
    return std::any_of(g_hidden.begin(), g_hidden.end(),
                       [&](HiddenApp const& hidden) { return hidden.key == key; });
}

bool IsHidden(std::wstring const& key) {
    SharedLock lock(g_lock);
    return IsHiddenLocked(key);
}

bool ShouldHideIcon(IconIdentity const& icon) {
    SharedLock lock(g_lock);
    std::wstring key = AppForIconLocked(icon);
    return !key.empty() && IsHiddenLocked(key);
}

// The hidden list is stored one app per value ("Hidden0", "Hidden1"..., with
// the program ids in "HiddenId0"...) and a count, so keys never collide with a
// separator. Called without g_lock: storage writes shouldn't hold up the flyout.
std::wstring HiddenValueName(int index) {
    return L"Hidden" + std::to_wstring(index);
}

std::wstring HiddenIdValueName(int index) {
    return L"HiddenId" + std::to_wstring(index);
}

void SaveHidden(std::vector<HiddenApp> const& hidden) {
    int oldCount = Wh_GetIntValue(L"HiddenCount", 0);
    int count = (int)hidden.size();
    for (int i = 0; i < count; i++) {
        Wh_SetStringValue(HiddenValueName(i).c_str(), hidden[i].key.c_str());
        Wh_SetStringValue(HiddenIdValueName(i).c_str(), hidden[i].id.c_str());
    }
    for (int i = count; i < oldCount; i++) {
        Wh_DeleteValue(HiddenValueName(i).c_str());
        Wh_DeleteValue(HiddenIdValueName(i).c_str());
    }
    Wh_SetIntValue(L"HiddenCount", count);
}

void SetHidden(std::wstring const& key, bool hide) {
    ExclusiveLock saving(g_saveLock);
    std::vector<HiddenApp> toSave;
    {
        ExclusiveLock lock(g_lock);
        if (IsHiddenLocked(key) == hide) {
            return;
        }
        if (hide) {
            auto app = g_apps.find(key);
            g_hidden.push_back({key, app != g_apps.end() ? app->second.id : L""});
        } else {
            std::erase_if(g_hidden, [&](HiddenApp const& hidden) {
                return hidden.key == key;
            });
        }
        toSave = g_hidden;
    }
    SaveHidden(toSave);
}

// Version 1.0 knew icons by name only and could take one for another app
// ("NVIDIA Container" is two executables). Until the flyout has opened once
// with the exact match, an icon hidden that way keeps hidden.
std::atomic<bool> g_adoptGuesses;

void AdoptGuessedIcons() {
    if (!g_adoptGuesses || !g_iconPathsWork) {
        return;
    }
    std::vector<std::wstring> adopted;
    {
        SharedLock lock(g_lock);
        if (g_apps.empty()) {
            return;  // the first scan isn't done
        }
        for (auto& icon : g_currentIcons) {
            if (icon.path.empty()) {
                continue;
            }
            std::wstring key = AppForPathLocked(icon);
            std::wstring guess = AppForNamesLocked(icon);
            if (g_apps.count(key) && key != guess && IsHiddenLocked(guess)) {
                adopted.push_back(key);
            }
        }
    }
    for (auto& key : adopted) {
        SetHidden(key, true);
    }
    g_adoptGuesses = false;
    Wh_SetIntValue(L"ExactMatch", 1);
}

void LoadHidden() {
    g_adoptGuesses = !Wh_GetIntValue(L"ExactMatch", 0);
    std::vector<HiddenApp> hidden;
    int count = Wh_GetIntValue(L"HiddenCount", 0);
    for (int i = 0; i < count; i++) {
        WCHAR key[1024];
        if (Wh_GetStringValue(HiddenValueName(i).c_str(), key, ARRAYSIZE(key)) &&
            key[0]) {
            WCHAR id[1024]{};
            Wh_GetStringValue(HiddenIdValueName(i).c_str(), id, ARRAYSIZE(id));
            hidden.push_back({key, id});
        }
    }

    // Earlier test builds kept file names in one "|"-separated value.
    bool migrated = false;
    std::vector<WCHAR> old(32768);
    if (Wh_GetStringValue(L"hidden", old.data(), old.size())) {
        std::wstring all = old.data();
        for (size_t start = 0; start < all.size();) {
            size_t end = std::min(all.find(L'|', start), all.size());
            if (end > start) {
                hidden.push_back({all.substr(start, end - start), L""});
            }
            start = end + 1;
        }
        Wh_DeleteValue(L"hidden");
        migrated = true;
    }

    if (hidden.empty() && g_adoptGuesses) {
        g_adoptGuesses = false;  // nothing hidden by version 1.0
        Wh_SetIntValue(L"ExactMatch", 1);
    }

    ExclusiveLock saving(g_saveLock);
    {
        ExclusiveLock lock(g_lock);
        g_hidden = std::move(hidden);
        migrated = DedupeHiddenLocked() || migrated;
        hidden = g_hidden;
    }
    if (migrated) {
        SaveHidden(hidden);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Flyout visual tree

bool IsIconView(DependencyObject const& obj) {
    auto cls = winrt::get_class_name(obj);
    return cls == L"SystemTray.NotifyIconView" || cls == L"SystemTray.IconView";
}

bool HasIconViewAncestor(DependencyObject obj) {
    for (; obj; obj = Media::VisualTreeHelper::GetParent(obj)) {
        if (IsIconView(obj)) {
            return true;
        }
    }
    return false;
}

void ForEachIconView(DependencyObject const& obj,
                     std::function<void(FrameworkElement const&)> const& cb,
                     int depth = 0) {
    if (depth > 40) {
        return;
    }
    if (IsIconView(obj)) {
        if (auto fe = obj.try_as<FrameworkElement>()) {
            cb(fe);
        }
        return;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(obj);
    for (int i = 0; i < count; i++) {
        ForEachIconView(Media::VisualTreeHelper::GetChild(obj, i), cb,
                        depth + 1);
    }
}

// The accessible names and tooltips of an icon, joined: "|Discord|tip:...".
void CollectLabels(DependencyObject const& obj, std::wstring& out, int depth) {
    if (auto ui = obj.try_as<UIElement>()) {
        auto add = [&out](winrt::hstring const& text, PCWSTR prefix) {
            if (!text.empty() && !ContainsI(out, text)) {
                out += prefix;
                out += text;
            }
        };
        add(Automation::AutomationProperties::GetName(ui), L"|");
        auto tip = Controls::ToolTipService::GetToolTip(ui);
        if (auto toolTip = tip.try_as<Controls::ToolTip>()) {
            tip = toolTip.Content();
        }
        if (auto value = tip.try_as<wf::IPropertyValue>();
            value && value.Type() == wf::PropertyType::String) {
            add(value.GetString(), L"|tip:");
        }
    }
    if (depth > 0) {
        int count = Media::VisualTreeHelper::GetChildrenCount(obj);
        for (int i = 0; i < count; i++) {
            CollectLabels(Media::VisualTreeHelper::GetChild(obj, i), out,
                          depth - 1);
        }
    }
}

std::wstring IconLabels(FrameworkElement const& iconView) {
    std::wstring labels;
    CollectLabels(iconView, labels, 8);
    return labels;
}

Controls::ItemsControl FindItemsControl(DependencyObject const& obj,
                                        int depth = 0) {
    if (auto ic = obj.try_as<Controls::ItemsControl>();
        ic && ic.Name() == L"OverflowItemsControl") {
        return ic;
    }
    if (depth < 12) {
        int count = Media::VisualTreeHelper::GetChildrenCount(obj);
        for (int i = 0; i < count; i++) {
            if (auto found = FindItemsControl(
                    Media::VisualTreeHelper::GetChild(obj, i), depth + 1)) {
                return found;
            }
        }
    }
    return nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// The app behind each flyout icon, as Windows names it (AppFriendlyName).
// Based on System Tray Folders by Ris Peng (GPL-3.0).

// WindowsUdk.UI.Shell.INotificationAreaIcon6, from the public WinRT metadata
// in windowsudk.winmd, where the IID and the member order come from.
constexpr GUID IID_INotificationAreaIcon6 = {
    0xD76CAD80,
    0x3103,
    0x54F4,
    {0x9A, 0xBE, 0x5F, 0x04, 0x7C, 0xBF, 0xE8, 0x5C}};
constexpr int kNotificationAreaIcon6_get_AppFriendlyName = 6;

// Internal SystemTray.dll types, resolved from symbols.
GUID* g_iconConfigurationIid;
void* g_iconConfigurationVftable;
void* g_iconConfiguration_get_DataModel;
GUID* g_iconsDataModelIid;
void* g_iconsDataModelVftable;
void* g_iconsDataModel_get_UDKObject;

// Internal taskbar.dll functions of the object behind an icon. Its identity
// holds the text Windows writes to the history as ExecutablePath.
using NotificationAreaIcon2_Identity_t = void*(WINAPI*)(void* pThis, void* result);
NotificationAreaIcon2_Identity_t NotificationAreaIcon2_Identity;
using NotificationAreaIconIdentity_Destroy_t = void(WINAPI*)(void* pThis);
NotificationAreaIconIdentity_Destroy_t NotificationAreaIconIdentity_Destroy;

// The public getter of the app name calls this one with the object itself,
// which can't be had from the interface without knowing the object's layout.
std::atomic<DWORD> g_captureThreadId;
void* g_capturedIcon;  // capture thread only

using NotificationAreaIcon2_AppFriendlyName_t = void*(WINAPI*)(void* pThis,
                                                               void* result);
NotificationAreaIcon2_AppFriendlyName_t NotificationAreaIcon2_AppFriendlyName_Original;
void* WINAPI NotificationAreaIcon2_AppFriendlyName_Hook(void* pThis, void* result) {
    if (g_captureThreadId == GetCurrentThreadId()) {
        g_capturedIcon = pThis;
    }
    return NotificationAreaIcon2_AppFriendlyName_Original(pThis, result);
}

// Fills in the executable and the slot of the icon behind nativeIcon.
void ReadIconPath(void* nativeIcon, IconIdentity& icon) {
    // NotificationAreaIconIdentity, with the std::wstring of Microsoft's STL.
    struct Identity {
        HWND hWnd;
        UINT uid;
        GUID guid;
        union {
            WCHAR* pointer;
            WCHAR inPlace[8];
        } path;
        size_t pathSize;
        size_t pathCapacity;
    };
    static_assert(offsetof(Identity, guid) == 0xC && offsetof(Identity, path) == 0x20);
    // Larger than the structure, in case a Windows update adds to it.
    alignas(16) BYTE buffer[512]{};
    NotificationAreaIcon2_Identity(nativeIcon, buffer);

    auto const& id = *(Identity const*)buffer;
    if (id.pathSize <= id.pathCapacity && id.pathCapacity < 0x8000) {
        PCWSTR text = id.pathCapacity < ARRAYSIZE(id.path.inPlace) ? id.path.inPlace
                                                                   : id.path.pointer;
        // Reading it this way fails, instead of crashing Explorer, if a Windows
        // update changes the layout and the pointer isn't one.
        std::wstring path(id.pathSize, L'\0');
        if (!ReadProcessMemory(GetCurrentProcess(), text, path.data(),
                               path.size() * sizeof(WCHAR), nullptr)) {
            path.clear();
        }
        path = Lowercase(path);
        if (path.find(L'\\') != std::wstring::npos && !FileName(path).empty()) {
            WCHAR guid[40]{};
            if (id.guid != GUID{}) {
                StringFromGUID2(id.guid, guid, ARRAYSIZE(guid));
            }
            icon.path = path;
            icon.slot = IconSlot(guid, id.uid);
            g_iconPathsWork = true;
        }
    }
    NotificationAreaIconIdentity_Destroy(buffer);
}

// XAML thread only.
[[clang::no_destroy]] Markup::IXamlMember g_configurationMember{nullptr};

// An interface of an internal type, only if it's backed by the expected
// implementation, which makes calling that implementation's getters safe.
winrt::com_ptr<IUnknown> QueryVerifiedInterface(wf::IInspectable const& object,
                                                GUID const* iid,
                                                void* expectedVftable) {
    winrt::com_ptr<IUnknown> result;
    if (!object || !iid || !expectedVftable) {
        return result;
    }
    ((IUnknown*)winrt::get_abi(object))->QueryInterface(*iid, result.put_void());
    if (result && *(void**)result.get() != expectedVftable) {
        result = nullptr;
    }
    return result;
}

void* CallAbiGetter(IUnknown* object, void* getter) {
    void* value = nullptr;
    HRESULT hr = ((HRESULT(WINAPI*)(void*, void**))getter)(object, &value);
    return SUCCEEDED(hr) ? value : nullptr;
}

// The app name, executable and slot of a flyout item (an IconViewModel), or
// what can be read of them.
IconIdentity ReadIconIdentity(wf::IInspectable const& viewModel) {
    IconIdentity icon;
    if (!g_iconConfiguration_get_DataModel || !g_iconsDataModel_get_UDKObject) {
        return icon;
    }
    try {
        if (!g_configurationMember) {
            auto provider =
                Application::Current().try_as<Markup::IXamlMetadataProvider>();
            auto type = provider ? provider.GetXamlType(L"SystemTray.IconViewModel")
                                 : nullptr;
            g_configurationMember = type ? type.GetMember(L"Configuration") : nullptr;
            if (!g_configurationMember) {
                return icon;
            }
        }
        auto configuration = QueryVerifiedInterface(
            g_configurationMember.GetValue(viewModel), g_iconConfigurationIid,
            g_iconConfigurationVftable);
        if (!configuration) {
            return icon;
        }
        wf::IInspectable dataModel{nullptr};
        winrt::attach_abi(dataModel, CallAbiGetter(configuration.get(),
                                                   g_iconConfiguration_get_DataModel));
        auto dataModelInterface = QueryVerifiedInterface(
            dataModel, g_iconsDataModelIid, g_iconsDataModelVftable);
        if (!dataModelInterface) {
            return icon;
        }
        wf::IInspectable udkIcon{nullptr};
        winrt::attach_abi(udkIcon, CallAbiGetter(dataModelInterface.get(),
                                                 g_iconsDataModel_get_UDKObject));
        if (!udkIcon) {
            return icon;
        }
        // A public interface: no vtable check needed.
        winrt::com_ptr<IUnknown> icon6;
        ((IUnknown*)winrt::get_abi(udkIcon))
            ->QueryInterface(IID_INotificationAreaIcon6, icon6.put_void());
        if (!icon6) {
            return icon;
        }
        void* getter =
            (*(void***)icon6.get())[kNotificationAreaIcon6_get_AppFriendlyName];
        winrt::hstring name;
        g_capturedIcon = nullptr;
        g_captureThreadId = GetCurrentThreadId();
        void* nameAbi = CallAbiGetter(icon6.get(), getter);
        g_captureThreadId = 0;
        winrt::attach_abi(name, nameAbi);
        icon.appName = NormalizeSpaces(std::wstring(name));
        if (g_capturedIcon && NotificationAreaIcon2_Identity) {
            ReadIconPath(g_capturedIcon, icon);
        }
    } catch (...) {
        Wh_Log(L"Reading an icon's identity failed");
    }
    return icon;
}

////////////////////////////////////////////////////////////////////////////////
// Flyout filter. The flyout's grid shows a copy of its item list without the
// hidden icons, so it closes the gaps. Touched only on the XAML thread.

using ItemVector = wfc::IObservableVector<wf::IInspectable>;

struct Filter {
    winrt::weak_ref<Controls::ItemsControl> itemsControl;
    ItemVector original{nullptr};
    ItemVector filtered{nullptr};
    wf::IInspectable originalLocal{nullptr};  // local value or binding
    winrt::event_token vectorChangedToken{};
    int64_t sourceChangedToken = 0;
    bool settingSource = false;
    bool minSizeSet = false;
    // Identity per item. Labels come from the item's view, so they're kept
    // for hidden items, which have none.
    std::vector<std::pair<wf::IInspectable, IconIdentity>> icons;
};

// Holds XAML objects: released by DetachFilter on the XAML thread, never by
// the automatic destructor at process exit.
[[clang::no_destroy]] std::optional<Filter> g_filter;

IconIdentity const* CachedIcon(wf::IInspectable const& item) {
    for (auto& [cached, icon] : g_filter->icons) {
        if (cached == item) {
            return &icon;
        }
    }
    return nullptr;
}

void RefreshIcons() {
    auto ic = g_filter->itemsControl.get();
    if (!ic) {
        return;
    }
    std::vector<std::pair<wf::IInspectable, IconIdentity>> next;
    std::vector<IconIdentity> current;
    for (auto const& item : g_filter->original) {
        IconIdentity icon = ReadIconIdentity(item);
        // The labels only matter for icons matched by name.
        bool needsLabels = icon.path.empty() || g_adoptGuesses;
        if (auto container = needsLabels ? ic.ContainerFromItem(item) : nullptr) {
            ForEachIconView(container, [&icon](FrameworkElement const& view) {
                icon.labels = IconLabels(view);
            });
        }
        if (icon.labels.empty()) {
            if (auto cached = CachedIcon(item)) {
                icon.labels = cached->labels;
            }
        }
        if (!icon.empty()) {
            current.push_back(icon);
        }
        next.emplace_back(item, std::move(icon));
    }
    g_filter->icons = std::move(next);

    ExclusiveLock lock(g_lock);
    g_currentIcons = std::move(current);
}

// Makes the list equal to desired touching only the items that differ, so the
// icons that stay aren't built again (which makes them all blink).
void SyncItems(ItemVector const& list, std::vector<wf::IInspectable> const& desired) {
    if (!list.Size() || desired.empty()) {
        if (list.Size() != desired.size()) {
            list.ReplaceAll(desired);
        }
        return;
    }
    for (uint32_t i = list.Size(); i-- > 0;) {
        if (std::find(desired.begin(), desired.end(), list.GetAt(i)) ==
            desired.end()) {
            list.RemoveAt(i);
        }
    }
    for (uint32_t i = 0; i < desired.size(); i++) {
        if (i < list.Size() && list.GetAt(i) == desired[i]) {
            continue;
        }
        if (uint32_t from; list.IndexOf(desired[i], from)) {
            list.RemoveAt(from);
        }
        list.InsertAt(i, desired[i]);
    }
}

// With every icon hidden, the flyout would shrink to nothing, leaving no spot
// to right-click to bring them back.
void KeepClickable(Controls::ItemsControl const& ic, bool isEmpty) {
    if (g_filter->minSizeSet == isEmpty) {
        return;
    }
    g_filter->minSizeSet = isEmpty;
    if (isEmpty) {
        ic.MinWidth(40);
        ic.MinHeight(40);
    } else {
        ic.ClearValue(FrameworkElement::MinWidthProperty());
        ic.ClearValue(FrameworkElement::MinHeightProperty());
    }
}

void RebuildFilter() {
    std::vector<wf::IInspectable> desired;
    for (auto const& item : g_filter->original) {
        auto icon = CachedIcon(item);
        if (!icon || icon->empty() || !ShouldHideIcon(*icon)) {
            desired.push_back(item);
        }
    }

    auto filtered = g_filter->filtered;
    SyncItems(filtered, desired);

    auto ic = g_filter->itemsControl.get();
    if (ic) {
        KeepClickable(ic, desired.empty() && g_filter->original.Size() > 0);
    }
    if (ic && ic.ItemsSource() != filtered) {
        g_filter->settingSource = true;
        ic.ItemsSource(filtered);
        g_filter->settingSource = false;
    }
}

void Refilter() {
    if (!g_filter || g_unloading) {
        return;
    }
    try {
        RefreshIcons();
        RebuildFilter();
    } catch (...) {
        Wh_Log(L"Refilter failed");
    }
}

void UnhookOriginal() {
    if (g_filter->original && g_filter->vectorChangedToken) {
        g_filter->original.VectorChanged(g_filter->vectorChangedToken);
        g_filter->vectorChangedToken = {};
    }
}

bool TakeOriginal(Controls::ItemsControl const& ic) {
    auto original = ic.ItemsSource().try_as<ItemVector>();
    if (!original) {
        Wh_Log(L"Unexpected flyout item list");
        return false;
    }
    UnhookOriginal();
    g_filter->original = original;
    g_filter->originalLocal =
        ic.ReadLocalValue(Controls::ItemsControl::ItemsSourceProperty());
    g_filter->vectorChangedToken = original.VectorChanged(
        [](auto const&, auto const&) { Refilter(); });
    return true;
}

void DetachFilter();

void EnsureFilter(UIElement const& overflow) {
    auto ic = FindItemsControl(overflow);
    if (!ic || (g_filter && g_filter->itemsControl.get() == ic)) {
        return;
    }
    DetachFilter();
    g_filter.emplace();
    g_filter->itemsControl = winrt::make_weak(ic);
    if (!TakeOriginal(ic)) {
        g_filter.reset();
        return;
    }
    g_filter->filtered =
        winrt::single_threaded_observable_vector<wf::IInspectable>();
    g_filter->sourceChangedToken = ic.RegisterPropertyChangedCallback(
        Controls::ItemsControl::ItemsSourceProperty(),
        [](DependencyObject const& sender, DependencyProperty const&) {
            if (g_unloading || !g_filter || g_filter->settingSource) {
                return;
            }
            // Windows replaced the list: filter the new one.
            auto ic = sender.as<Controls::ItemsControl>();
            if (ic.ItemsSource() != g_filter->filtered && TakeOriginal(ic)) {
                Refilter();
            }
        });
}

void DetachFilter() {
    if (!g_filter) {
        return;
    }
    try {
        UnhookOriginal();
        if (auto ic = g_filter->itemsControl.get()) {
            KeepClickable(ic, false);
            auto property = Controls::ItemsControl::ItemsSourceProperty();
            ic.UnregisterPropertyChangedCallback(property,
                                                 g_filter->sourceChangedToken);
            auto local = g_filter->originalLocal;
            if (auto binding = local.try_as<Data::BindingExpression>()) {
                ic.SetBinding(property, binding.ParentBinding());
            } else if (local && local != DependencyProperty::UnsetValue()) {
                ic.SetValue(property, local);
            } else {
                ic.ItemsSource(g_filter->original);
            }
        }
    } catch (...) {
        Wh_Log(L"Restoring the flyout failed");
    }
    g_filter.reset();
}

////////////////////////////////////////////////////////////////////////////////
// XAML thread

std::atomic<DWORD> g_xamlThreadId;

SRWLOCK g_runLock = SRWLOCK_INIT;

// Runs proc on the XAML thread and waits for it. One call at a time: every
// installed hook would run every call's proc.
bool RunOnXamlThread(std::function<void()> proc) {
    static const UINT message =
        RegisterWindowMessage(L"Windhawk_RunOnThread_" WH_MOD_ID);
    DWORD threadId = g_xamlThreadId;
    if (!threadId) {
        return false;
    }
    if (threadId == GetCurrentThreadId()) {
        proc();
        return true;
    }

    HWND target = nullptr;
    EnumThreadWindows(
        threadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            *(HWND*)lParam = hWnd;
            return FALSE;
        },
        (LPARAM)&target);
    if (!target) {
        return false;
    }

    ExclusiveLock lock(g_runLock);
    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                auto cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == message) {
                    try {
                        (*(std::function<void()>*)cwp->lParam)();
                    } catch (...) {
                        Wh_Log(L"XAML thread call failed");
                    }
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }
    SendMessage(target, message, 0, (LPARAM)&proc);
    UnhookWindowsHookEx(hook);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Window: layout and drawing (window thread only)

constexpr UINT WM_APP_SHOWAT = WM_APP + 1;
constexpr UINT_PTR IDT_WATCH = 1;   // flyout closed, clicks outside
constexpr UINT_PTR IDT_KNOBS = 2;   // toggle animation
constexpr UINT_PTR IDT_OPEN = 3;    // opening animation
constexpr UINT_PTR IDT_CLOSE = 4;   // closing animation

// Layout in DIPs.
constexpr float kWidth = 320;
constexpr float kPad = 16;
constexpr float kListTop = 64;
constexpr float kRowH = 40;
constexpr float kRowGap = 2;
constexpr float kHeaderH = 28;
constexpr float kSectionGap = 16;
constexpr float kTile = 28;
constexpr float kIcon = 18;
constexpr float kToggleW = 36;
constexpr float kToggleH = 18;
constexpr float kBottomPad = 10;
constexpr float kMaxViewH = 9 * (kRowH + kRowGap);
constexpr float kScrollZone = 14;  // scrollbar hit area from the right edge
constexpr float kNameX = kPad + kTile + 10;
constexpr float kNameRight = kWidth - kPad - kToggleW - 10;
constexpr DWORD kOpenMs = 180;
constexpr float kOpenRise = 14;
constexpr DWORD kCloseMs = 120;
constexpr float kCloseDrop = 6;

// Window text in the Windows display language, English when it isn't listed.
struct Strings {
    PCWSTR title, subtitle, running, others, all;
};

Strings const& Text() {
    static const Strings en{L"Tray icons",
                            L"Turn off to hide from the hidden icons menu",
                            L"Running", L"Other apps", L"All apps"};
    static const Strings es{L"Iconos de la bandeja",
                            L"Desactiva para ocultar en el menú de iconos ocultos",
                            L"En ejecución", L"Otras aplicaciones",
                            L"Todas las aplicaciones"};
    static const Strings pt{L"Ícones da bandeja",
                            L"Desative para ocultar no menu de ícones ocultos",
                            L"Em execução", L"Outros apps", L"Todos os apps"};
    static const Strings fr{L"Icônes de la zone de notification",
                            L"Désactivez pour masquer dans le menu des icônes cachées",
                            L"En cours d’exécution", L"Autres applications",
                            L"Toutes les applications"};
    static const Strings de{L"Infobereichssymbole",
                            L"Ausschalten, um im Menü der ausgeblendeten Symbole "
                            L"auszublenden",
                            L"Wird ausgeführt", L"Andere Apps", L"Alle Apps"};
    static const Strings it{L"Icone dell’area di notifica",
                            L"Disattiva per nascondere nel menu delle icone nascoste",
                            L"In esecuzione", L"Altre app", L"Tutte le app"};
    static const Strings nl{L"Systeemvakpictogrammen",
                            L"Uitschakelen om te verbergen in het menu met verborgen "
                            L"pictogrammen",
                            L"Actief", L"Andere apps", L"Alle apps"};
    static const Strings pl{L"Ikony zasobnika",
                            L"Wyłącz, aby ukryć w menu ukrytych ikon",
                            L"Uruchomione", L"Inne aplikacje",
                            L"Wszystkie aplikacje"};
    static const Strings ru{L"Значки области уведомлений",
                            L"Отключите, чтобы скрыть в меню скрытых значков",
                            L"Запущенные", L"Другие приложения", L"Все приложения"};
    static const Strings uk{L"Значки області сповіщень",
                            L"Вимкніть, щоб приховати в меню прихованих значків",
                            L"Запущені", L"Інші програми", L"Усі програми"};
    static const Strings tr{L"Bildirim alanı simgeleri",
                            L"Gizli simgeler menüsünde gizlemek için kapatın",
                            L"Çalışıyor", L"Diğer uygulamalar", L"Tüm uygulamalar"};
    static const Strings zhHans{L"托盘图标", L"关闭后将在隐藏图标菜单中隐藏",
                                L"正在运行", L"其他应用", L"所有应用"};
    static const Strings zhHant{L"系統匣圖示", L"關閉後會從隱藏圖示選單中隱藏",
                                L"執行中", L"其他應用程式", L"所有應用程式"};
    static const Strings ja{L"トレイ アイコン",
                            L"オフにすると隠れているアイコンのメニューに表示されません",
                            L"実行中", L"その他のアプリ", L"すべてのアプリ"};
    static const Strings ko{L"트레이 아이콘", L"끄면 숨겨진 아이콘 메뉴에서 숨겨집니다",
                            L"실행 중", L"기타 앱", L"모든 앱"};

    LANGID lang = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(lang)) {
        case LANG_SPANISH: return es;
        case LANG_PORTUGUESE: return pt;
        case LANG_FRENCH: return fr;
        case LANG_GERMAN: return de;
        case LANG_ITALIAN: return it;
        case LANG_DUTCH: return nl;
        case LANG_POLISH: return pl;
        case LANG_RUSSIAN: return ru;
        case LANG_UKRAINIAN: return uk;
        case LANG_TURKISH: return tr;
        case LANG_JAPANESE: return ja;
        case LANG_KOREAN: return ko;
        case LANG_CHINESE: {
            WORD sub = SUBLANGID(lang);
            return sub == SUBLANG_CHINESE_TRADITIONAL ||
                           sub == SUBLANG_CHINESE_HONGKONG ||
                           sub == SUBLANG_CHINESE_MACAU
                       ? zhHant
                       : zhHans;
        }
        default: return en;
    }
}

struct Row {
    TrayApp app;
    std::unique_ptr<Gdiplus::Bitmap> icon;
    float knob = 0;  // 0 = off (hidden), 1 = on (shown), animated
    bool truncated = false;
};

struct LayoutItem {
    int row;  // -1 for a section header
    PCWSTR text;
    float y;
    float h;
};

struct WindowState {
    std::vector<Row> rows;
    std::vector<LayoutItem> layout;
    float contentH = 0;
    float scroll = 0;
    float scale = 1;
    int hoverRow = -1;
    bool trackingMouse = false;
    bool sbHover = false;
    bool sbDrag = false;
    float dragStartY = 0;
    float dragStartScroll = 0;
    HWND tooltip = nullptr;
    int tooltipRow = -1;
    HWND flyout = nullptr;  // the flyout the list was opened from
    RECT flyoutRect{};      // where it was when the list was last placed
    float maxViewH = kMaxViewH;
    int rise = 1;  // the way it opens: 1 upwards, -1 downwards
    int finalX = 0;
    int finalY = 0;
    ULONGLONG openStart = 0;
    ULONGLONG closeStart = 0;
    bool closing = false;
    bool buttonsDown = false;
    HKEY historyKey = nullptr;     // watched for changes, so the list is
    HANDLE historyEvent = nullptr;  // read again only when Windows edits it
};

WindowState g_w;
HANDLE g_windowThread;
DWORD g_windowThreadId;
std::atomic<HWND> g_hWnd;
std::atomic<ULONGLONG> g_dismissedAt;  // when a click elsewhere closed the list

float ViewHeight() {
    return std::min(g_w.contentH, g_w.maxViewH);
}

float MaxScroll() {
    return std::max(0.0f, g_w.contentH - ViewHeight());
}

int Px(float v) {
    return (int)(v * g_w.scale + 0.5f);
}

std::unique_ptr<Gdiplus::Bitmap> DecodePng(std::vector<BYTE> const& data) {
    IStream* stream =
        data.empty() ? nullptr : SHCreateMemStream(data.data(), (UINT)data.size());
    if (!stream) {
        return nullptr;
    }
    std::unique_ptr<Gdiplus::Bitmap> result;
    {
        Gdiplus::Bitmap decoded(stream);
        if (decoded.GetLastStatus() == Gdiplus::Ok) {
            // Copy, so the bitmap doesn't depend on the stream.
            result = std::make_unique<Gdiplus::Bitmap>(
                decoded.GetWidth(), decoded.GetHeight(), PixelFormat32bppPARGB);
            Gdiplus::Graphics(result.get())
                .DrawImage(&decoded, 0, 0, decoded.GetWidth(),
                           decoded.GetHeight());
        }
    }
    stream->Release();
    return result;
}

// Nearly invisible: no pixel more than faintly opaque.
bool IsBlank(Gdiplus::Bitmap* bitmap) {
    if (!bitmap) {
        return true;
    }
    Gdiplus::BitmapData data;
    Gdiplus::Rect rect(0, 0, bitmap->GetWidth(), bitmap->GetHeight());
    if (bitmap->LockBits(&rect, Gdiplus::ImageLockModeRead,
                         PixelFormat32bppARGB, &data) != Gdiplus::Ok) {
        return false;
    }
    bool blank = true;
    for (UINT y = 0; blank && y < data.Height; y++) {
        auto line = (DWORD*)((BYTE*)data.Scan0 + y * data.Stride);
        for (UINT x = 0; blank && x < data.Width; x++) {
            blank = (line[x] >> 24) < 40;
        }
    }
    bitmap->UnlockBits(&data);
    return blank;
}

// The executable's own icon, large enough to scale down sharply.
std::unique_ptr<Gdiplus::Bitmap> ExeIcon(std::wstring const& path) {
    constexpr int size = 64;
    HICON icon = nullptr;
    if (FAILED(SHDefExtractIcon(path.c_str(), 0, 0, &icon, nullptr, size)) ||
        !icon) {
        return nullptr;
    }
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB};
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    std::unique_ptr<Gdiplus::Bitmap> result;
    if (dib) {
        HGDIOBJ old = SelectObject(dc, dib);
        DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);
        GdiFlush();
        Gdiplus::Bitmap wrapped(size, size, size * 4, PixelFormat32bppPARGB,
                                (BYTE*)bits);
        result = std::make_unique<Gdiplus::Bitmap>(size, size,
                                                   PixelFormat32bppPARGB);
        Gdiplus::Graphics(result.get()).DrawImage(&wrapped, 0, 0, size, size);
        SelectObject(dc, old);
        DeleteObject(dib);
    }
    DeleteDC(dc);
    // Icons without an alpha channel draw as fully transparent above: let
    // GDI+ apply their mask instead.
    if (IsBlank(result.get())) {
        result.reset(Gdiplus::Bitmap::FromHICON(icon));
    }
    DestroyIcon(icon);
    return result;
}

// Whether the tray history changed since the last read (or was never read).
bool HistoryChanged() {
    bool changed = g_w.rows.empty() || !g_w.historyKey ||
                   WaitForSingleObject(g_w.historyEvent, 0) == WAIT_OBJECT_0;
    if (!changed) {
        return false;
    }
    if (!g_w.historyEvent) {
        g_w.historyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    }
    if (!g_w.historyKey) {
        RegOpenKeyEx(HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings", 0,
                     KEY_NOTIFY, &g_w.historyKey);
    }
    ResetEvent(g_w.historyEvent);
    if (g_w.historyKey && g_w.historyEvent) {
        RegNotifyChangeKeyValue(g_w.historyKey, TRUE,
                                REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET,
                                g_w.historyEvent, TRUE);
    }
    return true;
}

void ReloadRows() {
    auto apps = ScanTrayApps(true);
    UpdateApps(apps);
    g_w.rows.clear();
    g_w.rows.resize(apps.size());
    for (size_t i = 0; i < apps.size(); i++) {
        auto& row = g_w.rows[i];
        // The executable's icon is sharper than the small snapshot Windows
        // keeps of the tray icon, which is the fallback.
        if (!apps[i].hosted) {
            row.icon = ExeIcon(apps[i].path);
        }
        if (IsBlank(row.icon.get())) {
            row.icon = DecodePng(apps[i].png);
        }
        apps[i].png = {};
        row.app = std::move(apps[i]);
    }
}

// Puts apps with an icon in the flyout first, each group by name, and
// returns how many there are.
int SortRows() {
    std::vector<std::wstring> open;
    {
        SharedLock lock(g_lock);
        for (auto& icon : g_currentIcons) {
            open.push_back(AppForIconLocked(icon));
        }
    }
    auto isOpen = [&open](Row const& row) {
        return std::find(open.begin(), open.end(), row.app.key) != open.end();
    };
    auto& rows = g_w.rows;
    auto mid = std::stable_partition(rows.begin(), rows.end(), isOpen);
    auto byName = [](Row const& a, Row const& b) {
        return _wcsicmp(a.app.name.c_str(), b.app.name.c_str()) < 0;
    };
    std::sort(rows.begin(), mid, byName);
    std::sort(mid, rows.end(), byName);
    return (int)(mid - rows.begin());
}

void BuildLayout(int openCount) {
    g_w.layout.clear();
    float y = 0;
    auto addSection = [&](PCWSTR title, int from, int to) {
        if (from >= to) {
            return;
        }
        if (y > 0) {
            y += kSectionGap;
        }
        g_w.layout.push_back({-1, title, y, kHeaderH});
        y += kHeaderH;
        for (int i = from; i < to; i++) {
            g_w.layout.push_back({i, nullptr, y, kRowH});
            y += kRowH + kRowGap;
        }
    };
    addSection(Text().running, 0, openCount);
    addSection(openCount > 0 ? Text().others : Text().all, openCount,
               (int)g_w.rows.size());
    g_w.contentH = std::max(0.0f, y - kRowGap);
}

void LoadRows() {
    // Scanning the history and extracting icons is slow: keep the rows until
    // Windows changes the history.
    if (HistoryChanged()) {
        ReloadRows();
    }
    int openCount = SortRows();
    for (auto& row : g_w.rows) {
        row.knob = IsHidden(row.app.key) ? 0.0f : 1.0f;
        row.truncated = false;
    }
    BuildLayout(openCount);
}

int RowAt(int x, int y) {
    float fy = y / g_w.scale - kListTop;
    if (fy < 0 || fy > ViewHeight()) {
        return -1;
    }
    float contentY = fy + g_w.scroll;
    for (auto& item : g_w.layout) {
        if (item.row >= 0 && contentY >= item.y && contentY < item.y + item.h) {
            return item.row;
        }
    }
    return -1;
}

float RowTop(int row) {
    for (auto& item : g_w.layout) {
        if (item.row == row) {
            return kListTop + item.y - g_w.scroll;
        }
    }
    return 0;
}

struct Thumb {
    float trackTop, trackH, y, h;
};

Thumb GetThumb() {
    float viewH = ViewHeight();
    Thumb t;
    t.trackTop = kListTop + 4;
    t.trackH = viewH - 8;
    t.h = std::max(24.0f, t.trackH * viewH / std::max(1.0f, g_w.contentH));
    float maxScroll = MaxScroll();
    t.y = t.trackTop +
          (maxScroll > 0 ? (t.trackH - t.h) * (g_w.scroll / maxScroll) : 0);
    return t;
}

bool InScrollZone(int x, int y) {
    float fx = x / g_w.scale, fy = y / g_w.scale;
    return MaxScroll() > 0 && fx >= kWidth - kScrollZone && fy >= kListTop &&
           fy <= kListTop + ViewHeight();
}

bool IsDarkTheme() {
    DWORD value = 0, size = sizeof(value);
    return RegGetValue(
               HKEY_CURRENT_USER,
               L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
               L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
               &size) != ERROR_SUCCESS ||
           value == 0;
}

// The accent shade Windows uses for toggles: lighter in dark mode, darker in
// light mode (AccentPalette: light3, light2, light1, accent, dark1, ...).
Gdiplus::Color AccentColor(bool dark) {
    BYTE palette[32];
    DWORD size = sizeof(palette);
    if (RegGetValue(HKEY_CURRENT_USER,
                    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
                    L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette,
                    &size) == ERROR_SUCCESS &&
        size >= 32) {
        BYTE* c = palette + (dark ? 1 : 4) * 4;
        return Gdiplus::Color(255, c[0], c[1], c[2]);
    }
    return dark ? Gdiplus::Color(255, 0x4C, 0xC2, 0xFF)
                : Gdiplus::Color(255, 0x00, 0x5F, 0xB8);
}

struct Palette {
    Gdiplus::Color bg, text, muted, tile, hover, offStroke, offKnob, onKnob,
        accent;
};

Palette GetPalette() {
    bool dark = IsDarkTheme();
    auto c = [](DWORD rgb) {
        return Gdiplus::Color(255, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb));
    };
    if (dark) {
        return {c(RGB(0x2C, 0x2C, 0x2C)), c(RGB(0xFF, 0xFF, 0xFF)),
                c(RGB(0xA8, 0xA8, 0xA8)), c(RGB(0x3B, 0x3B, 0x3B)),
                c(RGB(0x34, 0x34, 0x34)), c(RGB(0x9A, 0x9A, 0x9A)),
                c(RGB(0xCF, 0xCF, 0xCF)), c(RGB(0x00, 0x00, 0x00)),
                AccentColor(true)};
    }
    return {c(RGB(0xF9, 0xF9, 0xF9)), c(RGB(0x1A, 0x1A, 0x1A)),
            c(RGB(0x5F, 0x5F, 0x5F)), c(RGB(0xEC, 0xEC, 0xEC)),
            c(RGB(0xF0, 0xF0, 0xF0)), c(RGB(0x86, 0x86, 0x86)),
            c(RGB(0x5C, 0x5C, 0x5C)), c(RGB(0xFF, 0xFF, 0xFF)),
            AccentColor(false)};
}

// Colors and fonts, made once per opening (the theme and DPI don't change
// while the list is open) rather than on every animation frame.
struct ListStyle {
    Palette palette;
    HFONT title = nullptr, subtitle = nullptr, row = nullptr, header = nullptr;
    bool ready = false;
};

ListStyle g_style;  // window thread only

void ReleaseStyle() {
    for (HFONT font : {g_style.title, g_style.subtitle, g_style.row, g_style.header}) {
        if (font) {
            DeleteObject(font);
        }
    }
    g_style = {};
}

void PrepareStyle() {
    ReleaseStyle();
    auto font = [](float size, int weight) {
        return CreateFont(-Px(size), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                          DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                          CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    };
    g_style.palette = GetPalette();
    g_style.title = font(14, FW_SEMIBOLD);
    g_style.subtitle = font(11.5f, FW_NORMAL);
    g_style.row = font(13, FW_NORMAL);
    g_style.header = font(11.5f, FW_SEMIBOLD);
    g_style.ready = true;
}

Gdiplus::Color WithAlpha(Gdiplus::Color c, float alpha) {
    return Gdiplus::Color((BYTE)(255 * alpha), c.GetR(), c.GetG(), c.GetB());
}

void AddRoundRect(Gdiplus::GraphicsPath& path, Gdiplus::RectF r, float radius) {
    float d = std::min({radius * 2, r.Width, r.Height});
    path.AddArc(r.X, r.Y, d, d, 180, 90);
    path.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    path.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    path.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    path.CloseFigure();
}

void FillRoundRect(Gdiplus::Graphics& g, Gdiplus::Color color,
                   Gdiplus::RectF r, float radius) {
    Gdiplus::GraphicsPath path;
    AddRoundRect(path, r, radius);
    Gdiplus::SolidBrush brush(color);
    g.FillPath(&brush, &path);
}

void DrawToggle(Gdiplus::Graphics& g, Palette const& p, float x, float y,
                float k) {
    float w = kToggleW, h = kToggleH;
    if (k > 0) {
        FillRoundRect(g, WithAlpha(p.accent, k), {x, y, w, h}, h / 2);
    }
    if (k < 1) {
        Gdiplus::GraphicsPath outline;
        AddRoundRect(outline, {x + 0.5f, y + 0.5f, w - 1, h - 1}, (h - 1) / 2);
        Gdiplus::Pen pen(WithAlpha(p.offStroke, 1 - k), 1);
        g.DrawPath(&pen, &outline);
    }
    auto mix = [k](BYTE a, BYTE b) { return (BYTE)(a + (b - a) * k); };
    Gdiplus::SolidBrush knob(Gdiplus::Color(
        255, mix(p.offKnob.GetR(), p.onKnob.GetR()),
        mix(p.offKnob.GetG(), p.onKnob.GetG()),
        mix(p.offKnob.GetB(), p.onKnob.GetB())));
    float d = 10 + 2 * k;
    g.FillEllipse(&knob, x + 4 + k * (w - 8 - d), y + (h - d) / 2, d, d);
}

void PaintShapes(HDC mem, Palette const& p) {
    Gdiplus::Graphics g(mem);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    g.Clear(p.bg);
    g.ScaleTransform(g_w.scale, g_w.scale);

    float viewH = ViewHeight();
    g.SetClip(Gdiplus::RectF(0, kListTop, kWidth, viewH));
    for (auto& item : g_w.layout) {
        float y = kListTop + item.y - g_w.scroll;
        if (item.row < 0 || y + kRowH < kListTop || y > kListTop + viewH) {
            continue;
        }
        auto& row = g_w.rows[item.row];
        if (item.row == g_w.hoverRow) {
            FillRoundRect(g, p.hover, {6, y, kWidth - 12, kRowH}, 6);
        }
        Gdiplus::RectF tile(kPad, y + (kRowH - kTile) / 2, kTile, kTile);
        FillRoundRect(g, p.tile, tile, 8);
        if (row.icon) {
            g.DrawImage(row.icon.get(),
                        Gdiplus::RectF(tile.X + (kTile - kIcon) / 2,
                                       tile.Y + (kTile - kIcon) / 2, kIcon,
                                       kIcon));
        }
        DrawToggle(g, p, kWidth - kPad - kToggleW, y + (kRowH - kToggleH) / 2,
                   row.knob);
    }
    g.ResetClip();

    // Scrollbar: thin at rest; wider, with a track, under the mouse. It sits
    // over the list's right margin and never moves the content.
    if (MaxScroll() > 0) {
        auto t = GetThumb();
        bool active = g_w.sbHover || g_w.sbDrag;
        float w = active ? 6 : 3;
        float x = kWidth - (active ? 9 : 6);
        if (active) {
            FillRoundRect(g, WithAlpha(p.muted, 0.14f),
                          {x, t.trackTop, w, t.trackH}, w / 2);
        }
        FillRoundRect(g,
                      WithAlpha(p.muted, g_w.sbDrag ? 0.9f : active ? 0.75f : 0.47f),
                      {x, t.y, w, t.h}, w / 2);
    }
}

// Text with GDI, for ClearType and proper ellipsis.
void PaintText(HDC mem, Palette const& p, int width) {
    auto ref = [](Gdiplus::Color c) { return RGB(c.GetR(), c.GetG(), c.GetB()); };
    HFONT titleFont = g_style.title, subFont = g_style.subtitle,
          rowFont = g_style.row, headerFont = g_style.header;
    HGDIOBJ oldFont = SelectObject(mem, titleFont);
    SetBkMode(mem, TRANSPARENT);
    constexpr UINT kLine = DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS;

    SetTextColor(mem, ref(p.text));
    RECT r{Px(kPad), Px(12), Px(kWidth - kPad), Px(32)};
    DrawText(mem, Text().title, -1, &r, kLine);
    SelectObject(mem, subFont);
    SetTextColor(mem, ref(p.muted));
    r = {Px(kPad), Px(36), Px(kWidth - kPad), Px(56)};
    DrawText(mem, Text().subtitle, -1, &r,
             kLine);

    float viewH = ViewHeight();
    HRGN clip = CreateRectRgn(0, Px(kListTop), width, Px(kListTop + viewH));
    SelectClipRgn(mem, clip);
    for (auto& item : g_w.layout) {
        float y = kListTop + item.y - g_w.scroll;
        if (y + item.h < kListTop || y > kListTop + viewH) {
            continue;
        }
        if (item.row < 0) {
            SelectObject(mem, headerFont);
            SetTextColor(mem, ref(p.muted));
            r = {Px(kPad), Px(y), Px(kWidth - kPad), Px(y + item.h - 4)};
            DrawText(mem, item.text, -1, &r, DT_SINGLELINE | DT_BOTTOM | DT_NOPREFIX);
            continue;
        }
        auto& row = g_w.rows[item.row];
        SelectObject(mem, rowFont);
        SetTextColor(mem, ref(p.text));
        r = {Px(kNameX), Px(y), Px(kNameRight), Px(y + item.h)};
        RECT measure = r;
        // Measure the whole name: with DT_END_ELLIPSIS, DT_CALCRECT returns
        // the cut width.
        DrawText(mem, row.app.name.c_str(), -1, &measure,
                 (kLine & ~DT_END_ELLIPSIS) | DT_CALCRECT);
        row.truncated = measure.right > r.right;
        DrawText(mem, row.app.name.c_str(), -1, &r, kLine | DT_VCENTER);
    }
    SelectClipRgn(mem, nullptr);
    DeleteObject(clip);

    SelectObject(mem, oldFont);
}

void Paint(HWND hWnd, HDC hdc) {
    RECT rc;
    GetClientRect(hWnd, &rc);
    if (!g_style.ready) {
        PrepareStyle();
    }
    Palette const& p = g_style.palette;

    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);
    PaintShapes(mem, p);
    PaintText(mem, p, rc.right);
    BitBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

////////////////////////////////////////////////////////////////////////////////
// Window: behavior

// The flyout's window, when it's open.
HWND FindFlyoutWindow() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid;
            WCHAR cls[64];
            if (GetWindowThreadProcessId(hWnd, &pid) &&
                pid == GetCurrentProcessId() && IsWindowVisible(hWnd) &&
                GetClassName(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0) {
                *(HWND*)lParam = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&found);
    return found;
}

// The flyout under a right-click in it, whatever its window class.
HWND FlyoutAt(POINT click) {
    HWND root = GetAncestor(WindowFromPoint(click), GA_ROOT);
    DWORD pid = 0;
    if (!root || GetWindowThreadProcessId(root, &pid) != g_xamlThreadId ||
        pid != GetCurrentProcessId()) {
        return nullptr;
    }
    WCHAR cls[64]{};
    GetClassName(root, cls, ARRAYSIZE(cls));
    // The click may be on the arrow, which is in the taskbar.
    bool isTaskbar = _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
                     _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0;
    return isTaskbar ? nullptr : root;
}

bool AnyMouseButtonDown() {
    return (GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) |
            GetAsyncKeyState(VK_MBUTTON)) &
           0x8000;
}

void ApplyWindowTheme(HWND hWnd) {
    BOOL dark = IsDarkTheme();
    DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark,
                          sizeof(dark));
    DWM_WINDOW_CORNER_PREFERENCE corner = DWMWCP_ROUND;
    DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner,
                          sizeof(corner));
    if (g_w.tooltip) {
        SetWindowTheme(g_w.tooltip, dark ? L"DarkMode_Explorer" : nullptr,
                       nullptr);
    }
}

void SetLayered(HWND hWnd, bool layered) {
    LONG_PTR ex = GetWindowLongPtr(hWnd, GWL_EXSTYLE);
    SetWindowLongPtr(hWnd, GWL_EXSTYLE,
                     layered ? ex | WS_EX_LAYERED : ex & ~WS_EX_LAYERED);
}

void HideNow(HWND hWnd) {
    for (UINT_PTR id : {IDT_WATCH, IDT_OPEN, IDT_CLOSE}) {
        KillTimer(hWnd, id);
    }
    g_w.closing = false;
    SendMessage(g_w.tooltip, TTM_ACTIVATE, FALSE, 0);
    ShowWindow(hWnd, SW_HIDE);
}

// Fades out and sinks a little: the opening, reversed and quicker.
void HideWindow(HWND hWnd) {
    if (!IsWindowVisible(hWnd) || g_w.closing) {
        return;
    }
    KillTimer(hWnd, IDT_WATCH);
    KillTimer(hWnd, IDT_OPEN);
    SendMessage(g_w.tooltip, TTM_ACTIVATE, FALSE, 0);
    RECT r;
    GetWindowRect(hWnd, &r);
    g_w.finalX = r.left;
    g_w.finalY = r.top;
    SetLayered(hWnd, true);
    SetLayeredWindowAttributes(hWnd, 0, 255, LWA_ALPHA);
    g_w.closing = true;
    g_w.closeStart = GetTickCount64();
    SetTimer(hWnd, IDT_CLOSE, 10, nullptr);
}

void StepCloseAnimation(HWND hWnd) {
    float t = std::min(1.0f, (GetTickCount64() - g_w.closeStart) / (float)kCloseMs);
    if (t >= 1) {
        HideNow(hWnd);
        return;
    }
    float e = t * t;  // ease in
    SetWindowPos(hWnd, nullptr, g_w.finalX,
                 g_w.finalY + g_w.rise * Px(kCloseDrop * e), 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    SetLayeredWindowAttributes(hWnd, 0, (BYTE)(255 * (1 - e)), LWA_ALPHA);
}

// Comes from the flyout's side and fades in, like the flyouts of the taskbar.
void StepOpenAnimation(HWND hWnd) {
    float t = std::min(1.0f, (GetTickCount64() - g_w.openStart) / (float)kOpenMs);
    float e = 1 - (1 - t) * (1 - t) * (1 - t);  // ease out
    SetWindowPos(hWnd, nullptr, g_w.finalX,
                 g_w.finalY + g_w.rise * Px(kOpenRise * (1 - e)), 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    if (t < 1) {
        SetLayeredWindowAttributes(hWnd, 0, (BYTE)(255 * e), LWA_ALPHA);
    } else {
        KillTimer(hWnd, IDT_OPEN);
        SetLayered(hWnd, false);  // rounded corners need a non-layered window
    }
}

int WindowHeight(float viewH) {
    return Px(kListTop + viewH + kBottomPad);
}

// Sets where the window goes: above the flyout or, when there's no room there
// (taskbar at the top), below it, aligned to its right edge. The list gets
// shorter to fit; when it wouldn't show even a few apps, it goes to the side.
void PlaceNextTo(RECT const& anchor, RECT const& work) {
    int gap = Px(8);
    int w = Px(kWidth);
    float full = std::min(g_w.contentH, kMaxViewH);
    int least = WindowHeight(std::min(full, 3 * (kRowH + kRowGap)));
    int above = anchor.top - gap - work.top;
    int below = work.bottom - gap - anchor.bottom;
    auto fit = [full](int room) {
        return std::min(full, room / g_w.scale - kListTop - kBottomPad - 1);
    };

    g_w.finalX = std::clamp((int)anchor.right - w, (int)work.left,
                            std::max((int)work.left, (int)work.right - w));
    g_w.rise = 1;
    if (WindowHeight(full) <= above || (above >= below && least <= above)) {
        g_w.maxViewH = WindowHeight(full) <= above ? full : fit(above);
        g_w.finalY = anchor.top - gap - WindowHeight(g_w.maxViewH);
    } else if (least <= below) {
        g_w.maxViewH = WindowHeight(full) <= below ? full : fit(below);
        g_w.finalY = anchor.bottom + gap;
        g_w.rise = -1;
    } else {
        g_w.maxViewH = std::max(kRowH, fit(work.bottom - work.top));
        int left = anchor.left - gap - w;
        g_w.finalX = left >= work.left ? left
                                       : std::min((int)anchor.right + gap,
                                                  (int)work.right - w);
        g_w.finalY = std::clamp(
            (int)anchor.top, (int)work.top,
            std::max((int)work.top,
                     (int)work.bottom - WindowHeight(g_w.maxViewH)));
    }
    g_w.scroll = std::clamp(g_w.scroll, 0.0f, MaxScroll());
}

// Next to the flyout, or to the click when the flyout wasn't found.
void PlaceWindow(POINT click) {
    RECT anchor{click.x - Px(8), click.y - Px(8), click.x + Px(8), click.y + Px(8)};
    if (g_w.flyout && GetWindowRect(g_w.flyout, &g_w.flyoutRect)) {
        anchor = g_w.flyoutRect;
    }
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfo(MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST), &mi);
    PlaceNextTo(anchor, mi.rcWork);
}

// The flyout grows when an icon comes back: moves the list out of its way.
void AvoidFlyout(HWND hWnd) {
    RECT flyout, window, common;
    if (!GetWindowRect(g_w.flyout, &flyout) || EqualRect(&flyout, &g_w.flyoutRect)) {
        return;
    }
    g_w.flyoutRect = flyout;
    GetWindowRect(hWnd, &window);
    if (IntersectRect(&common, &flyout, &window)) {
        PlaceWindow({flyout.left, flyout.top});
        SetWindowPos(hWnd, nullptr, g_w.finalX, g_w.finalY, Px(kWidth),
                     WindowHeight(ViewHeight()), SWP_NOZORDER | SWP_NOACTIVATE);
        InvalidateRect(hWnd, nullptr, FALSE);
    }
}

void ShowAt(HWND hWnd, POINT pt) {
    KillTimer(hWnd, IDT_CLOSE);
    g_w.closing = false;
    LoadRows();
    ApplyWindowTheme(hWnd);
    // The monitor the window goes to, not the one it was last on. The cursor
    // may be on another one when the flyout was opened by touch.
    g_w.flyout = FindFlyoutWindow();
    if (!g_w.flyout) {
        g_w.flyout = FlyoutAt(pt);
    }
    HMONITOR monitor = g_w.flyout
                           ? MonitorFromWindow(g_w.flyout, MONITOR_DEFAULTTONEAREST)
                           : MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    g_w.scale = dpiX / 96.0f;
    PrepareStyle();
    g_w.scroll = 0;
    g_w.hoverRow = -1;
    g_w.tooltipRow = -1;
    g_w.sbHover = g_w.sbDrag = false;
    SendMessage(g_w.tooltip, TTM_ACTIVATE, FALSE, 0);

    PlaceWindow(pt);

    // Never take focus: the flyout closes when it loses it.
    SetLayered(hWnd, true);
    SetLayeredWindowAttributes(hWnd, 0, 0, LWA_ALPHA);
    SetWindowPos(hWnd, HWND_TOPMOST, g_w.finalX,
                 g_w.finalY + g_w.rise * Px(kOpenRise), Px(kWidth),
                 WindowHeight(ViewHeight()), SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_w.openStart = GetTickCount64();
    SetTimer(hWnd, IDT_OPEN, 10, nullptr);
    g_w.buttonsDown = AnyMouseButtonDown();
    SetTimer(hWnd, IDT_WATCH, 30, nullptr);
}

void Watch(HWND hWnd) {
    bool down = AnyMouseButtonDown();
    bool pressed = down && !g_w.buttonsDown;
    g_w.buttonsDown = down;
    POINT pt;
    GetCursorPos(&pt);
    RECT r;
    GetWindowRect(hWnd, &r);
    // Without the flyout's window, only a click elsewhere closes the list.
    bool flyoutClosed = g_w.flyout && !IsWindowVisible(g_w.flyout);
    bool dismissed = pressed && !PtInRect(&r, pt);
    if (dismissed && !g_w.closing) {
        g_dismissedAt = GetTickCount64();
    }
    if (dismissed || flyoutClosed) {
        HideWindow(hWnd);
    } else if (g_w.flyout) {
        AvoidFlyout(hWnd);
    }
}

void UpdateTooltip(HWND hWnd) {
    int row = g_w.hoverRow;
    bool show = row >= 0 && g_w.rows[row].truncated;
    if (!show) {
        if (g_w.tooltipRow != -1) {
            SendMessage(g_w.tooltip, TTM_ACTIVATE, FALSE, 0);
            g_w.tooltipRow = -1;
        }
        return;
    }
    if (row == g_w.tooltipRow) {
        return;
    }
    TTTOOLINFO ti{sizeof(ti)};
    ti.hwnd = hWnd;
    ti.uId = 1;
    float y = RowTop(row);
    ti.rect = {Px(kNameX), Px(y), Px(kNameRight), Px(y + kRowH)};
    ti.lpszText = (LPWSTR)g_w.rows[row].app.name.c_str();
    SendMessage(g_w.tooltip, TTM_NEWTOOLRECT, 0, (LPARAM)&ti);
    SendMessage(g_w.tooltip, TTM_UPDATETIPTEXT, 0, (LPARAM)&ti);
    SendMessage(g_w.tooltip, TTM_ACTIVATE, TRUE, 0);
    g_w.tooltipRow = row;
}

void CreateTooltip(HWND hWnd) {
    g_w.tooltip = CreateWindowEx(WS_EX_TOPMOST, TOOLTIPS_CLASS, nullptr,
                                 WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 0, 0,
                                 0, 0, hWnd, nullptr, nullptr, nullptr);
    TTTOOLINFO ti{sizeof(ti)};
    ti.uFlags = TTF_SUBCLASS;
    ti.hwnd = hWnd;
    ti.uId = 1;
    ti.lpszText = (LPWSTR)L"";
    SendMessage(g_w.tooltip, TTM_ADDTOOL, 0, (LPARAM)&ti);
    SendMessage(g_w.tooltip, TTM_ACTIVATE, FALSE, 0);
}

void SetScroll(HWND hWnd, float scroll) {
    scroll = std::clamp(scroll, 0.0f, MaxScroll());
    if (scroll != g_w.scroll) {
        g_w.scroll = scroll;
        InvalidateRect(hWnd, nullptr, FALSE);
    }
}

void OnMouseMove(HWND hWnd, int x, int y) {
    if (!g_w.trackingMouse) {
        TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
        TrackMouseEvent(&tme);
        g_w.trackingMouse = true;
    }
    if (g_w.sbDrag) {
        auto t = GetThumb();
        float travel = std::max(1.0f, t.trackH - t.h);
        SetScroll(hWnd, g_w.dragStartScroll +
                            (y / g_w.scale - g_w.dragStartY) * MaxScroll() / travel);
        return;
    }
    bool sbHover = InScrollZone(x, y);
    int row = sbHover ? -1 : RowAt(x, y);
    if (row != g_w.hoverRow || sbHover != g_w.sbHover) {
        g_w.hoverRow = row;
        g_w.sbHover = sbHover;
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    UpdateTooltip(hWnd);
}

void OnLeftDown(HWND hWnd, int x, int y) {
    if (!InScrollZone(x, y)) {
        return;
    }
    auto t = GetThumb();
    float fy = y / g_w.scale;
    if (fy >= t.y && fy <= t.y + t.h) {
        g_w.sbDrag = true;
        g_w.dragStartY = fy;
        g_w.dragStartScroll = g_w.scroll;
        SetCapture(hWnd);
        InvalidateRect(hWnd, nullptr, FALSE);
    } else {
        float page = ViewHeight() * 0.9f;
        SetScroll(hWnd, g_w.scroll + (fy < t.y ? -page : page));
    }
}

void OnLeftUp(HWND hWnd, int x, int y) {
    if (g_w.sbDrag) {
        ReleaseCapture();  // ends the drag in WM_CAPTURECHANGED
        return;
    }
    int row = InScrollZone(x, y) ? -1 : RowAt(x, y);
    if (row < 0) {
        return;
    }
    auto& key = g_w.rows[row].app.key;
    SetHidden(key, !IsHidden(key));
    SetTimer(hWnd, IDT_KNOBS, 15, nullptr);
    RunOnXamlThread(Refilter);
}

void StepKnobs(HWND hWnd) {
    bool moving = false;
    for (auto& row : g_w.rows) {
        float target = IsHidden(row.app.key) ? 0.0f : 1.0f;
        if (row.knob != target) {
            row.knob = row.knob < target ? std::min(target, row.knob + 0.18f)
                                         : std::max(target, row.knob - 0.18f);
            moving = true;
        }
    }
    if (!moving) {
        KillTimer(hWnd, IDT_KNOBS);
    }
    InvalidateRect(hWnd, nullptr, FALSE);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            CreateTooltip(hWnd);
            return 0;
        case WM_APP_SHOWAT:
            ShowAt(hWnd, {(int)wParam, (int)lParam});
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            OnMouseMove(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;
        case WM_MOUSELEAVE:
            g_w.trackingMouse = false;
            if (g_w.hoverRow != -1 || g_w.sbHover) {
                g_w.hoverRow = -1;
                g_w.sbHover = false;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            UpdateTooltip(hWnd);
            return 0;
        case WM_LBUTTONDOWN:
            OnLeftDown(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;
        case WM_LBUTTONUP:
            OnLeftUp(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;
        case WM_CAPTURECHANGED:
            if (g_w.sbDrag) {
                g_w.sbDrag = false;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEWHEEL: {
            float step = 2 * (kRowH + kRowGap);
            SetScroll(hWnd, g_w.scroll -
                                GET_WHEEL_DELTA_WPARAM(wParam) / 120.0f * step);
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hWnd, &pt);
            OnMouseMove(hWnd, pt.x, pt.y);
            return 0;
        }
        case WM_TIMER:
            if (wParam == IDT_WATCH) {
                Watch(hWnd);
            } else if (wParam == IDT_KNOBS) {
                StepKnobs(hWnd);
            } else if (wParam == IDT_OPEN) {
                StepOpenAnimation(hWnd);
            } else if (wParam == IDT_CLOSE) {
                StepCloseAnimation(hWnd);
            }
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            Paint(hWnd, hdc);
            EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_CLOSE:
            if (g_unloading) {
                DestroyWindow(hWnd);
            } else {
                HideWindow(hWnd);
            }
            return 0;
        case WM_DESTROY:
            if (g_w.historyKey) {
                RegCloseKey(g_w.historyKey);
            }
            if (g_w.historyEvent) {
                CloseHandle(g_w.historyEvent);
            }
            ReleaseStyle();
            g_w = {};
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

DWORD WINAPI WindowThread(void* param) {
    POINT pt = *(POINT*)param;
    delete (POINT*)param;

    ComApartment com;

    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_WIN95_CLASSES};
    InitCommonControlsEx(&icc);
    Gdiplus::GdiplusStartupInput gdiplusInput;
    ULONG_PTR gdiplusToken = 0;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusInput, nullptr);

    WNDCLASS wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"Windhawk_" WH_MOD_ID;
    RegisterClass(&wc);

    HWND hWnd = CreateWindowEx(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                               wc.lpszClassName, L"Tray Icon Toggle", WS_POPUP, 0,
                               0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    if (hWnd) {
        g_hWnd = hWnd;
        // The mod may have started unloading before the window existed, when
        // nothing could close it yet.
        if (!g_unloading) {
            PostMessage(hWnd, WM_APP_SHOWAT, pt.x, pt.y);
            MSG msg;
            while (GetMessage(&msg, nullptr, 0, 0) > 0) {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        if (IsWindow(hWnd)) {
            DestroyWindow(hWnd);
        }
        g_hWnd = nullptr;
    }

    UnregisterClass(wc.lpszClassName, wc.hInstance);
    Gdiplus::GdiplusShutdown(gdiplusToken);
    return 0;
}

void OpenWindow() {
    POINT pt;
    GetCursorPos(&pt);
    if (HWND hWnd = g_hWnd) {
        PostMessage(hWnd, WM_APP_SHOWAT, pt.x, pt.y);
    } else if (!g_windowThread) {
        g_windowThread = CreateThread(nullptr, 0, WindowThread, new POINT(pt), 0,
                                      &g_windowThreadId);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Flyout hooks

std::vector<UINT_PTR> g_refilterTimers;  // XAML thread only

winrt::weak_ref<UIElement> g_flyoutRoot;
wf::IInspectable g_rightTappedHandler{nullptr};

// Right-click on the flyout's empty area opens the window.
void AttachFlyout(UIElement const& overflow) {
    g_xamlThreadId = GetCurrentThreadId();
    if (g_flyoutRoot.get() != overflow) {
        if (auto old = g_flyoutRoot.get()) {
            old.RemoveHandler(UIElement::RightTappedEvent(), g_rightTappedHandler);
        }
        g_rightTappedHandler = winrt::box_value(Input::RightTappedEventHandler(
            [](auto const&, Input::RightTappedRoutedEventArgs const& e) {
                auto source = e.OriginalSource().try_as<DependencyObject>();
                if (!g_unloading && source && !HasIconViewAncestor(source)) {
                    e.Handled(true);
                    OpenWindow();
                }
            }));
        overflow.AddHandler(UIElement::RightTappedEvent(), g_rightTappedHandler,
                            true);
        g_flyoutRoot = winrt::make_weak(overflow);
    }
    EnsureFilter(overflow);
}

void KillRefilterTimers() {
    for (UINT_PTR id : g_refilterTimers) {
        KillTimer(nullptr, id);
    }
    g_refilterTimers.clear();
}

void DetachFlyout() {
    KillRefilterTimers();
    DetachFilter();
    if (auto root = g_flyoutRoot.get()) {
        root.RemoveHandler(UIElement::RightTappedEvent(), g_rightTappedHandler);
    }
    g_flyoutRoot = nullptr;
    g_rightTappedHandler = nullptr;
    g_configurationMember = nullptr;
}

std::atomic<bool> g_inShow;

void CALLBACK RefilterTimerProc(HWND, UINT, UINT_PTR id, DWORD) {
    KillTimer(nullptr, id);
    std::erase(g_refilterTimers, id);
    Refilter();
    // At the last check every icon has its labels.
    if (g_refilterTimers.empty() && g_adoptGuesses && g_filter && !g_unloading) {
        AdoptGuessedIcons();
        Refilter();
    }
}

// While Show positions the flyout, it measures the overflow control: filter
// right before that, so the flyout opens at the right size.
using NotificationAreaOverflow_Measure_t =
    void(WINAPI*)(void* pThis, wf::Size const* availableSize);
NotificationAreaOverflow_Measure_t NotificationAreaOverflow_Measure_Original;
void WINAPI NotificationAreaOverflow_Measure_Hook(void* pThis,
                                                  wf::Size const* availableSize) {
    if (g_inShow && !g_unloading) {
        try {
            if (auto overflow = reinterpret_cast<wf::IInspectable const*>(pThis)
                                    ->try_as<UIElement>()) {
                AttachFlyout(overflow);
                Refilter();
            }
        } catch (...) {
            Wh_Log(L"Attaching to the flyout failed");
        }
    }
    NotificationAreaOverflow_Measure_Original(pThis, availableSize);
}

// Set while a right-click on the arrow opens the flyout. XAML thread only.
bool g_openListOnShow;

using OverflowXamlIslandManager_Show_t = void(WINAPI*)(void* pThis,
                                                       POINT pt,
                                                       int inputDeviceKind);
OverflowXamlIslandManager_Show_t OverflowXamlIslandManager_Show_Original;
void WINAPI OverflowXamlIslandManager_Show_Hook(void* pThis,
                                                POINT pt,
                                                int inputDeviceKind) {
    // Known before the timers below, so unloading can always reach them.
    g_xamlThreadId = GetCurrentThreadId();
    g_inShow = true;
    OverflowXamlIslandManager_Show_Original(pThis, pt, inputDeviceKind);
    g_inShow = false;
    // The first time, Windows only starts loading the flyout here and calls
    // this again once it can be shown.
    if (g_openListOnShow && !g_unloading && FindFlyoutWindow()) {
        g_openListOnShow = false;
        OpenWindow();
    }
    if (!g_unloading) {
        // New icons get their labels only once laid out: check again then.
        for (UINT ms : {60u, 400u}) {
            if (UINT_PTR id = SetTimer(nullptr, 0, ms, RefilterTimerProc)) {
                g_refilterTimers.push_back(id);
            }
        }
    }
}

// Whether the list is open, or was until the press of the current click.
bool WasListOpen() {
    HWND hWnd = g_hWnd;
    return (hWnd && IsWindowVisible(hWnd)) || GetTickCount64() - g_dismissedAt < 500;
}

void* g_iconClickedEventArgsVftable;
using IconClickedEventArgs_get_IsSecondaryAction_t = HRESULT(WINAPI*)(void* pThis,
                                                                     bool* value);
IconClickedEventArgs_get_IsSecondaryAction_t
    IconClickedEventArgs_get_IsSecondaryAction;
using IconClickedEventArgs_put_IsSecondaryAction_t = HRESULT(WINAPI*)(void* pThis,
                                                                     bool value);
IconClickedEventArgs_put_IsSecondaryAction_t
    IconClickedEventArgs_put_IsSecondaryAction;

// Any click on the arrow. Windows ignores the right button: pass it on as the
// left one, which opens the flyout, and open the list along with it. With both
// already open, it closes them, as the left button does.
using ChevronDataModel_OnIconClicked_t = HRESULT(WINAPI*)(void* pThis, void* args);
ChevronDataModel_OnIconClicked_t ChevronDataModel_OnIconClicked_Original;
HRESULT WINAPI ChevronDataModel_OnIconClicked_Hook(void* pThis, void* args) {
    g_openListOnShow = false;
    bool secondary = false;
    // The getter and setter are only safe on the implementation they're from.
    if (g_unloading || !args || !g_iconClickedEventArgsVftable ||
        *(void**)args != g_iconClickedEventArgsVftable ||
        !IconClickedEventArgs_get_IsSecondaryAction ||
        !IconClickedEventArgs_put_IsSecondaryAction ||
        FAILED(IconClickedEventArgs_get_IsSecondaryAction(args, &secondary)) ||
        !secondary) {
        return ChevronDataModel_OnIconClicked_Original(pThis, args);
    }

    HWND flyout = FindFlyoutWindow();
    bool flyoutOpen = flyout != nullptr;
    bool listOpen = WasListOpen();
    Wh_Log(L"Right-click on the arrow: flyout=%d list=%d", flyoutOpen, listOpen);
    if (flyoutOpen && !listOpen) {
        // This click took the focus from the flyout, which would soon close.
        SetForegroundWindow(flyout);
        OpenWindow();
        return S_OK;
    }
    if (!flyoutOpen && listOpen) {
        return S_OK;  // the press of this click has just closed both
    }
    g_openListOnShow = !flyoutOpen;
    IconClickedEventArgs_put_IsSecondaryAction(args, false);
    HRESULT hr = ChevronDataModel_OnIconClicked_Original(pThis, args);
    IconClickedEventArgs_put_IsSecondaryAction(args, true);
    return hr;
}

////////////////////////////////////////////////////////////////////////////////
// Module loading

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE module) {
    HRSRC res = FindResource(module, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    HGLOBAL global = res ? LoadResource(module, res) : nullptr;
    void* data = global ? LockResource(global) : nullptr;
    void* info = nullptr;
    UINT len = 0;
    if (!data || !VerQueryValue(data, L"\\", &info, &len) || !len) {
        return nullptr;
    }
    return (VS_FIXEDFILEINFO*)info;
}

HMODULE GetSystemTrayModule() {
    if (HMODULE module = GetModuleHandle(L"SystemTray.dll")) {
        return module;
    }
    // Before Taskbar.View.dll 2604, the tray lived there.
    if (HMODULE module = GetModuleHandle(L"Taskbar.View.dll")) {
        auto info = GetModuleVersionInfo(module);
        WORD major = info ? HIWORD(info->dwFileVersionMS) : 0;
        if (major && major < 2604) {
            return module;
        }
    }
    return GetModuleHandle(L"ExplorerExtensions.dll");
}

std::atomic<bool> g_systemTrayHooked;

bool HookSystemTray(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: void __cdecl winrt::SystemTray::OverflowXamlIslandManager::Show(struct tagPOINT,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind))"},
            &OverflowXamlIslandManager_Show_Original,
            OverflowXamlIslandManager_Show_Hook,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IUIElement<struct winrt::SystemTray::NotificationAreaOverflow>::Measure(struct winrt::Windows::Foundation::Size const &)const )"},
            &NotificationAreaOverflow_Measure_Original,
            NotificationAreaOverflow_Measure_Hook,
        },
        // Optional: without them, only the flyout's empty area opens the list.
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::ChevronSystemTrayIconDataModel2,struct winrt::SystemTray::IIconDataModel>::OnIconClicked(void *))",
             LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::ChevronSystemTrayIconDataModel,struct winrt::SystemTray::IIconDataModel>::OnIconClicked(void *))"},
            &ChevronDataModel_OnIconClicked_Original,
            ChevronDataModel_OnIconClicked_Hook,
            true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::SystemTray::implementation::IconClickedEventArgs,struct winrt::SystemTray::IIconClickedEventArgs>::`vftable')"},
            &g_iconClickedEventArgsVftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::IconClickedEventArgs,struct winrt::SystemTray::IIconClickedEventArgs>::get_IsSecondaryAction(bool *))"},
            &IconClickedEventArgs_get_IsSecondaryAction,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::IconClickedEventArgs,struct winrt::SystemTray::IIconClickedEventArgs>::put_IsSecondaryAction(bool))"},
            &IconClickedEventArgs_put_IsSecondaryAction,
            nullptr,
            true,
        },
        // Optional: without them, icons are matched by their tooltip only.
        {
            {LR"(struct guid::guid const winrt::impl::guid_v<struct winrt::SystemTray::IIconConfiguration>)"},
            &g_iconConfigurationIid,
            nullptr,
            true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::SystemTray::implementation::IconConfiguration,struct winrt::SystemTray::IIconConfiguration>::`vftable')"},
            &g_iconConfigurationVftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::IconConfiguration,struct winrt::SystemTray::IIconConfiguration>::get_DataModel(void * *))"},
            &g_iconConfiguration_get_DataModel,
            nullptr,
            true,
        },
        {
            {LR"(struct guid::guid const winrt::impl::guid_v<struct winrt::SystemTray::INotificationAreaIconsDataModel>)"},
            &g_iconsDataModelIid,
            nullptr,
            true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::SystemTray::implementation::NotificationAreaIconsDataModel,struct winrt::SystemTray::INotificationAreaIconsDataModel>::`vftable')"},
            &g_iconsDataModelVftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::NotificationAreaIconsDataModel,struct winrt::SystemTray::INotificationAreaIconsDataModel>::get_UDKObject(void * *))"},
            &g_iconsDataModel_get_UDKObject,
            nullptr,
            true,
        },
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"Couldn't hook the system tray");
        return false;
    }
    return true;
}

// Without these, icons are matched by the name of their app. All optional, so
// Windhawk remembers which ones a Windows version lacks instead of looking them
// up again at every start.
void HookTaskbar() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    // taskbar.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: struct NotificationAreaIconIdentity __cdecl winrt::WindowsUdk::UI::Shell::implementation::NotificationAreaIcon2::Identity(void)const )"},
            &NotificationAreaIcon2_Identity,
            nullptr,
            true,
        },
        {
            {LR"(public: __cdecl NotificationAreaIconIdentity::~NotificationAreaIconIdentity(void))"},
            &NotificationAreaIconIdentity_Destroy,
            nullptr,
            true,
        },
        {
            {LR"(public: struct winrt::hstring __cdecl winrt::WindowsUdk::UI::Shell::implementation::NotificationAreaIcon2::AppFriendlyName(void))"},
            &NotificationAreaIcon2_AppFriendlyName_Original,
            NotificationAreaIcon2_AppFriendlyName_Hook,
            true,
        },
    };
    if (!module || !WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks)) ||
        !NotificationAreaIcon2_Identity || !NotificationAreaIconIdentity_Destroy) {
        Wh_Log(L"Can't read icon paths: matching icons by name");
        NotificationAreaIcon2_Identity = nullptr;
        NotificationAreaIconIdentity_Destroy = nullptr;
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && !g_systemTrayHooked && GetSystemTrayModule() == module &&
        !g_systemTrayHooked.exchange(true) && HookSystemTray(module)) {
        Wh_ApplyHookOperations();
    }
    return module;
}

////////////////////////////////////////////////////////////////////////////////
// Lifecycle

// Reads the tray history off Explorer's startup path: icons are matched to
// apps only once the flyout opens, and the scan reads many files.
HANDLE g_scanThread;

DWORD WINAPI ScanThread(void*) {
    {
        ComApartment com;
        UpdateApps(ScanTrayApps(false));
    }
    // Hidden icons in a flyout that opened before the scan finished.
    if (!g_unloading) {
        RunOnXamlThread(Refilter);
    }
    return 0;
}

BOOL Wh_ModInit() {
    LoadHidden();

    if (HMODULE module = GetSystemTrayModule()) {
        g_systemTrayHooked = true;
        if (!HookSystemTray(module)) {
            return FALSE;
        }
    } else {
        // The tray isn't loaded yet: hook it once it is.
        auto loadLibraryExW = (LoadLibraryExW_t)GetProcAddress(
            GetModuleHandle(L"kernelbase.dll"), "LoadLibraryExW");
        if (!loadLibraryExW ||
            !WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                            &LoadLibraryExW_Original)) {
            return FALSE;
        }
    }

    HookTaskbar();

    // Last: after a failed Wh_ModInit, Wh_ModBeforeUninit isn't called, so
    // the thread wouldn't be joined.
    g_scanThread = CreateThread(nullptr, 0, ScanThread, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModAfterInit() {
    // The tray may have loaded during Wh_ModInit, before the hook that waits
    // for it was in place.
    if (g_systemTrayHooked) {
        return;
    }
    HMODULE module = GetSystemTrayModule();
    if (module && !g_systemTrayHooked.exchange(true) && HookSystemTray(module)) {
        Wh_ApplyHookOperations();
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;

    if (g_scanThread) {
        WaitForSingleObject(g_scanThread, INFINITE);
        CloseHandle(g_scanThread);
        g_scanThread = nullptr;
    }

    // Give the flyout its own list back: hidden icons show again at once.
    if (!RunOnXamlThread(DetachFlyout) && g_filter) {
        Wh_Log(L"Couldn't restore the flyout");
    }

    // Stop the window thread, whatever point it has reached: closing the
    // window ends its loop, WM_QUIT does if the window isn't set yet, and a
    // thread still creating it sees g_unloading. Its code must be gone before
    // the mod is.
    if (g_windowThread) {
        if (HWND hWnd = g_hWnd) {
            PostMessage(hWnd, WM_CLOSE, 0, 0);
        }
        PostThreadMessage(g_windowThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_windowThread, INFINITE);
        CloseHandle(g_windowThread);
        g_windowThread = nullptr;
    }
}
