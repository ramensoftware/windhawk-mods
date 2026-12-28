// ==WindhawkMod==
// @id              explorer-bookmarks-bar
// @name            Explorer Bookmarks Bar
// @description     Bookmarks bar for File Explorer (Windows 11): folders, menus, drag and drop, tabs, manager, 10 languages. Inspired by Clover.
// @version         1.0.0
// @author          The-Marker
// @github          https://github.com/The-Marker
// @license         MIT
// @architecture    x86-64
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lshell32 -lshlwapi -luuid -ladvapi32 -luser32 -lgdi32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Bookmarks Bar

![Explorer Bookmarks Bar](https://raw.githubusercontent.com/The-Marker/windhawk-mod-assets/refs/heads/main/explorer-bookmarks-bar.gif)

A bookmarks bar for File Explorer in Windows 11, inspired by the bookmarks bar of "Clover". It uses only
Windhawk and Windows APIs: no helper programs, no files outside Windhawk's own mod storage.

## The bar

* It sits between the command bar and the file area, reserves its own space (it never covers the folder contents) and
  follows DPI, resizing and tabs. It matches the light or dark theme of Windows (or the theme you pick).
* **Star** (left): bookmarks the current folder, or removes it when it is already bookmarked. **Gear**: opens the
  settings. **"»"**: holds the bookmarks that do not fit. The three buttons can be moved by dragging them.
* A bookmark can point to a folder, a file, a program, a web address, a `.lnk`, a `shell:` location or anything else
  Windows can open. Folders of the mod open as menus with nested submenus; separators group the entries.
* Click opens in the current tab. Middle click or Ctrl+click opens a new tab, Shift+click a new window. Middle click on
  a folder opens all its bookmarks in tabs.
* Right click (also inside menus): open, open in a new tab or window, open all, rename, duplicate, delete, move to,
  new folder, new separator, change or reset the icon (a custom icon of a folder is matched by the folder's name, so
  folders with the same name share it). On an empty part of the bar: undo / redo, save the open
  tabs as a folder, import / export, bookmark manager and settings.

## Drag and drop

* Drop files, folders, links or Start menu apps on the bar (or on a folder / the "»" menu) to add them; drag
  bookmarks to reorder them or move them in and out of folders. Dropping many items at once asks first (adjustable).
* Drag a bookmark onto a folder of File Explorer to copy the real item there (web bookmark = `.url`, bookmark folder =
  real folder). Drop it on the tab strip or the toolbar to open it in new tab(s). Shift + drop of a real folder on the
  bar imports it as a bookmark folder.
* Alt + drag out of the bar deletes the bookmark (optional, off by default).

## Bookmark manager

Tree with drag and drop, search, sort (by name, address, type; reverse; folders first), new folder / separator,
rename, edit address, duplicate, move to top / bottom, check for duplicate and broken links, import and export of
Netscape HTML files (the format of Firefox, Chrome and Edge exports).

## Settings and shortcuts

The mod has no options on Windhawk's settings page: all of them are in its own settings window (it has more than Windhawk's settings page offers: a language picker, shortcut editing, and the bookmark manager next to it). Open it with the gear button, the right click menu of the bar or Ctrl+Shift+comma.

* Settings window (gear, right click menu or Ctrl+Shift+comma): show the bar, star and gear buttons, top and bottom
  borders, height, gap correction, theme, accent colour, icon-only entries, language, double click to open, drag-out
  delete, variables in new addresses, confirmation for many items, keyboard shortcuts and diagnostics.
* Ctrl+Shift+D star, Ctrl+Shift+B show / hide the bar, Ctrl+Shift+O manager, Ctrl+Shift+Z / Y undo / redo of bookmark
  changes (30 steps), Alt+1..8 open the n-th bookmark, Alt+9 the last one.
* Languages: English, Spanish, French, German, Portuguese, Italian, Russian, Chinese (Simplified), Japanese and Korean
  (automatic from the Windows display language, or chosen in the settings). This page and the log lines stay in English.

## Overlap with existing mods

"Explorer Folder Bookmarks Bar" (by MaxITService) also puts a bar of folder shortcuts in File Explorer. It works by adding
elements to Explorer's XAML tree. This mod does not touch that tree: the bar, the menus and the windows are plain Win32
windows (the bar is a child window right under the command bar), so it does not depend on Explorer's XAML layout and works
the same next to mods that restyle Explorer. It is also a full browser-style bookmarks bar: nested folders as cascading
menus, separators, any kind of target (folders, files, web addresses, Start menu apps), drag and drop in every direction,
a bookmark manager, import / export of Netscape HTML files, undo / redo, custom icons and 10 languages.

## Safety

* The bookmarks live in two alternating slots of Windhawk's mod storage with a checksum, so a half-written save can
  never corrupt the list. Addresses Windows cannot open are rejected. Saves from several Explorer processes (for example an
  elevated window) are serialized with a named mutex, so no change is lost.
* Windhawk's storage is shared by every Windows user of the PC, so the mod keeps its values per user (their names start with
  the SID of the user): bookmarks, custom icons, the icon cache and the settings are never shared between users.
* The bar is a plain Win32 window: it does not touch the XAML of File Explorer, so it is compatible with other mods
  that use XAML to modify the Windows File Explorer (the bar itself keeps a plain light / dark colour).
* If the layout of Explorer is not recognized, or failures repeat, the mod puts the layout back and stays inactive
  until it is reloaded.
* Developed and tested on Windows 11 build 26300 with Windhawk 1.7. Other builds should work but are untested.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commoncontrols.h>
#include <exdisp.h>
#include <objbase.h>
#include <servprov.h>
#include <shellapi.h>
#include <shlguid.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <sddl.h>
#include <shobjidl.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <deque>
#include <exception>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <type_traits>
#include <utility>
#include <vector>

// ===== BEGIN PORTABLE CORE (no Windows APIs; unit-tested off-device) =====
namespace core {

struct Bookmark {
    bool isFolder = false;
    std::wstring name;
    std::wstring target;             // links only
    std::vector<Bookmark> children;  // folders only
};

inline constexpr uint32_t kMagic = 0x4D424857;  // bytes 'W','H','B','M'
inline constexpr uint16_t kFormatVersion = 1;
inline constexpr size_t kHeaderSize = 20;
inline constexpr size_t kMaxBlobBytes = 2u * 1024 * 1024;
inline constexpr size_t kMaxNodes = 50000;
inline constexpr size_t kMaxDepth = 32;
inline constexpr size_t kMaxStringBytes = 8192;  // UTF-8 bytes per string
inline constexpr size_t kMaxLinkChars = 2083;

// ---- CRC32 ----
constexpr std::array<uint32_t, 256> MakeCrcTable() {
    std::array<uint32_t, 256> t{};
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++) c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
        t[i] = c;
    }
    return t;
}
inline constexpr auto kCrcTable = MakeCrcTable();

inline uint32_t Crc32(const uint8_t* p, size_t n) {
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; i++) c = kCrcTable[(c ^ p[i]) & 0xFF] ^ (c >> 8);
    return ~c;
}

// ---- UTF-16/32 <-> UTF-8 (strict: rejects lone surrogates and overlongs) ----
template <class CharT>
bool ToUtf8(std::basic_string_view<CharT> in, std::string& out) {
    using U = std::make_unsigned_t<CharT>;
    out.clear();
    out.reserve(in.size());
    for (size_t i = 0; i < in.size();) {
        uint32_t cp = static_cast<U>(in[i++]);
        if constexpr (sizeof(CharT) == 2) {
            if (cp >= 0xD800 && cp <= 0xDBFF) {
                if (i >= in.size()) return false;
                uint32_t lo = static_cast<U>(in[i]);
                if (lo < 0xDC00 || lo > 0xDFFF) return false;
                ++i;
                cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
            } else if (cp >= 0xDC00 && cp <= 0xDFFF) {
                return false;
            }
        } else {
            if (cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) return false;
        }
        if (cp < 0x80) {
            out.push_back(static_cast<char>(cp));
        } else if (cp < 0x800) {
            out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        } else if (cp < 0x10000) {
            out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        } else {
            out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
    }
    return true;
}

template <class StringT>
bool FromUtf8(std::string_view in, StringT& out) {
    using CharT = typename StringT::value_type;
    out.clear();
    out.reserve(in.size());
    for (size_t i = 0; i < in.size();) {
        uint32_t b = static_cast<uint8_t>(in[i++]);
        uint32_t cp;
        int extra;
        if (b < 0x80) { cp = b; extra = 0; }
        else if (b >= 0xC2 && b <= 0xDF) { cp = b & 0x1F; extra = 1; }
        else if (b >= 0xE0 && b <= 0xEF) { cp = b & 0x0F; extra = 2; }
        else if (b >= 0xF0 && b <= 0xF4) { cp = b & 0x07; extra = 3; }
        else return false;
        if (i + extra > in.size()) return false;
        for (int k = 0; k < extra; k++) {
            uint32_t c = static_cast<uint8_t>(in[i++]);
            if ((c & 0xC0) != 0x80) return false;
            cp = (cp << 6) | (c & 0x3F);
        }
        if ((extra == 2 && cp < 0x800) || (extra == 3 && cp < 0x10000)) return false;
        if (cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) return false;
        if constexpr (sizeof(CharT) == 2) {
            if (cp >= 0x10000) {
                cp -= 0x10000;
                out.push_back(static_cast<CharT>(0xD800 + (cp >> 10)));
                out.push_back(static_cast<CharT>(0xDC00 + (cp & 0x3FF)));
            } else {
                out.push_back(static_cast<CharT>(cp));
            }
        } else {
            out.push_back(static_cast<CharT>(cp));
        }
    }
    return true;
}

// ---- Little-endian helpers and varints ----
inline void Put16(uint8_t* p, uint16_t v) { p[0] = uint8_t(v); p[1] = uint8_t(v >> 8); }
inline void Put32(uint8_t* p, uint32_t v) {
    p[0] = uint8_t(v); p[1] = uint8_t(v >> 8); p[2] = uint8_t(v >> 16); p[3] = uint8_t(v >> 24);
}
inline uint16_t Get16(const uint8_t* p) { return uint16_t(p[0] | (p[1] << 8)); }
inline uint32_t Get32(const uint8_t* p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

inline void PutVarint(std::vector<uint8_t>& o, uint64_t v) {
    while (v >= 0x80) { o.push_back(uint8_t(v) | 0x80); v >>= 7; }
    o.push_back(uint8_t(v));
}

struct Reader {
    const uint8_t* p;
    const uint8_t* end;
    bool Byte(uint8_t& b) {
        if (p >= end) return false;
        b = *p++;
        return true;
    }
    bool Varint(uint64_t& v) {  // max 5 bytes (32-bit values)
        v = 0;
        for (int shift = 0; shift <= 28; shift += 7) {
            uint8_t b;
            if (!Byte(b)) return false;
            v |= uint64_t(b & 0x7F) << shift;
            if (!(b & 0x80)) return true;
        }
        return false;
    }
    bool String(std::wstring& out) {
        uint64_t len;
        if (!Varint(len) || len > kMaxStringBytes) return false;
        if (size_t(end - p) < len) return false;
        std::string_view sv(reinterpret_cast<const char*>(p), size_t(len));
        p += len;
        return FromUtf8(sv, out);
    }
};

// ---- Serialization ----
inline bool WriteString(std::vector<uint8_t>& o, const std::wstring& s) {
    std::string u8;
    if (!ToUtf8<wchar_t>(s, u8) || u8.size() > kMaxStringBytes) return false;
    PutVarint(o, u8.size());
    o.insert(o.end(), u8.begin(), u8.end());
    return true;
}

inline bool WriteNodes(std::vector<uint8_t>& o, const std::vector<Bookmark>& nodes, size_t depth, size_t& count) {
    if (depth > kMaxDepth) return false;
    PutVarint(o, nodes.size());
    for (const Bookmark& n : nodes) {
        if (++count > kMaxNodes) return false;
        o.push_back(n.isFolder ? 1 : 0);
        if (!WriteString(o, n.name)) return false;
        if (n.isFolder) {
            if (!WriteNodes(o, n.children, depth + 1, count)) return false;
        } else {
            if (!WriteString(o, n.target)) return false;
        }
        if (o.size() > kMaxBlobBytes) return false;
    }
    return true;
}

// Blob layout: magic u32 | version u16 | reserved u16 | seq u32 | payloadLen u32 | crc32(payload) u32 | payload
inline bool Serialize(const std::vector<Bookmark>& roots, uint32_t seq, std::vector<uint8_t>& blob) {
    std::vector<uint8_t> payload;
    size_t count = 0;
    if (!WriteNodes(payload, roots, 1, count)) return false;
    blob.assign(kHeaderSize, 0);
    Put32(&blob[0], kMagic);
    Put16(&blob[4], kFormatVersion);
    Put16(&blob[6], 0);
    Put32(&blob[8], seq);
    Put32(&blob[12], uint32_t(payload.size()));
    Put32(&blob[16], Crc32(payload.data(), payload.size()));
    blob.insert(blob.end(), payload.begin(), payload.end());
    return blob.size() <= kMaxBlobBytes;
}

inline bool ReadNodes(Reader& r, std::vector<Bookmark>& nodes, size_t depth, size_t& count) {
    if (depth > kMaxDepth) return false;
    uint64_t n;
    if (!r.Varint(n) || n > kMaxNodes) return false;
    nodes.reserve(size_t(std::min<uint64_t>(n, 1024)));
    for (uint64_t i = 0; i < n; i++) {
        if (++count > kMaxNodes) return false;
        uint8_t kind;
        if (!r.Byte(kind) || kind > 1) return false;
        Bookmark b;
        b.isFolder = (kind == 1);
        if (!r.String(b.name)) return false;
        if (b.isFolder) {
            if (!ReadNodes(r, b.children, depth + 1, count)) return false;
        } else {
            if (!r.String(b.target)) return false;
        }
        nodes.push_back(std::move(b));
    }
    return true;
}

inline bool Deserialize(const uint8_t* data, size_t size, std::vector<Bookmark>& out, uint32_t& seq) {
    out.clear();
    if (!data || size < kHeaderSize || size > kMaxBlobBytes) return false;
    if (Get32(data) != kMagic || Get16(data + 4) != kFormatVersion) return false;
    seq = Get32(data + 8);
    uint32_t len = Get32(data + 12);
    uint32_t crc = Get32(data + 16);
    if (len != size - kHeaderSize) return false;
    if (Crc32(data + kHeaderSize, len) != crc) return false;
    Reader r{data + kHeaderSize, data + size};
    size_t count = 0;
    if (!ReadNodes(r, out, 1, count) || r.p != r.end) {
        out.clear();
        return false;
    }
    return true;
}

// True if sequence a is newer than b (wrap-around safe).
inline bool SeqNewer(uint32_t a, uint32_t b) { return int32_t(a - b) > 0; }

inline bool TreesEqual(const std::vector<Bookmark>& a, const std::vector<Bookmark>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i].isFolder != b[i].isFolder || a[i].name != b[i].name || a[i].target != b[i].target) return false;
        if (!TreesEqual(a[i].children, b[i].children)) return false;
    }
    return true;
}

// ---- Link classification (syntax only; the Windows layer does the rest) ----
enum class LinkKind { Invalid, ShellParsingName, FilePath, UncPath, FileUrl, Url };

struct LinkSyntax {
    LinkKind kind = LinkKind::Invalid;
    std::wstring text;    // trimmed, unquoted
    std::wstring scheme;  // lowercase, for Url
    const wchar_t* reason = L"";
};

inline bool IsAsciiAlpha(wchar_t c) { return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z'); }
inline bool IsAsciiAlnum(wchar_t c) { return IsAsciiAlpha(c) || (c >= L'0' && c <= L'9'); }

// Schemes that are resource URIs of packaged apps (not launchable) or active-content schemes.
inline bool IsBlockedScheme(std::wstring_view s) {
    static constexpr std::wstring_view kBlocked[] = {
        L"ms-appx", L"ms-appx-web", L"ms-appdata", L"ms-resource", L"ms-resources",
        L"res", L"javascript", L"vbscript", L"data", L"about"};
    for (auto b : kBlocked)
        if (s == b) return true;
    return false;
}

inline LinkSyntax ClassifyLink(std::wstring_view raw) {
    LinkSyntax out;
    auto isWs = [](wchar_t c) { return c == L' ' || c == L'\t' || c == L'\r' || c == L'\n'; };
    while (!raw.empty() && isWs(raw.front())) raw.remove_prefix(1);
    while (!raw.empty() && isWs(raw.back())) raw.remove_suffix(1);
    if (raw.size() >= 2 && raw.front() == L'"' && raw.back() == L'"') {
        raw.remove_prefix(1);
        raw.remove_suffix(1);
    }
    if (raw.empty()) { out.reason = L"empty link"; return out; }
    if (raw.size() > kMaxLinkChars) { out.reason = L"link too long"; return out; }
    for (wchar_t c : raw)
        if (c < 0x20 || c == 0x7F) { out.reason = L"control characters"; return out; }
    out.text.assign(raw);

    if (raw.starts_with(L"::")) { out.kind = LinkKind::ShellParsingName; return out; }
    if (raw.starts_with(L"\\\\?\\") || raw.starts_with(L"\\\\.\\")) {
        out.reason = L"device paths are not supported";
        return out;
    }
    if (raw.starts_with(L"\\\\")) {
        if (raw.size() <= 2) { out.reason = L"incomplete UNC path"; return out; }
        out.kind = LinkKind::UncPath;
        return out;
    }
    if (raw.size() >= 3 && IsAsciiAlpha(raw[0]) && raw[1] == L':' && (raw[2] == L'\\' || raw[2] == L'/')) {
        out.kind = LinkKind::FilePath;
        return out;
    }
    if (raw.front() == L'%') { out.kind = LinkKind::FilePath; return out; }  // env var; checked after expansion

    size_t i = 0;
    if (IsAsciiAlpha(raw[0])) {
        i = 1;
        while (i < raw.size() && (IsAsciiAlnum(raw[i]) || raw[i] == L'+' || raw[i] == L'-' || raw[i] == L'.')) ++i;
    }
    if (i >= 2 && i + 1 < raw.size() && raw[i] == L':') {
        std::wstring scheme;
        for (size_t k = 0; k < i; k++) {
            wchar_t c = raw[k];
            scheme.push_back((c >= L'A' && c <= L'Z') ? wchar_t(c + 32) : c);
        }
        if (IsBlockedScheme(scheme)) { out.reason = L"scheme cannot be opened"; return out; }
        out.scheme = scheme;
        out.kind = (scheme == L"shell") ? LinkKind::ShellParsingName
                   : (scheme == L"file") ? LinkKind::FileUrl
                                         : LinkKind::Url;
        return out;
    }
    out.reason = (i == 1 && raw.size() > 1 && raw[1] == L':') ? L"drive-relative path" : L"relative path or unknown format";
    return out;
}

}  // namespace core
// ===== END PORTABLE CORE =====

// A separator is a saved entry whose address is this marker, so the saved format does not change (an older version
// of the mod would show it as an odd bookmark). It has no name worth showing and opens nothing.
constexpr wchar_t kSeparatorTarget[] = L"wh-separator:";
static bool IsSeparatorTarget(const std::wstring& t) { return t == kSeparatorTarget; }
static bool IsSeparator(const core::Bookmark& b) { return !b.isFolder && b.target == kSeparatorTarget; }
static core::Bookmark MakeSeparator() {
    core::Bookmark b;
    b.name = L"Separator";
    b.target = kSeparatorTarget;
    return b;
}

// ===== Languages =====
// T("English text") returns the text in the language chosen in the settings (English when there is no translation).
// The English text itself is the key; the table keeps the English first, then Spanish, French, German, Portuguese, Italian.

static std::atomic<int> g_lang{0};  // 0 English, 1 Spanish, 2 French, 3 German, 4 Portuguese, 5 Italian, 6 Russian, 7 Chinese (simplified), 8 Japanese, 9 Korean

struct TrRow {
    const wchar_t* t[6];
};

static const TrRow kTr[] = {
    {{L"Open", L"Abrir", L"Ouvrir", L"Öffnen", L"Abrir", L"Apri"}},
    {{L"Open in new tab", L"Abrir en una pestaña nueva", L"Ouvrir dans un nouvel onglet", L"In neuem Tab öffnen", L"Abrir em uma nova aba", L"Apri in una nuova scheda"}},
    {{L"Open in new window", L"Abrir en una ventana nueva", L"Ouvrir dans une nouvelle fenêtre", L"In neuem Fenster öffnen", L"Abrir em uma nova janela", L"Apri in una nuova finestra"}},
    {{L"Open all in tabs", L"Abrir todo en pestañas", L"Tout ouvrir dans des onglets", L"Alle in Tabs öffnen", L"Abrir tudo em abas", L"Apri tutto in schede"}},
    {{L"Open all in a new window", L"Abrir todo en una ventana nueva", L"Tout ouvrir dans une nouvelle fenêtre", L"Alle in neuem Fenster öffnen", L"Abrir tudo em uma nova janela", L"Apri tutto in una nuova finestra"}},
    {{L"Rename…", L"Cambiar nombre…", L"Renommer…", L"Umbenennen…", L"Renomear…", L"Rinomina…"}},
    {{L"Duplicate", L"Duplicar", L"Dupliquer", L"Duplizieren", L"Duplicar", L"Duplica"}},
    {{L"Change icon…", L"Cambiar icono…", L"Changer l’icône…", L"Symbol ändern…", L"Alterar ícone…", L"Cambia icona…"}},
    {{L"Reset icon", L"Restablecer icono", L"Réinitialiser l’icône", L"Symbol zurücksetzen", L"Redefinir ícone", L"Ripristina icona"}},
    {{L"Delete", L"Eliminar", L"Supprimer", L"Löschen", L"Excluir", L"Elimina"}},
    {{L"New folder inside…", L"Nueva carpeta dentro…", L"Nouveau dossier à l’intérieur…", L"Neuer Ordner darin…", L"Nova pasta dentro…", L"Nuova cartella all’interno…"}},
    {{L"Add separator after", L"Añadir separador después", L"Ajouter un séparateur après", L"Trennlinie danach einfügen", L"Adicionar separador depois", L"Aggiungi separatore dopo"}},
    {{L"Move to", L"Mover a", L"Déplacer vers", L"Verschieben nach", L"Mover para", L"Sposta in"}},
    {{L"Bookmarks bar", L"Barra de marcadores", L"Barre de favoris", L"Lesezeichenleiste", L"Barra de favoritos", L"Barra dei segnalibri"}},
    {{L"Move to %s", L"Mover a %s", L"Déplacer vers %s", L"Verschieben nach %s", L"Mover para %s", L"Sposta in %s"}},
    {{L"Copy to %s", L"Copiar a %s", L"Copier vers %s", L"Kopieren nach %s", L"Copiar para %s", L"Copia in %s"}},
    {{L"Drag preview", L"Vista previa al arrastrar", L"Aperçu du glisser-déposer", L"Ziehvorschau", L"Pré-visualização ao arrastar", L"Anteprima del trascinamento"}},
    {{L"Compact", L"Compacta", L"Compact", L"Kompakt", L"Compacta", L"Compatta"}},
    {{L"Windows style", L"Estilo Windows", L"Style Windows", L"Windows-Stil", L"Estilo Windows", L"Stile Windows"}},
    {{L"Compact: a small label with the icon and the name next to the pointer. Windows style: a large icon with the name and, below it, what dropping will do (move, copy, open in a new tab or window, delete). It changes as you move the pointer or press Ctrl, Shift or Alt.",
      L"Compacta: una etiqueta pequeña con el icono y el nombre junto al puntero. Estilo Windows: un icono grande con el nombre y, debajo, lo que hará soltar (mover, copiar, abrir en una pestaña o ventana nueva, eliminar). Cambia al mover el puntero o al pulsar Ctrl, Mayús o Alt.",
      L"Compact : une petite étiquette avec l’icône et le nom près du pointeur. Style Windows : une grande icône avec le nom et, dessous, ce que fera le dépôt (déplacer, copier, ouvrir dans un nouvel onglet ou une nouvelle fenêtre, supprimer). Elle change quand vous déplacez le pointeur ou appuyez sur Ctrl, Maj ou Alt.",
      L"Kompakt: ein kleines Etikett mit Symbol und Name neben dem Zeiger. Windows-Stil: ein großes Symbol mit dem Namen und darunter, was das Ablegen bewirkt (verschieben, kopieren, in neuem Tab oder Fenster öffnen, löschen). Es ändert sich, wenn Sie den Zeiger bewegen oder Strg, Umschalt oder Alt drücken.",
      L"Compacta: uma etiqueta pequena com o ícone e o nome junto ao ponteiro. Estilo Windows: um ícone grande com o nome e, abaixo, o que acontecerá ao soltar (mover, copiar, abrir em nova aba ou janela, excluir). Muda ao mover o ponteiro ou pressionar Ctrl, Shift ou Alt.",
      L"Compatta: una piccola etichetta con icona e nome accanto al puntatore. Stile Windows: una grande icona con il nome e, sotto, ciò che farà il rilascio (sposta, copia, apri in una nuova scheda o finestra, elimina). Cambia spostando il puntatore o premendo Ctrl, Maiusc o Alt."}},
    {{L"New folder…", L"Nueva carpeta…", L"Nouveau dossier…", L"Neuer Ordner…", L"Nova pasta…", L"Nuova cartella…"}},
    {{L"New separator", L"Nuevo separador", L"Nouveau séparateur", L"Neue Trennlinie", L"Novo separador", L"Nuovo separatore"}},
    {{L"Save open tabs as a folder…", L"Guardar las pestañas abiertas en una carpeta…", L"Enregistrer les onglets ouverts dans un dossier…", L"Geöffnete Tabs als Ordner speichern…", L"Salvar as abas abertas em uma pasta…", L"Salva le schede aperte in una cartella…"}},
    {{L"Import bookmarks…", L"Importar marcadores…", L"Importer des favoris…", L"Lesezeichen importieren…", L"Importar favoritos…", L"Importa segnalibri…"}},
    {{L"Export bookmarks…", L"Exportar marcadores…", L"Exporter les favoris…", L"Lesezeichen exportieren…", L"Exportar favoritos…", L"Esporta segnalibri…"}},
    {{L"Bookmark manager…", L"Administrador de marcadores…", L"Gestionnaire de favoris…", L"Lesezeichen-Manager…", L"Gerenciador de favoritos…", L"Gestione segnalibri…"}},
    {{L"Settings…", L"Ajustes…", L"Paramètres…", L"Einstellungen…", L"Configurações…", L"Impostazioni…"}},
    {{L"Undo bookmark change (%u)", L"Deshacer cambio de marcadores (%u)", L"Annuler la modification des favoris (%u)", L"Lesezeichenänderung rückgängig (%u)", L"Desfazer alteração de favoritos (%u)", L"Annulla modifica segnalibri (%u)"}},
    {{L"Redo bookmark change (%u)", L"Rehacer cambio de marcadores (%u)", L"Rétablir la modification des favoris (%u)", L"Lesezeichenänderung wiederholen (%u)", L"Refazer alteração de favoritos (%u)", L"Ripeti modifica segnalibri (%u)"}},
    {{L"Undo bookmark change", L"Deshacer cambio de marcadores", L"Annuler la modification des favoris", L"Lesezeichenänderung rückgängig", L"Desfazer alteração de favoritos", L"Annulla modifica segnalibri"}},
    {{L"Redo bookmark change", L"Rehacer cambio de marcadores", L"Rétablir la modification des favoris", L"Lesezeichenänderung wiederholen", L"Refazer alteração de favoritos", L"Ripeti modifica segnalibri"}},
    {{L"(Empty)", L"(Vacía)", L"(Vide)", L"(Leer)", L"(Vazia)", L"(Vuota)"}},
    {{L"(unnamed)", L"(sin nombre)", L"(sans nom)", L"(ohne Namen)", L"(sem nome)", L"(senza nome)"}},
    {{L"More… (%u)", L"Más… (%u)", L"Plus… (%u)", L"Mehr… (%u)", L"Mais… (%u)", L"Altro… (%u)"}},
    {{L"Bookmarks appear here. Click the star to add the current folder.", L"Los marcadores aparecen aquí. Pulsa la estrella para añadir la carpeta actual.", L"Les favoris apparaissent ici. Cliquez sur l’étoile pour ajouter le dossier actuel.", L"Lesezeichen erscheinen hier. Klicke auf den Stern, um den aktuellen Ordner hinzuzufügen.", L"Os favoritos aparecem aqui. Clique na estrela para adicionar a pasta atual.", L"I segnalibri compaiono qui. Fai clic sulla stella per aggiungere la cartella corrente."}},
    {{L"Bookmarks appear here. Drag a folder or a file onto the bar to add it.", L"Los marcadores aparecen aquí. Arrastra una carpeta o un archivo a la barra para añadirlo.", L"Les favoris apparaissent ici. Faites glisser un dossier ou un fichier sur la barre pour l’ajouter.", L"Lesezeichen erscheinen hier. Ziehe einen Ordner oder eine Datei auf die Leiste, um sie hinzuzufügen.", L"Os favoritos aparecem aqui. Arraste uma pasta ou um arquivo para a barra para adicioná-lo.", L"I segnalibri compaiono qui. Trascina una cartella o un file sulla barra per aggiungerlo."}},
    {{L"Undo", L"Deshacer", L"Annuler", L"Rückgängig", L"Desfazer", L"Annulla"}},
    {{L"Redo", L"Rehacer", L"Rétablir", L"Wiederholen", L"Refazer", L"Ripeti"}},
    {{L"Change icon", L"Cambiar icono", L"Changer l’icône", L"Symbol ändern", L"Alterar ícone", L"Cambia icona"}},
    {{L"Icon file and number, for example C:\\Windows\\System32\\imageres.dll,3:", L"Archivo de iconos y número, por ejemplo C:\\Windows\\System32\\imageres.dll,3:", L"Fichier d’icônes et numéro, par exemple C:\\Windows\\System32\\imageres.dll,3 :", L"Symboldatei und Nummer, zum Beispiel C:\\Windows\\System32\\imageres.dll,3:", L"Arquivo de ícones e número, por exemplo C:\\Windows\\System32\\imageres.dll,3:", L"File di icone e numero, ad esempio C:\\Windows\\System32\\imageres.dll,3:"}},
    {{L"Cancel", L"Cancelar", L"Annuler", L"Abbrechen", L"Cancelar", L"Annulla"}},
    {{L"HTML bookmarks (*.html;*.htm)", L"Marcadores HTML (*.html;*.htm)", L"Favoris HTML (*.html;*.htm)", L"HTML-Lesezeichen (*.html;*.htm)", L"Favoritos HTML (*.html;*.htm)", L"Segnalibri HTML (*.html;*.htm)"}},
    {{L"All files (*.*)", L"Todos los archivos (*.*)", L"Tous les fichiers (*.*)", L"Alle Dateien (*.*)", L"Todos os arquivos (*.*)", L"Tutti i file (*.*)"}},
    {{L"Export bookmarks", L"Exportar marcadores", L"Exporter les favoris", L"Lesezeichen exportieren", L"Exportar favoritos", L"Esporta segnalibri"}},
    {{L"Import bookmarks", L"Importar marcadores", L"Importer des favoris", L"Lesezeichen importieren", L"Importar favoritos", L"Importa segnalibri"}},
    {{L"There are no bookmarks to export.", L"No hay marcadores que exportar.", L"Il n’y a aucun favori à exporter.", L"Es gibt keine Lesezeichen zum Exportieren.", L"Não há favoritos para exportar.", L"Non ci sono segnalibri da esportare."}},
    {{L"The file could not be written.", L"No se pudo escribir el archivo.", L"Impossible d’écrire le fichier.", L"Die Datei konnte nicht geschrieben werden.", L"Não foi possível gravar o arquivo.", L"Impossibile scrivere il file."}},
    {{L"%u bookmark(s) exported.", L"%u marcador(es) exportado(s).", L"%u favori(s) exporté(s).", L"%u Lesezeichen exportiert.", L"%u favorito(s) exportado(s).", L"%u segnalibro/i esportato/i."}},
    {{L"The file is too large (over 32 MB).", L"El archivo es demasiado grande (más de 32 MB).", L"Le fichier est trop volumineux (plus de 32 Mo).", L"Die Datei ist zu groß (über 32 MB).", L"O arquivo é grande demais (mais de 32 MB).", L"Il file è troppo grande (oltre 32 MB)."}},
    {{L"The file could not be read.", L"No se pudo leer el archivo.", L"Impossible de lire le fichier.", L"Die Datei konnte nicht gelesen werden.", L"Não foi possível ler o arquivo.", L"Impossibile leggere il file."}},
    {{L"No bookmarks that can be opened were found in this file.", L"No se encontraron marcadores que se puedan abrir en este archivo.", L"Aucun favori pouvant être ouvert n’a été trouvé dans ce fichier.", L"In dieser Datei wurden keine Lesezeichen gefunden, die geöffnet werden können.", L"Nenhum favorito que possa ser aberto foi encontrado neste arquivo.", L"In questo file non sono stati trovati segnalibri apribili."}},
    {{L"Imported bookmarks", L"Marcadores importados", L"Favoris importés", L"Importierte Lesezeichen", L"Favoritos importados", L"Segnalibri importati"}},
    {{L"The bookmarks could not be saved: the list is full. Delete some bookmarks and try again.", L"No se pudieron guardar los marcadores: la lista está llena. Elimina algunos marcadores e inténtalo de nuevo.", L"Impossible d’enregistrer les favoris : la liste est pleine. Supprimez des favoris et réessayez.", L"Die Lesezeichen konnten nicht gespeichert werden: Die Liste ist voll. Lösche einige Lesezeichen und versuche es erneut.", L"Não foi possível salvar os favoritos: a lista está cheia. Exclua alguns favoritos e tente novamente.", L"Impossibile salvare i segnalibri: l’elenco è pieno. Elimina alcuni segnalibri e riprova."}},
    {{L" bookmark(s) imported into the folder \"Imported bookmarks\".", L" marcador(es) importado(s) en la carpeta \"Marcadores importados\".", L" favori(s) importé(s) dans le dossier \"Favoris importés\".", L" Lesezeichen in den Ordner \"Importierte Lesezeichen\" importiert.", L" favorito(s) importado(s) na pasta \"Favoritos importados\".", L" segnalibro/i importato/i nella cartella \"Segnalibri importati\"."}},
    {{L"\n\nThe bookmark list is full: ", L"\n\nLa lista de marcadores está llena: ", L"\n\nLa liste de favoris est pleine : ", L"\n\nDie Lesezeichenliste ist voll: ", L"\n\nA lista de favoritos está cheia: ", L"\n\nL’elenco dei segnalibri è pieno: "}},
    {{L" bookmark(s) did not fit. ", L" marcador(es) no cupieron. ", L" favori(s) n’ont pas tenu. ", L" Lesezeichen passten nicht hinein. ", L" favorito(s) não couberam. ", L" segnalibro/i non sono entrati. "}},
    {{L"They were saved in:\n", L"Se guardaron en:\n", L"Ils ont été enregistrés dans :\n", L"Sie wurden gespeichert in:\n", L"Foram salvos em:\n", L"Sono stati salvati in:\n"}},
    {{L"\n\nFree some space and import that file.", L"\n\nLibera espacio e importa ese archivo.", L"\n\nLibérez de la place et importez ce fichier.", L"\n\nSchaffe Platz und importiere diese Datei.", L"\n\nLibere espaço e importe esse arquivo.", L"\n\nLibera spazio e importa quel file."}},
    {{L"They could not be saved to a file either, so they were left out.", L"Tampoco se pudieron guardar en un archivo, así que se dejaron fuera.", L"Ils n’ont pas pu être enregistrés dans un fichier non plus ; ils ont donc été ignorés.", L"Sie konnten auch nicht in einer Datei gespeichert werden und wurden daher ausgelassen.", L"Também não foi possível salvá-los em um arquivo, então foram deixados de fora.", L"Non è stato possibile salvarli nemmeno in un file, quindi sono stati esclusi."}},
    {{L"\n\nSome entries were skipped because they cannot be opened from Explorer (browser pages, scripts...).", L"\n\nSe omitieron algunas entradas porque no se pueden abrir desde el Explorador (páginas del navegador, scripts...).", L"\n\nCertaines entrées ont été ignorées car elles ne peuvent pas être ouvertes depuis l’Explorateur (pages du navigateur, scripts...).", L"\n\nEinige Einträge wurden übersprungen, weil sie sich nicht aus dem Explorer öffnen lassen (Browserseiten, Skripte ...).", L"\n\nAlgumas entradas foram ignoradas porque não podem ser abertas pelo Explorador (páginas do navegador, scripts...).", L"\n\nAlcune voci sono state saltate perché non possono essere aperte da Esplora risorse (pagine del browser, script...)."}},
    {{L"\n\nThe file has more than 200,000 entries: the rest was ignored.", L"\n\nEl archivo tiene más de 200.000 entradas: el resto se ignoró.", L"\n\nLe fichier contient plus de 200 000 entrées : le reste a été ignoré.", L"\n\nDie Datei enthält mehr als 200.000 Einträge: Der Rest wurde ignoriert.", L"\n\nO arquivo tem mais de 200.000 entradas: o restante foi ignorado.", L"\n\nIl file contiene più di 200.000 voci: il resto è stato ignorato."}},
    {{L"There is no room for more custom icons. Reset some of them first.", L"No hay espacio para más iconos personalizados. Restablece algunos primero.", L"Il n’y a plus de place pour d’autres icônes personnalisées. Réinitialisez-en d’abord quelques-unes.", L"Es ist kein Platz mehr für weitere eigene Symbole. Setze zuerst einige zurück.", L"Não há espaço para mais ícones personalizados. Redefina alguns primeiro.", L"Non c’è spazio per altre icone personalizzate. Ripristinane prima alcune."}},
    {{L"None of the open tabs shows a location that can be bookmarked.", L"Ninguna de las pestañas abiertas muestra una ubicación que se pueda guardar como marcador.", L"Aucun des onglets ouverts n’affiche un emplacement pouvant être ajouté aux favoris.", L"Keiner der geöffneten Tabs zeigt einen Ort, der als Lesezeichen gespeichert werden kann.", L"Nenhuma das abas abertas mostra um local que possa ser salvo como favorito.", L"Nessuna delle schede aperte mostra una posizione che si possa salvare come segnalibro."}},
    {{L"Save open tabs", L"Guardar pestañas abiertas", L"Enregistrer les onglets ouverts", L"Geöffnete Tabs speichern", L"Salvar abas abertas", L"Salva schede aperte"}},
    {{L"Tabs %04d-%02d-%02d %02d:%02d:%02d", L"Pestañas %04d-%02d-%02d %02d:%02d:%02d", L"Onglets %04d-%02d-%02d %02d:%02d:%02d", L"Tabs %04d-%02d-%02d %02d:%02d:%02d", L"Abas %04d-%02d-%02d %02d:%02d:%02d", L"Schede %04d-%02d-%02d %02d:%02d:%02d"}},
    {{L"Folder name (%d tab(s) will be saved):", L"Nombre de la carpeta (se guardarán %d pestaña(s)):", L"Nom du dossier (%d onglet(s) seront enregistrés) :", L"Ordnername (%d Tab(s) werden gespeichert):", L"Nome da pasta (%d aba(s) serão salvas):", L"Nome della cartella (verranno salvate %d scheda/e):"}},
    {{L"Open the %d bookmarks of \"%ls\" in new windows?", L"¿Abrir los %d marcadores de \"%ls\" en ventanas nuevas?", L"Ouvrir les %d favoris de \"%ls\" dans de nouvelles fenêtres ?", L"Die %d Lesezeichen von \"%ls\" in neuen Fenstern öffnen?", L"Abrir os %d favoritos de \"%ls\" em novas janelas?", L"Aprire i %d segnalibri di \"%ls\" in nuove finestre?"}},
    {{L"Open the %d bookmarks of \"%ls\" in new tabs?", L"¿Abrir los %d marcadores de \"%ls\" en pestañas nuevas?", L"Ouvrir les %d favoris de \"%ls\" dans de nouveaux onglets ?", L"Die %d Lesezeichen von \"%ls\" in neuen Tabs öffnen?", L"Abrir os %d favoritos de \"%ls\" em novas abas?", L"Aprire i %d segnalibri di \"%ls\" in nuove schede?"}},
    {{L"Rename", L"Cambiar nombre", L"Renommer", L"Umbenennen", L"Renomear", L"Rinomina"}},
    {{L"Bookmark name:", L"Nombre del marcador:", L"Nom du favori :", L"Name des Lesezeichens:", L"Nome do favorito:", L"Nome del segnalibro:"}},
    {{L"Folder name:", L"Nombre de la carpeta:", L"Nom du dossier :", L"Ordnername:", L"Nome da pasta:", L"Nome della cartella:"}},
    {{L"New folder", L"Nueva carpeta", L"Nouveau dossier", L"Neuer Ordner", L"Nova pasta", L"Nuova cartella"}},
    {{L"Add %d items to the bookmarks bar?", L"¿Añadir %d elementos a la barra de marcadores?", L"Ajouter %d éléments à la barre de favoris ?", L"%d Elemente zur Lesezeichenleiste hinzufügen?", L"Adicionar %d itens à barra de favoritos?", L"Aggiungere %d elementi alla barra dei segnalibri?"}},
    {{L"Add %d bookmarks", L"Añadir %d marcadores", L"Ajouter %d favoris", L"%d Lesezeichen hinzufügen", L"Adicionar %d favoritos", L"Aggiungi %d segnalibri"}},
    {{L"Add them and raise the limit to %d\nDrops of up to %d items will not ask again.", L"Añadirlos y subir el límite a %d\nLos arrastres de hasta %d elementos no volverán a preguntar.", L"Les ajouter et porter la limite à %d\nLes dépôts de %d éléments maximum ne demanderont plus.", L"Hinzufügen und das Limit auf %d erhöhen\nBeim Ablegen von bis zu %d Elementen wird nicht mehr gefragt.", L"Adicioná-los e aumentar o limite para %d\nArrastes de até %d itens não perguntarão novamente.", L"Aggiungili e alza il limite a %d\nI trascinamenti fino a %d elementi non chiederanno più conferma."}},
    {{L"Add them and stop asking\nNo confirmation for any number of items (you can turn it on again in the mod's settings).", L"Añadirlos y dejar de preguntar\nSin confirmación para cualquier número de elementos (puedes volver a activarla en los ajustes del mod).", L"Les ajouter et ne plus demander\nAucune confirmation quel que soit le nombre d’éléments (vous pouvez la réactiver dans les paramètres du mod).", L"Hinzufügen und nicht mehr fragen\nKeine Bestätigung für beliebig viele Elemente (in den Einstellungen des Mods wieder aktivierbar).", L"Adicioná-los e parar de perguntar\nSem confirmação para qualquer número de itens (você pode reativá-la nas configurações do mod).", L"Aggiungili e non chiedere più\nNessuna conferma per qualsiasi numero di elementi (puoi riattivarla nelle impostazioni del mod)."}},
    {{L"The confirmation appears when %d items or more are dropped at once.", L"La confirmación aparece cuando se sueltan %d elementos o más a la vez.", L"La confirmation apparaît lorsque %d éléments ou plus sont déposés à la fois.", L"Die Bestätigung erscheint, wenn %d oder mehr Elemente auf einmal abgelegt werden.", L"A confirmação aparece quando %d itens ou mais são soltos de uma vez.", L"La conferma compare quando vengono rilasciati %d o più elementi insieme."}},
    {{L"Bookmarks bar - Settings", L"Barra de marcadores - Ajustes", L"Barre de favoris - Paramètres", L"Lesezeichenleiste – Einstellungen", L"Barra de favoritos - Configurações", L"Barra dei segnalibri - Impostazioni"}},
    {{L"Bar", L"Barra", L"Barre", L"Leiste", L"Barra", L"Barra"}},
    {{L"Show the bookmarks bar", L"Mostrar la barra de marcadores", L"Afficher la barre de favoris", L"Lesezeichenleiste anzeigen", L"Mostrar a barra de favoritos", L"Mostra la barra dei segnalibri"}},
    {{L"Show the star button", L"Mostrar el botón de estrella", L"Afficher le bouton étoile", L"Stern-Schaltfläche anzeigen", L"Mostrar o botão de estrela", L"Mostra il pulsante a stella"}},
    {{L"Show the settings button", L"Mostrar el botón de ajustes", L"Afficher le bouton des paramètres", L"Einstellungen-Schaltfläche anzeigen", L"Mostrar o botão de configurações", L"Mostra il pulsante delle impostazioni"}},
    {{L"On", L"Activado", L"Activé", L"Ein", L"Ativado", L"Attivato"}},
    {{L"Off", L"Desactivado", L"Désactivé", L"Aus", L"Desativado", L"Disattivato"}},
    {{L"Top border thickness", L"Grosor del borde superior", L"Épaisseur de la bordure supérieure", L"Stärke des oberen Rands", L"Espessura da borda superior", L"Spessore del bordo superiore"}},
    {{L"Bottom border thickness", L"Grosor del borde inferior", L"Épaisseur de la bordure inférieure", L"Stärke des unteren Rands", L"Espessura da borda inferior", L"Spessore del bordo inferiore"}},
    {{L"Thickness of the line the bar draws at its upper edge, in pixels at 100% display scaling (0 to 4). With 0 there is no line: the bar covers the line of the Explorer toolbar with its own background and looks like part of it.", L"Grosor de la línea que la barra dibuja en su borde superior, en píxeles con la escala de pantalla al 100 % (de 0 a 4). Con 0 no hay línea: la barra cubre la línea de la barra de herramientas del Explorador con su propio fondo y parece parte de ella.", L"Épaisseur de la ligne que la barre dessine sur son bord supérieur, en pixels à une mise à l’échelle de 100 % (de 0 à 4). Avec 0, il n’y a pas de ligne : la barre recouvre celle de la barre d’outils de l’Explorateur avec son propre fond et semble en faire partie.", L"Stärke der Linie am oberen Rand der Leiste, in Pixeln bei 100 % Skalierung (0 bis 4). Bei 0 gibt es keine Linie: Die Leiste überdeckt die Linie der Explorer-Symbolleiste mit ihrem Hintergrund und wirkt wie ein Teil davon.", L"Espessura da linha que a barra desenha na borda superior, em pixels com a escala de ecrã a 100 % (de 0 a 4). Com 0 não há linha: a barra cobre a linha da barra de ferramentas do Explorador com o seu próprio fundo e parece parte dela.", L"Spessore della linea che la barra disegna sul bordo superiore, in pixel con scala dello schermo al 100 % (da 0 a 4). Con 0 non c’è linea: la barra copre quella della barra degli strumenti di Esplora file con il proprio sfondo e sembra parte di essa."}},
    {{L"Thickness of the line the bar draws at its lower edge, between the bar and the folder contents, in pixels at 100% display scaling (0 to 4). With 0 there is no line.", L"Grosor de la línea que la barra dibuja en su borde inferior, entre la barra y el contenido de la carpeta, en píxeles con la escala de pantalla al 100 % (de 0 a 4). Con 0 no hay línea.", L"Épaisseur de la ligne que la barre dessine sur son bord inférieur, entre la barre et le contenu du dossier, en pixels à une mise à l’échelle de 100 % (de 0 à 4). Avec 0, il n’y a pas de ligne.", L"Stärke der Linie am unteren Rand der Leiste, zwischen Leiste und Ordnerinhalt, in Pixeln bei 100 % Skalierung (0 bis 4). Bei 0 gibt es keine Linie.", L"Espessura da linha que a barra desenha na borda inferior, entre a barra e o conteúdo da pasta, em pixels com a escala de ecrã a 100 % (de 0 a 4). Com 0 não há linha.", L"Spessore della linea che la barra disegna sul bordo inferiore, tra la barra e il contenuto della cartella, in pixel con scala dello schermo al 100 % (da 0 a 4). Con 0 non c’è linea."}},
    {{L"Bar height", L"Altura de la barra", L"Hauteur de la barre", L"Höhe der Leiste", L"Altura da barra", L"Altezza della barra"}},
    {{L"Gap correction", L"Corrección del espacio", L"Correction de l’espace", L"Abstandskorrektur", L"Correção do espaço", L"Correzione dello spazio"}},
    {{L"Appearance", L"Apariencia", L"Apparence", L"Darstellung", L"Aparência", L"Aspetto"}},
    {{L"Theme", L"Tema", L"Thème", L"Design", L"Tema", L"Tema"}},
    {{L"Use the Windows accent colour", L"Usar el color de énfasis de Windows", L"Utiliser la couleur d’accentuation de Windows", L"Windows-Akzentfarbe verwenden", L"Usar a cor de destaque do Windows", L"Usa il colore di accento di Windows"}},
    {{L"Icon-only entries on the bar", L"Entradas solo con icono en la barra", L"Entrées avec icône seule dans la barre", L"Nur Symbole in der Leiste für", L"Entradas somente com ícone na barra", L"Voci con sola icona nella barra"}},
    {{L"Behaviour", L"Comportamiento", L"Comportement", L"Verhalten", L"Comportamento", L"Comportamento"}},
    {{L"Open bookmarks with a double click", L"Abrir marcadores con doble clic", L"Ouvrir les favoris par double-clic", L"Lesezeichen per Doppelklick öffnen", L"Abrir favoritos com clique duplo", L"Apri i segnalibri con doppio clic"}},
    {{L"Write new addresses with variables", L"Escribir las direcciones nuevas con variables", L"Écrire les nouvelles adresses avec des variables", L"Neue Adressen mit Variablen schreiben", L"Gravar novos endereços com variáveis", L"Scrivi i nuovi indirizzi con le variabili"}},
    {{L"Collapse folders in \"Move to\"", L"Contraer las carpetas en \"Mover a\"", L"Réduire les dossiers dans \"Déplacer vers\"", L"Ordner in \"Verschieben nach\" zuklappen", L"Recolher as pastas em \"Mover para\"", L"Comprimi le cartelle in \"Sposta in\""}},
    {{L"In the \"Move to\" list of a bookmark's menu, folders that contain other folders start collapsed (click the + box to open them). Turned off, the whole tree starts open.", L"En la lista \"Mover a\" del menú de un marcador, las carpetas que contienen otras carpetas empiezan contraídas (haz clic en el cuadro + para abrirlas). Desactivado, todo el árbol empieza abierto.", L"Dans la liste \"Déplacer vers\" du menu d'un favori, les dossiers qui contiennent d'autres dossiers démarrent réduits (cliquez sur la case + pour les ouvrir). Désactivé, toute l'arborescence démarre ouverte.", L"In der Liste \"Verschieben nach\" im Menü eines Lesezeichens sind Ordner mit Unterordnern zunächst zugeklappt (auf das +-Kästchen klicken, um sie zu öffnen). Ausgeschaltet, ist der ganze Baum zunächst offen.", L"Na lista \"Mover para\" do menu de um favorito, as pastas que contêm outras pastas começam recolhidas (clique na caixa + para abri-las). Desativado, toda a árvore começa aberta.", L"Nell'elenco \"Sposta in\" del menu di un segnalibro, le cartelle che contengono altre cartelle partono compresse (fai clic sulla casella + per aprirle). Disattivato, l'intero albero parte aperto."}},
    {{L"Keep the current location open in \"Move to\"", L"Mantener abierta la ubicación actual en \"Mover a\"", L"Garder l'emplacement actuel ouvert dans \"Déplacer vers\"", L"Aktuellen Ort in \"Verschieben nach\" geöffnet lassen", L"Manter aberto o local atual em \"Mover para\"", L"Mantieni aperta la posizione attuale in \"Sposta in\""}},
    {{L"With the folders collapsed, the branch that leads to the folder where the bookmark is now stays open, and that folder is highlighted with the Windows accent colour. Available only while \"Collapse folders in Move to\" is on.", L"Con las carpetas contraídas, la rama que lleva a la carpeta donde está ahora el marcador permanece abierta, y esa carpeta se resalta con el color de acento de Windows. Solo está disponible mientras \"Contraer las carpetas en Mover a\" esté activado.", L"Avec les dossiers réduits, la branche qui mène au dossier où se trouve actuellement le favori reste ouverte, et ce dossier est mis en évidence avec la couleur d'accentuation de Windows. Disponible uniquement lorsque \"Réduire les dossiers dans Déplacer vers\" est activé.", L"Bei zugeklappten Ordnern bleibt der Zweig, der zum aktuellen Ordner des Lesezeichens führt, geöffnet, und dieser Ordner wird mit der Windows-Akzentfarbe hervorgehoben. Nur verfügbar, solange \"Ordner in Verschieben nach zuklappen\" eingeschaltet ist.", L"Com as pastas recolhidas, o ramo que leva à pasta onde o favorito está agora permanece aberto, e essa pasta é destacada com a cor de destaque do Windows. Disponível apenas enquanto \"Recolher as pastas em Mover para\" estiver ativado.", L"Con le cartelle compresse, il ramo che porta alla cartella in cui si trova ora il segnalibro resta aperto e quella cartella è evidenziata con il colore di accento di Windows. Disponibile solo quando \"Comprimi le cartelle in Sposta in\" è attivo."}},
    {{L"Ask before adding or opening many items at once", L"Preguntar antes de añadir o abrir muchos elementos a la vez", L"Demander avant d’ajouter ou d’ouvrir de nombreux éléments à la fois", L"Vor dem Hinzufügen oder Öffnen vieler Elemente nachfragen", L"Perguntar antes de adicionar ou abrir muitos itens de uma vez", L"Chiedi prima di aggiungere o aprire molti elementi insieme"}},
    {{L"Ask when this many items or more are involved", L"Preguntar cuando intervengan tantos elementos o más", L"Demander à partir de ce nombre d’éléments", L"Nachfragen ab dieser Anzahl von Elementen", L"Perguntar quando houver esta quantidade de itens ou mais", L"Chiedi quando sono coinvolti almeno tanti elementi"}},
    {{L"Other", L"Otros", L"Autres", L"Weitere", L"Outros", L"Altro"}},
    {{L"Keyboard shortcuts", L"Atajos de teclado", L"Raccourcis clavier", L"Tastenkombinationen", L"Atalhos de teclado", L"Scorciatoie da tastiera"}},
    {{L"Diagnostics", L"Diagnóstico", L"Diagnostic", L"Diagnose", L"Diagnóstico", L"Diagnostica"}},
    {{L"Defaults", L"Restablecer", L"Par défaut", L"Standard", L"Padrões", L"Predefiniti"}},
    {{L"OK", L"Aceptar", L"OK", L"OK", L"OK", L"OK"}},
    {{L"Language", L"Idioma", L"Langue", L"Sprache", L"Idioma", L"Lingua"}},
    {{L"Automatic (system language)", L"Automático (idioma del sistema)", L"Automatique (langue du système)", L"Automatisch (Systemsprache)", L"Automático (idioma do sistema)", L"Automatico (lingua del sistema)"}},
    {{L"Follow Windows", L"Seguir Windows", L"Suivre Windows", L"Windows folgen", L"Seguir o Windows", L"Segui Windows"}},
    {{L"Light", L"Claro", L"Clair", L"Hell", L"Claro", L"Chiaro"}},
    {{L"Dark", L"Oscuro", L"Sombre", L"Dunkel", L"Escuro", L"Scuro"}},
    {{L"Off", L"Desactivado", L"Désactivé", L"Aus", L"Desativado", L"Disattivato"}},
    {{L"Individual bookmarks only", L"Solo marcadores individuales", L"Favoris individuels uniquement", L"Nur einzelne Lesezeichen", L"Somente favoritos individuais", L"Solo segnalibri singoli"}},
    {{L"Folders only", L"Solo carpetas", L"Dossiers uniquement", L"Nur Ordner", L"Somente pastas", L"Solo cartelle"}},
    {{L"Bookmarks and folders", L"Marcadores y carpetas", L"Favoris et dossiers", L"Lesezeichen und Ordner", L"Favoritos e pastas", L"Segnalibri e cartelle"}},
    {{L"Off (single click)", L"Desactivado (un clic)", L"Désactivé (un seul clic)", L"Aus (Einzelklick)", L"Desativado (um clique)", L"Disattivato (clic singolo)"}},
    {{L"Only bookmarks on the bar", L"Solo marcadores de la barra", L"Uniquement les favoris de la barre", L"Nur Lesezeichen in der Leiste", L"Somente favoritos da barra", L"Solo i segnalibri della barra"}},
    {{L"Bar and menus", L"Barra y menús", L"Barre et menus", L"Leiste und Menüs", L"Barra e menus", L"Barra e menu"}},
    {{L"Shows or hides the bookmarks bar in every File Explorer window. Bookmarks are kept when it is hidden.", L"Muestra u oculta la barra de marcadores en todas las ventanas del Explorador de archivos. Los marcadores se conservan al ocultarla.", L"Affiche ou masque la barre de favoris dans toutes les fenêtres de l’Explorateur de fichiers. Les favoris sont conservés lorsqu’elle est masquée.", L"Zeigt oder verbirgt die Lesezeichenleiste in jedem Explorer-Fenster. Die Lesezeichen bleiben beim Ausblenden erhalten.", L"Mostra ou oculta a barra de favoritos em todas as janelas do Explorador de Arquivos. Os favoritos são mantidos quando ela está oculta.", L"Mostra o nasconde la barra dei segnalibri in ogni finestra di Esplora file. I segnalibri vengono conservati quando è nascosta."}},
    {{L"Shows the star on the bar (drag it to move it): click it to bookmark or unbookmark the folder you are in. Ctrl+Shift+D does the same, with or without the button.", L"Muestra la estrella en la barra (arrástrala para moverla): púlsala para añadir o quitar la carpeta actual de los marcadores. Ctrl+Mayús+D hace lo mismo, con o sin el botón.", L"Affiche l’étoile dans la barre (faites-la glisser pour la déplacer) : cliquez dessus pour ajouter ou retirer le dossier actuel des favoris. Ctrl+Maj+D fait de même, avec ou sans le bouton.", L"Zeigt den Stern in der Leiste (zum Verschieben ziehen): Ein Klick fügt den aktuellen Ordner als Lesezeichen hinzu oder entfernt ihn. Strg+Umschalt+D tut dasselbe, mit oder ohne Schaltfläche.", L"Mostra a estrela na barra (arraste para movê-la): clique nela para adicionar ou remover a pasta atual dos favoritos. Ctrl+Shift+D faz o mesmo, com ou sem o botão.", L"Mostra la stella nella barra (trascinala per spostarla): fai clic per aggiungere o rimuovere la cartella corrente dai segnalibri. Ctrl+Maiusc+D fa lo stesso, con o senza il pulsante."}},
    {{L"Shows a gear on the bar (drag it to move it) that opens this window. Ctrl+Shift+comma opens it too, and so does the right-click menu of the bar.", L"Muestra un engranaje en la barra (arrástralo para moverlo) que abre esta ventana. Ctrl+Mayús+coma también la abre, y el menú contextual de la barra igualmente.", L"Affiche un engrenage dans la barre (faites-le glisser pour le déplacer) qui ouvre cette fenêtre. Ctrl+Maj+virgule l’ouvre aussi, tout comme le menu contextuel de la barre.", L"Zeigt ein Zahnrad in der Leiste (zum Verschieben ziehen), das dieses Fenster öffnet. Strg+Umschalt+Komma öffnet es ebenfalls, ebenso das Kontextmenü der Leiste.", L"Mostra uma engrenagem na barra (arraste para movê-la) que abre esta janela. Ctrl+Shift+vírgula também a abre, assim como o menu de contexto da barra.", L"Mostra un ingranaggio nella barra (trascinalo per spostarlo) che apre questa finestra. Anche Ctrl+Maiusc+virgola la apre, così come il menu contestuale della barra."}},
    {{L"When you add a bookmark (star, drag and drop) or edit an address, a path that starts with a known folder is saved with its variable: C:\\Users\\You\\Documents becomes %USERPROFILE%\\Documents, so it keeps working if the user name or the drive changes. Bookmarks that already exist are not changed.", L"Al añadir un marcador (estrella, arrastrar y soltar) o editar una dirección, una ruta que empieza con una carpeta conocida se guarda con su variable: C:\\Users\\Tú\\Documents pasa a ser %USERPROFILE%\\Documents, así sigue funcionando si cambia el nombre de usuario o la unidad. Los marcadores que ya existen no se modifican.", L"Lorsque vous ajoutez un favori (étoile, glisser-déposer) ou modifiez une adresse, un chemin commençant par un dossier connu est enregistré avec sa variable : C:\\Users\\Vous\\Documents devient %USERPROFILE%\\Documents, ce qui continue de fonctionner si le nom d’utilisateur ou le lecteur change. Les favoris existants ne sont pas modifiés.", L"Beim Hinzufügen eines Lesezeichens (Stern, Drag & Drop) oder beim Bearbeiten einer Adresse wird ein Pfad, der mit einem bekannten Ordner beginnt, mit seiner Variablen gespeichert: C:\\Users\\Du\\Documents wird zu %USERPROFILE%\\Documents und funktioniert so auch, wenn sich Benutzername oder Laufwerk ändern. Vorhandene Lesezeichen werden nicht geändert.", L"Ao adicionar um favorito (estrela, arrastar e soltar) ou editar um endereço, um caminho que começa com uma pasta conhecida é salvo com a sua variável: C:\\Users\\Você\\Documents passa a ser %USERPROFILE%\\Documents e continua funcionando se o nome de usuário ou a unidade mudar. Os favoritos já existentes não são alterados.", L"Quando aggiungi un segnalibro (stella, trascinamento) o modifichi un indirizzo, un percorso che inizia con una cartella nota viene salvato con la sua variabile: C:\\Users\\Tu\\Documents diventa %USERPROFILE%\\Documents, così continua a funzionare se cambia il nome utente o l’unità. I segnalibri già esistenti non vengono modificati."}},
    {{L"Height of the bar, in pixels at 100% display scaling (20 to 64). It grows with the Windows scaling.", L"Altura de la barra, en píxeles con una escala de pantalla del 100 % (de 20 a 64). Crece con la escala de Windows.", L"Hauteur de la barre, en pixels à une mise à l’échelle de 100 % (de 20 à 64). Elle augmente avec la mise à l’échelle de Windows.", L"Höhe der Leiste in Pixeln bei 100 % Skalierung (20 bis 64). Sie wächst mit der Windows-Skalierung.", L"Altura da barra, em pixels com escala de exibição de 100% (de 20 a 64). Ela cresce com a escala do Windows.", L"Altezza della barra, in pixel con scala dello schermo al 100% (da 20 a 64). Cresce con la scala di Windows."}},
    {{L"Space (in device-independent pixels, 0 to 6) the bar overlaps the Explorer header above it. Raise it if you see a thin gap between the bar and the toolbar; lower it if the bar covers part of the toolbar.", L"Espacio (en píxeles independientes del dispositivo, de 0 a 6) que la barra se superpone al encabezado del Explorador que tiene encima. Súbelo si ves un hueco fino entre la barra y la barra de herramientas; bájalo si la barra tapa parte de la barra de herramientas.", L"Espace (en pixels indépendants de l’appareil, de 0 à 6) dont la barre chevauche l’en-tête de l’Explorateur situé au-dessus. Augmentez-le si vous voyez un mince interstice entre la barre et la barre d’outils ; diminuez-le si la barre masque une partie de la barre d’outils.", L"Abstand (in geräteunabhängigen Pixeln, 0 bis 6), um den die Leiste den darüberliegenden Explorer-Kopfbereich überlappt. Erhöhe ihn, wenn zwischen Leiste und Symbolleiste ein schmaler Spalt zu sehen ist; verringere ihn, wenn die Leiste einen Teil der Symbolleiste verdeckt.", L"Espaço (em pixels independentes de dispositivo, de 0 a 6) em que a barra se sobrepõe ao cabeçalho do Explorador acima dela. Aumente se vir uma fresta entre a barra e a barra de ferramentas; diminua se a barra cobrir parte da barra de ferramentas.", L"Spazio (in pixel indipendenti dal dispositivo, da 0 a 6) di cui la barra si sovrappone all’intestazione di Esplora file sopra di essa. Aumentalo se vedi una sottile fessura tra la barra e la barra degli strumenti; diminuiscilo se la barra copre parte della barra degli strumenti."}},
    {{L"Colours of the bar, its menus and these windows. \"Follow Windows\" uses the system light or dark mode; Light and Dark force one of them.", L"Colores de la barra, de sus menús y de estas ventanas. \"Seguir Windows\" usa el modo claro u oscuro del sistema; Claro y Oscuro fuerzan uno de ellos.", L"Couleurs de la barre, de ses menus et de ces fenêtres. « Suivre Windows » utilise le mode clair ou sombre du système ; Clair et Sombre en imposent un.", L"Farben der Leiste, ihrer Menüs und dieser Fenster. \"Windows folgen\" verwendet den hellen oder dunklen Systemmodus; Hell und Dunkel erzwingen einen davon.", L"Cores da barra, de seus menus e destas janelas. \"Seguir o Windows\" usa o modo claro ou escuro do sistema; Claro e Escuro forçam um deles.", L"Colori della barra, dei suoi menu e di queste finestre. \"Segui Windows\" usa la modalità chiara o scura del sistema; Chiaro e Scuro ne impongono una."}},
    {{L"Paints the star and the coloured part of the menu icons with your Windows accent colour. When off, they use the colour of the text.", L"Pinta la estrella y la parte coloreada de los iconos de los menús con tu color de énfasis de Windows. Si está desactivado, usan el color del texto.", L"Peint l’étoile et la partie colorée des icônes des menus avec votre couleur d’accentuation Windows. Désactivé, elles utilisent la couleur du texte.", L"Färbt den Stern und den farbigen Teil der Menüsymbole mit deiner Windows-Akzentfarbe. Ist die Option aus, wird die Textfarbe verwendet.", L"Pinta a estrela e a parte colorida dos ícones dos menus com a sua cor de destaque do Windows. Desativado, usam a cor do texto.", L"Colora la stella e la parte colorata delle icone dei menu con il colore di accento di Windows. Se disattivato, usano il colore del testo."}},
    {{L"Shows only the icon (no name) for the chosen kind of entry on the bar, to fit more of them. The name and address appear in a tooltip when the pointer rests on the icon.", L"Muestra solo el icono (sin nombre) para el tipo de entrada elegido en la barra, para que quepan más. El nombre y la dirección aparecen en una descripción emergente al dejar el puntero sobre el icono.", L"Affiche uniquement l’icône (sans nom) pour le type d’entrée choisi dans la barre, afin d’en faire tenir davantage. Le nom et l’adresse apparaissent dans une info-bulle lorsque le pointeur reste sur l’icône.", L"Zeigt für die gewählte Art von Einträgen nur das Symbol (ohne Namen) in der Leiste, damit mehr hineinpassen. Name und Adresse erscheinen in einem Tooltip, wenn der Zeiger auf dem Symbol verweilt.", L"Mostra apenas o ícone (sem nome) para o tipo de entrada escolhido na barra, para caber mais. O nome e o endereço aparecem em uma dica quando o ponteiro fica sobre o ícone.", L"Mostra solo l’icona (senza nome) per il tipo di voce scelto nella barra, per farne stare di più. Il nome e l’indirizzo compaiono in un suggerimento quando il puntatore si ferma sull’icona."}},
    {{L"Off: one click opens a bookmark. Only bookmarks on the bar: they need a double click, so a single click can be used to select or drag them. Bar and menus: the double click also applies inside folder menus. Folders always open with one click.", L"Desactivado: un clic abre un marcador. Solo marcadores de la barra: necesitan doble clic, así un solo clic sirve para seleccionarlos o arrastrarlos. Barra y menús: el doble clic también se aplica dentro de los menús de carpetas. Las carpetas siempre se abren con un clic.", L"Désactivé : un clic ouvre un favori. Uniquement les favoris de la barre : ils demandent un double-clic, ce qui laisse le simple clic pour les sélectionner ou les faire glisser. Barre et menus : le double-clic s’applique aussi dans les menus des dossiers. Les dossiers s’ouvrent toujours d’un seul clic.", L"Aus: Ein Klick öffnet ein Lesezeichen. Nur Lesezeichen in der Leiste: Sie benötigen einen Doppelklick, sodass ein Einzelklick zum Auswählen oder Ziehen genutzt werden kann. Leiste und Menüs: Der Doppelklick gilt auch in Ordnermenüs. Ordner öffnen sich immer mit einem Klick.", L"Desativado: um clique abre um favorito. Somente favoritos da barra: exigem clique duplo, assim um único clique serve para selecioná-los ou arrastá-los. Barra e menus: o clique duplo também vale dentro dos menus de pastas. As pastas sempre abrem com um clique.", L"Disattivato: un clic apre un segnalibro. Solo i segnalibri della barra: richiedono un doppio clic, così un clic singolo serve a selezionarli o trascinarli. Barra e menu: il doppio clic vale anche nei menu delle cartelle. Le cartelle si aprono sempre con un clic."}},
    {{L"Asks for confirmation before adding several items by one drop, or opening many bookmarks at once (\"Open all\"), so a slip does not flood the bar or the tabs.", L"Pide confirmación antes de añadir varios elementos de una sola vez al soltarlos, o de abrir muchos marcadores a la vez (\"Abrir todo\"), para que un descuido no inunde la barra o las pestañas.", L"Demande confirmation avant d’ajouter plusieurs éléments en un seul dépôt ou d’ouvrir de nombreux favoris à la fois (« Tout ouvrir »), afin qu’un faux geste n’inonde pas la barre ou les onglets.", L"Fragt nach, bevor mehrere Elemente mit einem Ablegen hinzugefügt oder viele Lesezeichen auf einmal geöffnet werden (\"Alle öffnen\"), damit ein Versehen nicht die Leiste oder die Tabs überflutet.", L"Pede confirmação antes de adicionar vários itens de uma vez ao soltá-los, ou de abrir muitos favoritos de uma vez (\"Abrir tudo\"), para que um descuido não inunde a barra ou as abas.", L"Chiede conferma prima di aggiungere più elementi con un solo rilascio o di aprire molti segnalibri insieme (\"Apri tutto\"), così una svista non inonda la barra o le schede."}},
    {{L"The question above appears when at least this many items (1 to 500) are involved.", L"La pregunta anterior aparece cuando intervienen al menos tantos elementos (de 1 a 500).", L"La question ci-dessus apparaît lorsqu’au moins ce nombre d’éléments (de 1 à 500) sont concernés.", L"Die obige Frage erscheint, wenn mindestens so viele Elemente (1 bis 500) betroffen sind.", L"A pergunta acima aparece quando pelo menos esta quantidade de itens (de 1 a 500) está envolvida.", L"La domanda sopra compare quando sono coinvolti almeno tanti elementi (da 1 a 500)."}},
    {{L"Ctrl+Shift+D: bookmark or unbookmark the current folder\n", L"Ctrl+Mayús+D: añadir o quitar la carpeta actual de los marcadores\n", L"Ctrl+Maj+D : ajouter ou retirer le dossier actuel des favoris\n", L"Strg+Umschalt+D: aktuellen Ordner als Lesezeichen setzen oder entfernen\n", L"Ctrl+Shift+D: adicionar ou remover a pasta atual dos favoritos\n", L"Ctrl+Maiusc+D: aggiungi o rimuovi la cartella corrente dai segnalibri\n"}},
    {{L"Ctrl+Shift+B: show or hide the bar\n", L"Ctrl+Mayús+B: mostrar u ocultar la barra\n", L"Ctrl+Maj+B : afficher ou masquer la barre\n", L"Strg+Umschalt+B: Leiste ein- oder ausblenden\n", L"Ctrl+Shift+B: mostrar ou ocultar a barra\n", L"Ctrl+Maiusc+B: mostra o nascondi la barra\n"}},
    {{L"Ctrl+Shift+O: bookmark manager\n", L"Ctrl+Mayús+O: administrador de marcadores\n", L"Ctrl+Maj+O : gestionnaire de favoris\n", L"Strg+Umschalt+O: Lesezeichen-Manager\n", L"Ctrl+Shift+O: gerenciador de favoritos\n", L"Ctrl+Maiusc+O: gestione segnalibri\n"}},
    {{L"Ctrl+Shift+comma: settings window\n", L"Ctrl+Mayús+coma: ventana de ajustes\n", L"Ctrl+Maj+virgule : fenêtre des paramètres\n", L"Strg+Umschalt+Komma: Einstellungsfenster\n", L"Ctrl+Shift+vírgula: janela de configurações\n", L"Ctrl+Maiusc+virgola: finestra delle impostazioni\n"}},
    {{L"Ctrl+Shift+Z: undo the last bookmark change\n", L"Ctrl+Mayús+Z: deshacer el último cambio de marcadores\n", L"Ctrl+Maj+Z : annuler la dernière modification des favoris\n", L"Strg+Umschalt+Z: letzte Lesezeichenänderung rückgängig machen\n", L"Ctrl+Shift+Z: desfazer a última alteração de favoritos\n", L"Ctrl+Maiusc+Z: annulla l’ultima modifica dei segnalibri\n"}},
    {{L"Ctrl+Shift+Y: redo it\n", L"Ctrl+Mayús+Y: rehacerlo\n", L"Ctrl+Maj+Y : la rétablir\n", L"Strg+Umschalt+Y: wiederholen\n", L"Ctrl+Shift+Y: refazê-la\n", L"Ctrl+Maiusc+Y: ripetila\n"}},
    {{L"Alt+1 to Alt+8: open the 1st to 8th bookmark\n", L"Alt+1 a Alt+8: abrir del 1.º al 8.º marcador\n", L"Alt+1 à Alt+8 : ouvrir du 1er au 8e favori\n", L"Alt+1 bis Alt+8: 1. bis 8. Lesezeichen öffnen\n", L"Alt+1 a Alt+8: abrir do 1º ao 8º favorito\n", L"Alt+1 – Alt+8: apri dal 1º all’8º segnalibro\n"}},
    {{L"Alt+9: open the last bookmark", L"Alt+9: abrir el último marcador", L"Alt+9 : ouvrir le dernier favori", L"Alt+9: letztes Lesezeichen öffnen", L"Alt+9: abrir o último favorito", L"Alt+9: apri l’ultimo segnalibro"}},
    {{L"Ctrl+click or middle click: open in a new tab (folders)\n", L"Ctrl+clic o clic central: abrir en una pestaña nueva (carpetas)\n", L"Ctrl+clic ou clic central : ouvrir dans un nouvel onglet (dossiers)\n", L"Strg+Klick oder Mittelklick: in neuem Tab öffnen (Ordner)\n", L"Ctrl+clique ou clique do meio: abrir numa nova guia (pastas)\n", L"Ctrl+clic o clic centrale: apri in una nuova scheda (cartelle)\n"}},
    {{L"Shift+click: open in a new window (folders)\n", L"Mayús+clic: abrir en una ventana nueva (carpetas)\n", L"Maj+clic : ouvrir dans une nouvelle fenêtre (dossiers)\n", L"Umschalt+Klick: in neuem Fenster öffnen (Ordner)\n", L"Shift+clique: abrir numa nova janela (pastas)\n", L"Maiusc+clic: apri in una nuova finestra (cartelle)\n"}},
    {{L"Middle click on a folder: open all its bookmarks in tabs\n", L"Clic central en una carpeta: abrir todos sus marcadores en pestañas\n", L"Clic central sur un dossier : tout ouvrir dans des onglets\n", L"Mittelklick auf einen Ordner: alle Lesezeichen in Tabs öffnen\n", L"Clique do meio numa pasta: abrir todos os favoritos em guias\n", L"Clic centrale su una cartella: apri tutti i segnalibri in schede\n"}},
    {{L"Ctrl+drag inside the bar: copy instead of move\n", L"Ctrl+arrastrar dentro de la barra: copiar en lugar de mover\n", L"Ctrl+glisser dans la barre : copier au lieu de déplacer\n", L"Strg+Ziehen in der Leiste: kopieren statt verschieben\n", L"Ctrl+arrastar na barra: copiar em vez de mover\n", L"Ctrl+trascina nella barra: copia invece di spostare\n"}},
    {{L"Drop on the tab strip or the toolbar: open in tabs\n", L"Soltar en la franja de pestañas o la barra de herramientas: abrir en pestañas\n", L"Déposer sur la zone des onglets ou la barre d'outils : ouvrir dans des onglets\n", L"Auf Tab-Leiste oder Symbolleiste ablegen: in Tabs öffnen\n", L"Soltar na faixa de guias ou na barra de ferramentas: abrir em guias\n", L"Rilascia sulla barra delle schede o degli strumenti: apri in schede\n"}},
    {{L"Shift+drop on the tab strip or the toolbar: open in a new window\n", L"Mayús+soltar en la franja de pestañas o la barra de herramientas: abrir en una ventana nueva\n", L"Maj+déposer sur la zone des onglets ou la barre d'outils : ouvrir dans une nouvelle fenêtre\n", L"Umschalt+Ablegen auf Tab-Leiste oder Symbolleiste: in neuem Fenster öffnen\n", L"Shift+soltar na faixa de guias ou na barra de ferramentas: abrir numa nova janela\n", L"Maiusc+rilascia sulla barra delle schede o degli strumenti: apri in una nuova finestra\n"}},
    {{L"Ctrl+drop outside the window: open in a new tab\n", L"Ctrl+soltar fuera de la ventana: abrir en una pestaña nueva\n", L"Ctrl+déposer hors de la fenêtre : ouvrir dans un nouvel onglet\n", L"Strg+Ablegen außerhalb des Fensters: in neuem Tab öffnen\n", L"Ctrl+soltar fora da janela: abrir numa nova guia\n", L"Ctrl+rilascia fuori dalla finestra: apri in una nuova scheda\n"}},
    {{L"Shift+drop outside the window: open in a new window\n", L"Mayús+soltar fuera de la ventana: abrir en una ventana nueva\n", L"Maj+déposer hors de la fenêtre : ouvrir dans une nouvelle fenêtre\n", L"Umschalt+Ablegen außerhalb des Fensters: in neuem Fenster öffnen\n", L"Shift+soltar fora da janela: abrir numa nova janela\n", L"Maiusc+rilascia fuori dalla finestra: apri in una nuova finestra\n"}},
    {{L"Drop on a folder of Explorer: copy it there\n", L"Soltar en una carpeta del Explorador: copiarlo allí\n", L"Déposer sur un dossier de l'Explorateur : l'y copier\n", L"Auf einen Ordner des Explorers ablegen: dorthin kopieren\n", L"Soltar numa pasta do Explorador: copiar para lá\n", L"Rilascia su una cartella di Esplora file: copia lì\n"}},
    {{L"Alt+drag out of the bar: delete (if enabled)\n", L"Alt+arrastrar fuera de la barra: eliminar (si está activado)\n", L"Alt+glisser hors de la barre : supprimer (si activé)\n", L"Alt+Ziehen aus der Leiste: löschen (wenn aktiviert)\n", L"Alt+arrastar para fora da barra: eliminar (se ativado)\n", L"Alt+trascina fuori dalla barra: elimina (se attivo)\n"}},
    {{L"Shift+drop a folder on the bar: import it with its subfolders", L"Mayús+soltar una carpeta en la barra: importarla con sus subcarpetas", L"Maj+déposer un dossier sur la barre : l'importer avec ses sous-dossiers", L"Umschalt+Ordner auf die Leiste ablegen: mit Unterordnern importieren", L"Shift+soltar uma pasta na barra: importá-la com as subpastas", L"Maiusc+rilascia una cartella sulla barra: importala con le sottocartelle"}},
    {{L"Writes extra information (self-tests, layout and icon decisions) to the Windhawk log. Only useful to find a problem; leave it off otherwise.", L"Escribe información adicional (autopruebas, decisiones de diseño e iconos) en el registro de Windhawk. Solo sirve para encontrar un problema; déjalo desactivado en otro caso.", L"Écrit des informations supplémentaires (auto-tests, décisions de mise en page et d’icônes) dans le journal de Windhawk. Utile uniquement pour trouver un problème ; laissez-le désactivé sinon.", L"Schreibt zusätzliche Informationen (Selbsttests, Layout- und Symbolentscheidungen) in das Windhawk-Protokoll. Nur zur Fehlersuche nützlich; sonst ausgeschaltet lassen.", L"Grava informações extras (autotestes, decisões de layout e de ícones) no log do Windhawk. Só é útil para encontrar um problema; deixe desativado nos demais casos.", L"Scrive informazioni aggiuntive (autotest, decisioni su layout e icone) nel log di Windhawk. Utile solo per trovare un problema; altrimenti lascialo disattivato."}},
    {{L"Puts every option back to its default value in this window. Nothing is saved until you press OK.", L"Devuelve todas las opciones a su valor predeterminado en esta ventana. No se guarda nada hasta que pulses Aceptar.", L"Remet toutes les options à leur valeur par défaut dans cette fenêtre. Rien n’est enregistré tant que vous n’appuyez pas sur OK.", L"Setzt in diesem Fenster alle Optionen auf ihre Standardwerte zurück. Gespeichert wird erst, wenn du auf OK klickst.", L"Restaura todas as opções para o valor padrão nesta janela. Nada é salvo até você pressionar OK.", L"Riporta tutte le opzioni ai valori predefiniti in questa finestra. Nulla viene salvato finché non premi OK."}},
    {{L"Saves the settings and closes this window.", L"Guarda los ajustes y cierra esta ventana.", L"Enregistre les paramètres et ferme cette fenêtre.", L"Speichert die Einstellungen und schließt dieses Fenster.", L"Salva as configurações e fecha esta janela.", L"Salva le impostazioni e chiude questa finestra."}},
    {{L"Closes this window and discards the changes made here.", L"Cierra esta ventana y descarta los cambios hechos aquí.", L"Ferme cette fenêtre et annule les modifications effectuées ici.", L"Schließt dieses Fenster und verwirft die hier vorgenommenen Änderungen.", L"Fecha esta janela e descarta as alterações feitas aqui.", L"Chiude questa finestra e scarta le modifiche fatte qui."}},
    {{L"Chooses the language of the bar, its menus and these windows. \"Automatic\" follows the display language of Windows.", L"Elige el idioma de la barra, de sus menús y de estas ventanas. \"Automático\" sigue el idioma de visualización de Windows.", L"Choisit la langue de la barre, de ses menus et de ces fenêtres. « Automatique » suit la langue d’affichage de Windows.", L"Legt die Sprache der Leiste, ihrer Menüs und dieser Fenster fest. \"Automatisch\" folgt der Anzeigesprache von Windows.", L"Escolhe o idioma da barra, de seus menus e destas janelas. \"Automático\" segue o idioma de exibição do Windows.", L"Sceglie la lingua della barra, dei suoi menu e di queste finestre. \"Automatico\" segue la lingua di visualizzazione di Windows."}},
    {{L"Bookmark manager", L"Administrador de marcadores", L"Gestionnaire de favoris", L"Lesezeichen-Manager", L"Gerenciador de favoritos", L"Gestione segnalibri"}},
    {{L"Bookmark manager - unsaved changes", L"Administrador de marcadores - cambios sin guardar", L"Gestionnaire de favoris - modifications non enregistrées", L"Lesezeichen-Manager – ungespeicherte Änderungen", L"Gerenciador de favoritos - alterações não salvas", L"Gestione segnalibri - modifiche non salvate"}},
    {{L"Up", L"Subir", L"Monter", L"Nach oben", L"Subir", L"Su"}},
    {{L"Down", L"Bajar", L"Descendre", L"Nach unten", L"Descer", L"Giù"}},
    {{L"Top", L"Al inicio", L"Début", L"Anfang", L"Início", L"In cima"}},
    {{L"Bottom", L"Al final", L"Fin", L"Ende", L"Fim", L"In fondo"}},
    {{L"New \x25BE", L"Nuevo \x25BE", L"Nouveau \x25BE", L"Neu \x25BE", L"Novo \x25BE", L"Nuovo \x25BE"}},
    {{L"Sort \x25BE", L"Ordenar \x25BE", L"Trier \x25BE", L"Sortieren \x25BE", L"Ordenar \x25BE", L"Ordina \x25BE"}},
    {{L"Reverse order", L"Orden inverso", L"Ordre inverse", L"Umgekehrte Reihenfolge", L"Ordem inversa", L"Ordine inverso"}},
    {{L"Folders first", L"Carpetas primero", L"Dossiers en premier", L"Ordner zuerst", L"Pastas primeiro", L"Cartelle per prime"}},
    {{L"Check links \x25BE", L"Comprobar vínculos \x25BE", L"Vérifier les liens \x25BE", L"Links prüfen \x25BE", L"Verificar links \x25BE", L"Controlla collegamenti \x25BE"}},
    {{L"Name", L"Nombre", L"Nom", L"Name", L"Nome", L"Nome"}},
    {{L"Address", L"Dirección", L"Adresse", L"Adresse", L"Endereço", L"Indirizzo"}},
    {{L"Import…", L"Importar…", L"Importer…", L"Importieren…", L"Importar…", L"Importa…"}},
    {{L"Export…", L"Exportar…", L"Exporter…", L"Exportieren…", L"Exportar…", L"Esporta…"}},
    {{L"\x2014\x2014\x2014  Separator  \x2014\x2014\x2014", L"\x2014\x2014\x2014  Separador  \x2014\x2014\x2014", L"\x2014\x2014\x2014  Séparateur  \x2014\x2014\x2014", L"\x2014\x2014\x2014  Trennlinie  \x2014\x2014\x2014", L"\x2014\x2014\x2014  Separador  \x2014\x2014\x2014", L"\x2014\x2014\x2014  Separatore  \x2014\x2014\x2014"}},
    {{L"Folder…", L"Carpeta…", L"Dossier…", L"Ordner…", L"Pasta…", L"Cartella…"}},
    {{L"Separator", L"Separador", L"Séparateur", L"Trennlinie", L"Separador", L"Separatore"}},
    {{L"By name", L"Por nombre", L"Par nom", L"Nach Name", L"Por nome", L"Per nome"}},
    {{L"By address (site or path)", L"Por dirección (sitio o ruta)", L"Par adresse (site ou chemin)", L"Nach Adresse (Website oder Pfad)", L"Por endereço (site ou caminho)", L"Per indirizzo (sito o percorso)"}},
    {{L"By type", L"Por tipo", L"Par type", L"Nach Typ", L"Por tipo", L"Per tipo"}},
    {{L"Keep the current order", L"Mantener el orden actual", L"Conserver l’ordre actuel", L"Aktuelle Reihenfolge beibehalten", L"Manter a ordem atual", L"Mantieni l’ordine attuale"}},
    {{L"Top level", L"Nivel superior", L"Niveau supérieur", L"Oberste Ebene", L"Nível superior", L"Livello principale"}},
    {{L"This folder", L"Esta carpeta", L"Ce dossier", L"Dieser Ordner", L"Esta pasta", L"Questa cartella"}},
    {{L"Top level and every folder", L"Nivel superior y todas las carpetas", L"Niveau supérieur et tous les dossiers", L"Oberste Ebene und alle Ordner", L"Nível superior e todas as pastas", L"Livello principale e tutte le cartelle"}},
    {{L"This folder and its subfolders", L"Esta carpeta y sus subcarpetas", L"Ce dossier et ses sous-dossiers", L"Dieser Ordner und seine Unterordner", L"Esta pasta e suas subpastas", L"Questa cartella e le sue sottocartelle"}},
    {{L"Everything", L"Todo", L"Tout", L"Alles", L"Tudo", L"Tutto"}},
    {{L"(top level)", L"(nivel superior)", L"(niveau supérieur)", L"(oberste Ebene)", L"(nível superior)", L"(livello principale)"}},
    {{L"Set %d", L"Grupo %d", L"Groupe %d", L"Gruppe %d", L"Grupo %d", L"Gruppo %d"}},
    {{L"%d set(s) of duplicates found. The extra copies are selected: \"Delete selected\" removes them and keeps the first of each set.", L"Se encontraron %d grupo(s) de duplicados. Las copias sobrantes están seleccionadas: \"Eliminar selección\" las quita y conserva la primera de cada grupo.", L"%d groupe(s) de doublons trouvé(s). Les copies en trop sont sélectionnées : « Supprimer la sélection » les supprime et conserve la première de chaque groupe.", L"%d Gruppe(n) von Duplikaten gefunden. Die überzähligen Kopien sind ausgewählt: \"Auswahl löschen\" entfernt sie und behält jeweils das erste.", L"%d grupo(s) de duplicatas encontrado(s). As cópias extras estão selecionadas: \"Excluir selecionados\" as remove e mantém a primeira de cada grupo.", L"Trovati %d gruppo/i di duplicati. Le copie in più sono selezionate: \"Elimina selezionati\" le rimuove e mantiene la prima di ogni gruppo."}},
    {{L"Compared ignoring capital letters, a final slash and \"www.\". Web pages that differ in the part after the address are not duplicates.", L"Se comparan sin distinguir mayúsculas, sin la barra final y sin \"www.\". Las páginas web que difieren en la parte posterior a la dirección no son duplicados.", L"Comparaison sans tenir compte des majuscules, d’une barre oblique finale ni de « www. ». Les pages web qui diffèrent après l’adresse ne sont pas des doublons.", L"Verglichen wird ohne Beachtung der Groß-/Kleinschreibung, eines abschließenden Schrägstrichs und von \"www.\". Webseiten, die sich im Teil nach der Adresse unterscheiden, sind keine Duplikate.", L"Comparados sem diferenciar maiúsculas, sem a barra final e sem \"www.\". Páginas da web que diferem na parte após o endereço não são duplicatas.", L"Il confronto ignora le maiuscole, la barra finale e \"www.\". Le pagine web che differiscono nella parte dopo l’indirizzo non sono duplicati."}},
    {{L"%d link(s) point to something that does not exist.", L"%d vínculo(s) apuntan a algo que no existe.", L"%d lien(s) pointent vers un élément qui n’existe pas.", L"%d Link(s) verweisen auf etwas, das nicht existiert.", L"%d link(s) apontam para algo que não existe.", L"%d collegamento/i puntano a qualcosa che non esiste."}},
    {{L"Not checked: web links, shell items and %d link(s) on network or removable drives (they may only be offline).", L"Sin comprobar: vínculos web, elementos del shell y %d vínculo(s) en unidades de red o extraíbles (puede que solo estén sin conexión).", L"Non vérifiés : liens web, éléments du shell et %d lien(s) sur des lecteurs réseau ou amovibles (ils peuvent simplement être hors ligne).", L"Nicht geprüft: Weblinks, Shell-Elemente und %d Link(s) auf Netzwerk- oder Wechsellaufwerken (sie sind möglicherweise nur offline).", L"Não verificados: links da web, itens do shell e %d link(s) em unidades de rede ou removíveis (podem estar apenas offline).", L"Non controllati: collegamenti web, elementi della shell e %d collegamento/i su unità di rete o rimovibili (potrebbero essere solo offline)."}},
    {{L"An environment variable in the address is not defined", L"Una variable de entorno de la dirección no está definida", L"Une variable d’environnement de l’adresse n’est pas définie", L"Eine Umgebungsvariable in der Adresse ist nicht definiert", L"Uma variável de ambiente no endereço não está definida", L"Una variabile d’ambiente nell’indirizzo non è definita"}},
    {{L"Does not exist", L"No existe", L"N’existe pas", L"Existiert nicht", L"Não existe", L"Non esiste"}},
    {{L"Duplicate bookmarks", L"Marcadores duplicados", L"Favoris en double", L"Doppelte Lesezeichen", L"Favoritos duplicados", L"Segnalibri duplicati"}},
    {{L"Broken links", L"Vínculos rotos", L"Liens rompus", L"Defekte Links", L"Links quebrados", L"Collegamenti interrotti"}},
    {{L"Go to", L"Ir a", L"Aller à", L"Gehe zu", L"Ir para", L"Vai a"}},
    {{L"Delete selected", L"Eliminar selección", L"Supprimer la sélection", L"Auswahl löschen", L"Excluir selecionados", L"Elimina selezionati"}},
    {{L"Close", L"Cerrar", L"Fermer", L"Schließen", L"Fechar", L"Chiudi"}},
    {{L"Folder", L"Carpeta", L"Dossier", L"Ordner", L"Pasta", L"Cartella"}},
    {{L"Problem", L"Problema", L"Problème", L"Problem", L"Problema", L"Problema"}},
    {{L"Set", L"Grupo", L"Groupe", L"Gruppe", L"Grupo", L"Gruppo"}},
    {{L"Select one or more entries. Double-click or Go to shows the first selected one in the manager.", L"Selecciona una o varias entradas. Con doble clic o Ir a se muestra la primera seleccionada en el administrador.", L"Sélectionnez une ou plusieurs entrées. Un double-clic ou Aller à affiche la première entrée sélectionnée dans le gestionnaire.", L"Wähle einen oder mehrere Einträge. Doppelklick oder „Gehe zu“ zeigt den ersten ausgewählten im Manager an.", L"Selecione uma ou mais entradas. Clique duplo ou Ir para mostra a primeira selecionada no gerenciador.", L"Seleziona una o più voci. Doppio clic o Vai a mostra la prima selezionata nella gestione."}},
    {{L"Closes this window and selects the first selected entry in the manager tree.", L"Cierra esta ventana y selecciona la primera entrada seleccionada en el árbol del administrador.", L"Ferme cette fenêtre et sélectionne la première entrée sélectionnée dans l’arborescence du gestionnaire.", L"Schließt dieses Fenster und wählt den ersten ausgewählten Eintrag in der Baumansicht des Managers aus.", L"Fecha esta janela e seleciona a primeira entrada selecionada na árvore do gerenciador.", L"Chiude questa finestra e seleziona la prima voce selezionata nell’albero della gestione."}},
    {{L"Removes the selected entries from the manager. Nothing is final until you press OK in the manager; Cancel there discards it.", L"Quita las entradas seleccionadas del administrador. Nada es definitivo hasta que pulses Aceptar en el administrador; Cancelar allí lo descarta.", L"Retire les entrées sélectionnées du gestionnaire. Rien n’est définitif tant que vous n’appuyez pas sur OK dans le gestionnaire ; Annuler l’abandonne.", L"Entfernt die ausgewählten Einträge aus dem Manager. Endgültig ist erst, wenn du im Manager auf OK klickst; Abbrechen verwirft es.", L"Remove as entradas selecionadas do gerenciador. Nada é definitivo até você pressionar OK no gerenciador; Cancelar lá descarta.", L"Rimuove le voci selezionate dalla gestione. Nulla è definitivo finché non premi OK nella gestione; Annulla lo scarta."}},
    {{L"Closes this window.", L"Cierra esta ventana.", L"Ferme cette fenêtre.", L"Schließt dieses Fenster.", L"Fecha esta janela.", L"Chiude questa finestra."}},
    {{L"Find duplicate bookmarks…", L"Buscar marcadores duplicados…", L"Rechercher les favoris en double…", L"Doppelte Lesezeichen suchen…", L"Localizar favoritos duplicados…", L"Trova segnalibri duplicati…"}},
    {{L"Find broken links…", L"Buscar vínculos rotos…", L"Rechercher les liens rompus…", L"Defekte Links suchen…", L"Localizar links quebrados…", L"Trova collegamenti interrotti…"}},
    {{L"No duplicate bookmarks found.", L"No se encontraron marcadores duplicados.", L"Aucun favori en double trouvé.", L"Keine doppelten Lesezeichen gefunden.", L"Nenhum favorito duplicado encontrado.", L"Nessun segnalibro duplicato trovato."}},
    {{L"No broken links found.", L"No se encontraron vínculos rotos.", L"Aucun lien rompu trouvé.", L"Keine defekten Links gefunden.", L"Nenhum link quebrado encontrado.", L"Nessun collegamento interrotto trovato."}},
    {{L"Check links", L"Comprobar vínculos", L"Vérifier les liens", L"Links prüfen", L"Verificar links", L"Controlla collegamenti"}},
    {{L"Delete the folder \"%.100ls\" and the %d bookmark(s) in it?", L"¿Eliminar la carpeta \"%.100ls\" y los %d marcador(es) que contiene?", L"Supprimer le dossier \"%.100ls\" et les %d favori(s) qu’il contient ?", L"Den Ordner \"%.100ls\" und die darin enthaltenen %d Lesezeichen löschen?", L"Excluir a pasta \"%.100ls\" e os %d favorito(s) que ela contém?", L"Eliminare la cartella \"%.100ls\" e i %d segnalibro/i al suo interno?"}},
    {{L"Delete the folder \"%ls\" and the %d bookmark(s) inside it?", L"¿Eliminar la carpeta \"%ls\" y los %d marcador(es) que contiene?", L"Supprimer le dossier \"%ls\" et les %d favori(s) qu’il contient ?", L"Den Ordner \"%ls\" und die darin enthaltenen %d Lesezeichen löschen?", L"Excluir a pasta \"%ls\" e os %d favorito(s) que ela contém?", L"Eliminare la cartella \"%ls\" e i %d segnalibro/i al suo interno?"}},
    {{L"Delete folder", L"Eliminar carpeta", L"Supprimer le dossier", L"Ordner löschen", L"Excluir pasta", L"Elimina cartella"}},
    {{L"A folder needs a name.", L"Una carpeta necesita un nombre.", L"Un dossier doit avoir un nom.", L"Ein Ordner braucht einen Namen.", L"Uma pasta precisa de um nome.", L"Una cartella deve avere un nome."}},
    {{L"This address cannot be used: ", L"Esta dirección no se puede usar: ", L"Cette adresse ne peut pas être utilisée : ", L"Diese Adresse kann nicht verwendet werden: ", L"Este endereço não pode ser usado: ", L"Questo indirizzo non può essere usato: "}},
    {{L"The bookmarks were changed elsewhere (another window or the star button) while this window was open.\n\nSaving will replace those changes with what you see here. Save anyway?", L"Los marcadores se modificaron en otro lugar (otra ventana o el botón de estrella) mientras esta ventana estaba abierta.\n\nAl guardar se sustituirán esos cambios por lo que ves aquí. ¿Guardar de todos modos?", L"Les favoris ont été modifiés ailleurs (autre fenêtre ou bouton étoile) pendant que cette fenêtre était ouverte.\n\nL’enregistrement remplacera ces modifications par ce que vous voyez ici. Enregistrer quand même ?", L"Die Lesezeichen wurden an anderer Stelle geändert (anderes Fenster oder Stern-Schaltfläche), während dieses Fenster geöffnet war.\n\nBeim Speichern werden diese Änderungen durch das ersetzt, was du hier siehst. Trotzdem speichern?", L"Os favoritos foram alterados em outro lugar (outra janela ou o botão de estrela) enquanto esta janela estava aberta.\n\nAo salvar, essas alterações serão substituídas pelo que você vê aqui. Salvar mesmo assim?", L"I segnalibri sono stati modificati altrove (un’altra finestra o il pulsante a stella) mentre questa finestra era aperta.\n\nSalvando, quelle modifiche saranno sostituite da ciò che vedi qui. Salvare comunque?"}},
    {{L"The bookmarks could not be saved: the list is too large. Delete some bookmarks and try again.", L"No se pudieron guardar los marcadores: la lista es demasiado grande. Elimina algunos marcadores e inténtalo de nuevo.", L"Impossible d’enregistrer les favoris : la liste est trop volumineuse. Supprimez des favoris et réessayez.", L"Die Lesezeichen konnten nicht gespeichert werden: Die Liste ist zu groß. Lösche einige Lesezeichen und versuche es erneut.", L"Não foi possível salvar os favoritos: a lista é grande demais. Exclua alguns favoritos e tente novamente.", L"Impossibile salvare i segnalibri: l’elenco è troppo grande. Elimina alcuni segnalibri e riprova."}},
    {{L"Import adds to the saved bookmarks. Save your changes first?", L"Importar añade a los marcadores guardados. ¿Guardar antes tus cambios?", L"L’importation s’ajoute aux favoris enregistrés. Enregistrer d’abord vos modifications ?", L"Der Import ergänzt die gespeicherten Lesezeichen. Zuerst deine Änderungen speichern?", L"A importação é adicionada aos favoritos salvos. Salvar suas alterações antes?", L"L’importazione si aggiunge ai segnalibri salvati. Salvare prima le modifiche?"}},
    {{L"Export writes the saved bookmarks. Save your changes first?", L"Exportar escribe los marcadores guardados. ¿Guardar antes tus cambios?", L"L’exportation écrit les favoris enregistrés. Enregistrer d’abord vos modifications ?", L"Der Export schreibt die gespeicherten Lesezeichen. Zuerst deine Änderungen speichern?", L"A exportação grava os favoritos salvos. Salvar suas alterações antes?", L"L’esportazione scrive i segnalibri salvati. Salvare prima le modifiche?"}},
    {{L"Discard your changes?", L"¿Descartar los cambios?", L"Abandonner vos modifications ?", L"Änderungen verwerfen?", L"Descartar as alterações?", L"Scartare le modifiche?"}},
    {{L"Search bookmarks (name or address)", L"Buscar marcadores (nombre o dirección)", L"Rechercher des favoris (nom ou adresse)", L"Lesezeichen suchen (Name oder Adresse)", L"Pesquisar favoritos (nome ou endereço)", L"Cerca segnalibri (nome o indirizzo)"}},
    {{L"Type part of a name or address: the list shows only the matching bookmarks, inside the folders that hold them (a folder whose name matches shows all its content). Press Enter to jump to the next match. Empty the box to see everything again.", L"Escribe parte de un nombre o dirección: la lista muestra solo los marcadores coincidentes, dentro de las carpetas que los contienen (una carpeta cuyo nombre coincide muestra todo su contenido). Pulsa Intro para ir a la siguiente coincidencia. Vacía el cuadro para ver todo de nuevo.", L"Saisissez une partie d’un nom ou d’une adresse : la liste n’affiche que les favoris correspondants, dans les dossiers qui les contiennent (un dossier dont le nom correspond affiche tout son contenu). Appuyez sur Entrée pour passer à la correspondance suivante. Videz la zone pour tout revoir.", L"Gib einen Teil eines Namens oder einer Adresse ein: Die Liste zeigt nur die passenden Lesezeichen innerhalb der Ordner, die sie enthalten (ein Ordner, dessen Name passt, zeigt seinen gesamten Inhalt). Mit Eingabe springst du zum nächsten Treffer. Leere das Feld, um wieder alles zu sehen.", L"Digite parte de um nome ou endereço: a lista mostra apenas os favoritos correspondentes, dentro das pastas que os contêm (uma pasta cujo nome corresponde mostra todo o seu conteúdo). Pressione Enter para ir à próxima correspondência. Esvazie a caixa para ver tudo novamente.", L"Digita parte di un nome o di un indirizzo: l’elenco mostra solo i segnalibri corrispondenti, all’interno delle cartelle che li contengono (una cartella il cui nome corrisponde mostra tutto il suo contenuto). Premi Invio per passare alla corrispondenza successiva. Svuota la casella per vedere di nuovo tutto."}},
    {{L"Moves the selected entry one place up inside its folder.", L"Sube la entrada seleccionada una posición dentro de su carpeta.", L"Déplace l’entrée sélectionnée d’une place vers le haut dans son dossier.", L"Verschiebt den ausgewählten Eintrag in seinem Ordner um eine Position nach oben.", L"Move a entrada selecionada uma posição para cima dentro da sua pasta.", L"Sposta la voce selezionata di una posizione in su all’interno della sua cartella."}},
    {{L"Moves the selected entry one place down inside its folder.", L"Baja la entrada seleccionada una posición dentro de su carpeta.", L"Déplace l’entrée sélectionnée d’une place vers le bas dans son dossier.", L"Verschiebt den ausgewählten Eintrag in seinem Ordner um eine Position nach unten.", L"Move a entrada selecionada uma posição para baixo dentro da sua pasta.", L"Sposta la voce selezionata di una posizione in giù all’interno della sua cartella."}},
    {{L"Moves the selected entry to the first place of its folder.", L"Lleva la entrada seleccionada a la primera posición de su carpeta.", L"Déplace l’entrée sélectionnée à la première place de son dossier.", L"Verschiebt den ausgewählten Eintrag an die erste Stelle seines Ordners.", L"Move a entrada selecionada para a primeira posição da sua pasta.", L"Sposta la voce selezionata nella prima posizione della sua cartella."}},
    {{L"Moves the selected entry to the last place of its folder.", L"Lleva la entrada seleccionada a la última posición de su carpeta.", L"Déplace l’entrée sélectionnée à la dernière place de son dossier.", L"Verschiebt den ausgewählten Eintrag an die letzte Stelle seines Ordners.", L"Move a entrada selecionada para a última posição da sua pasta.", L"Sposta la voce selezionata nell’ultima posizione della sua cartella."}},
    {{L"New folder: created inside the selected folder, or next to the selected bookmark, and named by you. New separator: a thin line right after the selected entry, to group bookmarks on the bar and in menus. F2 renames the selected entry.", L"Nueva carpeta: se crea dentro de la carpeta seleccionada, o junto al marcador seleccionado, y la nombras tú. Nuevo separador: una línea fina justo después de la entrada seleccionada, para agrupar marcadores en la barra y en los menús. F2 cambia el nombre de la entrada seleccionada.", L"Nouveau dossier : créé dans le dossier sélectionné, ou à côté du favori sélectionné, et nommé par vous. Nouveau séparateur : un trait fin juste après l’entrée sélectionnée, pour regrouper les favoris dans la barre et les menus. F2 renomme l’entrée sélectionnée.", L"Neuer Ordner: wird im ausgewählten Ordner oder neben dem ausgewählten Lesezeichen angelegt und von dir benannt. Neue Trennlinie: eine dünne Linie direkt nach dem ausgewählten Eintrag, um Lesezeichen in Leiste und Menüs zu gruppieren. F2 benennt den ausgewählten Eintrag um.", L"Nova pasta: criada dentro da pasta selecionada, ou ao lado do favorito selecionado, e nomeada por você. Novo separador: uma linha fina logo após a entrada selecionada, para agrupar favoritos na barra e nos menus. F2 renomeia a entrada selecionada.", L"Nuova cartella: creata all’interno della cartella selezionata, o accanto al segnalibro selezionato, e nominata da te. Nuovo separatore: una linea sottile subito dopo la voce selezionata, per raggruppare i segnalibri nella barra e nei menu. F2 rinomina la voce selezionata."}},
    {{L"Makes a copy of the selected bookmark or folder (with everything inside it) right after it.", L"Hace una copia del marcador o carpeta seleccionados (con todo su contenido) justo a continuación.", L"Crée une copie du favori ou du dossier sélectionné (avec tout son contenu) juste après lui.", L"Erstellt direkt danach eine Kopie des ausgewählten Lesezeichens oder Ordners (mit allem Inhalt).", L"Cria uma cópia do favorito ou da pasta selecionada (com tudo o que há dentro) logo depois dele.", L"Crea una copia del segnalibro o della cartella selezionata (con tutto il contenuto) subito dopo."}},
    {{L"Deletes the selected bookmark or folder (Delete key), with everything inside it. Nothing is final until you press OK.", L"Elimina el marcador o carpeta seleccionados (tecla Supr), con todo su contenido. Nada es definitivo hasta que pulses Aceptar.", L"Supprime le favori ou le dossier sélectionné (touche Suppr), avec tout son contenu. Rien n’est définitif tant que vous n’appuyez pas sur OK.", L"Löscht das ausgewählte Lesezeichen oder den ausgewählten Ordner (Entf-Taste) samt Inhalt. Endgültig ist erst, wenn du auf OK klickst.", L"Exclui o favorito ou a pasta selecionada (tecla Delete), com tudo o que há dentro. Nada é definitivo até você pressionar OK.", L"Elimina il segnalibro o la cartella selezionata (tasto Canc), con tutto il contenuto. Nulla è definitivo finché non premi OK."}},
    {{L"Sorts by name, address or type, in this folder, in it and its subfolders, or everywhere. \"Keep the current order\" only applies the two boxes below.", L"Ordena por nombre, dirección o tipo, en esta carpeta, en ella y sus subcarpetas, o en todas partes. \"Mantener el orden actual\" solo aplica las dos casillas de abajo.", L"Trie par nom, adresse ou type, dans ce dossier, dans celui-ci et ses sous-dossiers, ou partout. « Conserver l’ordre actuel » n’applique que les deux cases ci-dessous.", L"Sortiert nach Name, Adresse oder Typ, in diesem Ordner, in ihm und seinen Unterordnern oder überall. \"Aktuelle Reihenfolge beibehalten\" wendet nur die beiden Kontrollkästchen darunter an.", L"Ordena por nome, endereço ou tipo, nesta pasta, nela e em suas subpastas, ou em todo lugar. \"Manter a ordem atual\" aplica apenas as duas caixas abaixo.", L"Ordina per nome, indirizzo o tipo, in questa cartella, in essa e nelle sottocartelle, oppure ovunque. \"Mantieni l’ordine attuale\" applica solo le due caselle qui sotto."}},
    {{L"Reverses the order chosen in Sort (Z-A, last to first). With \"Keep the current order\" it turns the list around.", L"Invierte el orden elegido en Ordenar (Z-A, del último al primero). Con \"Mantener el orden actual\" da la vuelta a la lista.", L"Inverse l’ordre choisi dans Trier (Z-A, du dernier au premier). Avec « Conserver l’ordre actuel », elle retourne la liste.", L"Kehrt die unter Sortieren gewählte Reihenfolge um (Z–A, vom Letzten zum Ersten). Mit \"Aktuelle Reihenfolge beibehalten\" wird die Liste umgedreht.", L"Inverte a ordem escolhida em Ordenar (Z-A, do último para o primeiro). Com \"Manter a ordem atual\", vira a lista de cabeça para baixo.", L"Inverte l’ordine scelto in Ordina (Z-A, dall’ultimo al primo). Con \"Mantieni l’ordine attuale\" capovolge l’elenco."}},
    {{L"Looks for duplicate bookmarks (same address) or for links to files and folders that no longer exist, and lets you delete them or jump to them.", L"Busca marcadores duplicados (misma dirección) o vínculos a archivos y carpetas que ya no existen, y permite eliminarlos o ir a ellos.", L"Recherche les favoris en double (même adresse) ou les liens vers des fichiers et dossiers qui n’existent plus, et permet de les supprimer ou d’y accéder.", L"Sucht doppelte Lesezeichen (gleiche Adresse) oder Links zu Dateien und Ordnern, die nicht mehr existieren, und lässt dich sie löschen oder dorthin springen.", L"Procura favoritos duplicados (mesmo endereço) ou links para arquivos e pastas que não existem mais, e permite excluí-los ou ir até eles.", L"Cerca segnalibri duplicati (stesso indirizzo) o collegamenti a file e cartelle che non esistono più, e permette di eliminarli o di raggiungerli."}},
    {{L"Puts folders before bookmarks when sorting. Turn it off to mix them by the chosen criterion.", L"Coloca las carpetas antes que los marcadores al ordenar. Desactívalo para mezclarlos según el criterio elegido.", L"Place les dossiers avant les favoris lors du tri. Désactivez pour les mélanger selon le critère choisi.", L"Stellt beim Sortieren Ordner vor die Lesezeichen. Ausschalten, um sie nach dem gewählten Kriterium zu mischen.", L"Coloca as pastas antes dos favoritos ao ordenar. Desative para misturá-los segundo o critério escolhido.", L"Mette le cartelle prima dei segnalibri durante l’ordinamento. Disattivalo per mescolarli secondo il criterio scelto."}},
    {{L"The text shown on the bar and in menus. A bookmark with an empty name shows its address.", L"El texto que se muestra en la barra y en los menús. Un marcador sin nombre muestra su dirección.", L"Le texte affiché dans la barre et dans les menus. Un favori sans nom affiche son adresse.", L"Der Text, der in der Leiste und in Menüs angezeigt wird. Ein Lesezeichen ohne Namen zeigt seine Adresse.", L"O texto exibido na barra e nos menus. Um favorito sem nome mostra o seu endereço.", L"Il testo mostrato nella barra e nei menu. Un segnalibro senza nome mostra il suo indirizzo."}},
    {{L"The text shown on the bar and in menus. A bookmark with an empty name shows its address. Applied when you leave the box or press Enter.", L"El texto que se muestra en la barra y en los menús. Un marcador sin nombre muestra su dirección. Se aplica al salir del cuadro o pulsar Intro.", L"Le texte affiché dans la barre et dans les menus. Un favori sans nom affiche son adresse. Appliqué lorsque vous quittez la zone ou appuyez sur Entrée.", L"Der Text, der in der Leiste und in Menüs angezeigt wird. Ein Lesezeichen ohne Namen zeigt seine Adresse. Wird übernommen, wenn du das Feld verlässt oder Eingabe drückst.", L"O texto exibido na barra e nos menus. Um favorito sem nome mostra o seu endereço. Aplicado ao sair da caixa ou pressionar Enter.", L"Il testo mostrato nella barra e nei menu. Un segnalibro senza nome mostra il suo indirizzo. Applicato quando esci dalla casella o premi Invio."}},
    {{L"Web address, folder path, file or program the bookmark opens. Folders do not have one.", L"Dirección web, ruta de carpeta, archivo o programa que abre el marcador. Las carpetas no tienen.", L"Adresse web, chemin de dossier, fichier ou programme que le favori ouvre. Les dossiers n’en ont pas.", L"Webadresse, Ordnerpfad, Datei oder Programm, das das Lesezeichen öffnet. Ordner haben keine.", L"Endereço da web, caminho de pasta, arquivo ou programa que o favorito abre. As pastas não têm.", L"Indirizzo web, percorso di cartella, file o programma che il segnalibro apre. Le cartelle non ne hanno."}},
    {{L"Web address, folder path, file or program the bookmark opens. Applied when you leave the box or press Enter; an address that cannot be used is refused.", L"Dirección web, ruta de carpeta, archivo o programa que abre el marcador. Se aplica al salir del cuadro o pulsar Intro; una dirección que no se pueda usar se rechaza.", L"Adresse web, chemin de dossier, fichier ou programme que le favori ouvre. Appliquée lorsque vous quittez la zone ou appuyez sur Entrée ; une adresse inutilisable est refusée.", L"Webadresse, Ordnerpfad, Datei oder Programm, das das Lesezeichen öffnet. Wird übernommen, wenn du das Feld verlässt oder Eingabe drückst; eine unbrauchbare Adresse wird abgelehnt.", L"Endereço da web, caminho de pasta, arquivo ou programa que o favorito abre. Aplicado ao sair da caixa ou pressionar Enter; um endereço que não possa ser usado é recusado.", L"Indirizzo web, percorso di cartella, file o programma che il segnalibro apre. Applicato quando esci dalla casella o premi Invio; un indirizzo non utilizzabile viene rifiutato."}},
    {{L"Adds bookmarks from an HTML file (Firefox, Chrome, Edge) inside a new folder \"Imported bookmarks\".", L"Añade marcadores desde un archivo HTML (Firefox, Chrome, Edge) dentro de una carpeta nueva \"Marcadores importados\".", L"Ajoute des favoris depuis un fichier HTML (Firefox, Chrome, Edge) dans un nouveau dossier « Favoris importés ».", L"Fügt Lesezeichen aus einer HTML-Datei (Firefox, Chrome, Edge) in einem neuen Ordner \"Importierte Lesezeichen\" hinzu.", L"Adiciona favoritos de um arquivo HTML (Firefox, Chrome, Edge) dentro de uma nova pasta \"Favoritos importados\".", L"Aggiunge segnalibri da un file HTML (Firefox, Chrome, Edge) in una nuova cartella \"Segnalibri importati\"."}},
    {{L"Writes all saved bookmarks to an HTML file that browsers can import.", L"Escribe todos los marcadores guardados en un archivo HTML que los navegadores pueden importar.", L"Écrit tous les favoris enregistrés dans un fichier HTML que les navigateurs peuvent importer.", L"Schreibt alle gespeicherten Lesezeichen in eine HTML-Datei, die Browser importieren können.", L"Grava todos os favoritos salvos em um arquivo HTML que os navegadores podem importar.", L"Scrive tutti i segnalibri salvati in un file HTML che i browser possono importare."}},
    {{L"Saves every change made in this window and closes it.", L"Guarda todos los cambios hechos en esta ventana y la cierra.", L"Enregistre toutes les modifications faites dans cette fenêtre et la ferme.", L"Speichert alle in diesem Fenster vorgenommenen Änderungen und schließt es.", L"Salva todas as alterações feitas nesta janela e a fecha.", L"Salva tutte le modifiche fatte in questa finestra e la chiude."}},
    {{L"Closes this window and discards the changes (it asks first if there are unsaved ones).", L"Cierra esta ventana y descarta los cambios (pregunta antes si hay cambios sin guardar).", L"Ferme cette fenêtre et abandonne les modifications (demande d’abord s’il y en a de non enregistrées).", L"Schließt dieses Fenster und verwirft die Änderungen (fragt vorher nach, wenn es ungespeicherte gibt).", L"Fecha esta janela e descarta as alterações (pergunta antes se houver alterações não salvas).", L"Chiude questa finestra e scarta le modifiche (chiede prima conferma se ce ne sono di non salvate)."}},
    {{L"empty link", L"vínculo vacío", L"lien vide", L"leerer Link", L"link vazio", L"collegamento vuoto"}},
    {{L"link too long", L"vínculo demasiado largo", L"lien trop long", L"Link zu lang", L"link longo demais", L"collegamento troppo lungo"}},
    {{L"control characters", L"caracteres de control", L"caractères de contrôle", L"Steuerzeichen", L"caracteres de controle", L"caratteri di controllo"}},
    {{L"device paths are not supported", L"las rutas de dispositivo no son compatibles", L"les chemins de périphérique ne sont pas pris en charge", L"Gerätepfade werden nicht unterstützt", L"caminhos de dispositivo não são compatíveis", L"i percorsi di dispositivo non sono supportati"}},
    {{L"incomplete UNC path", L"ruta UNC incompleta", L"chemin UNC incomplet", L"unvollständiger UNC-Pfad", L"caminho UNC incompleto", L"percorso UNC incompleto"}},
    {{L"scheme cannot be opened", L"no se puede abrir este esquema", L"ce schéma ne peut pas être ouvert", L"Schema kann nicht geöffnet werden", L"não é possível abrir este esquema", L"questo schema non può essere aperto"}},
    {{L"drive-relative path", L"ruta relativa a la unidad", L"chemin relatif au lecteur", L"laufwerksrelativer Pfad", L"caminho relativo à unidade", L"percorso relativo all’unità"}},
    {{L"relative path or unknown format", L"ruta relativa o formato desconocido", L"chemin relatif ou format inconnu", L"relativer Pfad oder unbekanntes Format", L"caminho relativo ou formato desconhecido", L"percorso relativo o formato sconosciuto"}},
    {{L"cannot expand environment variables", L"no se pueden expandir las variables de entorno", L"impossible de développer les variables d’environnement", L"Umgebungsvariablen können nicht aufgelöst werden", L"não foi possível expandir as variáveis de ambiente", L"impossibile espandere le variabili d’ambiente"}},
    {{L"path is not absolute", L"la ruta no es absoluta", L"le chemin n’est pas absolu", L"der Pfad ist nicht absolut", L"o caminho não é absoluto", L"il percorso non è assoluto"}},
    {{L"drive not available", L"unidad no disponible", L"lecteur non disponible", L"Laufwerk nicht verfügbar", L"unidade não disponível", L"unità non disponibile"}},
    {{L"path not found", L"ruta no encontrada", L"chemin introuvable", L"Pfad nicht gefunden", L"caminho não encontrado", L"percorso non trovato"}},
    {{L"unknown shell location", L"ubicación del shell desconocida", L"emplacement du shell inconnu", L"unbekannter Shell-Ort", L"local do shell desconhecido", L"posizione della shell sconosciuta"}},
    {{L"invalid file URL", L"URL de archivo no válida", L"URL de fichier non valide", L"ungültige Datei-URL", L"URL de arquivo inválida", L"URL del file non valido"}},
    {{L"no application registered for this scheme", L"no hay ninguna aplicación registrada para este esquema", L"aucune application n’est enregistrée pour ce schéma", L"für dieses Schema ist keine Anwendung registriert", L"não há aplicativo registrado para este esquema", L"nessuna applicazione registrata per questo schema"}},
    {{L"Alt + drag out of the bar to delete", L"Alt + arrastrar fuera para eliminar", L"Alt + glisser dehors pour supprimer", L"Alt + Ziehen nach außen zum Löschen", L"Alt + arrastar para fora para excluir", L"Alt + trascina fuori per eliminare"}},
    {{L"Holding Alt while dragging an entry of the chosen kind out of the bar and dropping it outside deletes it (the dragged entry changes its look while it is over the deletion zone). Ctrl+Shift+Z undoes it. Without Alt, an entry dropped on a folder of File Explorer is copied there, and one dropped on the tab strip or the toolbar opens in a new tab.", L"Mantener Alt al arrastrar una entrada del tipo elegido fuera de la barra y soltarla fuera la elimina (la entrada arrastrada cambia de aspecto sobre la zona de eliminación). Ctrl+Mayús+Z lo deshace. Sin Alt, una entrada soltada sobre una carpeta del Explorador de archivos se copia allí, y una soltada sobre la barra de pestañas o la barra de herramientas se abre en una pestaña nueva.", L"Maintenir Alt en faisant glisser une entrée du type choisi hors de la barre et la déposer à l’extérieur la supprime (l’entrée change d’aspect au-dessus de la zone de suppression). Ctrl+Maj+Z annule l’opération. Sans Alt, une entrée déposée sur un dossier de l’Explorateur de fichiers y est copiée, et déposée sur la barre d’onglets ou la barre d’outils, elle s’ouvre dans un nouvel onglet.", L"Hält man Alt gedrückt, während ein Eintrag der gewählten Art aus der Leiste gezogen und außerhalb abgelegt wird, wird er gelöscht (der Eintrag ändert sein Aussehen über der Löschzone). Strg+Umschalt+Z macht es rückgängig. Ohne Alt wird ein auf einem Ordner des Datei-Explorers abgelegter Eintrag dorthin kopiert; auf der Tab-Leiste oder der Symbolleiste abgelegt, öffnet er sich in einem neuen Tab.", L"Manter Alt pressionado ao arrastar uma entrada do tipo escolhido para fora da barra e soltá-la fora a exclui (a entrada muda de aparência sobre a zona de exclusão). Ctrl+Shift+Z desfaz. Sem Alt, uma entrada solta sobre uma pasta do Explorador de Arquivos é copiada para lá, e uma solta sobre a barra de abas ou a barra de ferramentas abre em uma nova aba.", L"Tenendo premuto Alt mentre trascini una voce del tipo scelto fuori dalla barra e la rilasci all’esterno, la elimini (la voce cambia aspetto sopra la zona di eliminazione). Ctrl+Maiusc+Z annulla l’operazione. Senza Alt, una voce rilasciata su una cartella di Esplora file viene copiata lì, e una rilasciata sulla barra delle schede o degli strumenti si apre in una nuova scheda."}},
    {{L"Copy bookmarks", L"Copiar marcadores", L"Copier les favoris", L"Lesezeichen kopieren", L"Copiar favoritos", L"Copia segnalibri"}},
    {{L"%d item(s) could not be created: the path would be longer than Windows allows, or the bookmark cannot be saved as a file.", L"No se pudieron crear %d elemento(s): la ruta superaría el máximo de Windows, o el marcador no se puede guardar como archivo.", L"%d élément(s) n’ont pas pu être créés : le chemin dépasserait la longueur autorisée par Windows, ou le favori ne peut pas être enregistré en tant que fichier.", L"%d Element(e) konnten nicht erstellt werden: Der Pfad wäre länger, als Windows erlaubt, oder das Lesezeichen lässt sich nicht als Datei speichern.", L"%d item(ns) não puderam ser criados: o caminho ficaria maior do que o Windows permite, ou o favorito não pode ser salvo como arquivo.", L"Impossibile creare %d elemento/i: il percorso supererebbe la lunghezza consentita da Windows, oppure il segnalibro non può essere salvato come file."}},
    {{L"The bookmark could not be copied here.", L"No se pudo copiar el marcador aquí.", L"Le favori n’a pas pu être copié ici.", L"Das Lesezeichen konnte hier nicht kopiert werden.", L"Não foi possível copiar o favorito para cá.", L"Impossibile copiare qui il segnalibro."}},
    {{L"%d shortcut(s) were not added: their address cannot be used, or the limit of items was reached.", L"No se añadieron %d acceso(s) directo(s): su dirección no se puede usar o se alcanzó el límite de elementos.", L"%d raccourci(s) n’ont pas été ajoutés : leur adresse est inutilisable ou la limite d’éléments a été atteinte.", L"%d Verknüpfung(en) wurden nicht hinzugefügt: Ihre Adresse ist unbrauchbar oder das Limit an Elementen wurde erreicht.", L"%d atalho(s) não foram adicionados: o endereço não pode ser usado ou o limite de itens foi atingido.", L"%d collegamento/i non aggiunti: l’indirizzo non è utilizzabile oppure è stato raggiunto il limite di elementi."}}
};


// Russian, Simplified Chinese, Japanese and Korean: columns 1..4 here are languages 6..9 (my own translations, unreviewed).
struct TrRowX {
    const wchar_t* t[5];
};

static const TrRowX kTrX[] = {
    {{L"Open", L"Открыть", L"打开", L"開く", L"열기"}},
    {{L"Open in new tab", L"Открыть в новой вкладке", L"在新标签页中打开", L"新しいタブで開く", L"새 탭에서 열기"}},
    {{L"Open in new window", L"Открыть в новом окне", L"在新窗口中打开", L"新しいウィンドウで開く", L"새 창에서 열기"}},
    {{L"Open all in tabs", L"Открыть все во вкладках", L"全部在标签页中打开", L"すべてタブで開く", L"모두 탭에서 열기"}},
    {{L"Open all in a new window", L"Открыть все в новом окне", L"全部在新窗口中打开", L"すべて新しいウィンドウで開く", L"모두 새 창에서 열기"}},
    {{L"Rename…", L"Переименовать…", L"重命名…", L"名前の変更…", L"이름 바꾸기…"}},
    {{L"Duplicate", L"Дублировать", L"创建副本", L"複製", L"복제"}},
    {{L"Change icon…", L"Сменить значок…", L"更改图标…", L"アイコンの変更…", L"아이콘 변경…"}},
    {{L"Reset icon", L"Сбросить значок", L"重置图标", L"アイコンをリセット", L"아이콘 초기화"}},
    {{L"Delete", L"Удалить", L"删除", L"削除", L"삭제"}},
    {{L"New folder inside…", L"Новая папка внутри…", L"在其中新建文件夹…", L"中に新しいフォルダーを作成…", L"안에 새 폴더 만들기…"}},
    {{L"Add separator after", L"Добавить разделитель после", L"在后面添加分隔符", L"後ろに区切り線を追加", L"뒤에 구분선 추가"}},
    {{L"Move to", L"Переместить в", L"移动到", L"移動先", L"이동할 위치"}},
    {{L"Bookmarks bar", L"Панель закладок", L"书签栏", L"ブックマーク バー", L"북마크 모음"}},
    {{L"Move to %s", L"Переместить в %s", L"移动到 %s", L"%s に移動", L"%s(으)로 이동"}},
    {{L"Copy to %s", L"Копировать в %s", L"复制到 %s", L"%s にコピー", L"%s(으)로 복사"}},
    {{L"Drag preview", L"Предпросмотр перетаскивания", L"拖动预览", L"ドラッグのプレビュー", L"끌기 미리 보기"}},
    {{L"Compact", L"Компактный", L"紧凑", L"コンパクト", L"간단히"}},
    {{L"Windows style", L"Как в Windows", L"Windows 样式", L"Windows スタイル", L"Windows 스타일"}},
    {{L"Compact: a small label with the icon and the name next to the pointer. Windows style: a large icon with the name and, below it, what dropping will do (move, copy, open in a new tab or window, delete). It changes as you move the pointer or press Ctrl, Shift or Alt.",
      L"Компактный: небольшая подпись со значком и именем рядом с указателем. Как в Windows: крупный значок с именем и ниже — что произойдёт при отпускании (переместить, копировать, открыть в новой вкладке или окне, удалить). Меняется при движении указателя и нажатии Ctrl, Shift или Alt.",
      L"紧凑：指针旁显示带图标和名称的小标签。Windows 样式：显示大图标和名称，下方说明松开后将执行的操作（移动、复制、在新标签页或新窗口中打开、删除）。移动指针或按下 Ctrl、Shift、Alt 时会随之变化。",
      L"コンパクト: ポインターの横にアイコンと名前の小さなラベルを表示します。Windows スタイル: 大きなアイコンと名前を表示し、その下にドロップ時の動作（移動、コピー、新しいタブまたはウィンドウで開く、削除）を示します。ポインターの移動や Ctrl、Shift、Alt の操作で変わります。",
      L"간단히: 포인터 옆에 아이콘과 이름이 있는 작은 레이블을 표시합니다. Windows 스타일: 큰 아이콘과 이름을 표시하고 그 아래에 놓았을 때의 동작(이동, 복사, 새 탭 또는 새 창에서 열기, 삭제)을 보여 줍니다. 포인터를 움직이거나 Ctrl, Shift, Alt를 누르면 바뀝니다."}},
    {{L"New folder…", L"Новая папка…", L"新建文件夹…", L"新しいフォルダー…", L"새 폴더…"}},
    {{L"New separator", L"Новый разделитель", L"新建分隔符", L"新しい区切り線", L"새 구분선"}},
    {{L"Save open tabs as a folder…", L"Сохранить открытые вкладки в папку…", L"将打开的标签页保存为文件夹…", L"開いているタブをフォルダーとして保存…", L"열려 있는 탭을 폴더로 저장…"}},
    {{L"Import bookmarks…", L"Импорт закладок…", L"导入书签…", L"ブックマークのインポート…", L"북마크 가져오기…"}},
    {{L"Export bookmarks…", L"Экспорт закладок…", L"导出书签…", L"ブックマークのエクスポート…", L"북마크 내보내기…"}},
    {{L"Bookmark manager…", L"Менеджер закладок…", L"书签管理器…", L"ブックマーク マネージャー…", L"북마크 관리자…"}},
    {{L"Settings…", L"Параметры…", L"设置…", L"設定…", L"설정…"}},
    {{L"Undo bookmark change (%u)", L"Отменить изменение закладок (%u)", L"撤销书签更改 (%u)", L"ブックマークの変更を元に戻す (%u)", L"북마크 변경 실행 취소 (%u)"}},
    {{L"Redo bookmark change (%u)", L"Повторить изменение закладок (%u)", L"重做书签更改 (%u)", L"ブックマークの変更をやり直す (%u)", L"북마크 변경 다시 실행 (%u)"}},
    {{L"Undo bookmark change", L"Отменить изменение закладок", L"撤销书签更改", L"ブックマークの変更を元に戻す", L"북마크 변경 실행 취소"}},
    {{L"Redo bookmark change", L"Повторить изменение закладок", L"重做书签更改", L"ブックマークの変更をやり直す", L"북마크 변경 다시 실행"}},
    {{L"(Empty)", L"(Пусто)", L"（空）", L"(空)", L"(비어 있음)"}},
    {{L"(unnamed)", L"(без имени)", L"（未命名）", L"(名前なし)", L"(이름 없음)"}},
    {{L"More… (%u)", L"Ещё… (%u)", L"更多… (%u)", L"その他… (%u)", L"더 보기… (%u)"}},
    {{L"Bookmarks appear here. Click the star to add the current folder.", L"Здесь появятся закладки. Нажмите звёздочку, чтобы добавить текущую папку.", L"书签会显示在这里。单击星形按钮可添加当前文件夹。", L"ここにブックマークが表示されます。星をクリックすると現在のフォルダーを追加できます。", L"북마크가 여기에 표시됩니다. 별을 클릭하면 현재 폴더를 추가합니다."}},
    {{L"Bookmarks appear here. Drag a folder or a file onto the bar to add it.", L"Здесь появятся закладки. Перетащите папку или файл на панель, чтобы добавить их.", L"书签会显示在这里。将文件夹或文件拖到栏上即可添加。", L"ここにブックマークが表示されます。フォルダーまたはファイルをバーにドラッグすると追加できます。", L"북마크가 여기에 표시됩니다. 폴더나 파일을 모음으로 끌어다 놓으면 추가됩니다."}},
    {{L"Undo", L"Отменить", L"撤销", L"元に戻す", L"실행 취소"}},
    {{L"Redo", L"Повторить", L"重做", L"やり直す", L"다시 실행"}},
    {{L"Change icon", L"Сменить значок", L"更改图标", L"アイコンの変更", L"아이콘 변경"}},
    {{L"Icon file and number, for example C:\\Windows\\System32\\imageres.dll,3:", L"Файл значков и номер, например C:\\Windows\\System32\\imageres.dll,3:", L"图标文件和序号，例如 C:\\Windows\\System32\\imageres.dll,3：", L"アイコン ファイルと番号 (例: C:\\Windows\\System32\\imageres.dll,3):", L"아이콘 파일과 번호 (예: C:\\Windows\\System32\\imageres.dll,3):"}},
    {{L"Cancel", L"Отмена", L"取消", L"キャンセル", L"취소"}},
    {{L"HTML bookmarks (*.html;*.htm)", L"Закладки HTML (*.html;*.htm)", L"HTML 书签 (*.html;*.htm)", L"HTML ブックマーク (*.html;*.htm)", L"HTML 북마크 (*.html;*.htm)"}},
    {{L"All files (*.*)", L"Все файлы (*.*)", L"所有文件 (*.*)", L"すべてのファイル (*.*)", L"모든 파일 (*.*)"}},
    {{L"Export bookmarks", L"Экспорт закладок", L"导出书签", L"ブックマークのエクスポート", L"북마크 내보내기"}},
    {{L"Import bookmarks", L"Импорт закладок", L"导入书签", L"ブックマークのインポート", L"북마크 가져오기"}},
    {{L"There are no bookmarks to export.", L"Нет закладок для экспорта.", L"没有可导出的书签。", L"エクスポートするブックマークがありません。", L"내보낼 북마크가 없습니다."}},
    {{L"The file could not be written.", L"Не удалось записать файл.", L"无法写入该文件。", L"ファイルを書き込めませんでした。", L"파일을 쓸 수 없습니다."}},
    {{L"%u bookmark(s) exported.", L"Экспортировано закладок: %u.", L"已导出 %u 个书签。", L"%u 件のブックマークをエクスポートしました。", L"북마크 %u개를 내보냈습니다."}},
    {{L"The file is too large (over 32 MB).", L"Файл слишком большой (более 32 МБ).", L"文件太大（超过 32 MB）。", L"ファイルが大きすぎます (32 MB を超えています)。", L"파일이 너무 큽니다 (32MB 초과)."}},
    {{L"The file could not be read.", L"Не удалось прочитать файл.", L"无法读取该文件。", L"ファイルを読み取れませんでした。", L"파일을 읽을 수 없습니다."}},
    {{L"No bookmarks that can be opened were found in this file.", L"В этом файле не найдено закладок, которые можно открыть.", L"在此文件中未找到可以打开的书签。", L"このファイルに開けるブックマークが見つかりませんでした。", L"이 파일에서 열 수 있는 북마크를 찾지 못했습니다."}},
    {{L"Imported bookmarks", L"Импортированные закладки", L"导入的书签", L"インポートしたブックマーク", L"가져온 북마크"}},
    {{L"The bookmarks could not be saved: the list is full. Delete some bookmarks and try again.", L"Не удалось сохранить закладки: список заполнен. Удалите несколько закладок и повторите попытку.", L"无法保存书签：列表已满。请删除一些书签后重试。", L"ブックマークを保存できませんでした: 一覧がいっぱいです。いくつか削除してからもう一度お試しください。", L"북마크를 저장할 수 없습니다: 목록이 가득 찼습니다. 북마크를 일부 삭제한 후 다시 시도하세요."}},
    {{L" bookmark(s) imported into the folder \"Imported bookmarks\".", L" закладок импортировано в папку \"Импортированные закладки\".", L" 个书签已导入到文件夹“导入的书签”。", L" 件のブックマークをフォルダー「インポートしたブックマーク」にインポートしました。", L"개의 북마크를 \"가져온 북마크\" 폴더로 가져왔습니다."}},
    {{L"\n\nThe bookmark list is full: ", L"\n\nСписок закладок заполнен: ", L"\n\n书签列表已满：", L"\n\nブックマークの一覧がいっぱいです: ", L"\n\n북마크 목록이 가득 찼습니다: "}},
    {{L" bookmark(s) did not fit. ", L" закладок не поместилось. ", L" 个书签放不下。", L" 件のブックマークは入りきりませんでした。", L"개의 북마크가 들어가지 않았습니다. "}},
    {{L"They were saved in:\n", L"Они сохранены в:\n", L"它们已保存在：\n", L"次の場所に保存しました:\n", L"다음 위치에 저장되었습니다:\n"}},
    {{L"\n\nFree some space and import that file.", L"\n\nОсвободите место и импортируйте этот файл.", L"\n\n请腾出一些空间后再导入该文件。", L"\n\n空き容量を確保してから、そのファイルをインポートしてください。", L"\n\n공간을 확보한 후 해당 파일을 가져오세요."}},
    {{L"They could not be saved to a file either, so they were left out.", L"Их также не удалось сохранить в файл, поэтому они пропущены.", L"它们也无法保存到文件，因此被舍弃。", L"ファイルにも保存できなかったため、除外されました。", L"파일로도 저장할 수 없어 제외되었습니다."}},
    {{L"\n\nSome entries were skipped because they cannot be opened from Explorer (browser pages, scripts...).", L"\n\nНекоторые записи пропущены, так как их нельзя открыть из Проводника (страницы браузера, скрипты…).", L"\n\n部分条目已被跳过，因为无法从资源管理器中打开（浏览器页面、脚本等）。", L"\n\n一部の項目は、エクスプローラーから開けないためスキップされました (ブラウザー ページ、スクリプトなど)。", L"\n\n파일 탐색기에서 열 수 없는 항목(브라우저 페이지, 스크립트 등)은 건너뛰었습니다."}},
    {{L"\n\nThe file has more than 200,000 entries: the rest was ignored.", L"\n\nВ файле более 200 000 записей: остальные проигнорированы.", L"\n\n该文件包含超过 200,000 个条目：其余部分已被忽略。", L"\n\nファイルには 200,000 件を超える項目があります: 残りは無視されました。", L"\n\n파일에 항목이 200,000개를 넘습니다. 나머지는 무시되었습니다."}},
    {{L"There is no room for more custom icons. Reset some of them first.", L"Больше нет места для своих значков. Сначала сбросьте некоторые из них.", L"已没有空间容纳更多自定义图标。请先重置其中一些。", L"カスタム アイコンを追加する余裕がありません。先にいくつかをリセットしてください。", L"사용자 지정 아이콘을 더 추가할 공간이 없습니다. 먼저 일부를 초기화하세요."}},
    {{L"None of the open tabs shows a location that can be bookmarked.", L"Ни одна из открытых вкладок не показывает расположение, которое можно добавить в закладки.", L"打开的标签页中没有可添加为书签的位置。", L"ブックマークに追加できる場所を表示しているタブがありません。", L"열려 있는 탭 중 북마크에 추가할 수 있는 위치를 표시하는 탭이 없습니다."}},
    {{L"Save open tabs", L"Сохранить открытые вкладки", L"保存打开的标签页", L"開いているタブを保存", L"열려 있는 탭 저장"}},
    {{L"Tabs %04d-%02d-%02d %02d:%02d:%02d", L"Вкладки %04d-%02d-%02d %02d:%02d:%02d", L"标签页 %04d-%02d-%02d %02d:%02d:%02d", L"タブ %04d-%02d-%02d %02d:%02d:%02d", L"탭 %04d-%02d-%02d %02d:%02d:%02d"}},
    {{L"Folder name (%d tab(s) will be saved):", L"Название папки (будет сохранено вкладок: %d):", L"文件夹名称（将保存 %d 个标签页）：", L"フォルダー名 (%d 個のタブを保存します):", L"폴더 이름 (탭 %d개가 저장됩니다):"}},
    {{L"Open the %d bookmarks of \"%ls\" in new windows?", L"Открыть %d закладок из «%ls» в новых окнах?", L"在新窗口中打开“%ls”中的 %d 个书签吗？", L"「%ls」の %d 件のブックマークを新しいウィンドウで開きますか?", L"\"%ls\"의 북마크 %d개를 새 창에서 여시겠습니까?"}},
    {{L"Open the %d bookmarks of \"%ls\" in new tabs?", L"Открыть %d закладок из «%ls» в новых вкладках?", L"在新标签页中打开“%ls”中的 %d 个书签吗？", L"「%ls」の %d 件のブックマークを新しいタブで開きますか?", L"\"%ls\"의 북마크 %d개를 새 탭에서 여시겠습니까?"}},
    {{L"Rename", L"Переименовать", L"重命名", L"名前の変更", L"이름 바꾸기"}},
    {{L"Bookmark name:", L"Название закладки:", L"书签名称：", L"ブックマーク名:", L"북마크 이름:"}},
    {{L"Folder name:", L"Название папки:", L"文件夹名称：", L"フォルダー名:", L"폴더 이름:"}},
    {{L"New folder", L"Новая папка", L"新建文件夹", L"新しいフォルダー", L"새 폴더"}},
    {{L"Add %d items to the bookmarks bar?", L"Добавить элементов на панель закладок: %d?", L"将 %d 个项目添加到书签栏吗？", L"%d 個の項目をブックマーク バーに追加しますか?", L"항목 %d개를 북마크 모음에 추가할까요?"}},
    {{L"Add %d bookmarks", L"Добавить закладок: %d", L"添加 %d 个书签", L"%d 件のブックマークを追加", L"북마크 %d개 추가"}},
    {{L"Add them and raise the limit to %d\nDrops of up to %d items will not ask again.", L"Добавить и повысить лимит до %d\nПеретаскивание до %d элементов больше не будет запрашивать подтверждение.", L"添加并将上限提高到 %d\n不超过 %d 个项目的拖放将不再询问。", L"追加して上限を %d に引き上げる\n%d 個までの項目のドロップでは、今後確認しません。", L"추가하고 한도를 %d개로 올리기\n항목 %d개까지 끌어다 놓을 때는 더 이상 묻지 않습니다."}},
    {{L"Add them and stop asking\nNo confirmation for any number of items (you can turn it on again in the mod's settings).", L"Добавить и больше не спрашивать\nПодтверждение не будет запрашиваться при любом количестве элементов (его можно снова включить в параметрах мода).", L"添加并不再询问\n无论多少个项目都不再确认（可在此模组的设置中重新启用）。", L"追加して今後は確認しない\n項目数に関係なく確認しません (MOD の設定で再び有効にできます)。", L"추가하고 더 이상 묻지 않기\n항목 수와 관계없이 확인하지 않습니다 (모드 설정에서 다시 켤 수 있습니다)."}},
    {{L"The confirmation appears when %d items or more are dropped at once.", L"Подтверждение появляется, когда за один раз перетаскивается %d элементов или больше.", L"一次拖放 %d 个或更多项目时会出现确认。", L"一度に %d 個以上の項目をドロップすると確認が表示されます。", L"한 번에 항목 %d개 이상을 끌어다 놓으면 확인 창이 표시됩니다."}},
    {{L"Bookmarks bar - Settings", L"Панель закладок — Параметры", L"书签栏 - 设置", L"ブックマーク バー - 設定", L"북마크 모음 - 설정"}},
    {{L"Bar", L"Панель", L"书签栏", L"バー", L"모음"}},
    {{L"Show the bookmarks bar", L"Показывать панель закладок", L"显示书签栏", L"ブックマーク バーを表示する", L"북마크 모음 표시"}},
    {{L"Show the star button", L"Показывать кнопку со звёздочкой", L"显示星形按钮", L"星ボタンを表示する", L"별 단추 표시"}},
    {{L"Show the settings button", L"Показывать кнопку параметров", L"显示设置按钮", L"設定ボタンを表示する", L"설정 단추 표시"}},
    {{L"On", L"Вкл.", L"开", L"オン", L"켜짐"}},
    {{L"Off", L"Выкл.", L"关", L"オフ", L"꺼짐"}},
    {{L"Top border thickness", L"Толщина верхней границы", L"上边框粗细", L"上の境界線の太さ", L"위쪽 테두리 두께"}},
    {{L"Bottom border thickness", L"Толщина нижней границы", L"下边框粗细", L"下の境界線の太さ", L"아래쪽 테두리 두께"}},
    {{L"Thickness of the line the bar draws at its upper edge, in pixels at 100% display scaling (0 to 4). With 0 there is no line: the bar covers the line of the Explorer toolbar with its own background and looks like part of it.", L"Толщина линии, которую панель рисует по верхнему краю, в пикселях при масштабе 100 % (от 0 до 4). При значении 0 линии нет: панель закрывает линию панели инструментов Проводника своим фоном и выглядит её частью.", L"书签栏上边缘所画线条的粗细，单位为 100% 显示缩放下的像素（0 到 4）。设为 0 则没有线条：书签栏会用自己的背景盖住资源管理器工具栏的线条，看起来像是工具栏的一部分。", L"バーの上端に描く線の太さです。表示スケール 100% でのピクセル数 (0 ～ 4)。0 にすると線はなくなり、バーが自身の背景でエクスプローラーのツール バーの線を覆い、ツール バーの一部のように見えます。", L"모음이 위쪽 가장자리에 그리는 선의 두께입니다. 디스플레이 배율 100%에서의 픽셀 수 (0~4). 0이면 선이 없습니다: 모음이 자체 배경으로 파일 탐색기 도구 모음의 선을 덮어 도구 모음의 일부처럼 보입니다."}},
    {{L"Thickness of the line the bar draws at its lower edge, between the bar and the folder contents, in pixels at 100% display scaling (0 to 4). With 0 there is no line.", L"Толщина линии, которую панель рисует по нижнему краю, между панелью и содержимым папки, в пикселях при масштабе 100 % (от 0 до 4). При значении 0 линии нет.", L"书签栏下边缘（书签栏与文件夹内容之间）所画线条的粗细，单位为 100% 显示缩放下的像素（0 到 4）。设为 0 则没有线条。", L"バーの下端 (バーとフォルダーの内容の間) に描く線の太さです。表示スケール 100% でのピクセル数 (0 ～ 4)。0 にすると線はなくなります。", L"모음이 아래쪽 가장자리(모음과 폴더 내용 사이)에 그리는 선의 두께입니다. 디스플레이 배율 100%에서의 픽셀 수 (0~4). 0이면 선이 없습니다."}},
    {{L"Bar height", L"Высота панели", L"书签栏高度", L"バーの高さ", L"모음 높이"}},
    {{L"Gap correction", L"Коррекция зазора", L"间隙校正", L"すき間の補正", L"간격 보정"}},
    {{L"Appearance", L"Внешний вид", L"外观", L"外観", L"모양"}},
    {{L"Theme", L"Тема", L"主题", L"テーマ", L"테마"}},
    {{L"Use the Windows accent colour", L"Использовать цвет акцента Windows", L"使用 Windows 强调色", L"Windows のアクセント カラーを使う", L"Windows 강조 색 사용"}},
    {{L"Icon-only entries on the bar", L"Записи только со значками на панели", L"书签栏上仅显示图标的条目", L"バーでアイコンのみ表示する項目", L"모음에서 아이콘만 표시할 항목"}},
    {{L"Behaviour", L"Поведение", L"行为", L"動作", L"동작"}},
    {{L"Open bookmarks with a double click", L"Открывать закладки двойным щелчком", L"双击打开书签", L"ダブルクリックでブックマークを開く", L"두 번 클릭하여 북마크 열기"}},
    {{L"Write new addresses with variables", L"Записывать новые адреса с переменными", L"使用变量写入新地址", L"新しいアドレスを変数付きで書き込む", L"새 주소를 변수로 기록"}},
    {{L"Collapse folders in \"Move to\"", L"Сворачивать папки в списке «Переместить в»", L"在“移动到”中折叠文件夹", L"「移動先」でフォルダーを折りたたむ", L"\"이동할 위치\"에서 폴더 접기"}},
    {{L"In the \"Move to\" list of a bookmark's menu, folders that contain other folders start collapsed (click the + box to open them). Turned off, the whole tree starts open.", L"В списке «Переместить в» в меню закладки папки, содержащие другие папки, изначально свёрнуты (щёлкните поле +, чтобы развернуть). Если выключено, всё дерево изначально развёрнуто.", L"在书签菜单的“移动到”列表中，包含其他文件夹的文件夹默认处于折叠状态（单击 + 框可展开）。关闭后，整个树默认展开。", L"ブックマークのメニューの「移動先」の一覧では、ほかのフォルダーを含むフォルダーは最初は折りたたまれています (+ の枠をクリックすると開きます)。オフにすると、ツリー全体が最初から開いた状態になります。", L"북마크 메뉴의 \"이동할 위치\" 목록에서 다른 폴더를 포함한 폴더는 처음에 접혀 있습니다 (+ 상자를 클릭하면 펼쳐집니다). 끄면 전체 트리가 처음부터 펼쳐져 있습니다."}},
    {{L"Keep the current location open in \"Move to\"", L"Держать текущее расположение открытым в «Переместить в»", L"在“移动到”中保持当前位置展开", L"「移動先」で現在の場所を開いたままにする", L"\"이동할 위치\"에서 현재 위치를 펼쳐 둠"}},
    {{L"With the folders collapsed, the branch that leads to the folder where the bookmark is now stays open, and that folder is highlighted with the Windows accent colour. Available only while \"Collapse folders in Move to\" is on.", L"При свёрнутых папках ветка, ведущая к папке, где сейчас находится закладка, остаётся открытой, а сама папка выделяется акцентным цветом Windows. Доступно, только если включено «Сворачивать папки в списке «Переместить в»».", L"文件夹折叠时，通向书签当前所在文件夹的分支保持展开，该文件夹以 Windows 强调色突出显示。仅在“在“移动到”中折叠文件夹”开启时可用。", L"フォルダーを折りたたんでいるとき、ブックマークが今ある場所までの枝は開いたままになり、そのフォルダーは Windows のアクセント カラーで強調されます。「移動先でフォルダーを折りたたむ」がオンのときだけ使えます。", L"폴더를 접은 상태에서도 북마크가 현재 있는 폴더까지의 가지는 펼쳐진 채로 유지되고, 그 폴더는 Windows 강조 색으로 표시됩니다. \"이동할 위치에서 폴더 접기\"가 켜져 있을 때만 사용할 수 있습니다."}},
    {{L"Ask before adding or opening many items at once", L"Спрашивать перед добавлением или открытием многих элементов сразу", L"一次添加或打开多个项目前先询问", L"多数の項目を一度に追加または開く前に確認する", L"많은 항목을 한 번에 추가하거나 열기 전에 확인"}},
    {{L"Ask when this many items or more are involved", L"Спрашивать, если затрагивается столько элементов или больше", L"涉及不少于此数量的项目时询问", L"この数以上の項目が対象のときに確認する", L"항목이 이 개수 이상일 때 확인"}},
    {{L"Other", L"Прочее", L"其他", L"その他", L"기타"}},
    {{L"Keyboard shortcuts", L"Сочетания клавиш", L"键盘快捷键", L"キーボード ショートカット", L"바로 가기 키"}},
    {{L"Diagnostics", L"Диагностика", L"诊断", L"診断", L"진단"}},
    {{L"Defaults", L"По умолчанию", L"默认值", L"既定値", L"기본값"}},
    {{L"OK", L"OK", L"确定", L"OK", L"확인"}},
    {{L"Language", L"Язык", L"语言", L"言語", L"언어"}},
    {{L"Automatic (system language)", L"Автоматически (язык системы)", L"自动（系统语言）", L"自動 (システムの言語)", L"자동 (시스템 언어)"}},
    {{L"Follow Windows", L"Как в Windows", L"跟随 Windows", L"Windows に従う", L"Windows 설정 따르기"}},
    {{L"Light", L"Светлая", L"浅色", L"ライト", L"밝게"}},
    {{L"Dark", L"Тёмная", L"深色", L"ダーク", L"어둡게"}},
    {{L"Off", L"Выкл.", L"关", L"オフ", L"꺼짐"}},
    {{L"Individual bookmarks only", L"Только отдельные закладки", L"仅单个书签", L"個別のブックマークのみ", L"개별 북마크만"}},
    {{L"Folders only", L"Только папки", L"仅文件夹", L"フォルダーのみ", L"폴더만"}},
    {{L"Bookmarks and folders", L"Закладки и папки", L"书签和文件夹", L"ブックマークとフォルダー", L"북마크와 폴더"}},
    {{L"Off (single click)", L"Выкл. (один щелчок)", L"关（单击）", L"オフ (シングルクリック)", L"꺼짐 (한 번 클릭)"}},
    {{L"Only bookmarks on the bar", L"Только закладки на панели", L"仅书签栏上的书签", L"バー上のブックマークのみ", L"모음의 북마크만"}},
    {{L"Bar and menus", L"Панель и меню", L"书签栏和菜单", L"バーとメニュー", L"모음과 메뉴"}},
    {{L"Shows or hides the bookmarks bar in every File Explorer window. Bookmarks are kept when it is hidden.", L"Показывает или скрывает панель закладок в каждом окне Проводника. Закладки сохраняются, пока панель скрыта.", L"在每个文件资源管理器窗口中显示或隐藏书签栏。隐藏时书签仍会保留。", L"すべてのエクスプローラー ウィンドウでブックマーク バーを表示または非表示にします。非表示でもブックマークは保持されます。", L"모든 파일 탐색기 창에서 북마크 모음을 표시하거나 숨깁니다. 숨겨도 북마크는 유지됩니다."}},
    {{L"Shows the star on the bar (drag it to move it): click it to bookmark or unbookmark the folder you are in. Ctrl+Shift+D does the same, with or without the button.", L"Показывает на панели звёздочку (перетащите её, чтобы переместить): нажмите, чтобы добавить текущую папку в закладки или удалить из них. То же делает Ctrl+Shift+D, с кнопкой или без неё.", L"在栏上显示星形按钮（可拖动以移动）：单击可为当前所在文件夹添加或取消书签。Ctrl+Shift+D 的作用相同，无论是否显示该按钮。", L"バーに星を表示します (ドラッグで移動できます)。クリックすると、現在のフォルダーをブックマークに追加または削除します。Ctrl+Shift+D でも、ボタンの有無にかかわらず同じ操作ができます。", L"모음에 별을 표시합니다 (끌어서 이동할 수 있습니다). 클릭하면 현재 폴더를 북마크에 추가하거나 제거합니다. Ctrl+Shift+D도 단추 표시 여부와 관계없이 같은 동작을 합니다."}},
    {{L"Shows a gear on the bar (drag it to move it) that opens this window. Ctrl+Shift+comma opens it too, and so does the right-click menu of the bar.", L"Показывает на панели шестерёнку (перетащите её, чтобы переместить), которая открывает это окно. Его также открывают Ctrl+Shift+запятая и контекстное меню панели.", L"在栏上显示一个齿轮（可拖动以移动），单击可打开此窗口。Ctrl+Shift+逗号以及栏的右键菜单也可打开。", L"バーに歯車を表示します (ドラッグで移動できます)。クリックするとこのウィンドウが開きます。Ctrl+Shift+カンマやバーの右クリック メニューでも開けます。", L"모음에 톱니바퀴를 표시합니다 (끌어서 이동할 수 있습니다). 클릭하면 이 창이 열립니다. Ctrl+Shift+쉼표나 모음의 바로 가기 메뉴로도 열 수 있습니다."}},
    {{L"When you add a bookmark (star, drag and drop) or edit an address, a path that starts with a known folder is saved with its variable: C:\\Users\\You\\Documents becomes %USERPROFILE%\\Documents, so it keeps working if the user name or the drive changes. Bookmarks that already exist are not changed.", L"При добавлении закладки (звёздочкой, перетаскиванием) или изменении адреса путь, начинающийся с известной папки, сохраняется с её переменной: C:\\Users\\You\\Documents превращается в %USERPROFILE%\\Documents и продолжает работать при смене имени пользователя или диска. Уже существующие закладки не меняются.", L"添加书签（星形按钮、拖放）或编辑地址时，以已知文件夹开头的路径会连同其变量一起保存：C:\\Users\\You\\Documents 会变成 %USERPROFILE%\\Documents，这样用户名或驱动器改变后仍然有效。已有的书签不会改变。", L"ブックマーク (星、ドラッグ アンド ドロップ) の追加やアドレスの編集時に、既知のフォルダーで始まるパスはその変数付きで保存されます。C:\\Users\\You\\Documents は %USERPROFILE%\\Documents になり、ユーザー名やドライブが変わっても使えます。既存のブックマークは変更されません。", L"북마크(별, 끌어서 놓기)를 추가하거나 주소를 편집할 때, 알려진 폴더로 시작하는 경로는 해당 변수와 함께 저장됩니다. C:\\Users\\You\\Documents는 %USERPROFILE%\\Documents가 되어, 사용자 이름이나 드라이브가 바뀌어도 계속 작동합니다. 이미 있는 북마크는 변경되지 않습니다."}},
    {{L"Height of the bar, in pixels at 100% display scaling (20 to 64). It grows with the Windows scaling.", L"Высота панели в пикселях при масштабе 100 % (от 20 до 64). Увеличивается вместе с масштабом Windows.", L"书签栏的高度，单位为 100% 显示缩放下的像素（20 到 64）。会随 Windows 缩放比例增大。", L"バーの高さです。表示スケール 100% でのピクセル数 (20 ～ 64)。Windows の拡大率に合わせて大きくなります。", L"모음의 높이입니다. 디스플레이 배율 100%에서의 픽셀 수 (20~64). Windows 배율에 따라 커집니다."}},
    {{L"Space (in device-independent pixels, 0 to 6) the bar overlaps the Explorer header above it. Raise it if you see a thin gap between the bar and the toolbar; lower it if the bar covers part of the toolbar.", L"Пространство (в независимых от устройства пикселях, от 0 до 6), на которое панель заходит на заголовок Проводника выше. Увеличьте, если между панелью и панелью инструментов виден тонкий зазор; уменьшите, если панель закрывает часть панели инструментов.", L"书签栏与上方资源管理器标题区域重叠的空间（以与设备无关的像素计，0 到 6）。如果书签栏与工具栏之间出现细缝，请调大；如果书签栏盖住了部分工具栏，请调小。", L"バーが上のエクスプローラーのヘッダーに重なる幅です (デバイス非依存ピクセル、0 ～ 6)。バーとツール バーの間に細いすき間が見える場合は大きく、バーがツール バーの一部を隠す場合は小さくしてください。", L"모음이 위쪽 파일 탐색기 머리글과 겹치는 공간입니다 (장치 독립적 픽셀, 0~6). 모음과 도구 모음 사이에 가는 틈이 보이면 값을 올리고, 모음이 도구 모음 일부를 가리면 낮추세요."}},
    {{L"Colours of the bar, its menus and these windows. \"Follow Windows\" uses the system light or dark mode; Light and Dark force one of them.", L"Цвета панели, её меню и этих окон. «Как в Windows» использует светлый или тёмный режим системы; «Светлая» и «Тёмная» включают один из них принудительно.", L"书签栏、其菜单以及这些窗口的颜色。“跟随 Windows”使用系统的浅色或深色模式；“浅色”和“深色”则强制使用其中之一。", L"バー、そのメニュー、およびこれらのウィンドウの色です。「Windows に従う」はシステムのライト/ダーク モードを使い、「ライト」と「ダーク」はどちらかに固定します。", L"모음, 해당 메뉴 및 이 창들의 색입니다. \"Windows 설정 따르기\"는 시스템의 밝은/어두운 모드를 사용하고, \"밝게\"와 \"어둡게\"는 둘 중 하나로 고정합니다."}},
    {{L"Paints the star and the coloured part of the menu icons with your Windows accent colour. When off, they use the colour of the text.", L"Окрашивает звёздочку и цветную часть значков меню цветом акцента Windows. Когда выключено, используется цвет текста.", L"用 Windows 强调色绘制星形按钮和菜单图标的彩色部分。关闭时使用文字颜色。", L"星とメニュー アイコンの色付き部分を Windows のアクセント カラーで描きます。オフの場合は文字色を使います。", L"별과 메뉴 아이콘의 색이 있는 부분을 Windows 강조 색으로 칠합니다. 끄면 텍스트 색을 사용합니다."}},
    {{L"Shows only the icon (no name) for the chosen kind of entry on the bar, to fit more of them. The name and address appear in a tooltip when the pointer rests on the icon.", L"Показывает только значок (без названия) для выбранного вида записей на панели, чтобы их поместилось больше. Название и адрес появляются в подсказке, когда указатель находится над значком.", L"对栏上所选类型的条目只显示图标（不显示名称），以便容纳更多条目。指针停在图标上时，名称和地址会显示在提示中。", L"バー上で選んだ種類の項目に、名前を付けずアイコンだけを表示して、より多く並べられるようにします。ポインターをアイコンに合わせると、名前とアドレスがヒントに表示されます。", L"모음에서 선택한 종류의 항목을 이름 없이 아이콘만 표시하여 더 많이 들어가게 합니다. 포인터를 아이콘 위에 두면 이름과 주소가 설명 풍선에 표시됩니다."}},
    {{L"Off: one click opens a bookmark. Only bookmarks on the bar: they need a double click, so a single click can be used to select or drag them. Bar and menus: the double click also applies inside folder menus. Folders always open with one click.", L"Выкл.: один щелчок открывает закладку. Только закладки на панели: нужен двойной щелчок, поэтому одинарный можно использовать для выделения или перетаскивания. Панель и меню: двойной щелчок действует и внутри меню папок. Папки всегда открываются одним щелчком.", L"关：单击即可打开书签。仅书签栏上的书签：需要双击，因此单击可用于选择或拖动。书签栏和菜单：双击也适用于文件夹菜单内。文件夹始终单击即可打开。", L"オフ: 1 回のクリックでブックマークを開きます。バー上のブックマークのみ: ダブルクリックが必要なので、シングルクリックで選択やドラッグができます。バーとメニュー: フォルダー メニュー内でもダブルクリックが適用されます。フォルダーは常に 1 回のクリックで開きます。", L"꺼짐: 한 번 클릭하면 북마크가 열립니다. 모음의 북마크만: 두 번 클릭해야 하므로 한 번 클릭은 선택이나 끌기에 쓸 수 있습니다. 모음과 메뉴: 폴더 메뉴 안에서도 두 번 클릭이 적용됩니다. 폴더는 항상 한 번 클릭으로 열립니다."}},
    {{L"Asks for confirmation before adding several items by one drop, or opening many bookmarks at once (\"Open all\"), so a slip does not flood the bar or the tabs.", L"Запрашивает подтверждение перед добавлением нескольких элементов одним перетаскиванием или перед открытием многих закладок сразу («Открыть все»), чтобы случайное действие не заполнило панель или вкладки.", L"一次拖放添加多个项目，或一次打开许多书签（“全部打开”）之前先请求确认，避免误操作使书签栏或标签页被大量内容占满。", L"1 回のドロップで複数の項目を追加するとき、または多数のブックマークを一度に開く (「すべて開く」) 前に確認します。操作ミスでバーやタブがあふれるのを防ぎます。", L"한 번 끌어다 놓아 여러 항목을 추가하거나 많은 북마크를 한꺼번에 열기(\"모두 열기\") 전에 확인을 요청하여, 실수로 모음이나 탭이 가득 차지 않게 합니다."}},
    {{L"The question above appears when at least this many items (1 to 500) are involved.", L"Вопрос выше появляется, когда затрагивается не меньше указанного числа элементов (от 1 до 500).", L"涉及的项目数量不少于此值（1 到 500）时，会出现上面的询问。", L"上の確認は、対象の項目がこの数以上 (1 ～ 500) のときに表示されます。", L"위의 확인은 항목이 이 개수(1~500) 이상일 때 표시됩니다."}},
    {{L"Ctrl+Shift+D: bookmark or unbookmark the current folder\n", L"Ctrl+Shift+D: добавить текущую папку в закладки или удалить из них\n", L"Ctrl+Shift+D：为当前文件夹添加或取消书签\n", L"Ctrl+Shift+D: 現在のフォルダーをブックマークに追加または削除\n", L"Ctrl+Shift+D: 현재 폴더를 북마크에 추가하거나 제거\n"}},
    {{L"Ctrl+Shift+B: show or hide the bar\n", L"Ctrl+Shift+B: показать или скрыть панель\n", L"Ctrl+Shift+B：显示或隐藏书签栏\n", L"Ctrl+Shift+B: バーの表示/非表示\n", L"Ctrl+Shift+B: 모음 표시 또는 숨기기\n"}},
    {{L"Ctrl+Shift+O: bookmark manager\n", L"Ctrl+Shift+O: менеджер закладок\n", L"Ctrl+Shift+O：书签管理器\n", L"Ctrl+Shift+O: ブックマーク マネージャー\n", L"Ctrl+Shift+O: 북마크 관리자\n"}},
    {{L"Ctrl+Shift+comma: settings window\n", L"Ctrl+Shift+запятая: окно параметров\n", L"Ctrl+Shift+逗号：设置窗口\n", L"Ctrl+Shift+カンマ: 設定ウィンドウ\n", L"Ctrl+Shift+쉼표: 설정 창\n"}},
    {{L"Ctrl+Shift+Z: undo the last bookmark change\n", L"Ctrl+Shift+Z: отменить последнее изменение закладок\n", L"Ctrl+Shift+Z：撤销上一次书签更改\n", L"Ctrl+Shift+Z: 直前のブックマークの変更を元に戻す\n", L"Ctrl+Shift+Z: 마지막 북마크 변경 실행 취소\n"}},
    {{L"Ctrl+Shift+Y: redo it\n", L"Ctrl+Shift+Y: повторить его\n", L"Ctrl+Shift+Y：重做\n", L"Ctrl+Shift+Y: やり直す\n", L"Ctrl+Shift+Y: 다시 실행\n"}},
    {{L"Alt+1 to Alt+8: open the 1st to 8th bookmark\n", L"Alt+1 — Alt+8: открыть закладку с 1-й по 8-ю\n", L"Alt+1 到 Alt+8：打开第 1 到第 8 个书签\n", L"Alt+1 ～ Alt+8: 1 番目から 8 番目のブックマークを開く\n", L"Alt+1~Alt+8: 1번째~8번째 북마크 열기\n"}},
    {{L"Alt+9: open the last bookmark", L"Alt+9: открыть последнюю закладку", L"Alt+9：打开最后一个书签", L"Alt+9: 最後のブックマークを開く", L"Alt+9: 마지막 북마크 열기"}},
    {{L"Ctrl+click or middle click: open in a new tab (folders)\n", L"Ctrl+щелчок или средняя кнопка: открыть в новой вкладке (папки)\n", L"Ctrl+单击或鼠标中键：在新标签页中打开（文件夹）\n", L"Ctrl+クリックまたは中クリック: 新しいタブで開く (フォルダー)\n", L"Ctrl+클릭 또는 가운데 클릭: 새 탭에서 열기 (폴더)\n"}},
    {{L"Shift+click: open in a new window (folders)\n", L"Shift+щелчок: открыть в новом окне (папки)\n", L"Shift+单击：在新窗口中打开（文件夹）\n", L"Shift+クリック: 新しいウィンドウで開く (フォルダー)\n", L"Shift+클릭: 새 창에서 열기 (폴더)\n"}},
    {{L"Middle click on a folder: open all its bookmarks in tabs\n", L"Средняя кнопка на папке: открыть все закладки во вкладках\n", L"鼠标中键单击文件夹：在标签页中打开其所有书签\n", L"フォルダーを中クリック: すべてのブックマークをタブで開く\n", L"폴더를 가운데 클릭: 모든 북마크를 탭으로 열기\n"}},
    {{L"Ctrl+drag inside the bar: copy instead of move\n", L"Ctrl+перетаскивание в панели: копировать вместо перемещения\n", L"在栏内 Ctrl+拖动：复制而不是移动\n", L"バー内で Ctrl+ドラッグ: 移動ではなくコピー\n", L"막대 안에서 Ctrl+끌기: 이동 대신 복사\n"}},
    {{L"Drop on the tab strip or the toolbar: open in tabs\n", L"Перетащить на полосу вкладок или панель инструментов: открыть во вкладках\n", L"拖放到标签栏或工具栏：在标签页中打开\n", L"タブ バーまたはツール バーにドロップ: タブで開く\n", L"탭 표시줄이나 도구 모음에 놓기: 탭으로 열기\n"}},
    {{L"Shift+drop on the tab strip or the toolbar: open in a new window\n", L"Shift+отпустить на полосе вкладок или панели инструментов: открыть в новом окне\n", L"Shift+放开到标签栏或工具栏：在新窗口中打开\n", L"タブ バーまたはツール バーで Shift+ドロップ: 新しいウィンドウで開く\n", L"탭 표시줄이나 도구 모음에 Shift+놓기: 새 창에서 열기\n"}},
    {{L"Ctrl+drop outside the window: open in a new tab\n", L"Ctrl+отпустить за пределами окна: открыть в новой вкладке\n", L"在窗口外 Ctrl+放开：在新标签页中打开\n", L"ウィンドウの外で Ctrl+ドロップ: 新しいタブで開く\n", L"창 밖에서 Ctrl+놓기: 새 탭에서 열기\n"}},
    {{L"Shift+drop outside the window: open in a new window\n", L"Shift+отпустить за пределами окна: открыть в новом окне\n", L"在窗口外 Shift+放开：在新窗口中打开\n", L"ウィンドウの外で Shift+ドロップ: 新しいウィンドウで開く\n", L"창 밖에서 Shift+놓기: 새 창에서 열기\n"}},
    {{L"Drop on a folder of Explorer: copy it there\n", L"Перетащить на папку Проводника: скопировать туда\n", L"拖放到资源管理器的文件夹：复制到该处\n", L"エクスプローラーのフォルダーにドロップ: そこへコピー\n", L"탐색기 폴더에 놓기: 그 위치로 복사\n"}},
    {{L"Alt+drag out of the bar: delete (if enabled)\n", L"Alt+перетащить за пределы панели: удалить (если включено)\n", L"Alt+拖出栏外：删除（如已启用）\n", L"Alt+バーの外へドラッグ: 削除 (有効な場合)\n", L"Alt+막대 밖으로 끌기: 삭제 (사용 설정한 경우)\n"}},
    {{L"Shift+drop a folder on the bar: import it with its subfolders", L"Shift+перетащить папку на панель: импортировать с вложенными папками", L"Shift+将文件夹拖放到栏上：连同子文件夹导入", L"フォルダーを Shift+バーにドロップ: サブフォルダーごとインポート", L"폴더를 Shift+막대에 놓기: 하위 폴더와 함께 가져오기"}},
    {{L"Writes extra information (self-tests, layout and icon decisions) to the Windhawk log. Only useful to find a problem; leave it off otherwise.", L"Записывает дополнительные сведения (самопроверки, решения по раскладке и значкам) в журнал Windhawk. Полезно только для поиска проблем; в остальных случаях оставьте выключенным.", L"将额外信息（自检、布局和图标决策）写入 Windhawk 日志。仅在查找问题时有用，其余时候请保持关闭。", L"追加情報 (セルフテスト、レイアウトとアイコンの判断) を Windhawk のログに書き込みます。問題を調べるときにのみ役立ちます。それ以外はオフのままにしてください。", L"추가 정보(자체 테스트, 레이아웃 및 아이콘 결정)를 Windhawk 로그에 기록합니다. 문제를 찾을 때만 유용하며, 그 외에는 꺼 두세요."}},
    {{L"Puts every option back to its default value in this window. Nothing is saved until you press OK.", L"Возвращает в этом окне все параметры к значениям по умолчанию. Ничего не сохраняется, пока вы не нажмёте OK.", L"将此窗口中的所有选项恢复为默认值。在按“确定”之前不会保存任何内容。", L"このウィンドウのすべてのオプションを既定値に戻します。OK を押すまで何も保存されません。", L"이 창의 모든 옵션을 기본값으로 되돌립니다. 확인을 누르기 전에는 아무것도 저장되지 않습니다."}},
    {{L"Saves the settings and closes this window.", L"Сохраняет параметры и закрывает это окно.", L"保存设置并关闭此窗口。", L"設定を保存して、このウィンドウを閉じます。", L"설정을 저장하고 이 창을 닫습니다."}},
    {{L"Closes this window and discards the changes made here.", L"Закрывает это окно и отменяет сделанные здесь изменения.", L"关闭此窗口并放弃在此所做的更改。", L"このウィンドウを閉じて、ここで行った変更を破棄します。", L"이 창을 닫고 여기서 변경한 내용을 취소합니다."}},
    {{L"Chooses the language of the bar, its menus and these windows. \"Automatic\" follows the display language of Windows.", L"Выбирает язык панели, её меню и этих окон. «Автоматически» следует языку интерфейса Windows.", L"选择书签栏、其菜单以及这些窗口的语言。“自动”跟随 Windows 的显示语言。", L"バー、そのメニュー、およびこれらのウィンドウの言語を選びます。「自動」は Windows の表示言語に従います。", L"모음, 해당 메뉴 및 이 창들의 언어를 선택합니다. \"자동\"은 Windows 표시 언어를 따릅니다."}},
    {{L"Bookmark manager", L"Менеджер закладок", L"书签管理器", L"ブックマーク マネージャー", L"북마크 관리자"}},
    {{L"Bookmark manager - unsaved changes", L"Менеджер закладок — есть несохранённые изменения", L"书签管理器 - 有未保存的更改", L"ブックマーク マネージャー - 未保存の変更あり", L"북마크 관리자 - 저장하지 않은 변경 내용 있음"}},
    {{L"Up", L"Вверх", L"上移", L"上へ", L"위로"}},
    {{L"Down", L"Вниз", L"下移", L"下へ", L"아래로"}},
    {{L"Top", L"В начало", L"移到顶部", L"先頭へ", L"맨 위로"}},
    {{L"Bottom", L"В конец", L"移到底部", L"末尾へ", L"맨 아래로"}},
    {{L"New \x25BE", L"Создать \x25BE", L"新建 \x25BE", L"新規 \x25BE", L"새로 만들기 \x25BE"}},
    {{L"Sort \x25BE", L"Сортировка \x25BE", L"排序 \x25BE", L"並べ替え \x25BE", L"정렬 \x25BE"}},
    {{L"Reverse order", L"Обратный порядок", L"倒序", L"逆順", L"역순"}},
    {{L"Folders first", L"Сначала папки", L"文件夹优先", L"フォルダーを先に", L"폴더 먼저"}},
    {{L"Check links \x25BE", L"Проверка ссылок \x25BE", L"检查链接 \x25BE", L"リンクの確認 \x25BE", L"링크 확인 \x25BE"}},
    {{L"Name", L"Название", L"名称", L"名前", L"이름"}},
    {{L"Address", L"Адрес", L"地址", L"アドレス", L"주소"}},
    {{L"Import…", L"Импорт…", L"导入…", L"インポート…", L"가져오기…"}},
    {{L"Export…", L"Экспорт…", L"导出…", L"エクスポート…", L"내보내기…"}},
    {{L"\x2014\x2014\x2014  Separator  \x2014\x2014\x2014", L"\x2014\x2014\x2014  Разделитель  \x2014\x2014\x2014", L"\x2014\x2014\x2014  分隔符  \x2014\x2014\x2014", L"\x2014\x2014\x2014  区切り線  \x2014\x2014\x2014", L"\x2014\x2014\x2014  구분선  \x2014\x2014\x2014"}},
    {{L"Folder…", L"Папка…", L"文件夹…", L"フォルダー…", L"폴더…"}},
    {{L"Separator", L"Разделитель", L"分隔符", L"区切り線", L"구분선"}},
    {{L"By name", L"По названию", L"按名称", L"名前順", L"이름순"}},
    {{L"By address (site or path)", L"По адресу (сайту или пути)", L"按地址（网站或路径）", L"アドレス順 (サイトまたはパス)", L"주소순 (사이트 또는 경로)"}},
    {{L"By type", L"По типу", L"按类型", L"種類順", L"형식순"}},
    {{L"Keep the current order", L"Сохранить текущий порядок", L"保持当前顺序", L"現在の順序を維持", L"현재 순서 유지"}},
    {{L"Top level", L"Верхний уровень", L"顶层", L"最上位", L"최상위"}},
    {{L"This folder", L"Эта папка", L"此文件夹", L"このフォルダー", L"이 폴더"}},
    {{L"Top level and every folder", L"Верхний уровень и все папки", L"顶层及所有文件夹", L"最上位とすべてのフォルダー", L"최상위 및 모든 폴더"}},
    {{L"This folder and its subfolders", L"Эта папка и её подпапки", L"此文件夹及其子文件夹", L"このフォルダーとサブフォルダー", L"이 폴더와 하위 폴더"}},
    {{L"Everything", L"Всё", L"全部", L"すべて", L"전체"}},
    {{L"(top level)", L"(верхний уровень)", L"（顶层）", L"(最上位)", L"(최상위)"}},
    {{L"Set %d", L"Набор %d", L"第 %d 组", L"セット %d", L"집합 %d"}},
    {{L"%d set(s) of duplicates found. The extra copies are selected: \"Delete selected\" removes them and keeps the first of each set.", L"Найдено наборов дубликатов: %d. Лишние копии выделены: «Удалить выбранные» удаляет их и оставляет первую в каждом наборе.", L"找到 %d 组重复项。多余的副本已被选中：“删除所选”会将其删除，并保留每组中的第一个。", L"重複が %d セット見つかりました。余分なコピーが選択されています。「選択した項目を削除」で、各セットの最初の 1 件を残して削除します。", L"중복 집합 %d개를 찾았습니다. 불필요한 사본이 선택되었습니다: \"선택 항목 삭제\"는 각 집합의 첫 번째 항목만 남기고 삭제합니다."}},
    {{L"Compared ignoring capital letters, a final slash and \"www.\". Web pages that differ in the part after the address are not duplicates.", L"Сравнение без учёта регистра, косой черты в конце и «www.». Веб-страницы, отличающиеся частью после адреса, дубликатами не считаются.", L"比较时忽略大小写、末尾的斜杠和“www.”。网页地址之后的部分不同则不算重复。", L"大文字と小文字、末尾のスラッシュ、「www.」を無視して比較します。アドレスより後ろの部分が異なる Web ページは重複とは見なされません。", L"대/소문자, 끝의 슬래시, \"www.\"를 무시하고 비교했습니다. 주소 뒤의 부분이 다른 웹 페이지는 중복이 아닙니다."}},
    {{L"%d link(s) point to something that does not exist.", L"Ссылок на несуществующие объекты: %d.", L"有 %d 个链接指向不存在的内容。", L"存在しないものを指すリンクが %d 件あります。", L"존재하지 않는 대상을 가리키는 링크가 %d개 있습니다."}},
    {{L"Not checked: web links, shell items and %d link(s) on network or removable drives (they may only be offline).", L"Не проверено: веб-ссылки, элементы оболочки и ссылок на сетевых или съёмных дисках: %d (они могут быть просто недоступны).", L"未检查：网页链接、外壳项目，以及网络或可移动驱动器上的 %d 个链接（它们可能只是处于离线状态）。", L"未確認: Web リンク、シェル項目、およびネットワーク ドライブやリムーバブル ドライブ上の %d 件のリンク (オフラインなだけの可能性があります)。", L"확인하지 않음: 웹 링크, 셸 항목, 네트워크 또는 이동식 드라이브의 링크 %d개 (오프라인일 뿐일 수 있습니다)."}},
    {{L"An environment variable in the address is not defined", L"Переменная среды в адресе не определена", L"地址中的环境变量未定义", L"アドレス内の環境変数が定義されていません", L"주소의 환경 변수가 정의되지 않았습니다"}},
    {{L"Does not exist", L"Не существует", L"不存在", L"存在しません", L"존재하지 않음"}},
    {{L"Duplicate bookmarks", L"Дубликаты закладок", L"重复的书签", L"重複したブックマーク", L"중복된 북마크"}},
    {{L"Broken links", L"Нерабочие ссылки", L"失效的链接", L"リンク切れ", L"끊어진 링크"}},
    {{L"Go to", L"Перейти", L"转到", L"移動", L"이동"}},
    {{L"Delete selected", L"Удалить выбранные", L"删除所选", L"選択した項目を削除", L"선택 항목 삭제"}},
    {{L"Close", L"Закрыть", L"关闭", L"閉じる", L"닫기"}},
    {{L"Folder", L"Папка", L"文件夹", L"フォルダー", L"폴더"}},
    {{L"Problem", L"Проблема", L"问题", L"問題", L"문제"}},
    {{L"Set", L"Набор", L"组", L"セット", L"집합"}},
    {{L"Select one or more entries. Double-click or Go to shows the first selected one in the manager.", L"Выберите одну или несколько записей. Двойной щелчок или «Перейти» показывает первую выбранную в менеджере.", L"请选择一个或多个条目。双击或“转到”会在管理器中显示第一个选中的条目。", L"1 つ以上の項目を選択してください。ダブルクリックまたは「移動」で、選択した最初の項目をマネージャーに表示します。", L"항목을 하나 이상 선택하세요. 두 번 클릭하거나 \"이동\"을 누르면 선택한 첫 항목을 관리자에 표시합니다."}},
    {{L"Closes this window and selects the first selected entry in the manager tree.", L"Закрывает это окно и выделяет первую выбранную запись в дереве менеджера.", L"关闭此窗口，并在管理器树中选中第一个选中的条目。", L"このウィンドウを閉じて、マネージャーのツリーで選択した最初の項目を選びます。", L"이 창을 닫고 관리자 트리에서 선택한 첫 항목을 선택합니다."}},
    {{L"Removes the selected entries from the manager. Nothing is final until you press OK in the manager; Cancel there discards it.", L"Удаляет выбранные записи из менеджера. Ничего не окончательно, пока вы не нажмёте OK в менеджере; «Отмена» там отменяет изменения.", L"从管理器中移除所选条目。在管理器中按“确定”之前不会生效；在那里按“取消”则会放弃。", L"選択した項目をマネージャーから削除します。マネージャーで OK を押すまで確定しません。そこでキャンセルすると破棄されます。", L"선택한 항목을 관리자에서 제거합니다. 관리자에서 확인을 누르기 전에는 확정되지 않으며, 거기서 취소하면 되돌립니다."}},
    {{L"Closes this window.", L"Закрывает это окно.", L"关闭此窗口。", L"このウィンドウを閉じます。", L"이 창을 닫습니다."}},
    {{L"Find duplicate bookmarks…", L"Найти дубликаты закладок…", L"查找重复的书签…", L"重複したブックマークを検索…", L"중복된 북마크 찾기…"}},
    {{L"Find broken links…", L"Найти нерабочие ссылки…", L"查找失效的链接…", L"リンク切れを検索…", L"끊어진 링크 찾기…"}},
    {{L"No duplicate bookmarks found.", L"Дубликатов закладок не найдено.", L"未找到重复的书签。", L"重複したブックマークは見つかりませんでした。", L"중복된 북마크를 찾지 못했습니다."}},
    {{L"No broken links found.", L"Нерабочих ссылок не найдено.", L"未找到失效的链接。", L"リンク切れは見つかりませんでした。", L"끊어진 링크를 찾지 못했습니다."}},
    {{L"Check links", L"Проверка ссылок", L"检查链接", L"リンクの確認", L"링크 확인"}},
    {{L"Delete the folder \"%.100ls\" and the %d bookmark(s) in it?", L"Удалить папку «%.100ls» и закладок в ней: %d?", L"删除文件夹“%.100ls”及其中的 %d 个书签吗？", L"フォルダー「%.100ls」と、その中の %d 件のブックマークを削除しますか?", L"폴더 \"%.100ls\"와(과) 그 안의 북마크 %d개를 삭제하시겠습니까?"}},
    {{L"Delete the folder \"%ls\" and the %d bookmark(s) inside it?", L"Удалить папку «%ls» и закладок внутри неё: %d?", L"删除文件夹“%ls”及其内部的 %d 个书签吗？", L"フォルダー「%ls」と、その中の %d 件のブックマークを削除しますか?", L"폴더 \"%ls\"와(과) 그 안의 북마크 %d개를 삭제하시겠습니까?"}},
    {{L"Delete folder", L"Удалить папку", L"删除文件夹", L"フォルダーの削除", L"폴더 삭제"}},
    {{L"A folder needs a name.", L"У папки должно быть название.", L"文件夹需要一个名称。", L"フォルダーには名前が必要です。", L"폴더에는 이름이 필요합니다."}},
    {{L"This address cannot be used: ", L"Этот адрес нельзя использовать: ", L"无法使用此地址：", L"このアドレスは使用できません: ", L"이 주소는 사용할 수 없습니다: "}},
    {{L"The bookmarks were changed elsewhere (another window or the star button) while this window was open.\n\nSaving will replace those changes with what you see here. Save anyway?", L"Закладки были изменены в другом месте (в другом окне или кнопкой со звёздочкой), пока это окно было открыто.\n\nСохранение заменит эти изменения тем, что вы видите здесь. Всё равно сохранить?", L"在此窗口打开期间，书签在其他位置（另一个窗口或星形按钮）被更改了。\n\n保存将用您在此看到的内容替换那些更改。仍要保存吗？", L"このウィンドウを開いている間に、ブックマークが別の場所 (別のウィンドウまたは星ボタン) で変更されました。\n\n保存すると、それらの変更がここに表示されている内容で置き換えられます。このまま保存しますか?", L"이 창이 열려 있는 동안 다른 곳(다른 창 또는 별 단추)에서 북마크가 변경되었습니다.\n\n저장하면 그 변경 내용이 여기에 보이는 내용으로 바뀝니다. 그래도 저장하시겠습니까?"}},
    {{L"The bookmarks could not be saved: the list is too large. Delete some bookmarks and try again.", L"Не удалось сохранить закладки: список слишком большой. Удалите несколько закладок и повторите попытку.", L"无法保存书签：列表太大。请删除一些书签后重试。", L"ブックマークを保存できませんでした: 一覧が大きすぎます。いくつか削除してからもう一度お試しください。", L"북마크를 저장할 수 없습니다: 목록이 너무 큽니다. 북마크를 일부 삭제한 후 다시 시도하세요."}},
    {{L"Import adds to the saved bookmarks. Save your changes first?", L"Импорт добавляет закладки к сохранённым. Сначала сохранить ваши изменения?", L"导入会添加到已保存的书签中。先保存您的更改吗？", L"インポートは保存済みのブックマークに追加されます。先に変更を保存しますか?", L"가져오기는 저장된 북마크에 추가됩니다. 먼저 변경 내용을 저장하시겠습니까?"}},
    {{L"Export writes the saved bookmarks. Save your changes first?", L"Экспорт записывает сохранённые закладки. Сначала сохранить ваши изменения?", L"导出会写入已保存的书签。先保存您的更改吗？", L"エクスポートは保存済みのブックマークを書き出します。先に変更を保存しますか?", L"내보내기는 저장된 북마크를 기록합니다. 먼저 변경 내용을 저장하시겠습니까?"}},
    {{L"Discard your changes?", L"Отменить ваши изменения?", L"放弃您的更改吗？", L"変更を破棄しますか?", L"변경 내용을 취소하시겠습니까?"}},
    {{L"Search bookmarks (name or address)", L"Поиск закладок (по названию или адресу)", L"搜索书签（名称或地址）", L"ブックマークを検索 (名前またはアドレス)", L"북마크 검색 (이름 또는 주소)"}},
    {{L"Type part of a name or address: the list shows only the matching bookmarks, inside the folders that hold them (a folder whose name matches shows all its content). Press Enter to jump to the next match. Empty the box to see everything again.", L"Введите часть названия или адреса: в списке останутся только подходящие закладки внутри содержащих их папок (если название папки подходит, показывается всё её содержимое). Нажмите Enter, чтобы перейти к следующему совпадению. Очистите поле, чтобы снова увидеть всё.", L"输入名称或地址的一部分：列表只显示匹配的书签及其所在的文件夹（名称匹配的文件夹会显示其全部内容）。按 Enter 可跳到下一个匹配项。清空输入框即可再次查看全部。", L"名前またはアドレスの一部を入力してください。一致するブックマークだけが、それを含むフォルダーの中に表示されます (名前が一致したフォルダーはその内容がすべて表示されます)。Enter キーで次の一致に移動します。ボックスを空にすると、すべて表示されます。", L"이름이나 주소의 일부를 입력하세요. 일치하는 북마크만 해당 북마크가 들어 있는 폴더 안에 표시됩니다 (이름이 일치하는 폴더는 내용 전체가 표시됩니다). Enter를 누르면 다음 일치 항목으로 이동합니다. 입력란을 비우면 다시 모두 표시됩니다."}},
    {{L"Moves the selected entry one place up inside its folder.", L"Перемещает выбранную запись на одно место вверх внутри её папки.", L"将所选条目在其文件夹内上移一位。", L"選択した項目を、そのフォルダー内で 1 つ上に移動します。", L"선택한 항목을 해당 폴더 안에서 한 칸 위로 이동합니다."}},
    {{L"Moves the selected entry one place down inside its folder.", L"Перемещает выбранную запись на одно место вниз внутри её папки.", L"将所选条目在其文件夹内下移一位。", L"選択した項目を、そのフォルダー内で 1 つ下に移動します。", L"선택한 항목을 해당 폴더 안에서 한 칸 아래로 이동합니다."}},
    {{L"Moves the selected entry to the first place of its folder.", L"Перемещает выбранную запись на первое место в её папке.", L"将所选条目移到其文件夹的第一位。", L"選択した項目を、そのフォルダーの先頭に移動します。", L"선택한 항목을 해당 폴더의 맨 앞으로 이동합니다."}},
    {{L"Moves the selected entry to the last place of its folder.", L"Перемещает выбранную запись на последнее место в её папке.", L"将所选条目移到其文件夹的最后一位。", L"選択した項目を、そのフォルダーの末尾に移動します。", L"선택한 항목을 해당 폴더의 맨 뒤로 이동합니다."}},
    {{L"New folder: created inside the selected folder, or next to the selected bookmark, and named by you. New separator: a thin line right after the selected entry, to group bookmarks on the bar and in menus. F2 renames the selected entry.", L"Новая папка: создаётся внутри выбранной папки или рядом с выбранной закладкой, название задаёте вы. Новый разделитель: тонкая линия сразу после выбранной записи, чтобы группировать закладки на панели и в меню. F2 переименовывает выбранную запись.", L"新建文件夹：创建在所选文件夹内，或所选书签旁边，名称由您指定。新建分隔符：在所选条目之后加一条细线，用于在书签栏和菜单中为书签分组。按 F2 可重命名所选条目。", L"新しいフォルダー: 選択したフォルダーの中、または選択したブックマークの隣に作成し、名前を付けます。新しい区切り線: 選択した項目の直後に細い線を入れて、バーとメニューでブックマークをグループ分けします。F2 キーで選択した項目の名前を変更できます。", L"새 폴더: 선택한 폴더 안이나 선택한 북마크 옆에 만들며, 이름은 직접 지정합니다. 새 구분선: 선택한 항목 바로 뒤에 가는 선을 넣어 모음과 메뉴에서 북마크를 묶습니다. F2 키로 선택한 항목의 이름을 바꿀 수 있습니다."}},
    {{L"Makes a copy of the selected bookmark or folder (with everything inside it) right after it.", L"Создаёт копию выбранной закладки или папки (со всем содержимым) сразу после неё.", L"在所选书签或文件夹（连同其中全部内容）之后创建一份副本。", L"選択したブックマークまたはフォルダー (中身ごと) のコピーを、その直後に作成します。", L"선택한 북마크나 폴더(안의 내용 포함)의 사본을 바로 뒤에 만듭니다."}},
    {{L"Deletes the selected bookmark or folder (Delete key), with everything inside it. Nothing is final until you press OK.", L"Удаляет выбранную закладку или папку (клавиша Delete) со всем содержимым. Ничего не окончательно, пока вы не нажмёте OK.", L"删除所选书签或文件夹（Delete 键）及其中全部内容。在按“确定”之前不会生效。", L"選択したブックマークまたはフォルダーを、中身ごと削除します (Delete キー)。OK を押すまで確定しません。", L"선택한 북마크나 폴더를 안의 내용과 함께 삭제합니다 (Delete 키). 확인을 누르기 전에는 확정되지 않습니다."}},
    {{L"Sorts by name, address or type, in this folder, in it and its subfolders, or everywhere. \"Keep the current order\" only applies the two boxes below.", L"Сортирует по названию, адресу или типу: в этой папке, в ней и её подпапках или везде. «Сохранить текущий порядок» применяет только два флажка ниже.", L"按名称、地址或类型排序，范围可以是此文件夹、此文件夹及其子文件夹，或所有位置。“保持当前顺序”只应用下面两个复选框。", L"名前、アドレス、種類で並べ替えます。対象はこのフォルダー、このフォルダーとサブフォルダー、またはすべてです。「現在の順序を維持」は、下の 2 つのチェック ボックスだけを適用します。", L"이름, 주소 또는 형식순으로 정렬합니다. 범위는 이 폴더, 이 폴더와 하위 폴더, 또는 전체입니다. \"현재 순서 유지\"는 아래의 두 확인란만 적용합니다."}},
    {{L"Reverses the order chosen in Sort (Z-A, last to first). With \"Keep the current order\" it turns the list around.", L"Меняет порядок, выбранный в «Сортировке», на обратный (Я—А, с конца к началу). Вместе с «Сохранить текущий порядок» просто переворачивает список.", L"反转“排序”中选择的顺序（Z-A，从后往前）。配合“保持当前顺序”时，会将列表倒过来。", L"「並べ替え」で選んだ順序を逆にします (Z～A、後ろから前)。「現在の順序を維持」と組み合わせると、一覧を逆順にします。", L"\"정렬\"에서 선택한 순서를 뒤집습니다 (Z-A, 마지막부터). \"현재 순서 유지\"와 함께 쓰면 목록을 거꾸로 만듭니다."}},
    {{L"Looks for duplicate bookmarks (same address) or for links to files and folders that no longer exist, and lets you delete them or jump to them.", L"Ищет дубликаты закладок (с одинаковым адресом) или ссылки на несуществующие файлы и папки и позволяет удалить их или перейти к ним.", L"查找重复的书签（地址相同）或指向已不存在的文件和文件夹的链接，并让您删除它们或跳转到它们。", L"重複したブックマーク (同じアドレス) や、存在しなくなったファイルやフォルダーへのリンクを探し、削除またはその場所へ移動できます。", L"중복된 북마크(같은 주소)나 더 이상 없는 파일 및 폴더로 연결되는 링크를 찾아, 삭제하거나 해당 위치로 이동할 수 있게 합니다."}},
    {{L"Puts folders before bookmarks when sorting. Turn it off to mix them by the chosen criterion.", L"При сортировке ставит папки перед закладками. Выключите, чтобы смешивать их по выбранному критерию.", L"排序时将文件夹放在书签之前。关闭后将按所选条件混合排列。", L"並べ替えるときに、フォルダーをブックマークより前に置きます。オフにすると、選んだ基準で混ぜて並べます。", L"정렬할 때 폴더를 북마크보다 앞에 둡니다. 끄면 선택한 기준에 따라 섞어서 정렬합니다."}},
    {{L"The text shown on the bar and in menus. A bookmark with an empty name shows its address.", L"Текст, показываемый на панели и в меню. У закладки с пустым названием показывается её адрес.", L"显示在书签栏和菜单中的文字。名称为空的书签会显示其地址。", L"バーとメニューに表示される文字です。名前が空のブックマークはアドレスが表示されます。", L"모음과 메뉴에 표시되는 텍스트입니다. 이름이 비어 있는 북마크는 주소를 표시합니다."}},
    {{L"The text shown on the bar and in menus. A bookmark with an empty name shows its address. Applied when you leave the box or press Enter.", L"Текст, показываемый на панели и в меню. У закладки с пустым названием показывается её адрес. Применяется, когда вы покидаете поле или нажимаете Enter.", L"显示在书签栏和菜单中的文字。名称为空的书签会显示其地址。离开输入框或按 Enter 时生效。", L"バーとメニューに表示される文字です。名前が空のブックマークはアドレスが表示されます。ボックスから移動するか Enter キーを押すと反映されます。", L"모음과 메뉴에 표시되는 텍스트입니다. 이름이 비어 있는 북마크는 주소를 표시합니다. 입력란을 벗어나거나 Enter를 누르면 적용됩니다."}},
    {{L"Web address, folder path, file or program the bookmark opens. Folders do not have one.", L"Веб-адрес, путь к папке, файл или программа, которые открывает закладка. У папок его нет.", L"书签所打开的网址、文件夹路径、文件或程序。文件夹没有此项。", L"ブックマークが開く Web アドレス、フォルダーのパス、ファイル、またはプログラムです。フォルダーにはありません。", L"북마크가 여는 웹 주소, 폴더 경로, 파일 또는 프로그램입니다. 폴더에는 없습니다."}},
    {{L"Web address, folder path, file or program the bookmark opens. Applied when you leave the box or press Enter; an address that cannot be used is refused.", L"Веб-адрес, путь к папке, файл или программа, которые открывает закладка. Применяется, когда вы покидаете поле или нажимаете Enter; непригодный адрес отклоняется.", L"书签所打开的网址、文件夹路径、文件或程序。离开输入框或按 Enter 时生效；无法使用的地址会被拒绝。", L"ブックマークが開く Web アドレス、フォルダーのパス、ファイル、またはプログラムです。ボックスから移動するか Enter キーを押すと反映されます。使用できないアドレスは拒否されます。", L"북마크가 여는 웹 주소, 폴더 경로, 파일 또는 프로그램입니다. 입력란을 벗어나거나 Enter를 누르면 적용되며, 사용할 수 없는 주소는 거부됩니다."}},
    {{L"Adds bookmarks from an HTML file (Firefox, Chrome, Edge) inside a new folder \"Imported bookmarks\".", L"Добавляет закладки из файла HTML (Firefox, Chrome, Edge) в новую папку «Импортированные закладки».", L"将 HTML 文件（Firefox、Chrome、Edge）中的书签添加到新文件夹“导入的书签”中。", L"HTML ファイル (Firefox、Chrome、Edge) のブックマークを、新しいフォルダー「インポートしたブックマーク」の中に追加します。", L"HTML 파일(Firefox, Chrome, Edge)의 북마크를 새 폴더 \"가져온 북마크\" 안에 추가합니다."}},
    {{L"Writes all saved bookmarks to an HTML file that browsers can import.", L"Записывает все сохранённые закладки в файл HTML, который могут импортировать браузеры.", L"将所有已保存的书签写入浏览器可以导入的 HTML 文件。", L"保存済みのすべてのブックマークを、ブラウザーでインポートできる HTML ファイルに書き出します。", L"저장된 모든 북마크를 브라우저에서 가져올 수 있는 HTML 파일로 기록합니다."}},
    {{L"Saves every change made in this window and closes it.", L"Сохраняет все изменения, сделанные в этом окне, и закрывает его.", L"保存在此窗口中所做的全部更改并关闭窗口。", L"このウィンドウで行ったすべての変更を保存して、閉じます。", L"이 창에서 변경한 모든 내용을 저장하고 창을 닫습니다."}},
    {{L"Closes this window and discards the changes (it asks first if there are unsaved ones).", L"Закрывает это окно и отменяет изменения (если есть несохранённые, сначала спросит).", L"关闭此窗口并放弃更改（若有未保存的更改会先询问）。", L"このウィンドウを閉じて、変更を破棄します (未保存の変更がある場合は先に確認します)。", L"이 창을 닫고 변경 내용을 취소합니다 (저장하지 않은 내용이 있으면 먼저 묻습니다)."}},
    {{L"empty link", L"пустая ссылка", L"空链接", L"空のリンク", L"빈 링크"}},
    {{L"link too long", L"ссылка слишком длинная", L"链接过长", L"リンクが長すぎます", L"링크가 너무 깁니다"}},
    {{L"control characters", L"управляющие символы", L"控制字符", L"制御文字", L"제어 문자"}},
    {{L"device paths are not supported", L"пути к устройствам не поддерживаются", L"不支持设备路径", L"デバイス パスはサポートされていません", L"장치 경로는 지원되지 않습니다"}},
    {{L"incomplete UNC path", L"неполный путь UNC", L"不完整的 UNC 路径", L"不完全な UNC パス", L"불완전한 UNC 경로"}},
    {{L"scheme cannot be opened", L"схему нельзя открыть", L"无法打开该协议", L"このスキームは開けません", L"이 스킴은 열 수 없습니다"}},
    {{L"drive-relative path", L"путь относительно диска", L"相对于驱动器的路径", L"ドライブ相対パス", L"드라이브 상대 경로"}},
    {{L"relative path or unknown format", L"относительный путь или неизвестный формат", L"相对路径或未知格式", L"相対パスまたは不明な形式", L"상대 경로 또는 알 수 없는 형식"}},
    {{L"cannot expand environment variables", L"не удаётся развернуть переменные среды", L"无法展开环境变量", L"環境変数を展開できません", L"환경 변수를 확장할 수 없습니다"}},
    {{L"path is not absolute", L"путь не является абсолютным", L"路径不是绝对路径", L"パスが絶対パスではありません", L"경로가 절대 경로가 아닙니다"}},
    {{L"drive not available", L"диск недоступен", L"驱动器不可用", L"ドライブを使用できません", L"드라이브를 사용할 수 없습니다"}},
    {{L"path not found", L"путь не найден", L"找不到路径", L"パスが見つかりません", L"경로를 찾을 수 없습니다"}},
    {{L"unknown shell location", L"неизвестное расположение оболочки", L"未知的外壳位置", L"不明なシェルの場所", L"알 수 없는 셸 위치"}},
    {{L"invalid file URL", L"недопустимый URL файла", L"无效的文件 URL", L"無効なファイル URL", L"잘못된 파일 URL"}},
    {{L"no application registered for this scheme", L"для этой схемы не зарегистрировано приложение", L"没有为此协议注册应用程序", L"このスキームに登録されているアプリケーションがありません", L"이 스킴에 등록된 응용 프로그램이 없습니다"}},
    {{L"Alt + drag out of the bar to delete", L"Alt + перетаскивание за пределы панели для удаления", L"按住 Alt 拖出书签栏即可删除", L"Alt + バーの外へドラッグして削除", L"Alt + 모음 밖으로 끌어서 삭제"}},
    {{L"Holding Alt while dragging an entry of the chosen kind out of the bar and dropping it outside deletes it (the dragged entry changes its look while it is over the deletion zone). Ctrl+Shift+Z undoes it. Without Alt, an entry dropped on a folder of File Explorer is copied there, and one dropped on the tab strip or the toolbar opens in a new tab.", L"Если удерживать Alt, перетащить запись выбранного вида за пределы панели и отпустить, она будет удалена (при перетаскивании над зоной удаления вид записи меняется). Ctrl+Shift+Z отменяет удаление. Без Alt запись, отпущенная на папке Проводника, копируется туда, а отпущенная на полосе вкладок или панели инструментов открывается в новой вкладке.", L"按住 Alt 将所选类型的条目拖出书签栏并在栏外放开，即可将其删除（条目在删除区域上方时外观会改变）。按 Ctrl+Shift+Z 可撤销。不按 Alt 时，放在文件资源管理器文件夹上的条目会被复制到该处，放在标签栏或工具栏上的条目会在新标签页中打开。", L"Alt キーを押しながら、選んだ種類の項目をバーの外へドラッグして放すと、削除されます (削除エリア上にある間、ドラッグ中の項目の見た目が変わります)。Ctrl+Shift+Z で元に戻せます。Alt キーなしでエクスプローラーのフォルダーに放した項目はそこへコピーされ、タブ ストリップまたはツール バーに放した項目は新しいタブで開きます。", L"Alt 키를 누른 채 선택한 종류의 항목을 모음 밖으로 끌어다 놓으면 삭제됩니다 (삭제 영역 위에 있는 동안 끌고 있는 항목의 모양이 바뀝니다). Ctrl+Shift+Z로 되돌릴 수 있습니다. Alt 키 없이 파일 탐색기 폴더에 놓은 항목은 그곳에 복사되고, 탭 표시줄이나 도구 모음에 놓은 항목은 새 탭에서 열립니다."}},
    {{L"Copy bookmarks", L"Копирование закладок", L"复制书签", L"ブックマークのコピー", L"북마크 복사"}},
    {{L"%d item(s) could not be created: the path would be longer than Windows allows, or the bookmark cannot be saved as a file.", L"Не удалось создать элементов: %d. Путь был бы длиннее, чем допускает Windows, или закладку нельзя сохранить как файл.", L"有 %d 个项目无法创建：路径将超过 Windows 允许的长度，或该书签无法保存为文件。", L"%d 個の項目を作成できませんでした: パスが Windows の許容する長さを超えるか、ブックマークをファイルとして保存できません。", L"항목 %d개를 만들 수 없습니다: 경로가 Windows에서 허용하는 길이를 넘거나 북마크를 파일로 저장할 수 없습니다."}},
    {{L"The bookmark could not be copied here.", L"Не удалось скопировать закладку сюда.", L"无法将书签复制到此处。", L"ここにブックマークをコピーできませんでした。", L"북마크를 여기에 복사할 수 없습니다."}},
    {{L"%d shortcut(s) were not added: their address cannot be used, or the limit of items was reached.", L"Не добавлено ярлыков: %d. Их адрес непригоден, или достигнут лимит элементов.", L"有 %d 个快捷方式未添加：其地址无法使用，或已达到项目数量上限。", L"%d 個のショートカットが追加されませんでした: アドレスが使用できないか、項目数の上限に達しました。", L"바로 가기 %d개가 추가되지 않았습니다: 주소를 사용할 수 없거나 항목 수 한도에 도달했습니다."}}
};

static const wchar_t* T(const wchar_t* en) {
    int l = g_lang.load(std::memory_order_relaxed);
    if (l <= 0 || l > 9 || !en) return en;
    if (l > 5) {
        for (const TrRowX& r : kTrX)
            if (r.t[0] == en || wcscmp(r.t[0], en) == 0) return r.t[l - 5][0] ? r.t[l - 5] : en;
        return en;
    }
    for (const TrRow& r : kTr) {
        if (r.t[0] == en || wcscmp(r.t[0], en) == 0) return r.t[l][0] ? r.t[l] : en;
    }
    return en;
}

// The setting (0 automatic, 1..10 fixed) -> the language (column of the tables).
static int ResolveLanguage(int setting) {
    if (setting >= 1 && setting <= 10) return setting == 1 ? 0 : setting - 1;
    switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
        case LANG_SPANISH: return 1;
        case LANG_FRENCH: return 2;
        case LANG_GERMAN: return 3;
        case LANG_PORTUGUESE: return 4;
        case LANG_ITALIAN: return 5;
        case LANG_RUSSIAN: return 6;
        case LANG_CHINESE: {  // only the simplified script; traditional falls back to English
            LANGID id = GetUserDefaultUILanguage();
            return (SUBLANGID(id) == SUBLANG_CHINESE_SIMPLIFIED || SUBLANGID(id) == SUBLANG_CHINESE_SINGAPORE) ? 7 : 0;
        }
        case LANG_JAPANESE: return 8;
        case LANG_KOREAN: return 9;
        default: return 0;
    }
}

// ===== Settings, environment and safety net =====

enum class ThemeMode { Auto, Light, Dark };

struct Settings {
    bool showBar = true;
    int barHeight = 40;  // as tall as the command bar of Explorer
    int gapFix = 1;
    ThemeMode theme = ThemeMode::Auto;
    bool useAccent = true;
    bool confirmDrop = true;
    int dblClick = 0;  // 0 off, 1 only the bookmarks on the bar, 2 bar and menus
    int hideLabels = 0;  // 0 off, 1 bookmarks, 2 folders, 3 both
    int dragOutDelete = 0;  // 0 off, 1 bookmarks, 2 folders, 3 both
    int dragStyle = 1;      // the preview that follows a dragged bookmark: 0 compact label, 1 Windows style (large icon + what dropping does)
    int confirmDropLimit = 5;
    bool shortcuts = true;  // keyboard shortcuts
    bool showStar = true;  // the star button on the bar
    bool showSettingsButton = true;  // the settings button on the bar
    int topBorderW = 0;     // thickness in dp of the line the bar paints at its top (0 = none: the toolbar's own line is covered)
    int bottomBorderW = 1;  // thickness in dp of the line the bar paints at its bottom (0 = none)
    int btnSides = 6;  // bit n: button n (0 star, 1 settings, 2 "»") is in the right-hand area (default: star left, the rest right)
    int btnRanks = 4;  // 2 bits per button: its order inside its area
    bool moveCollapsed = true;  // the folders of the "Move to" list start folded
    bool moveReveal = true;     // ... except the branch that leads to where the bookmark is (only with moveCollapsed)
    bool useVariables = true;  // new addresses are written with %USERPROFILE% and similar variables when they match
    bool diagnostics = false;
    int language = 0;  // 0 automatic (Windows display language), 1 English, 2 Spanish, 3 French, 4 German, 5 Portuguese, 6 Italian, 7 Russian, 8 Chinese, 9 Japanese, 10 Korean
};

static std::mutex g_settingsMutex;
static Settings g_settings;

static Settings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ===== Per-user storage =====
// Windhawk's mod storage is shared by every Windows user of the PC, and the mod runs in the Explorer of each signed-in
// user. Every value name therefore starts with the SID of the current user, so each user has their own bookmarks,
// custom icons, icon cache and settings, and nobody sees another user's paths.
static const std::wstring& UserSid() {
    static const std::wstring sid = [] {
        std::wstring r;
        HANDLE tok = nullptr;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok)) {
            DWORD need = 0;
            GetTokenInformation(tok, TokenUser, nullptr, 0, &need);
            std::vector<uint8_t> buf(need ? need : 1);
            if (need && GetTokenInformation(tok, TokenUser, buf.data(), need, &need)) {
                LPWSTR str = nullptr;
                if (ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buf.data())->User.Sid, &str) && str) {
                    r = str;
                    LocalFree(str);
                }
            }
            CloseHandle(tok);
        }
        if (r.empty()) {
            Wh_Log(L"Could not read the SID of the current user");
            r = L"unknown-user";
        }
        return r;
    }();
    return sid;
}
static std::wstring UKey(PCWSTR name) { return UserSid() + L"." + name; }
static int UGetInt(PCWSTR n, int def) { return Wh_GetIntValue(UKey(n).c_str(), def); }
static bool USetInt(PCWSTR n, int v) { return Wh_SetIntValue(UKey(n).c_str(), v) != 0; }
static void UDelete(PCWSTR n) { Wh_DeleteValue(UKey(n).c_str()); }
static size_t UGetBin(PCWSTR n, void* b, size_t size) { return Wh_GetBinaryValue(UKey(n).c_str(), b, size); }
static bool USetBin(PCWSTR n, const void* b, size_t size) { return Wh_SetBinaryValue(UKey(n).c_str(), b, size) != 0; }

// The settings live in the mod's own storage (edited in the mod's settings window), not in Windhawk's settings page.
static void LoadSettings() {
    Settings s;  // the defaults are the initial values of the struct
    s.showBar = UGetInt(L"cfg.showBar", s.showBar ? 1 : 0) != 0;
    s.barHeight = std::clamp(UGetInt(L"cfg.barHeight", s.barHeight), 20, 64);
    s.gapFix = std::clamp(UGetInt(L"cfg.gapFix", s.gapFix), 0, 6);
    int t = UGetInt(L"cfg.theme", 0);
    s.theme = t == 1 ? ThemeMode::Light : t == 2 ? ThemeMode::Dark : ThemeMode::Auto;
    s.useAccent = UGetInt(L"cfg.useAccent", s.useAccent ? 1 : 0) != 0;
    s.confirmDrop = UGetInt(L"cfg.confirmDrop", s.confirmDrop ? 1 : 0) != 0;
    s.dblClick = std::clamp(UGetInt(L"cfg.dblClickMode", s.dblClick), 0, 2);
    s.hideLabels = std::clamp(UGetInt(L"cfg.hideLabels", s.hideLabels), 0, 3);
    s.dragOutDelete = std::clamp(UGetInt(L"cfg.dragOutDelete", s.dragOutDelete), 0, 3);
    s.dragStyle = std::clamp(UGetInt(L"cfg.dragStyle", s.dragStyle), 0, 1);
    s.confirmDropLimit = std::clamp(UGetInt(L"cfg.confirmDropLimit", s.confirmDropLimit), 1, 500);
    s.shortcuts = UGetInt(L"cfg.shortcuts", s.shortcuts ? 1 : 0) != 0;
    s.showStar = UGetInt(L"cfg.showStar", s.showStar ? 1 : 0) != 0;
    s.showSettingsButton = UGetInt(L"cfg.showSettingsButton", s.showSettingsButton ? 1 : 0) != 0;
    s.topBorderW = std::clamp(UGetInt(L"cfg.topBorderW", s.topBorderW), 0, 4);
    s.bottomBorderW = std::clamp(UGetInt(L"cfg.bottomBorderW", s.bottomBorderW), 0, 4);
    s.btnSides = std::clamp(UGetInt(L"cfg.btnSides", s.btnSides), 0, 7);
    s.btnRanks = std::clamp(UGetInt(L"cfg.btnRanks", s.btnRanks), 0, 63);
    s.useVariables = UGetInt(L"cfg.useVariables", s.useVariables ? 1 : 0) != 0;
    s.moveCollapsed = UGetInt(L"cfg.moveCollapsed", s.moveCollapsed ? 1 : 0) != 0;
    s.moveReveal = UGetInt(L"cfg.moveReveal", s.moveReveal ? 1 : 0) != 0;
    s.diagnostics = UGetInt(L"cfg.diagnostics", s.diagnostics ? 1 : 0) != 0;
    s.language = std::clamp(UGetInt(L"cfg.language", s.language), 0, 10);
    g_lang.store(ResolveLanguage(s.language));
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = s;
}

static void SaveSettings(const Settings& s) {
    USetInt(L"cfg.showBar", s.showBar ? 1 : 0);
    USetInt(L"cfg.barHeight", s.barHeight);
    USetInt(L"cfg.gapFix", s.gapFix);
    USetInt(L"cfg.theme", s.theme == ThemeMode::Light ? 1 : s.theme == ThemeMode::Dark ? 2 : 0);
    USetInt(L"cfg.useAccent", s.useAccent ? 1 : 0);
    USetInt(L"cfg.confirmDrop", s.confirmDrop ? 1 : 0);
    USetInt(L"cfg.dblClickMode", s.dblClick);
    USetInt(L"cfg.hideLabels", s.hideLabels);
    USetInt(L"cfg.dragOutDelete", s.dragOutDelete);
    USetInt(L"cfg.dragStyle", s.dragStyle);
    USetInt(L"cfg.confirmDropLimit", s.confirmDropLimit);
    USetInt(L"cfg.shortcuts", s.shortcuts ? 1 : 0);
    USetInt(L"cfg.showStar", s.showStar ? 1 : 0);
    USetInt(L"cfg.showSettingsButton", s.showSettingsButton ? 1 : 0);
    USetInt(L"cfg.topBorderW", s.topBorderW);
    USetInt(L"cfg.bottomBorderW", s.bottomBorderW);
    USetInt(L"cfg.btnSides", s.btnSides);
    USetInt(L"cfg.btnRanks", s.btnRanks);
    USetInt(L"cfg.useVariables", s.useVariables ? 1 : 0);
    USetInt(L"cfg.moveCollapsed", s.moveCollapsed ? 1 : 0);
    USetInt(L"cfg.moveReveal", s.moveReveal ? 1 : 0);
    USetInt(L"cfg.diagnostics", s.diagnostics ? 1 : 0);
    USetInt(L"cfg.language", s.language);
}

static bool SystemAppsUseDarkTheme() {
    DWORD value = 1, size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size) != ERROR_SUCCESS)
        return false;
    return value == 0;
}

static bool ResolveDarkTheme(ThemeMode mode) {
    return mode == ThemeMode::Dark || (mode == ThemeMode::Auto && SystemAppsUseDarkTheme());
}

static DWORD GetOsBuildNumber() {
    using RtlGetVersion_t = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto fn = ntdll ? reinterpret_cast<RtlGetVersion_t>(GetProcAddress(ntdll, "RtlGetVersion")) : nullptr;
    if (!fn) return 0;
    RTL_OSVERSIONINFOW vi{};
    vi.dwOSVersionInfoSize = sizeof(vi);
    return fn(&vi) == 0 ? vi.dwBuildNumber : 0;
}

constexpr DWORD kMinSupportedBuild = 22621;  // Windows 11 22H2: first build with Explorer tabs

static std::atomic<bool> g_supported{false};
static std::atomic<bool> g_shuttingDown{false};
static std::atomic<bool> g_disabled{false};  // circuit breaker
static std::atomic<int> g_failures{0};
constexpr int kMaxFailures = 3;

static void PostRelayoutAll();  // defined with the layout code
static void ShowSettingsDialog(HWND owner);
static void ShowManagerDialog(HWND owner);

static thread_local const char* tl_step = "";  // diagnostic: the last step of a long operation that was reached
static void ReportFailure(PCWSTR where, const char* what = nullptr, UINT msg = 0) {
    int n = ++g_failures;
    Wh_Log(L"Failure in %s (%d/%d)", where, n, kMaxFailures);
    if (what) Wh_Log(L"  cause: %S (message 0x%04X, last step: %S)", what, msg, tl_step);  // which exception, and which window message was being handled
    if (n >= kMaxFailures && !g_disabled.exchange(true)) {
        Wh_Log(L"Circuit breaker tripped: the layout is restored and the mod stays inactive until it is reloaded.");
        PostRelayoutAll();  // with g_disabled set, every tab goes back to its original rectangle
    }
}

// ===== Chunked binary values: Windhawk limits the size of one stored value, so big blobs are split in pieces =====
// A blob called "x" is stored as "x.len" (total bytes), "x.c0", "x.c1"... (kChunkBytes each).
constexpr size_t kChunkBytes = 16000;  // below 16 KB

static std::wstring BlobPart(PCWSTR name, const wchar_t* suffix, size_t i = static_cast<size_t>(-1)) {
    std::wstring r = name;
    r += suffix;
    if (i != static_cast<size_t>(-1)) r += std::to_wstring(i);
    return r;
}

static void DeleteBlobChunks(PCWSTR name, size_t from, size_t to) {
    for (size_t i = from; i < to; i++) UDelete(BlobPart(name, L".c", i).c_str());
}

static void DeleteBlob(PCWSTR name) {
    int len = UGetInt(BlobPart(name, L".len").c_str(), 0);
    if (len > 0) DeleteBlobChunks(name, 0, (static_cast<size_t>(len) + kChunkBytes - 1) / kChunkBytes);
    UDelete(BlobPart(name, L".len").c_str());
}

static bool WriteBlob(PCWSTR name, const void* data, size_t size) {
    if (!data || size == 0) {
        DeleteBlob(name);
        return true;
    }
    if (size > 0x7fffffff) return false;
    int oldLen = UGetInt(BlobPart(name, L".len").c_str(), 0);
    size_t n = (size + kChunkBytes - 1) / kChunkBytes;
    const uint8_t* p = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < n; i++) {
        size_t part = std::min(kChunkBytes, size - i * kChunkBytes);
        if (!USetBin(BlobPart(name, L".c", i).c_str(), p + i * kChunkBytes, part)) return false;
    }
    if (!USetInt(BlobPart(name, L".len").c_str(), static_cast<int>(size))) return false;
    if (oldLen > 0) DeleteBlobChunks(name, n, (static_cast<size_t>(oldLen) + kChunkBytes - 1) / kChunkBytes);  // leftovers of a longer blob
    return true;
}

static bool ReadBlob(PCWSTR name, size_t maxBytes, std::vector<uint8_t>& out) {
    out.clear();
    int len = UGetInt(BlobPart(name, L".len").c_str(), 0);
    if (len <= 0 || static_cast<size_t>(len) > maxBytes) return false;
    out.resize(static_cast<size_t>(len));
    size_t n = (out.size() + kChunkBytes - 1) / kChunkBytes;
    for (size_t i = 0; i < n; i++) {
        size_t part = std::min(kChunkBytes, out.size() - i * kChunkBytes);
        // Windhawk returns 0 when the buffer is smaller than the stored value, so a wrong length fails here
        if (UGetBin(BlobPart(name, L".c", i).c_str(), out.data() + i * kChunkBytes, part) != part) {
            out.clear();
            return false;
        }
    }
    return true;
}

// ===== Persistent storage: two alternating slots in Windhawk's own mod storage =====

struct SlotKeys {
    PCWSTR blob[2];
};
static constexpr SlotKeys kBookmarkKeys{{L"bookmarks.a", L"bookmarks.b"}};
static constexpr SlotKeys kSelfTestKeys{{L"selftest.a", L"selftest.b"}};

struct LoadResult {
    bool found = false;
    int slot = -1;
    uint32_t seq = 0;
    std::vector<core::Bookmark> data;
};

static bool ReadSlot(const SlotKeys& k, int i, LoadResult& out) {
    std::vector<uint8_t> buf;
    if (!ReadBlob(k.blob[i], core::kMaxBlobBytes, buf) || buf.size() < core::kHeaderSize) return false;
    return core::Deserialize(buf.data(), buf.size(), out.data, out.seq);
}

// Newest valid slot wins. A half-written or corrupt slot simply fails its checksum.
static LoadResult LoadBestSlot(const SlotKeys& k) {
    LoadResult best;
    for (int i = 0; i < 2; i++) {
        LoadResult cur;
        if (!ReadSlot(k, i, cur)) continue;
        if (!best.found || core::SeqNewer(cur.seq, best.seq)) {
            best = std::move(cur);
            best.found = true;
            best.slot = i;
        }
    }
    return best;
}

// Writes into the slot that does NOT hold the newest data, so the newest copy is never at risk.
static bool SaveToSlots(const SlotKeys& k, const std::vector<core::Bookmark>& tree, uint32_t* newSeq = nullptr) {
    LoadResult latest = LoadBestSlot(k);  // re-read: another Explorer process may have saved meanwhile
    uint32_t seq = latest.found ? latest.seq + 1 : 1;
    int target = latest.found ? 1 - latest.slot : 0;
    std::vector<uint8_t> blob;
    if (!core::Serialize(tree, seq, blob)) return false;
    if (!WriteBlob(k.blob[target], blob.data(), blob.size())) return false;
    if (newSeq) *newSeq = seq;
    return true;
}

static void DeleteSlots(const SlotKeys& k) {
    for (int i = 0; i < 2; i++) {
        DeleteBlob(k.blob[i]);
    }
}

// Several explorer.exe processes of the same user (the "separate process" option, an elevated window) share one list:
// a named mutex makes their read-modify-write cycles run one at a time, so two saves can never pick the same sequence
// number and lose a change. Only the user's own SID may open it (see SaveMutex), so no other account can hold it or
// change its security. If it cannot be had in 5 seconds the save goes on without it.
static HANDLE g_saveMutex = nullptr;
static std::mutex g_saveMutexInit;
static HANDLE SaveMutex() {
    std::lock_guard<std::mutex> l(g_saveMutexInit);
    if (!g_saveMutex) {
        // Only the user's own SID gets access (an elevated and a normal Explorer of the same user both have it), and the
        // mandatory label is Medium / no-write-up so that a normal window can open what an elevated one created.
        // The name has no "Global\\" prefix: it is local to the session, where every Explorer of the user runs.
        const std::wstring name = L"WHBM_Save_" + UserSid();
        const std::wstring dacl = L"D:(A;;GA;;;" + UserSid() + L")";
        for (const std::wstring& sddl : {dacl + L"S:(ML;;NW;;;ME)", dacl}) {
            PSECURITY_DESCRIPTOR psd = nullptr;
            if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &psd, nullptr)) continue;
            SECURITY_ATTRIBUTES sa{sizeof(sa), psd, FALSE};
            g_saveMutex = CreateMutexW(&sa, FALSE, name.c_str());
            LocalFree(psd);
            if (g_saveMutex) break;
        }
        if (!g_saveMutex) Wh_Log(L"Could not create the save lock (error %lu): saves go on without it", GetLastError());
    }
    return g_saveMutex;
}
static void CloseSaveMutex() {
    std::lock_guard<std::mutex> l(g_saveMutexInit);
    if (g_saveMutex) CloseHandle(g_saveMutex);
    g_saveMutex = nullptr;
}
class CrossProcessSaveLock {
   public:
    CrossProcessSaveLock() {
        h_ = SaveMutex();
        if (h_) {
            DWORD r = WaitForSingleObject(h_, 5000);
            held_ = r == WAIT_OBJECT_0 || r == WAIT_ABANDONED;
            if (!held_) Wh_Log(L"The save lock of another Explorer process was not released in time; saving anyway");
        }
    }
    ~CrossProcessSaveLock() {
        if (held_) ReleaseMutex(h_);
    }
    CrossProcessSaveLock(const CrossProcessSaveLock&) = delete;
    CrossProcessSaveLock& operator=(const CrossProcessSaveLock&) = delete;

   private:
    HANDLE h_ = nullptr;
    bool held_ = false;
};

class BookmarkStore {
   public:
    explicit BookmarkStore(const SlotKeys& keys) : keys_(keys) {}

    void Load() {
        LoadResult r = LoadBestSlot(keys_);
        std::lock_guard<std::mutex> lock(mu_);
        if (r.found) {
            tree_ = std::move(r.data);
            seq_ = r.seq;
            hasData_ = true;
        }
    }

    // Cheap check meant to be called when a menu opens: picks up saves made by other Explorer processes.
    bool RefreshIfChanged() {
        LoadResult r = LoadBestSlot(keys_);
        if (!r.found) return false;
        std::lock_guard<std::mutex> lock(mu_);
        if (hasData_ && !core::SeqNewer(r.seq, seq_)) return false;
        tree_ = std::move(r.data);
        seq_ = r.seq;
        hasData_ = true;
        return true;
    }

    std::vector<core::Bookmark> Snapshot() const {
        std::lock_guard<std::mutex> lock(mu_);
        return tree_;
    }

    // Atomic read-modify-write: starts from the newest persisted data (so saves made by another Explorer
    // process are not lost), lets `fn` edit it, and persists the result. `fn` returns false to cancel.
    bool Mutate(const std::function<bool(std::vector<core::Bookmark>&)>& fn) {
        std::lock_guard<std::mutex> saveLock(saveMu_);
        CrossProcessSaveLock procLock;
        LoadResult latest = LoadBestSlot(keys_);
        std::vector<core::Bookmark> tree;
        if (latest.found) {
            tree = std::move(latest.data);
        } else {
            std::lock_guard<std::mutex> lock(mu_);
            tree = tree_;
        }
        std::vector<core::Bookmark> before = tree;  // for Undo
        if (!fn(tree)) return false;
        uint32_t seq = 0;
        if (!SaveToSlots(keys_, tree, &seq)) return false;
        std::lock_guard<std::mutex> lock(mu_);
        tree_ = std::move(tree);
        seq_ = seq;
        hasData_ = true;
        PushUndo(std::move(before));
        redo_.clear();
        return true;
    }

    // Undo / redo of the changes made in this Explorer process (kept in memory only).
    size_t UndoCount() const {
        std::lock_guard<std::mutex> lock(mu_);
        return undo_.size();
    }
    size_t RedoCount() const {
        std::lock_guard<std::mutex> lock(mu_);
        return redo_.size();
    }
    bool Undo() { return Step(true); }
    bool Redo() { return Step(false); }

   private:
    static constexpr size_t kMaxHistory = 30;
    static constexpr size_t kMaxHistoryNodes = 300000;  // all saved copies together

    static size_t CountAll(const std::vector<core::Bookmark>& v) {
        size_t n = v.size();
        for (const core::Bookmark& b : v) n += CountAll(b.children);
        return n;
    }

    // mu_ must be held.
    void PushUndo(std::vector<core::Bookmark> t) {
        undo_.push_back(std::move(t));
        size_t total = 0;
        for (const auto& u : undo_) total += CountAll(u);
        while (undo_.size() > 1 && (undo_.size() > kMaxHistory || total > kMaxHistoryNodes)) {
            total -= CountAll(undo_.front());
            undo_.erase(undo_.begin());
        }
    }

    bool Step(bool undo) {
        std::lock_guard<std::mutex> saveLock(saveMu_);
        CrossProcessSaveLock procLock;
        std::vector<core::Bookmark> target, current;
        {
            std::lock_guard<std::mutex> lock(mu_);
            auto& from = undo ? undo_ : redo_;
            if (from.empty()) return false;
            target = from.back();
        }
        LoadResult latest = LoadBestSlot(keys_);
        if (latest.found) {
            current = std::move(latest.data);
        } else {
            std::lock_guard<std::mutex> lock(mu_);
            current = tree_;
        }
        uint32_t seq = 0;
        if (!SaveToSlots(keys_, target, &seq)) return false;
        std::lock_guard<std::mutex> lock(mu_);
        auto& from = undo ? undo_ : redo_;
        auto& to = undo ? redo_ : undo_;
        from.pop_back();
        to.push_back(std::move(current));
        tree_ = std::move(target);
        seq_ = seq;
        hasData_ = true;
        return true;
    }

    const SlotKeys& keys_;
    std::vector<std::vector<core::Bookmark>> undo_, redo_;
    mutable std::mutex saveMu_;
    mutable std::mutex mu_;
    std::vector<core::Bookmark> tree_;
    uint32_t seq_ = 0;
    bool hasData_ = false;
};

static std::unique_ptr<BookmarkStore> g_store;

// ===== Link validation (only keep what Windows can actually open) =====

struct LinkCheck {
    bool ok = false;
    core::LinkKind kind = core::LinkKind::Invalid;
    std::wstring normalized;  // what gets stored
    const wchar_t* reason = L"";
};

static bool ShellCanParse(const std::wstring& text) {
    PIDLIST_ABSOLUTE pidl = nullptr;
    SFGAOF attrs = 0;
    HRESULT hr = SHParseDisplayName(text.c_str(), nullptr, &pidl, 0, &attrs);
    if (pidl) CoTaskMemFree(pidl);
    return SUCCEEDED(hr);
}

static bool HasUrlProtocolHandler(const std::wstring& scheme) {
    // `scheme` is guaranteed [a-z0-9+.-] by ClassifyLink, so it is safe as a registry key name.
    HKEY key;
    if (RegOpenKeyExW(HKEY_CLASSES_ROOT, scheme.c_str(), 0, KEY_QUERY_VALUE, &key) == ERROR_SUCCESS) {
        bool isProtocol = RegQueryValueExW(key, L"URL Protocol", nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS;
        RegCloseKey(key);
        if (isProtocol) return true;
    }
#ifndef ASSOCF_IS_PROTOCOL
#define ASSOCF_IS_PROTOCOL 0x00001000
#endif
    // Packaged (UWP) protocol handlers are not always visible under HKCR.
    wchar_t buf[256];
    DWORD len = ARRAYSIZE(buf);
    return SUCCEEDED(AssocQueryStringW(ASSOCF_IS_PROTOCOL | ASSOCF_INIT_IGNOREUNKNOWN, ASSOCSTR_FRIENDLYAPPNAME,
                                       scheme.c_str(), nullptr, buf, &len));
}

// Local path: must be absolute and resolvable by the shell. Network drives are accepted by syntax only,
// because parsing a path on an unreachable share can block for a long time.
static bool CheckLocalPath(const std::wstring& path, const wchar_t*& reason) {
    wchar_t expanded[MAX_PATH * 2];
    DWORD n = ExpandEnvironmentStringsW(path.c_str(), expanded, ARRAYSIZE(expanded));
    if (n == 0 || n > ARRAYSIZE(expanded)) { reason = L"cannot expand environment variables"; return false; }
    if (PathIsRelativeW(expanded)) { reason = L"path is not absolute"; return false; }
    if (expanded[1] == L':') {
        wchar_t root[4] = {expanded[0], L':', L'\\', 0};
        UINT type = GetDriveTypeW(root);
        if (type == DRIVE_REMOTE) return true;
        if (type == DRIVE_NO_ROOT_DIR || type == DRIVE_UNKNOWN) { reason = L"drive not available"; return false; }
    }
    if (!ShellCanParse(expanded)) { reason = L"path not found"; return false; }
    return true;
}

// Must run on a thread with COM initialized (Explorer UI threads already are).
static LinkCheck ValidateLink(std::wstring_view raw) {
    LinkCheck r;
    core::LinkSyntax syn = core::ClassifyLink(raw);
    r.kind = syn.kind;
    r.normalized = syn.text;
    if (syn.kind == core::LinkKind::Invalid) { r.reason = syn.reason; return r; }

    switch (syn.kind) {
        case core::LinkKind::ShellParsingName:
            r.ok = ShellCanParse(syn.text);
            if (!r.ok) r.reason = L"unknown shell location";
            break;
        case core::LinkKind::UncPath:
            r.ok = true;  // syntax only, see CheckLocalPath
            break;
        case core::LinkKind::FilePath:
            r.ok = CheckLocalPath(syn.text, r.reason);
            break;
        case core::LinkKind::FileUrl: {
            wchar_t path[MAX_PATH * 2];
            DWORD len = ARRAYSIZE(path);
            if (FAILED(PathCreateFromUrlW(syn.text.c_str(), path, &len, 0))) { r.reason = L"invalid file URL"; break; }
            r.normalized = path;
            r.kind = PathIsUNCW(path) ? core::LinkKind::UncPath : core::LinkKind::FilePath;
            r.ok = (r.kind == core::LinkKind::UncPath) || CheckLocalPath(r.normalized, r.reason);
            break;
        }
        case core::LinkKind::Url:
            r.ok = HasUrlProtocolHandler(syn.scheme);
            if (!r.ok) r.reason = L"no application registered for this scheme";
            break;
        default:
            break;
    }
    return r;
}

// ===== Layout probe (strictly read-only) =====

struct LayoutProbe {
    bool shellTab = false;
    bool defView = false;
    bool navPane = false;
    bool addressBand = false;
    int xamlLikeHosts = 0;
    int windows = 0;
};

static void DumpChildren(HWND parent, HWND frame, int depth, int& budget, LayoutProbe& p, bool verbose) {
    for (HWND c = GetWindow(parent, GW_CHILD); c && budget > 0; c = GetWindow(c, GW_HWNDNEXT)) {
        --budget;
        ++p.windows;
        wchar_t cls[128] = L"";
        GetClassNameW(c, cls, ARRAYSIZE(cls));
        if (wcscmp(cls, L"ShellTabWindowClass") == 0) p.shellTab = true;
        else if (wcscmp(cls, L"SHELLDLL_DefView") == 0) p.defView = true;
        else if (wcscmp(cls, L"NamespaceTreeControl") == 0) p.navPane = true;
        else if (wcscmp(cls, L"Address Band Root") == 0) p.addressBand = true;
        if (wcsstr(cls, L"Xaml") || wcsstr(cls, L"Bridge") || wcsstr(cls, L"Island") || wcsstr(cls, L"Composition"))
            ++p.xamlLikeHosts;

        if (verbose) {
            RECT rc{};
            GetWindowRect(c, &rc);
            MapWindowPoints(nullptr, frame, reinterpret_cast<POINT*>(&rc), 2);
            std::wstring indent(static_cast<size_t>(depth) * 2, L' ');
            Wh_Log(L"%s%s hwnd=%p %s rect=(%ld,%ld)-(%ld,%ld)", indent.c_str(), cls, static_cast<void*>(c),
                   IsWindowVisible(c) ? L"visible" : L"hidden", rc.left, rc.top, rc.right, rc.bottom);
        }
        if (depth < 8) DumpChildren(c, frame, depth + 1, budget, p, verbose);
    }
}

static void ProbeFrame(HWND frame, bool verbose) {
    LayoutProbe p;
    int budget = 400;
    RECT rc{};
    GetWindowRect(frame, &rc);
    Wh_Log(L"Probing Explorer frame %p (thread %lu, dpi %u, %ldx%ld)", static_cast<void*>(frame),
           GetWindowThreadProcessId(frame, nullptr), GetDpiForWindow(frame), rc.right - rc.left, rc.bottom - rc.top);
    DumpChildren(frame, frame, 1, budget, p, verbose);
    Wh_Log(L"Probe summary: ShellTabWindowClass=%d SHELLDLL_DefView=%d NamespaceTreeControl=%d AddressBand=%d xamlLikeHosts=%d windows=%d",
           p.shellTab, p.defView, p.navPane, p.addressBand, p.xamlLikeHosts, p.windows);
    if (!p.shellTab || !p.defView)
        Wh_Log(L"WARNING: expected windows are missing; on this layout the bar would not be inserted (fallback: do nothing).");
}

// ===== Shared state, registered messages and small COM helpers =====

template <class T>
class ComPtr {
   public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr(ComPtr&& o) noexcept : p_(o.p_) { o.p_ = nullptr; }
    ComPtr& operator=(ComPtr&& o) noexcept {
        if (p_ != o.p_) {  // not `this != &o`: operator& is overloaded to hand out the inner pointer
            Reset();
            p_ = o.p_;
            o.p_ = nullptr;
        }
        return *this;
    }
    T* Get() const { return p_; }
    T** operator&() {
        Reset();
        return &p_;
    }
    T* operator->() const { return p_; }
    explicit operator bool() const { return p_ != nullptr; }
    void Reset() {
        if (p_) {
            p_->Release();
            p_ = nullptr;
        }
    }

   private:
    T* p_ = nullptr;
};

// Registered (not WM_APP) messages: Explorer's own windows may use WM_APP+n for their own purposes.
static UINT g_msgRelayout = 0;  // posted to a tab: re-apply the layout
static UINT g_msgUnload = 0;    // sent to a frame: undo everything on its own thread
static UINT g_msgForceClose = 0;  // posted to one of the mod's dialogs while the mod unloads: end yourself without asking anything
static UINT g_msgBar = 0;       // posted to a bar: wParam = BarFlags
static UINT g_msgAttach = 0;    // posted to a frame: create its bar and attach to its tabs (on its UI thread)

constexpr UINT_PTR kProbeTimerId = 0xB00C1;  // frame timer: diagnostic dump after layout settles
constexpr UINT_PTR kStarTimerId = 1;         // bar timer: debounce for current-folder refresh
constexpr UINT_PTR kNewTabTimerId = 9;       // bar timer: waiting for a new tab to appear before browsing it
constexpr UINT_PTR kTipTimerId = 11;         // bar timer: delay before the tooltip of an icon-only entry
constexpr UINT_PTR kHandoffTimerId = 10;     // bar timer: waiting for the new window's bar
constexpr WPARAM kCmdNewTab = 0xA21B;        // Explorer's own "new tab" command (WM_COMMAND on the frame)

enum BarFlags : WPARAM {
    kBarRebuild = 1,  // reload items from the store and rebuild icons
    kBarStar = 2,     // re-read the current folder and the star state
    kBarTheme = 4,    // re-resolve light/dark
    kBarSync = 8,     // reload only if another Explorer process saved newer data
    kBarRunAction = 32, // run the action chosen in one of our own menus (after the menus are gone)
    kBarRunDrop = 64,   // something was dropped on the bar or a menu: add the bookmarks (after OLE is done)
    kBarCloseMenus = 128,
    kBarOpenMenu = 512,  // open the menu of a bar entry (lParam = its index, or kHitOverflow)
    kBarNavDone = 256,  // a worker thread finished parsing a bookmark's location (lParam = NavDone*)
    kBarOpenList = 1024,  // open these bookmarks as tabs (lParam = std::vector<std::wstring>*, from another window's bar)
    kBarOpenSettings = 2048,  // show the mod's settings window
    kBarShortcut = 4096,      // a keyboard shortcut was pressed (lParam = ShortcutCmd)
    kBarOpenContext = 8192,   // open the context menu of a bar entry (lParam = its index; the place is tl_ctxPt)
};

static HINSTANCE g_hInst = nullptr;
static thread_local POINT tl_ctxPt{};  // where the right click that asked for kBarOpenContext happened (screen)
constexpr wchar_t kBarClass[] = L"WHBM_BookmarksBar";
constexpr wchar_t kTabClass[] = L"ShellTabWindowClass";
constexpr wchar_t kFrameClass[] = L"CabinetWClass";

struct FrameCtx {
    HWND frame = nullptr;
    HWND bar = nullptr;  // created and touched only on the frame's UI thread
};

struct TabCtx {
    HWND tab = nullptr;
    FrameCtx* fc = nullptr;
    RECT orig{};             // rectangle Explorer wants for this tab (frame client coordinates)
    bool haveOrig = false;
    int applied = 0;         // pixels carved from the top of the tab for the bar
    bool selfApply = false;  // true while this mod itself moves the tab
    int requestsLogged = 0;
    bool layoutLogged = false;
};

static std::mutex g_regMutex;
static std::map<HWND, FrameCtx*> g_frameCtx;
static std::map<HWND, TabCtx*> g_tabCtx;
static std::set<HWND> g_installedFrames;  // frames carrying our subclass

static LRESULT CALLBACK FrameSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);
static LRESULT CALLBACK TabSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);

static bool IsWindowClass(HWND h, PCWSTR cls) {
    wchar_t buf[64] = L"";
    return h && GetClassNameW(h, buf, ARRAYSIZE(buf)) && wcscmp(buf, cls) == 0;
}

static bool IsTabVisible(HWND tab) {
    return (GetWindowLongW(tab, GWL_STYLE) & WS_VISIBLE) != 0;
}

static int DesiredBarHeightPx(HWND frame) {
    Settings s = GetSettings();
    if (!s.showBar || g_disabled || g_shuttingDown) return 0;
    return MulDiv(s.barHeight, static_cast<int>(GetDpiForWindow(frame)), 96);
}

// The last rows of Explorer's XAML header are transparent (the window backdrop shows through). The bar extends up
// over them so no gap is visible. Rounded up: 1 dp is 3 px at 225 % scaling.
static int NativeLinePx(int dpi) { return std::max(1, (dpi + 48) / 96); }  // the toolbar's own line: 1 dp rounded to the nearest pixel

static int OverlapPx(int dpi) {
    Settings cfg = GetSettings();
    int dp = cfg.gapFix;
    int px = dp > 0 ? (dp * dpi + 95) / 96 : 0;
    px += NativeLinePx(dpi);  // also cover the toolbar's own bottom line (the bar paints its own top line when asked to)
    return px;
}

// The line the bar paints at its top: where the toolbar's line was, with the thickness chosen.
static int TopLinePx(int dpi) {
    int w = GetSettings().topBorderW;
    return w > 0 ? std::max(1, (w * dpi + 48) / 96) : 0;
}

// Rectangle of a tab window in its frame's client coordinates (same space as WINDOWPOS of a child).
static bool GetTabRectInFrame(const TabCtx* t, RECT& rc) {
    if (!t->fc || !GetWindowRect(t->tab, &rc)) return false;
    MapWindowPoints(nullptr, t->fc->frame, reinterpret_cast<POINT*>(&rc), 2);
    return true;
}

// The tab Explorer is showing. Normally only one tab is flagged visible. If several are, they all occupy the same
// rectangle, so the one that is actually displayed is the topmost in z-order.
static HWND FindActiveTab(HWND frame) {
    std::vector<HWND> visible;
    {
        std::lock_guard<std::mutex> lock(g_regMutex);
        for (auto& entry : g_tabCtx)
            if (entry.second->fc && entry.second->fc->frame == frame && IsTabVisible(entry.first))
                visible.push_back(entry.first);
    }
    if (visible.empty()) return nullptr;
    if (visible.size() == 1) return visible[0];
    for (HWND c = GetWindow(frame, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT))
        if (std::find(visible.begin(), visible.end(), c) != visible.end()) return c;
    return visible[0];
}

// Screen rectangle of Explorer's own tab strip (the title bar area without the caption buttons).
static bool TabStripRect(HWND frame, RECT& rc) {
    int dpi = static_cast<int>(GetDpiForWindow(frame));
    if (dpi <= 0) dpi = 96;
    HWND tb = FindWindowExW(frame, nullptr, L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS", nullptr);
    if (tb && IsWindowVisible(tb)) {
        if (!GetWindowRect(tb, &rc)) return false;
    } else {
        if (!GetWindowRect(frame, &rc)) return false;
        rc.bottom = rc.top + MulDiv(40, dpi, 96);
    }
    rc.right -= MulDiv(150, dpi, 96);  // minimize / maximize / close
    return rc.right > rc.left && rc.bottom > rc.top;
}

static void PostRelayoutAll() {
    if (!g_msgRelayout) return;
    std::lock_guard<std::mutex> lock(g_regMutex);
    for (auto& entry : g_tabCtx) PostMessageW(entry.first, g_msgRelayout, 0, 0);
}

static void BroadcastBars(WPARAM flags) {
    if (!g_msgBar) return;
    std::lock_guard<std::mutex> lock(g_regMutex);
    for (auto& entry : g_frameCtx) {
        HWND bar = entry.second->bar;
        if (bar && IsWindow(bar)) PostMessageW(bar, g_msgBar, flags, 0);
    }
}

// ---- Bookmark tree helpers ----

// ---- Environment variables in addresses ----

static std::wstring ExpandVars(const std::wstring& s) {
    if (s.find(L'%') == std::wstring::npos) return s;
    wchar_t buf[4096];
    DWORD n = ExpandEnvironmentStringsW(s.c_str(), buf, ARRAYSIZE(buf));
    return (n > 0 && n <= ARRAYSIZE(buf)) ? std::wstring(buf) : s;
}

// The variables worth using in a path, each with what it stands for here.
static std::vector<std::pair<std::wstring, std::wstring>> KnownVariables() {
    static const wchar_t* const names[] = {L"USERPROFILE", L"OneDrive",    L"LOCALAPPDATA",       L"APPDATA", L"ProgramFiles",
                                           L"ProgramFiles(x86)", L"ProgramData", L"PUBLIC", L"SystemRoot"};
    std::vector<std::pair<std::wstring, std::wstring>> v;
    for (const wchar_t* n : names) {
        wchar_t buf[MAX_PATH * 2];
        DWORD len = GetEnvironmentVariableW(n, buf, ARRAYSIZE(buf));
        if (len < 3 || len >= ARRAYSIZE(buf)) continue;
        std::wstring val(buf, len);
        while (val.size() > 3 && val.back() == L'\\') val.pop_back();
        v.emplace_back(n, val);
    }
    return v;
}

// C:\Users\X\Documents -> %USERPROFILE%\Documents (the longest matching folder wins). Other addresses stay as they are.
static std::wstring ToVariableForm(const std::wstring& address) {
    core::LinkSyntax ls = core::ClassifyLink(address);
    if (ls.kind != core::LinkKind::FilePath || ls.text.find(L'%') != std::wstring::npos) return address;
    size_t best = 0;
    std::wstring bestName;
    for (const auto& kv : KnownVariables()) {
        size_t n = kv.second.size();
        if (n <= best || ls.text.size() < n) continue;
        if (CompareStringOrdinal(ls.text.c_str(), static_cast<int>(n), kv.second.c_str(), static_cast<int>(n), TRUE) != CSTR_EQUAL) continue;
        if (ls.text.size() != n && ls.text[n] != L'\\' && ls.text[n] != L'/') continue;
        best = n;
        bestName = kv.first;
    }
    if (!best) return address;
    return L"%" + bestName + L"%" + ls.text.substr(best);
}

// What new bookmarks are saved with: the variable form, unless the setting is off.
static std::wstring StoredForm(const std::wstring& address) { return GetSettings().useVariables ? ToVariableForm(address) : address; }

// Two addresses are the same when they are equal once their variables are expanded.
static bool SameTarget(const std::wstring& a, const std::wstring& b) {
    if (lstrcmpiW(a.c_str(), b.c_str()) == 0) return true;
    if (a.find(L'%') == std::wstring::npos && b.find(L'%') == std::wstring::npos) return false;
    return lstrcmpiW(ExpandVars(a).c_str(), ExpandVars(b).c_str()) == 0;
}

static bool ContainsTarget(const std::vector<core::Bookmark>& tree, const std::wstring& target) {
    for (const core::Bookmark& n : tree) {
        if (!n.isFolder && SameTarget(n.target, target)) return true;
        if (n.isFolder && ContainsTarget(n.children, target)) return true;
    }
    return false;
}

static bool RemoveTarget(std::vector<core::Bookmark>& tree, const std::wstring& target) {
    bool removed = false;
    for (size_t i = 0; i < tree.size();) {
        if (!tree[i].isFolder && SameTarget(tree[i].target, target)) {
            tree.erase(tree.begin() + static_cast<std::ptrdiff_t>(i));
            removed = true;
            continue;
        }
        if (tree[i].isFolder && RemoveTarget(tree[i].children, target)) removed = true;
        ++i;
    }
    return removed;
}

// ---- Current folder and navigation (documented shell COM; the tab is matched by window handle) ----

// Own copies of two well-known GUIDs, so nothing depends on which import library defines them.
static const GUID kClsidShellWindows = {0x9BA05972, 0xF6A8, 0x11CF, {0xA4, 0x42, 0x00, 0xA0, 0xC9, 0x0A, 0x8F, 0x39}};
static const GUID kSidTopLevelBrowser = {0x4C96BE40, 0x915C, 0x11CF, {0x99, 0xD3, 0x00, 0xAA, 0x00, 0x4A, 0xE8, 0x37}};

constexpr UINT kWmGetIShellBrowser = WM_USER + 7;  // classic message: returns the window's IShellBrowser* (no AddRef)
static std::atomic<int> g_lookupLogs{0};

// True when the browser's current view window lives inside `tab`.
static bool BrowserBelongsToTab(IShellBrowser* sb, HWND tab) {
    ComPtr<IShellView> view;
    if (FAILED(sb->QueryActiveShellView(&view)) || !view) return false;
    HWND vw = nullptr;
    if (FAILED(view->GetWindow(&vw)) || !vw) return false;
    return vw == tab || IsChild(tab, vw);
}

static void LogLookup(HWND frame, HWND tab, long items, PCWSTR result) {
    if (g_lookupLogs.load() >= 60 || !GetSettings().diagnostics) return;
    ++g_lookupLogs;
    Wh_Log(L"Browser lookup: frame=%p activeTab=%p items=%ld -> %s", static_cast<void*>(frame),
           static_cast<void*>(tab), items, result);
}

// Finds the IShellBrowser of the tab Explorer is showing. Several independent checks are accepted (any one is
// enough), and with several tabs open it never guesses: no proof means no match.
static bool GetActiveShellBrowser(HWND frame, ComPtr<IShellBrowser>& out) {
    HWND activeTab = FindActiveTab(frame);

    // Ask the tab itself which browser it hosts. The value is only compared, never dereferenced: the message may
    // be unsupported by this window and return something unrelated.
    void* raw = nullptr;
    if (activeTab) {
        DWORD_PTR r = 0;
        if (SendMessageTimeoutW(activeTab, kWmGetIShellBrowser, 0, 0, SMTO_ABORTIFHUNG, 200, &r))
            raw = reinterpret_cast<void*>(r);
    }

    ComPtr<IShellWindows> shellWindows;
    if (FAILED(CoCreateInstance(kClsidShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&shellWindows)))) return false;
    long count = 0;
    if (FAILED(shellWindows->get_Count(&count))) return false;

    ComPtr<IShellBrowser> onlyCandidate;
    int candidates = 0;
    for (long i = 0; i < count; i++) {
        VARIANT index;
        VariantInit(&index);
        index.vt = VT_I4;
        index.lVal = i;
        ComPtr<IDispatch> disp;
        if (FAILED(shellWindows->Item(index, &disp)) || !disp) continue;
        ComPtr<IServiceProvider> sp;
        if (FAILED(disp->QueryInterface(IID_PPV_ARGS(&sp)))) continue;
        ComPtr<IShellBrowser> sb;
        if (FAILED(sp->QueryService(kSidTopLevelBrowser, IID_PPV_ARGS(&sb)))) continue;

        HWND w = nullptr;
        if (FAILED(sb->GetWindow(&w)) || !w) w = nullptr;

        PCWSTR how = nullptr;
        if (activeTab) {
            if (raw && static_cast<void*>(sb.Get()) == raw) how = L"tab message";
            else if (BrowserBelongsToTab(sb.Get(), activeTab)) how = L"view window";
            else if (w && (w == activeTab || IsChild(activeTab, w))) how = L"browser window";
        }
        if (how) {
            LogLookup(frame, activeTab, count, how);
            out = std::move(sb);
            return true;
        }
        if (w && GetAncestor(w, GA_ROOT) == frame) {
            onlyCandidate = std::move(sb);
            ++candidates;
        }
    }
    // Without proof, only accept an unambiguous single candidate; never guess between tabs.
    if (candidates == 1) {
        LogLookup(frame, activeTab, count, L"single candidate");
        out = std::move(onlyCandidate);
        return true;
    }
    LogLookup(frame, activeTab, count, L"NO MATCH");
    return false;
}

static bool GetFolderNames(IShellBrowser* sb, std::wstring& parseName, std::wstring& displayName) {
    ComPtr<IShellView> view;
    if (FAILED(sb->QueryActiveShellView(&view)) || !view) return false;
    ComPtr<IFolderView> folderView;
    if (FAILED(view->QueryInterface(IID_PPV_ARGS(&folderView)))) return false;
    ComPtr<IPersistFolder2> folder;
    if (FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder)))) return false;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(folder->GetCurFolder(&pidl)) || !pidl) return false;
    PWSTR parse = nullptr;
    PWSTR display = nullptr;
    bool ok = SUCCEEDED(SHGetNameFromIDList(pidl, SIGDN_DESKTOPABSOLUTEPARSING, &parse)) && parse;
    if (SUCCEEDED(SHGetNameFromIDList(pidl, SIGDN_NORMALDISPLAY, &display)) && display) displayName = display;
    if (ok) parseName = parse;
    CoTaskMemFree(parse);
    CoTaskMemFree(display);
    CoTaskMemFree(pidl);
    return ok;
}

// Turns a stored local target (path, file URL, env-var path, shell name) into a string the shell can parse.
static bool ResolveLocalText(const core::LinkSyntax& syn, std::wstring& out) {
    std::wstring text = syn.text;
    if (syn.kind == core::LinkKind::FileUrl) {
        wchar_t path[MAX_PATH * 2];
        DWORD len = ARRAYSIZE(path);
        if (FAILED(PathCreateFromUrlW(text.c_str(), path, &len, 0))) return false;
        text = path;
    }
    wchar_t expanded[MAX_PATH * 2];
    DWORD n = ExpandEnvironmentStringsW(text.c_str(), expanded, ARRAYSIZE(expanded));
    if (n == 0 || n > ARRAYSIZE(expanded)) return false;
    out = expanded;
    return true;
}

// ---- Worker threads ----
// Every worker thread of the mod is registered here, and Wh_ModUninit waits for all of them, so no thread of the mod
// is still running when Windhawk unloads the module. The wait has no time limit: Windhawk frees the image right after
// Wh_ModUninit, so the module must be completely finished by then. What a worker waits for always ends: a copy is
// aborted through its progress sink, and an unreachable network location answers when the network times out.
static std::mutex g_workerMutex;
static std::vector<HANDLE> g_workers;

static bool StartWorker(LPTHREAD_START_ROUTINE fn, void* param) {
    std::lock_guard<std::mutex> lock(g_workerMutex);
    if (g_shuttingDown) return false;
    HANDLE th = CreateThread(nullptr, 0, fn, param, 0, nullptr);
    if (!th) return false;
    for (size_t i = 0; i < g_workers.size();) {  // forget the ones that already finished
        if (WaitForSingleObject(g_workers[i], 0) == WAIT_OBJECT_0) {
            CloseHandle(g_workers[i]);
            g_workers.erase(g_workers.begin() + static_cast<std::ptrdiff_t>(i));
        } else {
            ++i;
        }
    }
    g_workers.push_back(th);
    return true;
}

// Called once g_shuttingDown is set: no new worker can start after the list is taken.
static void WaitForWorkers() {
    std::vector<HANDLE> list;
    {
        std::lock_guard<std::mutex> lock(g_workerMutex);
        list.swap(g_workers);
    }
    for (HANDLE h : list) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
    }
}

// Folders open in the current tab; files and everything else go through the shell's normal "open".
// The shell parses and opens locations on a worker thread: a network share or a sleeping drive can take a long time
// to answer, and doing that on Explorer's UI thread freezes the window (and Windows then kills it).
struct NavJob {
    HWND bar;
    std::wstring text;
    int mode;  // 0 current tab, 1 new tab, 2 new window
    bool queued;  // part of "open all": the next one starts when this one is done
};
struct NavDone {
    PIDLIST_ABSOLUTE pidl = nullptr;
    SFGAOF attrs = 0;
    std::wstring target;
    int mode = 0;
    bool queued = false;
};
static std::atomic<int> g_navJobs{0};

static DWORD WINAPI NavThread(LPVOID param) {
    std::unique_ptr<NavJob> job(static_cast<NavJob*>(param));
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    auto* done = new NavDone();
    done->target = job->text;
    done->mode = job->mode;
    done->queued = job->queued;
    if (FAILED(SHParseDisplayName(job->text.c_str(), nullptr, &done->pidl, SFGAO_FOLDER, &done->attrs))) done->pidl = nullptr;
    HWND bar = job->bar;
    if (!IsWindow(bar) || !PostMessageW(bar, g_msgBar, kBarNavDone, reinterpret_cast<LPARAM>(done))) {
        if (done->pidl) CoTaskMemFree(done->pidl);
        delete done;
    }
    if (SUCCEEDED(co)) CoUninitialize();
    job.reset();
    --g_navJobs;
    return 0;
}

// Runs on the UI thread once the worker has the item list ready.
static bool BrowseInActiveTab(HWND frame, PIDLIST_ABSOLUTE pidl) {
    ComPtr<IShellBrowser> sb;
    return GetActiveShellBrowser(frame, sb) &&
           SUCCEEDED(sb->BrowseObject(reinterpret_cast<PCUIDLIST_RELATIVE>(pidl), SBSP_SAMEBROWSER | SBSP_ABSOLUTE));
}

// Opens a folder in a new Explorer window: the shell's own "open in new window" verb, or the browser's new-window flag.
static bool OpenInNewWindow(HWND frame, PIDLIST_ABSOLUTE pidl) {
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.fMask = SEE_MASK_IDLIST | SEE_MASK_FLAG_NO_UI;
    sei.hwnd = frame;
    sei.lpVerb = L"opennewwindow";
    sei.lpIDList = pidl;
    sei.nShow = SW_SHOWNORMAL;
    if (ShellExecuteExW(&sei)) return true;
    ComPtr<IShellBrowser> sb;
    return GetActiveShellBrowser(frame, sb) &&
           SUCCEEDED(sb->BrowseObject(reinterpret_cast<PCUIDLIST_RELATIVE>(pidl), SBSP_NEWBROWSER | SBSP_ABSOLUTE));
}

static bool CompleteNavigation(HWND frame, PIDLIST_ABSOLUTE pidl, SFGAOF attrs) {
    if (!pidl) return false;
    bool done = false;
    if ((attrs & SFGAO_FOLDER) && BrowseInActiveTab(frame, pidl)) done = true;
    if (!done) {
        SHELLEXECUTEINFOW sei{};
        sei.cbSize = sizeof(sei);
        sei.fMask = SEE_MASK_IDLIST | SEE_MASK_FLAG_NO_UI;
        sei.hwnd = frame;
        sei.lpIDList = pidl;
        sei.nShow = SW_SHOWNORMAL;
        done = ShellExecuteExW(&sei) != FALSE;
    }
    return done;
}

// Returns true when the work was started (web links are opened right away; they never block).
static bool NavigateToTarget(HWND frame, HWND bar, const std::wstring& target, int mode = 0, bool queued = false,
                             bool* pending = nullptr) {
    if (pending) *pending = false;
    core::LinkSyntax syn = core::ClassifyLink(target);
    if (syn.kind == core::LinkKind::Invalid) return false;

    if (syn.kind == core::LinkKind::Url) {
        SHELLEXECUTEINFOW sei{};
        sei.cbSize = sizeof(sei);
        sei.fMask = SEE_MASK_FLAG_NO_UI;
        sei.hwnd = frame;
        sei.lpVerb = L"open";
        sei.lpFile = syn.text.c_str();
        sei.nShow = SW_SHOWNORMAL;
        return ShellExecuteExW(&sei) != FALSE;
    }

    std::wstring text;
    if (!ResolveLocalText(syn, text)) return false;
    if (g_navJobs.load() >= 4) return false;  // a few unreachable locations are already being tried
    auto* job = new NavJob{bar, text, mode, queued};
    ++g_navJobs;
    if (!StartWorker(NavThread, job)) {
        --g_navJobs;
        delete job;
        return false;
    }
    if (pending) *pending = true;
    return true;
}

// ===== The bar window: state, icons, star, drawing =====

#ifndef WM_DPICHANGED_AFTERPARENT
#define WM_DPICHANGED_AFTERPARENT 0x02E3
#endif
#ifndef WM_DWMCOLORIZATIONCOLORCHANGED
#define WM_DWMCOLORIZATIONCOLORCHANGED 0x0320
#endif
#ifndef SWP_ASYNCWINDOWPOS
#define SWP_ASYNCWINDOWPOS 0x4000
#endif

constexpr size_t kMaxBarItems = 64;  // icons are loaded on the UI thread, so keep the work bounded

struct Palette {
    COLORREF bg, border, text, textDim, hover, pressed, accent;
};

// Same source and shade the Windows 11 UI uses for accent-coloured text and glyphs (WinUI "AccentTextFillColorPrimary"):
// the lightest shade of the system palette on dark backgrounds, the second darkest on light ones.
static COLORREF GetAccentColor(bool dark) {
    BYTE pal[32] = {};
    DWORD psize = sizeof(pal);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent", L"AccentPalette",
                     RRF_RT_REG_BINARY, nullptr, pal, &psize) == ERROR_SUCCESS && psize >= 28) {
        const BYTE* c = pal + (dark ? 0 : 5) * 4;  // entries are R, G, B, A: Light3, Light2, Light1, Base, Dark1, Dark2, Dark3
        return RGB(c[0], c[1], c[2]);
    }
    DWORD v = 0, size = sizeof(v);
    // Stored as 0xAABBGGRR, which is exactly a COLORREF once the alpha byte is dropped.
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", RRF_RT_REG_DWORD,
                     nullptr, &v, &size) == ERROR_SUCCESS)
        return v & 0x00FFFFFF;
    return RGB(0, 120, 212);
}

static COLORREF Blend(COLORREF a, COLORREF b, int pctB) {
    auto mix = [&](int x, int y) { return (x * (100 - pctB) + y * pctB) / 100; };
    return RGB(mix(GetRValue(a), GetRValue(b)), mix(GetGValue(a), GetGValue(b)), mix(GetBValue(a), GetBValue(b)));
}

static COLORREF BlendF(COLORREF a, COLORREF b, double f) {
    auto mix = [&](int x, int y) { return static_cast<int>(x + (y - x) * f + 0.5); };
    return RGB(mix(GetRValue(a), GetRValue(b)), mix(GetGValue(a), GetGValue(b)), mix(GetBValue(a), GetBValue(b)));
}

static int Luma(COLORREF c) { return (299 * GetRValue(c) + 587 * GetGValue(c) + 114 * GetBValue(c)) / 1000; }

// Every colour is derived from the background, so text, hover and border always contrast with it.
static Palette PaletteFromBackground(COLORREF bg) {
    Palette p{};
    bool dark = Luma(bg) < 128;
    COLORREF ink = dark ? RGB(255, 255, 255) : RGB(0, 0, 0);
    p.bg = bg;
    p.text = dark ? RGB(240, 240, 240) : RGB(28, 28, 28);
    p.textDim = Blend(bg, p.text, 45);
    p.hover = BlendF(bg, ink, dark ? 0.0605 : 0.0373);    // the same fills as the buttons of the command bar
    p.pressed = BlendF(bg, ink, dark ? 0.0419 : 0.0241);
    p.border = Blend(bg, ink, dark ? 14 : 12);
    if (dark) p.border = RGB(std::min(255, GetRValue(p.border) + 1), std::min(255, GetGValue(p.border) + 1), std::min(255, GetBValue(p.border) + 1));
    p.accent = GetSettings().useAccent ? GetAccentColor(dark) : p.text;
    return p;
}

// Fallback / forced themes. The backgrounds are the values measured on Windows 11 (command bar and file list).
static Palette MakePalette(bool dark) {
    return PaletteFromBackground(dark ? RGB(25, 25, 25) : RGB(255, 255, 255));
}


struct BarItem {
    bool folder = false;
    std::wstring name;
    std::wstring target;
    HICON icon = nullptr;
    int textWidth = 0;
    bool noLabel = false;  // "icon-only" setting
    bool sep = false;  // a separator: a thin line, opens nothing
    bool folderLink = false;  // a bookmark (not a mod folder) that points to a folder: the only kind that opens in tabs / windows
    RECT rc{};  // empty when the item does not fit (clipped)
};

struct BarState {
    FrameCtx* fc = nullptr;
    HWND hwnd = nullptr;
    int dpi = 96;
    bool dark = false;
    Palette pal{};
    HFONT textFont = nullptr;
    HFONT iconFont = nullptr;
    HFONT bigFont = nullptr;  // the "»" button
    std::vector<BarItem> items;
    RECT starRc{};
    RECT gearRc{};  // the settings button (empty when hidden)
    int itemsX0 = 0;  // where the first entry starts
    int itemsX1 = 0;  // where the entries must stop (before the right-hand button)
    RECT slotRc[2]{};  // the two reserved places of the star and settings buttons (left, right)
    bool btnMoving = false;  // the star or the settings button is being dragged to the other place
    POINT btnPt{};
    int hover = -1;    // -1 none, 0 star, n -> items[n - 1]
    int pressed = -1;
    bool tracking = false;
    std::wstring curTarget;  // current folder, empty when it cannot be bookmarked
    std::wstring curName;
    bool curBookmarkable = false;
    bool curBookmarked = false;
    DWORD lastStarRefresh = 0;
    DWORD lastSync = 0;
    int busy = 0;  // >0 while a window procedure call is running (COM calls can re-enter)
    bool deleteLater = false;
    size_t rootCount = 0;  // number of top level bookmarks (items may hold fewer)
    int overflowFrom = -1;  // index of the first top level bookmark that lives in the "»" menu, -1 when none
    RECT overflowRc{};
    int menuIdx = -1;  // item whose menu is open (drawn pressed)
    HWND tip = nullptr;      // tooltip for icon-only entries (shown by hand: name and address)
    std::wstring tipText;
    int tipIdx = -1;         // entry the tooltip is waiting for / showing
    POINT downPt{};    // where the left button went down on an item (drag threshold)
    int midPressed = -1;  // item the middle button went down on
    std::vector<std::wstring> openQueue;  // "open all": targets still to open (one at a time)
    bool queueBusy = false;               // one of them is being resolved or waits for its tab
    bool tabQueued = false;               // the pending new tab belongs to the queue
    int queueMode = 1;                    // how the queue opens its bookmarks: 1 new tabs, 2 new windows
    int tabPhase = 0;                     // new tab in progress: 2 waiting for the tab to appear
    std::vector<HWND> winBefore;          // Explorer windows that existed before "open all in a new window"
    std::vector<std::wstring> handoff;    // bookmarks for the new window
    int handoffTries = 0;
    PIDLIST_ABSOLUTE tabPidl = nullptr;  // location waiting for the new tab (owned here)
    SFGAOF tabAttrs = 0;
    HWND tabOld = nullptr;  // the tab that was active when the new one was requested
    int tabTries = 0;
    std::wstring tabTarget;

    ~BarState() {
        if (tabPidl) CoTaskMemFree(tabPidl);
        for (BarItem& it : items)
            if (it.icon) DestroyIcon(it.icon);
        if (textFont) DeleteObject(textFont);
        if (iconFont) DeleteObject(iconFont);
        if (bigFont) DeleteObject(bigFont);
    }
};

// Keeps the state alive while a handler runs; the bar can be destroyed from inside a COM call that pumps messages.
struct BusyGuard {
    BarState* s;
    explicit BusyGuard(BarState* st) : s(st) {
        if (s) ++s->busy;
    }
    ~BusyGuard() {
        if (s && --s->busy == 0 && s->deleteLater) delete s;
    }
    BusyGuard(const BusyGuard&) = delete;
    BusyGuard& operator=(const BusyGuard&) = delete;
};

static int Px(const BarState* s, int v) { return MulDiv(v, s->dpi, 96); }

// The highlight of a button: 27 dp tall and centred, like the buttons of the command bar (the item itself uses the whole bar).
static RECT HoverRect(const BarState* s, RECT rc) {
    int hh = Px(s, 27), h = rc.bottom - rc.top;
    if (h > hh) {
        rc.top += (h - hh) / 2;
        rc.bottom = rc.top + hh;
    }
    return rc;
}

// Thickness of the bottom border: the measured native line, or 1 dp rounded to the nearest pixel (2 px at 225 %).
static int BorderPx(const BarState* s) {
    int w = GetSettings().bottomBorderW;
    return w > 0 ? std::max(1, (w * s->dpi + 48) / 96) : 0;
}

constexpr int kHitOverflow = 1 << 20;
constexpr int kHitGear = (1 << 20) + 1;

static int CALLBACK FontEnumProc(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM lp) {
    *reinterpret_cast<bool*>(lp) = true;
    return 0;
}

static bool FontExists(HDC dc, PCWSTR face) {
    LOGFONTW lf{};
    lf.lfCharSet = DEFAULT_CHARSET;
    wcsncpy(lf.lfFaceName, face, LF_FACESIZE - 1);
    bool found = false;
    EnumFontFamiliesExW(dc, &lf, FontEnumProc, reinterpret_cast<LPARAM>(&found), 0);
    return found;
}

static void RebuildFonts(BarState* s) {
    if (s->textFont) {
        DeleteObject(s->textFont);
        s->textFont = nullptr;
    }
    if (s->iconFont) {
        DeleteObject(s->iconFont);
        s->iconFont = nullptr;
    }
    if (s->bigFont) {
        DeleteObject(s->bigFont);
        s->bigFont = nullptr;
    }
    {  // the labels of the command bar: 12 epx, Segoe UI Variable Text (Segoe UI on systems without it)
        PCWSTR textFace = L"Segoe UI";
        if (HDC fdc = GetDC(nullptr)) {
            if (FontExists(fdc, L"Segoe UI Variable Text")) textFace = L"Segoe UI Variable Text";
            ReleaseDC(nullptr, fdc);
        }
        s->textFont = CreateFontW(-Px(s, 12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                  CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, textFace);
    }

    s->bigFont = CreateFontW(-Px(s, 22), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    PCWSTR face = nullptr;
    if (HDC dc = GetDC(nullptr)) {
        if (FontExists(dc, L"Segoe Fluent Icons")) face = L"Segoe Fluent Icons";
        else if (FontExists(dc, L"Segoe MDL2 Assets")) face = L"Segoe MDL2 Assets";
        ReleaseDC(nullptr, dc);
    }
    if (face)
        s->iconFont = CreateFontW(-Px(s, 16), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                  OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                                  DEFAULT_PITCH | FF_DONTCARE, face);
}

// With "open with a double click", the first click only selects: the same target must be clicked again in time.
static thread_local std::wstring tl_lastTarget;  // cleared by UnloadFrame (heap data of a thread that may outlive the mod's code)
static thread_local DWORD tl_lastTick = 0;
static bool ClickGate(const std::wstring& target, bool fromBar) {
    int mode = GetSettings().dblClick;
    if (mode == 0 || (mode == 1 && !fromBar)) return true;
    std::wstring& lastTarget = tl_lastTarget;
    DWORD& lastTick = tl_lastTick;
    DWORD now = GetTickCount();
    if (!lastTarget.empty() && lastTarget == target && now - lastTick <= GetDoubleClickTime()) {
        lastTarget.clear();
        return true;
    }
    lastTarget = target;
    lastTick = now;
    return false;
}

// ---- Icons: only sources that cannot block on the network are queried ----

// Folders made by this mod are drawn with a flat glyph in the accent colour, so they cannot be mistaken for a
// bookmark that points to a real folder (that one keeps the shell's yellow folder icon).
static COLORREF g_modFolderColor = RGB(255, 255, 255);

static HICON ModFolderIcon() {
    int sz = GetSystemMetrics(SM_CXSMICON);
    if (sz <= 0) sz = 16;
    HDC sdc = GetDC(nullptr);
    if (!sdc) return nullptr;
    PCWSTR face = nullptr;
    if (FontExists(sdc, L"Segoe Fluent Icons")) face = L"Segoe Fluent Icons";
    else if (FontExists(sdc, L"Segoe MDL2 Assets")) face = L"Segoe MDL2 Assets";
    HICON icon = nullptr;
    if (face) {
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = sz;
        bi.bmiHeader.biHeight = -sz;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        HDC dc = CreateCompatibleDC(sdc);
        HFONT font = CreateFontW(-(sz * 9 / 10), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                 OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
        if (dib && dc && font && bits) {
            HGDIOBJ ob = SelectObject(dc, dib);
            HGDIOBJ of = SelectObject(dc, font);
            memset(bits, 0, static_cast<size_t>(sz) * static_cast<size_t>(sz) * 4);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            RECT r{0, 0, sz, sz};
            DrawTextW(dc, L"\uE8B7", 1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            GdiFlush();
            auto* px = static_cast<uint32_t*>(bits);
            uint32_t cr = GetRValue(g_modFolderColor), cg = GetGValue(g_modFolderColor), cb = GetBValue(g_modFolderColor);
            for (int i = 0; i < sz * sz; ++i) {  // the glyph was drawn white on black: its brightness is the alpha
                uint32_t v = px[i];
                uint32_t a = std::max({(v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF});
                px[i] = (a << 24) | (cr << 16) | (cg << 8) | cb;
            }
            HBITMAP mask = CreateBitmap(sz, sz, 1, 1, nullptr);
            if (mask) {
                ICONINFO ii{};
                ii.fIcon = TRUE;
                ii.hbmMask = mask;
                ii.hbmColor = dib;
                icon = CreateIconIndirect(&ii);
                DeleteObject(mask);
            }
            SelectObject(dc, of);
            SelectObject(dc, ob);
        }
        if (font) DeleteObject(font);
        if (dc) DeleteDC(dc);
        if (dib) DeleteObject(dib);
    }
    ReleaseDC(nullptr, sdc);
    return icon;
}

static HICON GenericIcon(PCWSTR name, DWORD attrs) {
    SHFILEINFOW fi{};
    if (SHGetFileInfoW(name, attrs, &fi, sizeof(fi), SHGFI_ICON | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES))
        return fi.hIcon;
    return nullptr;
}

// Icons of things that come and go (portable devices, removable drives) are remembered in the mod's storage while they
// are connected, so the bookmark keeps its icon when the device is away and when it comes back.
struct IconPix {
    int w = 0, h = 0;
    std::vector<uint32_t> px;  // top-down BGRA
};
static std::mutex g_iconMutex;
static std::unordered_map<uint64_t, IconPix> g_iconMem;
static std::vector<uint64_t> g_iconOrder;  // oldest first, mirrors the stored list
static bool g_iconIndexLoaded = false;
constexpr size_t kMaxCachedIcons = 48;

static uint64_t IconKey(const std::wstring& target) {
    uint64_t h = 1469598103934665603ull;
    for (wchar_t c : target) {
        uint32_t u = static_cast<uint32_t>(towlower(c));
        for (int i = 0; i < 2; ++i) {
            h ^= (u >> (8 * i)) & 0xFF;
            h *= 1099511628211ull;
        }
    }
    return h;
}

static std::wstring IconValueName(uint64_t k) {
    wchar_t buf[40];
    swprintf(buf, ARRAYSIZE(buf), L"icon.%016llx", static_cast<unsigned long long>(k));
    return buf;
}

static void SaveIconIndex() {  // caller holds g_iconMutex
    if (g_iconOrder.empty()) UDelete(L"icons.index");
    else USetBin(L"icons.index", g_iconOrder.data(), g_iconOrder.size() * sizeof(uint64_t));
}

static void LoadIconIndex() {  // caller holds g_iconMutex
    if (g_iconIndexLoaded) return;
    g_iconIndexLoaded = true;
    uint64_t buf[kMaxCachedIcons + 1] = {};
    size_t n = UGetBin(L"icons.index", buf, sizeof(buf));
    if (n == 0 || n % sizeof(uint64_t) != 0 || n > kMaxCachedIcons * sizeof(uint64_t)) return;
    g_iconOrder.assign(buf, buf + n / sizeof(uint64_t));
}

static bool IconToPix(HICON icon, IconPix& out) {
    ICONINFO ii{};
    if (!GetIconInfo(icon, &ii)) return false;
    bool ok = false;
    BITMAP bm{};
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm) && bm.bmWidth >= 8 && bm.bmWidth <= 256 && bm.bmHeight >= 8 && bm.bmHeight <= 256) {
        int w = bm.bmWidth, h = bm.bmHeight;
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        std::vector<uint32_t> color(static_cast<size_t>(w) * static_cast<size_t>(h)), mask(color.size());
        HDC dc = GetDC(nullptr);
        if (dc) {
            ok = GetDIBits(dc, ii.hbmColor, 0, static_cast<UINT>(h), color.data(), &bi, DIB_RGB_COLORS) == h;
            bool anyAlpha = false;
            for (uint32_t v : color) anyAlpha = anyAlpha || (v >> 24) != 0;
            if (ok && !anyAlpha && ii.hbmMask && GetDIBits(dc, ii.hbmMask, 0, static_cast<UINT>(h), mask.data(), &bi, DIB_RGB_COLORS) == h) {
                for (size_t i = 0; i < color.size(); ++i)  // old style icon: the mask says what is see-through
                    color[i] = (mask[i] & 0xFFFFFF) ? 0 : (color[i] | 0xFF000000u);
            }
            ReleaseDC(nullptr, dc);
        }
        if (ok) {
            out.w = w;
            out.h = h;
            out.px = std::move(color);
        }
    }
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return ok;
}

static HICON PixToIcon(const IconPix& p) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = p.w;
    bi.bmiHeader.biHeight = -p.h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC dc = GetDC(nullptr);
    HBITMAP dib = dc ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    if (dc) ReleaseDC(nullptr, dc);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        return nullptr;
    }
    memcpy(bits, p.px.data(), p.px.size() * sizeof(uint32_t));
    HICON icon = nullptr;
    if (HBITMAP mask = CreateBitmap(p.w, p.h, 1, 1, nullptr)) {
        ICONINFO ii{};
        ii.fIcon = TRUE;
        ii.hbmMask = mask;
        ii.hbmColor = dib;
        icon = CreateIconIndirect(&ii);
        DeleteObject(mask);
    }
    DeleteObject(dib);
    return icon;
}

static HICON CachedIconLoad(const std::wstring& target) {
    uint64_t key = IconKey(target);
    std::lock_guard<std::mutex> lock(g_iconMutex);
    LoadIconIndex();
    auto it = g_iconMem.find(key);
    if (it == g_iconMem.end()) {
        if (std::find(g_iconOrder.begin(), g_iconOrder.end(), key) == g_iconOrder.end()) return nullptr;
        std::vector<uint8_t> buf;
        if (!ReadBlob(IconValueName(key).c_str(), 8 + 256 * 256 * 4, buf)) return nullptr;
        size_t n = buf.size();
        if (n < 8) return nullptr;
        int32_t w = 0, h = 0;
        memcpy(&w, buf.data(), 4);
        memcpy(&h, buf.data() + 4, 4);
        if (w < 8 || w > 256 || h < 8 || h > 256 || n != 8 + static_cast<size_t>(w) * static_cast<size_t>(h) * 4) return nullptr;
        IconPix p;
        p.w = w;
        p.h = h;
        p.px.resize(static_cast<size_t>(w) * static_cast<size_t>(h));
        memcpy(p.px.data(), buf.data() + 8, p.px.size() * 4);
        it = g_iconMem.emplace(key, std::move(p)).first;
    }
    return PixToIcon(it->second);
}

static void CachedIconStore(const std::wstring& target, HICON icon) {
    IconPix p;
    if (!icon || !IconToPix(icon, p)) return;
    uint64_t key = IconKey(target);
    std::lock_guard<std::mutex> lock(g_iconMutex);
    LoadIconIndex();
    auto it = g_iconMem.find(key);
    if (it != g_iconMem.end() && it->second.w == p.w && it->second.h == p.h && it->second.px == p.px) return;  // nothing new
    if (it == g_iconMem.end() && std::find(g_iconOrder.begin(), g_iconOrder.end(), key) != g_iconOrder.end()) {
        // stored earlier in a previous session: compare with what is stored before writing again
        std::vector<uint8_t> buf;
        ReadBlob(IconValueName(key).c_str(), 8 + 256 * 256 * 4, buf);
        size_t n = buf.size();
        size_t want = 8 + p.px.size() * 4;
        if (n == want) {
            std::vector<uint8_t> mine(want);
            int32_t w = p.w, h = p.h;
            memcpy(mine.data(), &w, 4);
            memcpy(mine.data() + 4, &h, 4);
            memcpy(mine.data() + 8, p.px.data(), p.px.size() * 4);
            if (memcmp(mine.data(), buf.data(), want) == 0) {
                g_iconMem[key] = std::move(p);
                return;
            }
        }
    }
    std::vector<uint8_t> blob(8 + p.px.size() * 4);
    int32_t w = p.w, h = p.h;
    memcpy(blob.data(), &w, 4);
    memcpy(blob.data() + 4, &h, 4);
    memcpy(blob.data() + 8, p.px.data(), p.px.size() * 4);
    if (!WriteBlob(IconValueName(key).c_str(), blob.data(), blob.size())) return;
    g_iconMem[key] = std::move(p);
    auto pos = std::find(g_iconOrder.begin(), g_iconOrder.end(), key);
    if (pos != g_iconOrder.end()) g_iconOrder.erase(pos);
    g_iconOrder.push_back(key);
    while (g_iconOrder.size() > kMaxCachedIcons) {  // forget the oldest
        uint64_t old = g_iconOrder.front();
        g_iconOrder.erase(g_iconOrder.begin());
        g_iconMem.erase(old);
        DeleteBlob(IconValueName(old).c_str());
    }
    SaveIconIndex();
}

// ---- Custom icons: a reference (icon file and number) per address / folder name, kept in one value of the mod's storage ----
// Nothing is copied: the icon is read from its file each time the entry is built. Links are keyed by their address (with
// variables expanded, case ignored), folders by their name.
static std::mutex g_ciMu;
static std::unordered_map<std::wstring, std::wstring> g_ciMap;  // key -> "path,index"
static bool g_ciLoaded = false;
constexpr size_t kCiMaxBytes = 60000;

static std::wstring CustomIconKey(bool folder, const std::wstring& name, const std::wstring& target) {
    std::wstring k = folder ? L"F|" + name : L"L|" + ExpandVars(target);
    for (wchar_t& c : k) c = c < 32 ? L' ' : static_cast<wchar_t>(towlower(c));
    return k;
}

static void CiLoadLocked() {
    if (g_ciLoaded) return;
    g_ciLoaded = true;
    std::vector<uint8_t> buf;
    ReadBlob(L"icons.custom", kCiMaxBytes, buf);
    size_t n = buf.size();
    if (n < 2 || n % 2 != 0 || n > buf.size()) return;
    std::wstring all(reinterpret_cast<const wchar_t*>(buf.data()), n / 2);
    size_t pos = 0;
    while (pos < all.size() && g_ciMap.size() < 1000) {
        size_t e = all.find(L'\x1e', pos);
        if (e == std::wstring::npos) e = all.size();
        std::wstring rec = all.substr(pos, e - pos);
        pos = e + 1;
        size_t u = rec.find(L'\x1f');
        if (u != std::wstring::npos && u > 0) g_ciMap[rec.substr(0, u)] = rec.substr(u + 1);
    }
}

static bool CiSaveLocked() {
    std::wstring all;
    for (const auto& e : g_ciMap) {
        all += e.first;
        all += L'\x1f';
        all += e.second;
        all += L'\x1e';
    }
    if (all.size() * sizeof(wchar_t) > kCiMaxBytes) return false;
    return WriteBlob(L"icons.custom", all.data(), all.size() * sizeof(wchar_t));  // an empty list deletes the value
}

static std::wstring CustomIconSpec(bool folder, const std::wstring& name, const std::wstring& target) {
    std::lock_guard<std::mutex> lock(g_ciMu);
    CiLoadLocked();
    if (g_ciMap.empty()) return L"";
    auto it = g_ciMap.find(CustomIconKey(folder, name, target));
    return it == g_ciMap.end() ? std::wstring() : it->second;
}

static bool HasCustomIcon(bool folder, const std::wstring& name, const std::wstring& target) {
    return !CustomIconSpec(folder, name, target).empty();
}

// false: the list is full (nothing changed).
static bool CustomIconSet(bool folder, const std::wstring& name, const std::wstring& target, const std::wstring& spec) {
    std::lock_guard<std::mutex> lock(g_ciMu);
    CiLoadLocked();
    std::wstring key = CustomIconKey(folder, name, target);
    auto old = g_ciMap.find(key);
    std::wstring prev = old == g_ciMap.end() ? std::wstring() : old->second;
    bool had = old != g_ciMap.end();
    g_ciMap[key] = spec;
    if (CiSaveLocked()) return true;
    if (had) g_ciMap[key] = prev;
    else g_ciMap.erase(key);
    return false;
}

static void CustomIconReset(bool folder, const std::wstring& name, const std::wstring& target) {
    std::lock_guard<std::mutex> lock(g_ciMu);
    CiLoadLocked();
    if (g_ciMap.erase(CustomIconKey(folder, name, target))) CiSaveLocked();
}

// A folder was renamed: its icon follows.
static void CustomIconRenameFolder(const std::wstring& oldName, const std::wstring& newName) {
    std::lock_guard<std::mutex> lock(g_ciMu);
    CiLoadLocked();
    auto it = g_ciMap.find(CustomIconKey(true, oldName, L""));
    if (it == g_ciMap.end()) return;
    std::wstring spec = it->second;
    g_ciMap.erase(it);
    g_ciMap[CustomIconKey(true, newName, L"")] = spec;
    CiSaveLocked();
}

static HICON LoadCustomIcon(bool folder, const std::wstring& name, const std::wstring& target) {
    std::wstring spec = CustomIconSpec(folder, name, target);
    if (spec.empty()) return nullptr;
    size_t c = spec.rfind(L',');
    std::wstring path = c == std::wstring::npos ? spec : spec.substr(0, c);
    int index = c == std::wstring::npos ? 0 : static_cast<int>(wcstol(spec.c_str() + c + 1, nullptr, 10));
    if (path.size() >= 2 && path.front() == L'"' && path.back() == L'"') path = path.substr(1, path.size() - 2);
    path = ExpandVars(path);
    if (path.empty()) return nullptr;
    if (path.size() >= 2 && path[0] == L'\\' && path[1] == L'\\') return nullptr;  // never wait for the network
    if (path.size() >= 3 && core::IsAsciiAlpha(path[0]) && path[1] == L':') {
        UINT dt = GetDriveTypeW(path.substr(0, 3).c_str());
        if (dt == DRIVE_REMOTE || dt == DRIVE_NO_ROOT_DIR || dt == DRIVE_UNKNOWN) return nullptr;
    }
    int sz = GetSystemMetrics(SM_CXSMICON);
    HICON ic = nullptr;
    UINT n = PrivateExtractIconsW(path.c_str(), index, sz, sz, &ic, nullptr, 1, 0);
    return (n != 0 && n != 0xFFFFFFFFu) ? ic : nullptr;
}

static HICON LoadBookmarkIcon(const core::Bookmark& b, int* folderHint = nullptr) {
    if (IsSeparator(b)) return nullptr;
    if (HICON custom = LoadCustomIcon(b.isFolder, b.name, b.target)) return custom;
    if (b.isFolder) {
        HICON mine = ModFolderIcon();
        return mine ? mine : GenericIcon(L"folder", FILE_ATTRIBUTE_DIRECTORY);
    }
    core::LinkSyntax syn = core::ClassifyLink(b.target);
    if (syn.kind == core::LinkKind::Url) return GenericIcon(L"link.url", FILE_ATTRIBUTE_NORMAL);
    if (syn.kind == core::LinkKind::Invalid || syn.kind == core::LinkKind::UncPath)
        return GenericIcon(L"folder", FILE_ATTRIBUTE_DIRECTORY);

    std::wstring text;
    if (!ResolveLocalText(syn, text)) {
        HICON c = CachedIconLoad(b.target);
        return c ? c : GenericIcon(L"folder", FILE_ATTRIBUTE_DIRECTORY);
    }
    bool absentDrive = false, cacheable = (syn.kind == core::LinkKind::ShellParsingName);
    if (text.size() >= 3 && core::IsAsciiAlpha(text[0]) && text[1] == L':') {
        std::wstring root = text.substr(0, 3);
        UINT dt = GetDriveTypeW(root.c_str());
        if (dt == DRIVE_REMOTE) return GenericIcon(L"folder", FILE_ATTRIBUTE_DIRECTORY);
        absentDrive = (dt == DRIVE_NO_ROOT_DIR || dt == DRIVE_UNKNOWN);  // not there now: do not trust what the shell invents
        if (dt == DRIVE_REMOVABLE || dt == DRIVE_CDROM) cacheable = true;
    }
    HICON icon = nullptr;
    if (!absentDrive) {
        PIDLIST_ABSOLUTE pidl = nullptr;
        SFGAOF attrs = SFGAO_FOLDER | SFGAO_STREAM;
        if (SUCCEEDED(SHParseDisplayName(text.c_str(), nullptr, &pidl, SFGAO_FOLDER | SFGAO_STREAM, &attrs)) && pidl) {
            if (folderHint) *folderHint = ((attrs & SFGAO_FOLDER) && !(attrs & SFGAO_STREAM)) ? 1 : 0;  // a zip is not a folder here
            SHFILEINFOW fi{};
            if (SHGetFileInfoW(reinterpret_cast<PCWSTR>(pidl), 0, &fi, sizeof(fi),
                               SHGFI_PIDL | SHGFI_ICON | SHGFI_SMALLICON))
                icon = fi.hIcon;
            CoTaskMemFree(pidl);
        }
    }
    if (icon && cacheable) CachedIconStore(b.target, icon);
    if (!icon) icon = CachedIconLoad(b.target);  // device away: show the icon it had when it was connected
    return icon ? icon : GenericIcon(L"folder", FILE_ATTRIBUTE_DIRECTORY);
}

// One icon for every bookmark folder and one for every web link, shared by all menu entries (they never destroy it).
// A new one is made when the icon size or the accent colour changes; the old ones stay until the mod unloads, because
// an open menu may still draw them.
static std::mutex g_sharedIconMu;
static std::vector<HICON> g_sharedIconAll;
static HICON g_sharedFolder = nullptr, g_sharedUrl = nullptr;
static int g_sharedFolderSz = 0, g_sharedUrlSz = 0;
static COLORREF g_sharedFolderColor = 0;

static HICON SharedFolderIcon() {
    std::lock_guard<std::mutex> lock(g_sharedIconMu);
    int sz = GetSystemMetrics(SM_CXSMICON);
    if (!g_sharedFolder || sz != g_sharedFolderSz || g_modFolderColor != g_sharedFolderColor) {
        HICON mine = ModFolderIcon();
        HICON ic = mine ? mine : GenericIcon(L"folder", FILE_ATTRIBUTE_DIRECTORY);
        if (ic) {
            g_sharedIconAll.push_back(ic);
            g_sharedFolder = ic;
            g_sharedFolderSz = sz;
            g_sharedFolderColor = g_modFolderColor;
        }
    }
    return g_sharedFolder;
}

static HICON SharedUrlIcon() {
    std::lock_guard<std::mutex> lock(g_sharedIconMu);
    int sz = GetSystemMetrics(SM_CXSMICON);
    if (!g_sharedUrl || sz != g_sharedUrlSz) {
        HICON ic = GenericIcon(L"link.url", FILE_ATTRIBUTE_NORMAL);
        if (ic) {
            g_sharedIconAll.push_back(ic);
            g_sharedUrl = ic;
            g_sharedUrlSz = sz;
        }
    }
    return g_sharedUrl;
}

static void FreeSharedIcons() {
    std::lock_guard<std::mutex> lock(g_sharedIconMu);
    for (HICON ic : g_sharedIconAll) DestroyIcon(ic);
    g_sharedIconAll.clear();
    g_sharedFolder = g_sharedUrl = nullptr;
}

// Does this bookmark point to a folder? Only cheap, local checks: nothing here may wait for the network.
static bool LinkPointsToFolder(const core::Bookmark& b) {
    core::LinkSyntax syn = core::ClassifyLink(b.target);
    switch (syn.kind) {
        case core::LinkKind::ShellParsingName:
            return syn.text.find(L"AppsFolder") == std::wstring::npos;  // This PC, devices, library folders ...; app entries are not
        case core::LinkKind::UncPath:
            return syn.text.find_last_of(L'.') == std::wstring::npos || syn.text.find_last_of(L'.') < syn.text.find_last_of(L'\\');
        case core::LinkKind::FilePath:
        case core::LinkKind::FileUrl: {
            std::wstring text;
            if (!ResolveLocalText(syn, text)) return false;
            if (text.size() >= 3 && core::IsAsciiAlpha(text[0]) && text[1] == L':') {
                std::wstring root = text.substr(0, 3);
                UINT dt = GetDriveTypeW(root.c_str());
                if (dt == DRIVE_REMOTE || dt == DRIVE_NO_ROOT_DIR || dt == DRIVE_UNKNOWN) return text.size() <= 3;
            }
            DWORD a = GetFileAttributesW(text.c_str());
            return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY) != 0;
        }
        default:
            return false;
    }
}

static void RebuildItems(BarState* s) {
    for (BarItem& it : s->items)
        if (it.icon) DestroyIcon(it.icon);
    s->items.clear();
    s->rootCount = 0;
    if (!g_store || !s->hwnd) return;
    std::vector<core::Bookmark> tree = g_store->Snapshot();
    s->rootCount = tree.size();
    HDC dc = GetDC(s->hwnd);
    HGDIOBJ oldFont = (dc && s->textFont) ? SelectObject(dc, s->textFont) : nullptr;
    for (const core::Bookmark& b : tree) {
        if (s->items.size() >= kMaxBarItems) break;
        BarItem it;
        it.folder = b.isFolder;
        it.name = b.name.empty() ? b.target : b.name;
        it.target = b.target;
        if (IsSeparator(b)) {
            it.sep = true;
            s->items.push_back(std::move(it));
            continue;
        }
        int folderHint = -1;  // what the shell says about the target, when it was asked
        it.icon = LoadBookmarkIcon(b, &folderHint);
        {
            int hide = GetSettings().hideLabels;
            bool asFolder = b.isFolder;
            if (!asFolder) {
                asFolder = folderHint >= 0 ? folderHint == 1 : LinkPointsToFolder(b);
                it.folderLink = asFolder;
            }
            it.noLabel = (hide & (asFolder ? 2 : 1)) != 0;
            if (GetSettings().diagnostics && hide && !b.isFolder)
                Wh_Log(L"Icon-only check: %ls -> hint=%d guess=%d label %ls", b.target.c_str(), folderHint, LinkPointsToFolder(b) ? 1 : 0,
                       it.noLabel ? L"hidden" : L"shown");
        }
        SIZE sz{};
        if (!it.noLabel && dc && GetTextExtentPoint32W(dc, it.name.c_str(), static_cast<int>(it.name.size()), &sz))
            it.textWidth = sz.cx;
        s->items.push_back(std::move(it));
    }
    if (dc) {
        if (oldFont) SelectObject(dc, oldFont);
        ReleaseDC(s->hwnd, dc);
    }
}

// The three movable buttons: 0 star, 1 settings, 2 "»". Each sits in the left (0) or right (1) area, ordered by rank.
struct BtnCfg {
    int side[3];
    int rank[3];
};
static BtnCfg BtnCfgOf(const Settings& c) {
    BtnCfg b{};
    for (int i = 0; i < 3; ++i) {
        b.side[i] = (c.btnSides >> i) & 1;
        b.rank[i] = (c.btnRanks >> (2 * i)) & 3;
    }
    return b;
}
static std::vector<int> BtnOrder(const BtnCfg& b, int side) {
    std::vector<int> v;
    for (int i = 0; i < 3; ++i)
        if (b.side[i] == side) v.push_back(i);
    std::stable_sort(v.begin(), v.end(), [&](int x, int y) { return b.rank[x] < b.rank[y]; });
    return v;
}
static void BtnStore(Settings& c, const std::vector<int>& left, const std::vector<int>& right) {
    c.btnSides = 0;
    c.btnRanks = 0;
    for (size_t k = 0; k < left.size(); ++k) c.btnRanks |= static_cast<int>(std::min<size_t>(k, 3)) << (2 * left[k]);
    for (size_t k = 0; k < right.size(); ++k) {
        c.btnSides |= 1 << right[k];
        c.btnRanks |= static_cast<int>(std::min<size_t>(k, 3)) << (2 * right[k]);
    }
}
static int BtnIdOfHit(int hit) { return hit == 0 ? 0 : hit == kHitGear ? 1 : hit == kHitOverflow ? 2 : -1; }
static const RECT* BtnRc(const BarState* s, int id) { return id == 0 ? &s->starRc : id == 1 ? &s->gearRc : &s->overflowRc; }

static void LayoutItems(BarState* s) {
    if (!s->hwnd) return;
    RECT cr{};
    GetClientRect(s->hwnd, &cr);
    int W = cr.right, H = cr.bottom;
    int ov = OverlapPx(s->dpi), top = std::max(ov, ov - NativeLinePx(s->dpi) + TopLinePx(s->dpi)) + Px(s, 2), bottom = H - BorderPx(s) - Px(s, 2);  // the overlap strip is not usable
    if (bottom <= top) bottom = H;
    int side = bottom - top;
    const Settings cfg = GetSettings();
    // The star, the settings button and "»" live in two reserved areas, left and right (each one can hold several);
    // the user moves them by dragging. Order inside an area: by rank.
    s->slotRc[0] = RECT{Px(s, 4), top, Px(s, 4) + side, bottom};
    s->slotRc[1] = RECT{W - Px(s, 4) - side, top, W - Px(s, 4), bottom};
    const BtnCfg bc = BtnCfgOf(cfg);
    bool shown[3] = {cfg.showStar, cfg.showSettingsButton, false};
    RECT* brc[3] = {&s->starRc, &s->gearRc, &s->overflowRc};
    int x0 = 0, right = 0;
    auto arrange = [&](bool withOverflow) {
        shown[2] = withOverflow;
        for (int i = 0; i < 3; ++i) *brc[i] = RECT{0, top, 0, bottom};
        int lx = Px(s, 4);
        bool anyL = false;
        for (int id : BtnOrder(bc, 0))
            if (shown[id]) {
                *brc[id] = RECT{lx, top, lx + side, bottom};
                lx += side + Px(s, 2);
                anyL = true;
            }
        x0 = anyL ? lx - Px(s, 2) + Px(s, 10) : Px(s, 6);
        int rx = W - Px(s, 4);
        bool anyR = false;
        std::vector<int> ro = BtnOrder(bc, 1);
        for (size_t k = ro.size(); k-- > 0;) {
            int id = ro[k];
            if (shown[id]) {
                *brc[id] = RECT{rx - side, top, rx, bottom};
                rx -= side + Px(s, 2);
                anyR = true;
            }
        }
        right = anyR ? rx + Px(s, 2) - Px(s, 4) : W - Px(s, 4);
        s->itemsX0 = x0;
        s->itemsX1 = right;
    };
    arrange(false);
    int padX = Px(s, 8), iconSz = Px(s, 16), gap = Px(s, 6), maxText = Px(s, 180), spacing = Px(s, 2);

    // Everything after the first item that does not fit is hidden (keeps the order intact); it goes to the
    // overflow menu. Returns the index of the first hidden item.
    auto place = [&](int limit) {
        size_t firstHidden = s->items.size();
        int x = x0;
        for (size_t i = 0; i < s->items.size(); i++) {
            BarItem& it = s->items[i];
            int w = it.sep ? Px(s, 11) : it.noLabel ? padX * 2 + iconSz : padX * 2 + iconSz + gap + std::min(it.textWidth, maxText);
            if (firstHidden != s->items.size() || x + w > limit) {
                if (firstHidden == s->items.size()) firstHidden = i;
                it.rc = RECT{};
                continue;
            }
            it.rc = RECT{x, top, x + w, bottom};
            x += w + spacing;
        }
        return firstHidden;
    };

    size_t first = place(right);
    bool overflow = first < s->items.size() || s->rootCount > s->items.size();
    if (overflow) {
        arrange(true);  // make room for the "»" button and place again
        first = place(right);
    }
    s->overflowFrom = overflow ? static_cast<int>(first) : -1;
}

static int HitTest(const BarState* s, int x, int y) {
    POINT pt{x, y};
    if (s->starRc.right > s->starRc.left && PtInRect(&s->starRc, pt)) return 0;
    if (s->gearRc.right > s->gearRc.left && PtInRect(&s->gearRc, pt)) return kHitGear;
    if (s->overflowRc.right > s->overflowRc.left && PtInRect(&s->overflowRc, pt)) return kHitOverflow;
    for (size_t i = 0; i < s->items.size(); i++) {
        const RECT& r = s->items[i].rc;
        if (r.right > r.left && PtInRect(&r, pt)) return static_cast<int>(i) + 1;
    }
    return -1;
}

// Where a dragged button would land: the area by the pointer's half of the bar, the place by the neighbours' centres.
struct BtnDrop {
    int side = 0, index = 0;
    RECT mark{};
    bool line = false;  // an insertion line between buttons (otherwise the whole empty area is marked)
};
static BtnDrop BtnDropAt(const BarState* s, int id, int px) {
    BtnDrop d;
    int mid = (s->slotRc[0].left + s->slotRc[1].right) / 2;
    d.side = px < mid ? 0 : 1;
    std::vector<int> vis;
    for (int o : BtnOrder(BtnCfgOf(GetSettings()), d.side)) {
        const RECT* r = BtnRc(s, o);
        if (o != id && r->right > r->left) vis.push_back(o);
    }
    for (int o : vis) {
        const RECT* r = BtnRc(s, o);
        if ((r->left + r->right) / 2 < px) ++d.index;
    }
    if (vis.empty()) {
        d.mark = s->slotRc[d.side];
    } else {
        int x = static_cast<size_t>(d.index) < vis.size() ? BtnRc(s, vis[static_cast<size_t>(d.index)])->left - Px(s, 1)
                                                          : BtnRc(s, vis.back())->right + Px(s, 1);
        int w = std::max(2, Px(s, 2));
        d.mark = RECT{x - w / 2, s->slotRc[0].top, x - w / 2 + w, s->slotRc[0].bottom};
        d.line = true;
    }
    return d;
}

static void ApplySettingsChange();

// Moves button `id` to where the pointer is; true when the arrangement changed (and was saved).
static bool BtnApplyDrop(const BarState* s, int id, int px) {
    BtnDrop d = BtnDropAt(s, id, px);
    Settings upd = GetSettings();
    BtnCfg bc = BtnCfgOf(upd);
    std::vector<int> L = BtnOrder(bc, 0), R = BtnOrder(bc, 1);
    L.erase(std::remove(L.begin(), L.end(), id), L.end());
    R.erase(std::remove(R.begin(), R.end(), id), R.end());
    std::vector<int>& T = d.side == 0 ? L : R;
    size_t pos = T.size();
    int seen = 0;
    for (size_t k = 0; k < T.size(); ++k) {
        const RECT* r = BtnRc(s, T[k]);
        if (r->right > r->left) {
            if (seen == d.index) {
                pos = k;
                break;
            }
            ++seen;
        }
    }
    T.insert(T.begin() + static_cast<std::ptrdiff_t>(pos), id);
    Settings before = upd;
    BtnStore(upd, L, R);
    if (upd.btnSides == before.btnSides && upd.btnRanks == before.btnRanks) return false;
    SaveSettings(upd);
    LoadSettings();
    ApplySettingsChange();
    return true;
}

// ---- Star: current folder and bookmark state ----

static void UpdateStarBookmarked(BarState* s) {
    if (!g_store || s->curTarget.empty()) {
        s->curBookmarked = false;
        return;
    }
    s->curBookmarked = ContainsTarget(g_store->Snapshot(), s->curTarget);
}

static void RefreshStar(BarState* s, bool force) {
    DWORD now = GetTickCount();
    if (!force && now - s->lastStarRefresh < 200) return;
    s->lastStarRefresh = now;
    if (!s->fc) return;
    HWND frame = s->fc->frame;

    ComPtr<IShellBrowser> sb;
    std::wstring parse, display;
    bool ok = GetActiveShellBrowser(frame, sb) && GetFolderNames(sb.Get(), parse, display);
    if (!s->hwnd) return;  // destroyed while a COM call was pumping messages

    std::wstring target, name;
    bool bookmarkable = false;
    if (ok) {
        LinkCheck lc = ValidateLink(parse);
        if (lc.ok) {
            bookmarkable = true;
            target = StoredForm(lc.normalized);
            name = display.empty() ? parse : display;
        }
    }
    bool changed = (bookmarkable != s->curBookmarkable) || target != s->curTarget;
    bool was = s->curBookmarked;
    s->curBookmarkable = bookmarkable;
    s->curTarget = target;
    s->curName = name;
    UpdateStarBookmarked(s);
    if (changed || was != s->curBookmarked) InvalidateRect(s->hwnd, nullptr, FALSE);
}

static std::wstring ClampName(std::wstring n) {
    constexpr size_t kMaxChars = 512;
    if (n.size() > kMaxChars) {
        n.resize(kMaxChars);
        if (n.back() >= 0xD800 && n.back() <= 0xDBFF) n.pop_back();  // do not split a surrogate pair
    }
    return n;
}

static void ToggleCurrentFolder(BarState* s) {
    RefreshStar(s, true);
    if (!s->hwnd || !s->curBookmarkable || !g_store) {
        MessageBeep(MB_ICONEXCLAMATION);
        return;
    }
    std::wstring target = s->curTarget;
    std::wstring name = ClampName(s->curName);
    bool ok = g_store->Mutate([&](std::vector<core::Bookmark>& tree) {
        if (RemoveTarget(tree, target)) return true;  // already bookmarked: the star toggles it off
        core::Bookmark b;
        b.name = name;
        b.target = target;
        tree.push_back(std::move(b));
        return true;
    });
    if (!ok) {
        Wh_Log(L"Could not save the bookmark list");
        MessageBeep(MB_ICONHAND);
        return;
    }
    BroadcastBars(kBarRebuild | kBarStar);
}

// ---- Editing the tree by path ----
// A path is the list of child indexes from the root. Every edit also carries the node it expects to find
// (kind, name, target); if another Explorer window changed the list meanwhile, the edit is refused.

struct NodeRef {
    std::vector<int> path;
    bool folder = false;
    std::wstring name, target;
};

static NodeRef MakeRef(const core::Bookmark& b, const std::vector<int>& path) {
    NodeRef r;
    r.path = path;
    r.folder = b.isFolder;
    r.name = b.name;
    r.target = b.target;
    return r;
}

// The list of children of the folder at `path` ({} is the root); nullptr when the path is not a folder.
static std::vector<core::Bookmark>* ChildrenAt(std::vector<core::Bookmark>& root, const std::vector<int>& path) {
    std::vector<core::Bookmark>* v = &root;
    for (int i : path) {
        if (i < 0 || static_cast<size_t>(i) >= v->size() || !(*v)[static_cast<size_t>(i)].isFolder) return nullptr;
        v = &(*v)[static_cast<size_t>(i)].children;
    }
    return v;
}

static core::Bookmark* NodeAt(std::vector<core::Bookmark>& root, const std::vector<int>& path) {
    if (path.empty()) return nullptr;
    std::vector<int> parent(path.begin(), path.end() - 1);
    std::vector<core::Bookmark>* v = ChildrenAt(root, parent);
    int i = path.back();
    if (!v || i < 0 || static_cast<size_t>(i) >= v->size()) return nullptr;
    return &(*v)[static_cast<size_t>(i)];
}

static bool NodeMatches(const core::Bookmark& b, const NodeRef& r) {
    return b.isFolder == r.folder && b.name == r.name && (b.isFolder || SameTarget(b.target, r.target));
}

static core::Bookmark* FindExpected(std::vector<core::Bookmark>& tree, const NodeRef& r) {
    core::Bookmark* n = NodeAt(tree, r.path);
    return (n && NodeMatches(*n, r)) ? n : nullptr;
}

static bool IsPrefixPath(const std::vector<int>& a, const std::vector<int>& b) {  // a equals b or contains it
    return a.size() <= b.size() && std::equal(a.begin(), a.end(), b.begin());
}

static int CountLinks(const core::Bookmark& b) {
    if (!b.isFolder) return IsSeparator(b) ? 0 : 1;
    int n = 0;
    for (const core::Bookmark& c : b.children) n += CountLinks(c);
    return n;
}

static bool RenameNode(std::vector<core::Bookmark>& tree, const NodeRef& r, const std::wstring& name) {
    core::Bookmark* n = FindExpected(tree, r);
    if (!n) return false;
    n->name = name;
    return true;
}

static bool DeleteNode(std::vector<core::Bookmark>& tree, const NodeRef& r) {
    if (!FindExpected(tree, r)) return false;
    std::vector<int> parent(r.path.begin(), r.path.end() - 1);
    std::vector<core::Bookmark>* v = ChildrenAt(tree, parent);
    if (!v) return false;
    v->erase(v->begin() + r.path.back());
    return true;
}

// parent == nullptr: the root. Otherwise the folder the reference points to.
// The locations shown by the tabs of one Explorer window (one entry per tab that can be bookmarked; the same location
// twice is kept once). The order is the one Explorer registers its tabs in, which is usually the order they were opened.
static std::vector<std::pair<std::wstring, std::wstring>> CollectFrameTabs(HWND frame, int* tabCount) {
    std::vector<std::pair<std::wstring, std::wstring>> out;
    if (tabCount) *tabCount = 0;
    ComPtr<IShellWindows> shellWindows;
    if (FAILED(CoCreateInstance(kClsidShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&shellWindows)))) return out;
    long count = 0;
    if (FAILED(shellWindows->get_Count(&count))) return out;
    for (long i = 0; i < count && i < 500; i++) {
        VARIANT index;
        VariantInit(&index);
        index.vt = VT_I4;
        index.lVal = i;
        ComPtr<IDispatch> disp;
        if (FAILED(shellWindows->Item(index, &disp)) || !disp) continue;
        ComPtr<IServiceProvider> sp;
        if (FAILED(disp->QueryInterface(IID_PPV_ARGS(&sp)))) continue;
        ComPtr<IShellBrowser> sb;
        if (FAILED(sp->QueryService(kSidTopLevelBrowser, IID_PPV_ARGS(&sb)))) continue;
        HWND w = nullptr;
        if (FAILED(sb->GetWindow(&w)) || !w || GetAncestor(w, GA_ROOT) != frame) continue;
        if (tabCount) ++*tabCount;
        std::wstring parse, display;
        if (!GetFolderNames(sb.Get(), parse, display)) continue;
        LinkCheck lc = ValidateLink(parse);
        if (!lc.ok) continue;
        std::wstring target = StoredForm(lc.normalized);
        bool dup = false;
        for (const auto& e : out)
            if (SameTarget(e.first, target)) dup = true;
        if (dup) continue;
        out.emplace_back(target, ClampName(display.empty() ? parse : display));
    }
    return out;
}

static bool PromptText(HWND owner, PCWSTR title, PCWSTR label, std::wstring& text);

// ---- Modal windows ----
// Dialogs and message boxes run their own message loop inside a bar message. If the mod were unloaded while one is open,
// the unload (sent to the frame) would be handled inside that loop and destroy the bar whose window procedure is still on
// the stack. So every modal call is registered per thread, and Wh_ModBeforeUninit closes them first (CloseOpenModals).
static std::mutex g_modalMutex;
static std::map<DWORD, int> g_modalDepth;  // thread id -> number of modal calls in progress

struct ModalScope {
    DWORD tid = GetCurrentThreadId();
    ModalScope() {
        std::lock_guard<std::mutex> lock(g_modalMutex);
        ++g_modalDepth[tid];
    }
    ~ModalScope() {
        std::lock_guard<std::mutex> lock(g_modalMutex);
        auto it = g_modalDepth.find(tid);
        if (it != g_modalDepth.end() && --it->second <= 0) g_modalDepth.erase(it);
    }
    ModalScope(const ModalScope&) = delete;
    ModalScope& operator=(const ModalScope&) = delete;
};

static int ModalMsgBox(HWND owner, PCWSTR text, PCWSTR caption, UINT flags) {
    if (g_shuttingDown) return IDCANCEL;  // nothing new opens while the mod unloads
    ModalScope scope;
    return MessageBoxW(owner, text, caption, flags);
}

static int ModalTrackPopup(HMENU menu, int x, int y, HWND owner) {  // the manager's drop-down menus
    ModalScope scope;
    return TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN, x, y, owner, nullptr);
}

static INT_PTR ModalDialog(LPCDLGTEMPLATEW tpl, HWND owner, DLGPROC proc, LPARAM lp) {
    if (g_shuttingDown) return IDCANCEL;
    ModalScope scope;
    return DialogBoxIndirectParamW(g_hInst, tpl, owner, proc, lp);
}

// Windows' own "Change Icon" chooser (the one of a shortcut's properties); "path,number" comes back. Where it is not
// there, the path is asked as text.
static bool ChooseIconSpec(HWND owner, const std::wstring& current, std::wstring& out) {
    using PickIconFn = int(WINAPI*)(HWND, PWSTR, UINT, int*);
    wchar_t path[2 * MAX_PATH] = {};
    int index = 0;
    size_t c = current.rfind(L',');
    if (!current.empty()) {
        wcsncpy(path, (c == std::wstring::npos ? current : current.substr(0, c)).c_str(), ARRAYSIZE(path) - 1);
        if (c != std::wstring::npos) index = static_cast<int>(wcstol(current.c_str() + c + 1, nullptr, 10));
    } else {
        wcscpy(path, L"%SystemRoot%\\System32\\imageres.dll");
    }
    HMODULE sh = GetModuleHandleW(L"shell32.dll");
    auto fp = sh ? GetProcAddress(sh, "PickIconDlg") : nullptr;  // exported by name (declared in shlobj.h); looked up at run time so a missing export only falls back to the text prompt
    if (fp) {
        PickIconFn pick = reinterpret_cast<PickIconFn>(reinterpret_cast<void*>(fp));
        ModalScope scope;
        if (!pick(owner, path, ARRAYSIZE(path), &index)) return false;
        if (!path[0]) return false;
        out = std::wstring(path) + L"," + std::to_wstring(index);
        return true;
    }
    std::wstring text = current;
    if (!PromptText(owner, T(L"Change icon"), T(L"Icon file and number, for example C:\\Windows\\System32\\imageres.dll,3:"), text)) return false;
    while (!text.empty() && text.back() == L' ') text.pop_back();
    if (text.empty()) return false;
    out = text;
    return true;
}

static bool AddFolder(std::vector<core::Bookmark>& tree, const NodeRef* parent, const std::wstring& name) {
    std::vector<core::Bookmark>* v = &tree;
    if (parent) {
        core::Bookmark* n = FindExpected(tree, *parent);
        if (!n || !n->isFolder) return false;
        v = &n->children;
    }
    core::Bookmark f;
    f.isFolder = true;
    f.name = name;
    v->push_back(std::move(f));
    return true;
}

// A separator right after the referenced entry (same folder); without a reference, at the end of the top level.
static bool AddSeparator(std::vector<core::Bookmark>& tree, const NodeRef* after) {
    if (!after) {
        tree.push_back(MakeSeparator());
        return true;
    }
    if (!FindExpected(tree, *after)) return false;
    std::vector<int> parent(after->path.begin(), after->path.end() - 1);
    std::vector<core::Bookmark>* v = ChildrenAt(tree, parent);
    if (!v) return false;
    v->insert(v->begin() + after->path.back() + 1, MakeSeparator());
    return true;
}

// Moves the node to the end of the folder at `dest` ({} is the root).
static bool MoveNode(std::vector<core::Bookmark>& tree, const NodeRef& r, std::vector<int> dest) {
    if (!FindExpected(tree, r)) return false;
    if (r.folder && IsPrefixPath(r.path, dest)) return false;  // a folder cannot go into itself
    if (!ChildrenAt(tree, dest)) return false;
    std::vector<int> parent(r.path.begin(), r.path.end() - 1);
    int idx = r.path.back();
    // Removing the node shifts later siblings, which may be on the way to the destination.
    if (dest.size() > parent.size() && std::equal(parent.begin(), parent.end(), dest.begin()) &&
        dest[parent.size()] > idx)
        dest[parent.size()]--;
    std::vector<core::Bookmark>* pv = ChildrenAt(tree, parent);
    if (!pv) return false;
    core::Bookmark moved = std::move((*pv)[static_cast<size_t>(idx)]);
    pv->erase(pv->begin() + idx);
    std::vector<core::Bookmark>* dv = ChildrenAt(tree, dest);
    if (!dv) return false;
    dv->push_back(std::move(moved));
    return true;
}

// Inserts `nodes` into the folder at `folder`, before position `index` (-1 = at the end). Links whose target already
// exists among that folder's own links are skipped; `firstDup` receives the position of the first such link.
// Returns false (nothing to save) when nothing was added.
static bool InsertNodesAt(std::vector<core::Bookmark>& tree, const std::vector<int>& folder, int index,
                          std::vector<core::Bookmark> nodes, size_t* added) {
    if (added) *added = 0;
    std::vector<core::Bookmark>* v = ChildrenAt(tree, folder);
    if (!v) return false;
    size_t pos = (index < 0 || static_cast<size_t>(index) > v->size()) ? v->size() : static_cast<size_t>(index);
    size_t n = 0;
    for (core::Bookmark& b : nodes) {
        v->insert(v->begin() + static_cast<std::ptrdiff_t>(pos), std::move(b));
        ++pos;
        ++n;
    }
    if (added) *added = n;
    return n > 0;
}

// Moves (or, with `copy`, duplicates) the node to the folder at `dest`, before position `index` (-1 = at the end).
static bool MoveNodeAt(std::vector<core::Bookmark>& tree, const NodeRef& r, std::vector<int> dest, int index, bool copy) {
    core::Bookmark* n = FindExpected(tree, r);
    if (!n) return false;
    if (IsPrefixPath(r.path, dest) && r.folder) return false;  // a folder cannot go into itself
    if (!ChildrenAt(tree, dest)) return false;
    if (copy) {
        core::Bookmark c = *n;
        std::vector<core::Bookmark>* dv = ChildrenAt(tree, dest);
        size_t pos = (index < 0 || static_cast<size_t>(index) > dv->size()) ? dv->size() : static_cast<size_t>(index);
        dv->insert(dv->begin() + static_cast<std::ptrdiff_t>(pos), std::move(c));
        return true;
    }
    std::vector<int> parent(r.path.begin(), r.path.end() - 1);
    int idx = r.path.back();
    if (dest == parent && (index == idx || index == idx + 1)) return false;  // already there
    if (dest == parent && index > idx) --index;  // the node leaves its slot first
    if (dest.size() > parent.size() && std::equal(parent.begin(), parent.end(), dest.begin()) &&
        dest[parent.size()] > idx)
        dest[parent.size()]--;  // later siblings shift down on the way to the destination
    std::vector<core::Bookmark>* pv = ChildrenAt(tree, parent);
    if (!pv) return false;
    core::Bookmark moved = std::move((*pv)[static_cast<size_t>(idx)]);
    pv->erase(pv->begin() + idx);
    std::vector<core::Bookmark>* dv = ChildrenAt(tree, dest);
    if (!dv) return false;
    size_t pos = (index < 0 || static_cast<size_t>(index) > dv->size()) ? dv->size() : static_cast<size_t>(index);
    dv->insert(dv->begin() + static_cast<std::ptrdiff_t>(pos), std::move(moved));
    return true;
}

// ---- Text prompt: a small dialog built in memory (no resource file needed) ----

struct PromptCtx {
    PCWSTR title;
    PCWSTR label;
    std::wstring text;
};

static INT_PTR CALLBACK PromptDlgProc(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_msgForceClose && msg == g_msgForceClose) {
        EndDialog(dlg, IDCANCEL);
        return TRUE;
    }
    switch (msg) {
        case WM_INITDIALOG: {
            auto* c = reinterpret_cast<PromptCtx*>(lParam);
            SetWindowLongPtrW(dlg, DWLP_USER, lParam);
            SetWindowTextW(dlg, c->title);
            SetDlgItemTextW(dlg, 100, c->label);
            SetDlgItemTextW(dlg, 101, c->text.c_str());
            SendDlgItemMessageW(dlg, 101, EM_SETLIMITTEXT, 512, 0);
            RECT orc{}, drc{};
            HWND owner = GetWindow(dlg, GW_OWNER);
            if (owner && GetWindowRect(owner, &orc) && GetWindowRect(dlg, &drc))
                SetWindowPos(dlg, nullptr, orc.left + ((orc.right - orc.left) - (drc.right - drc.left)) / 2,
                             orc.top + ((orc.bottom - orc.top) - (drc.bottom - drc.top)) / 3, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            HWND edit = GetDlgItem(dlg, 101);
            SetFocus(edit);
            SendMessageW(edit, EM_SETSEL, 0, -1);
            return FALSE;  // focus was set by hand
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                auto* c = reinterpret_cast<PromptCtx*>(GetWindowLongPtrW(dlg, DWLP_USER));
                wchar_t buf[513] = {};
                GetDlgItemTextW(dlg, 101, buf, 513);
                if (c) c->text = buf;
                EndDialog(dlg, IDOK);
                return TRUE;
            }
            if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(dlg, IDCANCEL);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

static void BuildPromptTemplate(std::vector<uint8_t>& b) {
    auto align4 = [&] {
        while (b.size() % 4) b.push_back(0);
    };
    auto w16 = [&](uint16_t v) {
        b.push_back(static_cast<uint8_t>(v));
        b.push_back(static_cast<uint8_t>(v >> 8));
    };
    auto w32 = [&](uint32_t v) {
        w16(static_cast<uint16_t>(v));
        w16(static_cast<uint16_t>(v >> 16));
    };
    auto str = [&](const wchar_t* t) {
        do {
            w16(static_cast<uint16_t>(*t));
        } while (*t++);
    };
    auto item = [&](uint32_t style, int x, int y, int cx, int cy, uint16_t id, uint16_t cls, const wchar_t* text) {
        align4();
        w32(style);
        w32(0);
        w16(static_cast<uint16_t>(x));
        w16(static_cast<uint16_t>(y));
        w16(static_cast<uint16_t>(cx));
        w16(static_cast<uint16_t>(cy));
        w16(id);
        w16(0xFFFF);
        w16(cls);
        str(text);
        w16(0);  // no creation data
    };
    w32(DS_MODALFRAME | DS_SETFONT | WS_POPUP | WS_CAPTION | WS_SYSMENU);
    w32(0);
    w16(4);  // item count
    w16(0);
    w16(0);
    w16(220);
    w16(62);
    w16(0);  // no menu
    w16(0);  // default class
    str(L"");
    w16(9);
    str(L"Segoe UI");
    item(WS_CHILD | WS_VISIBLE | SS_LEFT, 7, 7, 206, 10, 100, 0x0082, L"");
    item(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL, 7, 19, 206, 13, 101, 0x0081, L"");
    item(WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, 101, 40, 50, 14, IDOK, 0x0080, T(L"OK"));
    item(WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, 157, 40, 56, 14, IDCANCEL, 0x0080, T(L"Cancel"));
}

static bool PromptText(HWND owner, PCWSTR title, PCWSTR label, std::wstring& text) {
    std::vector<uint8_t> tpl;
    BuildPromptTemplate(tpl);
    PromptCtx c{title, label, text};
    INT_PTR r = ModalDialog(reinterpret_cast<LPCDLGTEMPLATEW>(tpl.data()), owner, PromptDlgProc,
                                        reinterpret_cast<LPARAM>(&c));
    if (r != IDOK) return false;
    size_t a = c.text.find_first_not_of(L" \t");
    size_t z = c.text.find_last_not_of(L" \t");
    if (a == std::wstring::npos) return false;
    text = ClampName(c.text.substr(a, z - a + 1));
    return true;
}

// ---- Actions ----

enum class ActKind { Navigate, Rename, Delete, NewFolder, NewSeparator, MoveTo, OpenAll, Import, Export, Settings, Manager, Undo, Redo, SaveTabs, Duplicate, ChangeIcon, ResetIcon };

struct Action {
    ActKind kind = ActKind::Navigate;
    int openMode = 0;  // Navigate: 0 current tab, 1 new tab, 2 new window
    bool hasNode = false;  // NewFolder without a node creates the folder at the top level
    NodeRef node;
    std::vector<int> dest;  // MoveTo
    std::vector<std::vector<int>> reopen;  // Delete from a menu: the folders whose menus were open, to open them again
};
static void ReopenMenus(BarState* s, const std::vector<std::vector<int>>& chain);
static void HandleBarFlags(BarState* s, WPARAM flags);

// ---- Import / export: the "Netscape bookmark file" HTML format (Firefox, Chrome, Edge and others read and write it) ----

static std::wstring HtmlEscape(const std::wstring& s) {
    std::wstring o;
    o.reserve(s.size() + 8);
    for (wchar_t c : s) {
        switch (c) {
            case L'&': o += L"&amp;"; break;
            case L'<': o += L"&lt;"; break;
            case L'>': o += L"&gt;"; break;
            case L'"': o += L"&quot;"; break;
            default: o.push_back(c);
        }
    }
    return o;
}

static std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return std::string();
    std::string o(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), &o[0], n, nullptr, nullptr);
    return o;
}

// Local paths become file:/// URLs (what browsers write); everything else is stored as it is.
static std::wstring ExportHref(const std::wstring& target) {
    core::LinkSyntax syn = core::ClassifyLink(target);
    bool drive = syn.kind == core::LinkKind::FilePath && syn.text.size() >= 3 && syn.text[1] == L':';
    if (drive || syn.kind == core::LinkKind::UncPath) {
        std::wstring buf(2200, L'\0');
        DWORD len = static_cast<DWORD>(buf.size());
        if (SUCCEEDED(UrlCreateFromPathW(syn.text.c_str(), &buf[0], &len, 0))) {
            buf.resize(wcslen(buf.c_str()));
            return buf;
        }
    }
    return target;
}

static void ExportNodes(std::wstring& out, const std::vector<core::Bookmark>& v, int depth, size_t& links) {
    std::wstring ind(static_cast<size_t>(depth) * 4, L' ');
    for (const core::Bookmark& b : v) {
        if (b.isFolder) {
            out += ind + L"<DT><H3>" + HtmlEscape(b.name) + L"</H3>\r\n" + ind + L"<DL><p>\r\n";
            ExportNodes(out, b.children, depth + 1, links);
            out += ind + L"</DL><p>\r\n";
        } else if (IsSeparator(b)) {
            out += ind + L"<HR>\r\n";
        } else {
            out += ind + L"<DT><A HREF=\"" + HtmlEscape(ExportHref(b.target)) + L"\">" +
                   HtmlEscape(b.name.empty() ? b.target : b.name) + L"</A>\r\n";
            ++links;
        }
    }
}

static bool PickBookmarkFile(HWND owner, bool save, std::wstring& path, const wchar_t* defaultName = nullptr) {
    IFileDialog* dlg = nullptr;
    if (FAILED(CoCreateInstance(save ? CLSID_FileSaveDialog : CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&dlg))) || !dlg)
        return false;
    COMDLG_FILTERSPEC filters[] = {{T(L"HTML bookmarks (*.html;*.htm)"), L"*.html;*.htm"}, {T(L"All files (*.*)"), L"*.*"}};
    dlg->SetFileTypes(2, filters);
    dlg->SetFileTypeIndex(1);
    DWORD opts = 0;
    dlg->GetOptions(&opts);
    dlg->SetOptions(opts | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST | (save ? FOS_OVERWRITEPROMPT : FOS_FILEMUSTEXIST));
    dlg->SetTitle(save ? T(L"Export bookmarks") : T(L"Import bookmarks"));
    if (save) {
        dlg->SetDefaultExtension(L"html");
        if (defaultName) dlg->SetFileName(defaultName);
    }
    bool ok = false;
    ModalScope scope;  // (the dialog is closed by CloseOpenModals when the mod unloads)
    if (SUCCEEDED(dlg->Show(owner))) {
        IShellItem* item = nullptr;
        if (SUCCEEDED(dlg->GetResult(&item)) && item) {
            PWSTR p = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &p)) && p) {
                path = p;
                ok = true;
                CoTaskMemFree(p);
            }
            item->Release();
        }
    }
    dlg->Release();
    return ok;
}

static std::wstring BuildExportHtml(const std::vector<core::Bookmark>& tree, size_t& links, bool barWrapper) {
    std::wstring html =
        L"<!DOCTYPE NETSCAPE-Bookmark-file-1>\r\n"
        L"<!-- This is an automatically generated file. It will be read and overwritten. DO NOT EDIT! -->\r\n"
        L"<META HTTP-EQUIV=\"Content-Type\" CONTENT=\"text/html; charset=UTF-8\">\r\n"
        L"<TITLE>Bookmarks</TITLE>\r\n<H1>Bookmarks</H1>\r\n<DL><p>\r\n";
    if (barWrapper) html += L"    <DT><H3 PERSONAL_TOOLBAR_FOLDER=\"true\">Bookmarks bar</H3>\r\n    <DL><p>\r\n";
    ExportNodes(html, tree, barWrapper ? 2 : 1, links);
    if (barWrapper) html += L"    </DL><p>\r\n";
    html += L"</DL><p>\r\n";
    return html;
}

static bool WriteUtf8File(const std::wstring& path, const std::wstring& text) {
    std::string bytes = WideToUtf8(text);
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    bool ok = WriteFile(f, bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr) && written == bytes.size();
    CloseHandle(f);
    return ok;
}

static size_t CountNodesIn(const std::vector<core::Bookmark>& v) {
    size_t n = 0;
    for (const core::Bookmark& b : v) n += 1 + CountNodesIn(b.children);
    return n;
}

static size_t CountLinksIn(const std::vector<core::Bookmark>& v) {
    size_t n = 0;
    for (const core::Bookmark& b : v) n += b.isFolder ? CountLinksIn(b.children) : (IsSeparator(b) ? 0 : 1);
    return n;
}

// Splits a list after its first `keep` nodes (depth-first order). A folder cut in the middle appears in both parts.
static void SplitAt(const std::vector<core::Bookmark>& v, size_t keep, size_t& seen, std::vector<core::Bookmark>& head,
                    std::vector<core::Bookmark>& tail) {
    for (const core::Bookmark& b : v) {
        if (seen >= keep) {
            tail.push_back(b);
            continue;
        }
        ++seen;
        if (!b.isFolder) {
            head.push_back(b);
            continue;
        }
        core::Bookmark h, t;
        h.isFolder = t.isFolder = true;
        h.name = t.name = b.name;
        SplitAt(b.children, keep, seen, h.children, t.children);
        head.push_back(std::move(h));
        if (!t.children.empty()) tail.push_back(std::move(t));
    }
}

static void ExportBookmarks(HWND frame) {
    if (!g_store) return;
    std::vector<core::Bookmark> tree = g_store->Snapshot();
    if (tree.empty()) {
        ModalMsgBox(frame, T(L"There are no bookmarks to export."), T(L"Export bookmarks"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    SYSTEMTIME now{};
    GetLocalTime(&now);
    wchar_t defName[96];  // <mod name>_<date>_<time>.html
    swprintf(defName, ARRAYSIZE(defName), L"explorer-bookmarks-bar_%04d%02d%02d_%02d%02d%02d.html", now.wYear, now.wMonth, now.wDay,
             now.wHour, now.wMinute, now.wSecond);
    std::wstring path;
    if (!PickBookmarkFile(frame, true, path, defName)) return;
    size_t links = 0;
    bool ok = WriteUtf8File(path, BuildExportHtml(tree, links, true));
    if (GetSettings().diagnostics) Wh_Log(L"Export: %u bookmark(s) to %s: %s", static_cast<unsigned>(links), path.c_str(), ok ? L"ok" : L"failed");
    if (!ok) {
        ModalMsgBox(frame, T(L"The file could not be written."), T(L"Export bookmarks"), MB_OK | MB_ICONERROR);
        return;
    }
    wchar_t msg[300];
    swprintf(msg, 300, T(L"%u bookmark(s) exported."), static_cast<unsigned>(links));
    ModalMsgBox(frame, msg, T(L"Export bookmarks"), MB_OK | MB_ICONINFORMATION);
}

struct ImportStats {
    size_t links = 0, folders = 0, skipped = 0;
    bool truncated = false;
};
constexpr size_t kImportMaxNodes = 200000;  // only what is read from the file; what fits in the list is decided when saving
constexpr size_t kImportMaxDepth = 12;

static wchar_t LowerAscii(wchar_t c) { return (c >= L'A' && c <= L'Z') ? static_cast<wchar_t>(c + 32) : c; }

static std::wstring DecodeEntities(const std::wstring& s) {
    std::wstring o;
    o.reserve(s.size());
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] != L'&') { o.push_back(s[i]); continue; }
        size_t e = s.find(L';', i + 1);
        if (e == std::wstring::npos || e - i > 10) { o.push_back(s[i]); continue; }
        std::wstring ent = s.substr(i + 1, e - i - 1);
        unsigned cp = 0;
        bool ok = true;
        if (ent == L"amp") cp = L'&';
        else if (ent == L"lt") cp = L'<';
        else if (ent == L"gt") cp = L'>';
        else if (ent == L"quot") cp = L'"';
        else if (ent == L"apos") cp = L'\'';
        else if (ent == L"nbsp") cp = L' ';
        else if (ent.size() >= 2 && ent[0] == L'#') {
            bool hex = ent[1] == L'x' || ent[1] == L'X';
            size_t k = hex ? 2 : 1;
            ok = k < ent.size();
            for (; ok && k < ent.size(); k++) {
                wchar_t c = ent[k];
                unsigned d = (c >= L'0' && c <= L'9') ? c - L'0' : (hex && LowerAscii(c) >= L'a' && LowerAscii(c) <= L'f') ? LowerAscii(c) - L'a' + 10 : 99;
                if (d >= (hex ? 16u : 10u)) { ok = false; break; }
                cp = cp * (hex ? 16 : 10) + d;
                if (cp > 0x10FFFF) { ok = false; break; }
            }
            if (ok && (cp == 0 || (cp >= 0xD800 && cp <= 0xDFFF))) ok = false;
        } else {
            ok = false;
        }
        if (!ok) { o.push_back(s[i]); continue; }
        if (cp >= 0x10000) {
            cp -= 0x10000;
            o.push_back(static_cast<wchar_t>(0xD800 + (cp >> 10)));
            o.push_back(static_cast<wchar_t>(0xDC00 + (cp & 0x3FF)));
        } else {
            o.push_back(static_cast<wchar_t>(cp));
        }
        i = e;
    }
    return o;
}

static std::wstring StripTags(const std::wstring& s) {
    std::wstring o;
    bool in = false;
    for (wchar_t c : s) {
        if (c == L'<') in = true;
        else if (c == L'>' && in) in = false;
        else if (!in) o.push_back(c);
    }
    return o;
}

static std::wstring TrimWs(const std::wstring& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == L' ' || s[a] == L'\t' || s[a] == L'\r' || s[a] == L'\n')) ++a;
    while (b > a && (s[b - 1] == L' ' || s[b - 1] == L'\t' || s[b - 1] == L'\r' || s[b - 1] == L'\n')) --b;
    return s.substr(a, b - a);
}

// Value of attribute `name` (lowercase) in the text of a tag after its name; empty when missing.
static std::wstring TagAttr(const std::wstring& a, const wchar_t* name) {
    size_t i = 0, n = a.size();
    auto ws = [](wchar_t c) { return c == L' ' || c == L'\t' || c == L'\r' || c == L'\n'; };
    while (i < n) {
        while (i < n && (ws(a[i]) || a[i] == L'/')) ++i;
        size_t ns = i;
        while (i < n && !ws(a[i]) && a[i] != L'=' && a[i] != L'/') ++i;
        std::wstring key;
        for (size_t k = ns; k < i; k++) key.push_back(LowerAscii(a[k]));
        while (i < n && ws(a[i])) ++i;
        std::wstring val;
        if (i < n && a[i] == L'=') {
            ++i;
            while (i < n && ws(a[i])) ++i;
            if (i < n && (a[i] == L'"' || a[i] == L'\'')) {
                wchar_t q = a[i++];
                size_t vs = i;
                while (i < n && a[i] != q) ++i;
                val = a.substr(vs, i - vs);
                if (i < n) ++i;
            } else {
                size_t vs = i;
                while (i < n && !ws(a[i])) ++i;
                val = a.substr(vs, i - vs);
            }
        }
        if (!key.empty() && key == name) return val;
    }
    return std::wstring();
}

// Position of the closing tag `</tag` (lowercase, without the '>') at or after `from`, or npos.
static size_t FindClosing(const std::wstring& t, size_t from, const wchar_t* tag) {
    size_t len = wcslen(tag);
    for (size_t i = t.find(L"</", from); i != std::wstring::npos; i = t.find(L"</", i + 2)) {
        size_t k = 0;
        while (k < len && i + 2 + k < t.size() && LowerAscii(t[i + 2 + k]) == tag[k]) ++k;
        if (k == len) return i;
    }
    return std::wstring::npos;
}

static bool IsBrowserInternalScheme(const std::wstring& s) {
    static const wchar_t* const kSkip[] = {L"place", L"chrome", L"chrome-extension", L"edge", L"brave", L"opera", L"vivaldi", L"firefox", L"moz-extension"};
    for (const wchar_t* k : kSkip)
        if (s == k) return true;
    return false;
}

static void ParseNetscape(const std::wstring& t, std::vector<core::Bookmark>& out, ImportStats& st) {
    std::vector<std::vector<core::Bookmark>*> stack{&out};
    bool pendingFolder = false;
    std::wstring pendingName;
    size_t nodes = 0;
    size_t i = 0, n = t.size();
    while (i < n) {
        if (t[i] != L'<') { ++i; continue; }
        if (t.compare(i, 4, L"<!--") == 0) {
            size_t e = t.find(L"-->", i + 4);
            i = (e == std::wstring::npos) ? n : e + 3;
            continue;
        }
        size_t j = i + 1;
        bool closing = false;
        if (j < n && t[j] == L'/') { closing = true; ++j; }
        size_t ns = j;
        while (j < n && ((t[j] >= L'a' && t[j] <= L'z') || (t[j] >= L'A' && t[j] <= L'Z') || (t[j] >= L'0' && t[j] <= L'9'))) ++j;
        std::wstring name;
        for (size_t k = ns; k < j; k++) name.push_back(LowerAscii(t[k]));
        size_t k = j;
        wchar_t q = 0;
        while (k < n) {  // end of the tag, ignoring a '>' inside quotes
            wchar_t c = t[k];
            if (q) { if (c == q) q = 0; }
            else if (c == L'"' || c == L'\'') q = c;
            else if (c == L'>') break;
            ++k;
        }
        size_t after = (k < n) ? k + 1 : n;
        if (name == L"dl") {
            if (closing) {
                if (stack.size() > 1) stack.pop_back();
            } else if (pendingFolder && stack.size() < kImportMaxDepth && nodes < kImportMaxNodes) {
                core::Bookmark f;
                f.isFolder = true;
                f.name = ClampName(pendingName);
                stack.back()->push_back(std::move(f));
                stack.push_back(&stack.back()->back().children);
                ++nodes;
                ++st.folders;
                pendingFolder = false;
            } else {
                stack.push_back(stack.back());  // top-level list, or too deep: its entries join the current folder
                pendingFolder = false;
            }
            i = after;
        } else if (!closing && name == L"hr") {  // a separator
            if (nodes < kImportMaxNodes) {
                stack.back()->push_back(MakeSeparator());
                ++nodes;
            }
            i = after;
        } else if (!closing && name == L"h3") {
            size_t e = FindClosing(t, after, L"h3");
            std::wstring text = (e == std::wstring::npos) ? t.substr(after, 0) : t.substr(after, e - after);
            pendingName = TrimWs(DecodeEntities(StripTags(text)));
            if (pendingName.empty()) pendingName = L"Folder";
            pendingFolder = true;
            i = (e == std::wstring::npos) ? after : e;
        } else if (!closing && name == L"a") {
            std::wstring href = TagAttr(t.substr(j, k > j ? k - j : 0), L"href");
            size_t e = FindClosing(t, after, L"a");
            std::wstring text = (e == std::wstring::npos) ? std::wstring() : t.substr(after, e - after);
            i = (e == std::wstring::npos) ? after : e;
            href = TrimWs(DecodeEntities(href));
            core::LinkSyntax syn = core::ClassifyLink(href);
            std::wstring target = syn.text;
            bool ok = syn.kind != core::LinkKind::Invalid;
            if (ok && syn.kind == core::LinkKind::FileUrl) {
                std::wstring buf(2200, L'\0');
                DWORD len = static_cast<DWORD>(buf.size());
                if (SUCCEEDED(PathCreateFromUrlW(syn.text.c_str(), &buf[0], &len, 0))) target.assign(buf.c_str());
                else ok = false;
            }
            if (ok && syn.kind == core::LinkKind::Url && IsBrowserInternalScheme(syn.scheme)) ok = false;
            if (!ok) { ++st.skipped; continue; }
            if (nodes >= kImportMaxNodes) { st.truncated = true; continue; }
            core::Bookmark b;
            b.target = target;
            b.name = ClampName(TrimWs(DecodeEntities(StripTags(text))));
            if (b.name.empty()) b.name = ClampName(target);
            stack.back()->push_back(std::move(b));
            ++nodes;
            ++st.links;
        } else {
            i = after;
        }
    }
}

static std::wstring DecodeFileText(const std::string& raw) {
    if (raw.size() >= 2 && static_cast<unsigned char>(raw[0]) == 0xFF && static_cast<unsigned char>(raw[1]) == 0xFE)
        return std::wstring(reinterpret_cast<const wchar_t*>(raw.data() + 2), (raw.size() - 2) / 2);  // UTF-16 LE
    const char* p = raw.data();
    int len = static_cast<int>(raw.size());
    if (len >= 3 && static_cast<unsigned char>(p[0]) == 0xEF && static_cast<unsigned char>(p[1]) == 0xBB && static_cast<unsigned char>(p[2]) == 0xBF) {
        p += 3;
        len -= 3;
    }
    if (len <= 0) return std::wstring();
    UINT cp = CP_UTF8;
    int n = MultiByteToWideChar(cp, MB_ERR_INVALID_CHARS, p, len, nullptr, 0);
    if (n <= 0) {  // not valid UTF-8: assume the system code page
        cp = CP_ACP;
        n = MultiByteToWideChar(cp, 0, p, len, nullptr, 0);
        if (n <= 0) return std::wstring();
    }
    std::wstring w(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(cp, cp == CP_UTF8 ? MB_ERR_INVALID_CHARS : 0, p, len, &w[0], n);
    return w;
}

static void ImportBookmarks(HWND frame) {
    if (!g_store) return;
    std::wstring path;
    if (!PickBookmarkFile(frame, false, path)) return;
    std::string raw;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    bool readOk = f != INVALID_HANDLE_VALUE;
    bool tooBig = false;
    if (readOk) {
        LARGE_INTEGER size{};
        if (!GetFileSizeEx(f, &size) || size.QuadPart > 32ll * 1024 * 1024) {
            tooBig = size.QuadPart > 32ll * 1024 * 1024;
            readOk = false;
        } else {
            raw.resize(static_cast<size_t>(size.QuadPart));
            DWORD got = 0;
            readOk = raw.empty() || (ReadFile(f, &raw[0], static_cast<DWORD>(raw.size()), &got, nullptr) && got == raw.size());
        }
        CloseHandle(f);
    }
    if (!readOk) {
        ModalMsgBox(frame, tooBig ? T(L"The file is too large (over 32 MB).") : T(L"The file could not be read."), T(L"Import bookmarks"), MB_OK | MB_ICONERROR);
        return;
    }
    std::vector<core::Bookmark> items;
    ImportStats st;
    ParseNetscape(DecodeFileText(raw), items, st);
    bool diag = GetSettings().diagnostics;
    if (st.links == 0) {
        if (diag) Wh_Log(L"Import: nothing usable in %s (%u skipped)", path.c_str(), static_cast<unsigned>(st.skipped));
        ModalMsgBox(frame, T(L"No bookmarks that can be opened were found in this file."), T(L"Import bookmarks"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    // How much fits: the saved list is limited in size and in number of entries. Find the largest first part of the file
    // that still saves (more folders and bookmarks mean a bigger list, so a binary search works); the rest goes to a file.
    const size_t total = CountNodesIn(items);
    size_t keep = total;
    std::vector<core::Bookmark> head, tail;
    bool saved = g_store->Mutate([&](std::vector<core::Bookmark>& t) {
        auto fits = [&](size_t k, std::vector<core::Bookmark>* outHead, std::vector<core::Bookmark>* outTail) {
            core::Bookmark wrap;
            wrap.isFolder = true;
            wrap.name = T(L"Imported bookmarks");
            size_t seen = 0;
            std::vector<core::Bookmark> tl;
            SplitAt(items, k, seen, wrap.children, tl);
            t.push_back(std::move(wrap));
            std::vector<uint8_t> blob;
            bool ok = core::Serialize(t, 1, blob);
            if (ok && outHead) {
                *outHead = std::move(t.back().children);
                *outTail = std::move(tl);
            }
            t.pop_back();
            return ok;
        };
        size_t lo = 0, hi = total;
        if (!fits(0, nullptr, nullptr)) return false;  // not even an empty folder fits: the list is full
        if (!fits(total, nullptr, nullptr)) {
            while (lo < hi) {  // largest k that fits (fits(lo) is true)
                size_t mid = lo + (hi - lo + 1) / 2;
                if (fits(mid, nullptr, nullptr)) lo = mid;
                else hi = mid - 1;
            }
            keep = lo;
        }
        if (keep == 0) return false;
        if (!fits(keep, &head, &tail)) return false;
        core::Bookmark wrap;
        wrap.isFolder = true;
        wrap.name = T(L"Imported bookmarks");
        wrap.children = head;
        t.push_back(std::move(wrap));
        return true;
    });
    size_t importedLinks = CountLinksIn(head), restLinks = CountLinksIn(tail);
    if (diag) Wh_Log(L"Import: %u of %u bookmark(s) saved, %u not fitting, %u skipped, from %s: %s", static_cast<unsigned>(importedLinks),
                     static_cast<unsigned>(st.links), static_cast<unsigned>(restLinks), static_cast<unsigned>(st.skipped), path.c_str(),
                     saved ? L"saved" : L"not saved");
    if (!saved) {
        ModalMsgBox(frame, T(L"The bookmarks could not be saved: the list is full. Delete some bookmarks and try again."), T(L"Import bookmarks"), MB_OK | MB_ICONERROR);
        return;
    }
    BroadcastBars(kBarRebuild | kBarStar);
    std::wstring restFile;
    bool restWritten = false;
    if (restLinks > 0) {  // keep what did not fit, ready to import later
        size_t slash = path.find_last_of(L"\\/");
        size_t dot = path.find_last_of(L'.');
        restFile = (dot != std::wstring::npos && (slash == std::wstring::npos || dot > slash)) ? path.substr(0, dot) : path;
        restFile += L"_not-imported.html";
        size_t l = 0;
        restWritten = WriteUtf8File(restFile, BuildExportHtml(tail, l, false));
        if (diag) Wh_Log(L"Import: the rest (%u bookmark(s)) %s %s", static_cast<unsigned>(restLinks), restWritten ? L"was saved to" : L"could not be saved to", restFile.c_str());
    }
    std::wstring msg = std::to_wstring(importedLinks) + T(L" bookmark(s) imported into the folder \"Imported bookmarks\".");
    if (restLinks > 0) {
        msg += T(L"\n\nThe bookmark list is full: ") + std::to_wstring(restLinks) + T(L" bookmark(s) did not fit. ");
        msg += restWritten ? T(L"They were saved in:\n") + restFile + T(L"\n\nFree some space and import that file.")
                           : T(L"They could not be saved to a file either, so they were left out.");
    }
    if (st.skipped) msg += T(L"\n\nSome entries were skipped because they cannot be opened from Explorer (browser pages, scripts...).");
    if (st.truncated) msg += T(L"\n\nThe file has more than 200,000 entries: the rest was ignored.");
    ModalMsgBox(frame, msg.c_str(), T(L"Import bookmarks"), MB_OK | MB_ICONINFORMATION);
}

// "Open all": the queue is worked off one bookmark at a time (a worker thread resolves each one).
static void PumpOpenQueue(BarState* s) {
    while (!s->queueBusy && !s->openQueue.empty() && s->fc && s->hwnd) {
        std::wstring target = s->openQueue.front();
        s->openQueue.erase(s->openQueue.begin());
        bool pending = false;
        if (NavigateToTarget(s->fc->frame, s->hwnd, target, s->queueMode, true, &pending) && pending) s->queueBusy = true;
    }
}

// ===== The mod's own settings window =====
// A standard Windows dialog built in memory (no resources), shown modally over the Explorer window it was opened from.

static void ApplySettingsChange() {
    g_failures = 0;
    g_disabled = false;
    PostRelayoutAll();
    BroadcastBars(kBarTheme | kBarRebuild);
}

namespace setdlg {

// The font of the windows: Segoe UI Variable Text (the Windows 11 font) when installed, Segoe UI otherwise.
static const wchar_t* DialogFace() {
    static std::wstring face;
    if (face.empty()) {
        face = L"Segoe UI";
        if (HDC dc = GetDC(nullptr)) {
            if (FontExists(dc, L"Segoe UI Variable Text")) face = L"Segoe UI Variable Text";
            ReleaseDC(nullptr, dc);
        }
    }
    return face.c_str();
}

constexpr int kLabelBase = 1000;  // a label has the id of its control + this

enum : int {
    IDC_SHOW = 101, IDC_HEIGHT, IDC_HEIGHT_UD, IDC_GAP, IDC_GAP_UD, IDC_THEME, IDC_ACCENT, IDC_LABELS, IDC_DBL, IDC_DRAGDEL,
    IDC_CONFIRM, IDC_LIMIT, IDC_LIMIT_UD, IDC_DIAG, IDC_DEFAULTS, IDC_SHORTCUTS, IDC_STARBTN, IDC_GEARBTN, IDC_USEVARS, IDC_MOVECOLLAPSED, IDC_MOVEREVEAL, IDC_LANG, IDC_TOPBORDER, IDC_BOTTOMBORDER, IDC_TOPBORDER_UD, IDC_BOTTOMBORDER_UD, IDC_DRAGSTYLE,
    IDC_TITLE = 150, IDC_NAV = 151
};

struct DlgBuilder {
    std::vector<BYTE> b;
    size_t countPos = 0;
    WORD count = 0;
    template <class T>
    void Put(T v) {
        const BYTE* p = reinterpret_cast<const BYTE*>(&v);
        b.insert(b.end(), p, p + sizeof(T));
    }
    void Str(const wchar_t* t) {
        do Put<WORD>(static_cast<WORD>(*t));
        while (*t++);
    }
    void Align() {
        while (b.size() % 4) b.push_back(0);
    }
    void Begin(const wchar_t* title, short cx, short cy, DWORD style) {
        Put<DWORD>(style);
        Put<DWORD>(0);
        countPos = b.size();
        Put<WORD>(0);  // item count, filled in by Finish
        Put<short>(0);
        Put<short>(0);
        Put<short>(cx);
        Put<short>(cy);
        Put<WORD>(0);  // no menu
        Put<WORD>(0);  // default dialog class
        Str(title);
        Put<WORD>(9);  // font size (DS_SETFONT)
        Str(DialogFace());
    }
    void Head(DWORD style, DWORD ex, short x, short y, short cx, short cy, int id) {
        Align();
        Put<DWORD>(style | WS_CHILD | WS_VISIBLE);
        Put<DWORD>(ex);
        Put<short>(x);
        Put<short>(y);
        Put<short>(cx);
        Put<short>(cy);
        Put<WORD>(static_cast<WORD>(id));
        ++count;
    }
    void Item(WORD atom, DWORD style, DWORD ex, short x, short y, short cx, short cy, int id, const wchar_t* text) {
        Head(style, ex, x, y, cx, cy, id);
        Put<WORD>(0xFFFF);
        Put<WORD>(atom);
        Str(text);
        Put<WORD>(0);
    }
    void ItemClass(const wchar_t* cls, DWORD style, DWORD ex, short x, short y, short cx, short cy, int id) {
        Head(style, ex, x, y, cx, cy, id);
        Str(cls);
        Str(L"");
        Put<WORD>(0);
    }
    const DLGTEMPLATE* Finish() {
        *reinterpret_cast<WORD*>(&b[countPos]) = count;
        return reinterpret_cast<const DLGTEMPLATE*>(b.data());
    }
};

constexpr WORD kAtomButton = 0x0080, kAtomEdit = 0x0081, kAtomStatic = 0x0082, kAtomCombo = 0x0085;

// Which page (0 Bar, 1 Appearance, 2 Behaviour, 3 Other) each control of the window belongs to, and how many rows a page has.
static std::vector<std::pair<int, int>> g_tabCtl;
static int g_tabRows[4] = {0, 0, 0, 0};
static int g_lastTab = 0;  // the page that was open last time
constexpr int kPageX = 100, kRowsTop = 42, kRowH = 20;  // dialog units

static void BuildTemplate(DlgBuilder& d) {
    g_tabCtl.clear();
    for (int& r : g_tabRows) r = 0;
    d.Begin(T(L"Bookmarks bar - Settings"), 420, 226, DS_MODALFRAME | DS_SETFONT | WS_POPUP | WS_CAPTION | WS_SYSMENU);
    const DWORD tab = WS_TABSTOP;
    int page = 0, row = 0;
    auto rec = [&](int id) { g_tabCtl.push_back({id, page}); };
    auto rowY = [&]() { return kRowsTop + row * kRowH; };
    auto nextRow = [&]() { ++row; g_tabRows[page] = row; };
    auto check = [&](int id, const wchar_t* t) {
        d.Item(kAtomButton, BS_AUTOCHECKBOX | tab, 0, kPageX + 10, static_cast<short>(rowY()), 290, 14, id, t);
        rec(id);
        nextRow();
    };
    auto label = [&](const wchar_t* t, int forId, short w) {
        d.Item(kAtomStatic, SS_LEFT | SS_NOTIFY, 0, kPageX + 10, static_cast<short>(rowY() + 3), w, 10, forId + kLabelBase, t);
        rec(forId + kLabelBase);
    };
    auto number = [&](const wchar_t* t, int editId, int udId) {
        label(t, editId, 224);
        d.Item(kAtomEdit, ES_NUMBER | ES_AUTOHSCROLL | tab, WS_EX_CLIENTEDGE, kPageX + 264, static_cast<short>(rowY() + 1), 36, 12, editId, L"");
        d.ItemClass(L"msctls_updown32", UDS_SETBUDDYINT | UDS_ALIGNRIGHT | UDS_AUTOBUDDY | UDS_ARROWKEYS | UDS_NOTHOUSANDS, 0, 0, 0, 0, 0, udId);
        rec(editId);
        rec(udId);
        nextRow();
    };
    auto combo = [&](const wchar_t* t, int id) {
        label(t, id, 150);
        d.Item(kAtomCombo, CBS_DROPDOWNLIST | WS_VSCROLL | tab, 0, kPageX + 170, static_cast<short>(rowY()), 130, 80, id, L"");
        rec(id);
        nextRow();
    };
    // The navigation pane and the page title come first (tab order), then the pages.
    d.Item(kAtomStatic, SS_NOTIFY | tab, 0, 6, 10, 88, 150, IDC_NAV, L"");
    d.Item(kAtomStatic, SS_LEFT, 0, kPageX, 8, 300, 20, IDC_TITLE, L"");
    page = 0;
    row = 0;
    check(IDC_SHOW, T(L"Show the bookmarks bar"));
    check(IDC_STARBTN, T(L"Show the star button"));
    check(IDC_GEARBTN, T(L"Show the settings button"));
    number(T(L"Bar height"), IDC_HEIGHT, IDC_HEIGHT_UD);
    number(T(L"Top border thickness"), IDC_TOPBORDER, IDC_TOPBORDER_UD);
    number(T(L"Bottom border thickness"), IDC_BOTTOMBORDER, IDC_BOTTOMBORDER_UD);
    number(T(L"Gap correction"), IDC_GAP, IDC_GAP_UD);
    page = 1;
    row = 0;
    combo(T(L"Theme"), IDC_THEME);
    check(IDC_ACCENT, T(L"Use the Windows accent colour"));
    combo(T(L"Icon-only entries on the bar"), IDC_LABELS);
    combo(T(L"Language"), IDC_LANG);
    page = 2;
    row = 0;
    combo(T(L"Open bookmarks with a double click"), IDC_DBL);
    combo(T(L"Alt + drag out of the bar to delete"), IDC_DRAGDEL);
    combo(T(L"Drag preview"), IDC_DRAGSTYLE);
    check(IDC_USEVARS, T(L"Write new addresses with variables"));
    check(IDC_MOVECOLLAPSED, T(L"Collapse folders in \"Move to\""));
    check(IDC_MOVEREVEAL, T(L"Keep the current location open in \"Move to\""));
    check(IDC_CONFIRM, T(L"Ask before adding or opening many items at once"));
    number(T(L"Ask when this many items or more are involved"), IDC_LIMIT, IDC_LIMIT_UD);
    page = 3;
    row = 0;
    check(IDC_SHORTCUTS, T(L"Keyboard shortcuts"));
    check(IDC_DIAG, T(L"Diagnostics"));
    int y = 204;
    d.Item(kAtomButton, BS_PUSHBUTTON | tab, 0, kPageX + 10, static_cast<short>(y), 84, 14, IDC_DEFAULTS, T(L"Defaults"));
    d.Item(kAtomButton, BS_DEFPUSHBUTTON | tab, 0, kPageX + 214, static_cast<short>(y), 40, 14, IDOK, T(L"OK"));
    d.Item(kAtomButton, BS_PUSHBUTTON | tab, 0, kPageX + 258, static_cast<short>(y), 42, 14, IDCANCEL, T(L"Cancel"));
}

struct State {
    bool dark = false;
    HBRUSH bg = nullptr;
    HBRUSH field = nullptr;
    HFONT head = nullptr;  // the large font of the page title
    int tab = 0;           // the page that is showing
};

static std::atomic<HWND> g_dlg{nullptr};  // the open settings window (only one at a time; read from other Explorer threads)
static std::atomic<bool> g_open{false};   // claimed for the whole life of the window: two Explorer windows cannot build it at once

static void SetCheck(HWND h, int id, bool on) { CheckDlgButton(h, id, on ? BST_CHECKED : BST_UNCHECKED); }

static bool GetCheck(HWND h, int id) { return IsDlgButtonChecked(h, id) == BST_CHECKED; }

// "Keep the current location open" only makes sense while the folders start collapsed.
static void UpdateMoveDeps(HWND h) {
    HWND c = GetDlgItem(h, IDC_MOVEREVEAL);
    if (!c) return;
    EnableWindow(c, GetCheck(h, IDC_MOVECOLLAPSED) ? TRUE : FALSE);
    InvalidateRect(c, nullptr, TRUE);
}

static void FillControls(HWND h, const Settings& s) {
    SetCheck(h, IDC_SHOW, s.showBar);
    SendDlgItemMessageW(h, IDC_HEIGHT_UD, UDM_SETPOS32, 0, s.barHeight);
    SendDlgItemMessageW(h, IDC_GAP_UD, UDM_SETPOS32, 0, s.gapFix);
    SendDlgItemMessageW(h, IDC_THEME, CB_SETCURSEL, s.theme == ThemeMode::Light ? 1 : s.theme == ThemeMode::Dark ? 2 : 0, 0);
    SetCheck(h, IDC_ACCENT, s.useAccent);
    SendDlgItemMessageW(h, IDC_LABELS, CB_SETCURSEL, s.hideLabels, 0);
    SendDlgItemMessageW(h, IDC_DBL, CB_SETCURSEL, s.dblClick, 0);
    SendDlgItemMessageW(h, IDC_DRAGDEL, CB_SETCURSEL, s.dragOutDelete, 0);
    SendDlgItemMessageW(h, IDC_DRAGSTYLE, CB_SETCURSEL, s.dragStyle, 0);
    SetCheck(h, IDC_CONFIRM, s.confirmDrop);
    SendDlgItemMessageW(h, IDC_LIMIT_UD, UDM_SETPOS32, 0, s.confirmDropLimit);
    SetCheck(h, IDC_SHORTCUTS, s.shortcuts);
    SetCheck(h, IDC_STARBTN, s.showStar);
    SetCheck(h, IDC_GEARBTN, s.showSettingsButton);
    SendDlgItemMessageW(h, IDC_TOPBORDER_UD, UDM_SETPOS32, 0, s.topBorderW);
    SendDlgItemMessageW(h, IDC_BOTTOMBORDER_UD, UDM_SETPOS32, 0, s.bottomBorderW);
    SetCheck(h, IDC_USEVARS, s.useVariables);
    SetCheck(h, IDC_MOVECOLLAPSED, s.moveCollapsed);
    SetCheck(h, IDC_MOVEREVEAL, s.moveReveal);
    UpdateMoveDeps(h);
    SetCheck(h, IDC_DIAG, s.diagnostics);
    SendDlgItemMessageW(h, IDC_LANG, CB_SETCURSEL, s.language, 0);
}

static int ReadNumber(HWND h, int id, int lo, int hi, int fallback) {
    BOOL ok = FALSE;
    UINT v = GetDlgItemInt(h, id, &ok, FALSE);
    return ok ? std::clamp(static_cast<int>(v), lo, hi) : fallback;
}

static Settings ReadControls(HWND h) {
    Settings cur = GetSettings();
    Settings s;
    s.showBar = GetCheck(h, IDC_SHOW);
    s.barHeight = ReadNumber(h, IDC_HEIGHT, 20, 64, cur.barHeight);
    s.gapFix = ReadNumber(h, IDC_GAP, 0, 6, cur.gapFix);
    int t = static_cast<int>(SendDlgItemMessageW(h, IDC_THEME, CB_GETCURSEL, 0, 0));
    s.theme = t == 1 ? ThemeMode::Light : t == 2 ? ThemeMode::Dark : ThemeMode::Auto;
    s.useAccent = GetCheck(h, IDC_ACCENT);
    s.hideLabels = std::clamp(static_cast<int>(SendDlgItemMessageW(h, IDC_LABELS, CB_GETCURSEL, 0, 0)), 0, 3);
    s.dblClick = std::clamp(static_cast<int>(SendDlgItemMessageW(h, IDC_DBL, CB_GETCURSEL, 0, 0)), 0, 2);
    s.dragOutDelete = std::clamp(static_cast<int>(SendDlgItemMessageW(h, IDC_DRAGDEL, CB_GETCURSEL, 0, 0)), 0, 3);
    s.dragStyle = std::clamp(static_cast<int>(SendDlgItemMessageW(h, IDC_DRAGSTYLE, CB_GETCURSEL, 0, 0)), 0, 1);
    s.confirmDrop = GetCheck(h, IDC_CONFIRM);
    s.confirmDropLimit = ReadNumber(h, IDC_LIMIT, 1, 500, cur.confirmDropLimit);
    s.shortcuts = GetCheck(h, IDC_SHORTCUTS);
    s.showStar = GetCheck(h, IDC_STARBTN);
    s.showSettingsButton = GetCheck(h, IDC_GEARBTN);
    s.topBorderW = ReadNumber(h, IDC_TOPBORDER, 0, 4, cur.topBorderW);
    s.bottomBorderW = ReadNumber(h, IDC_BOTTOMBORDER, 0, 4, cur.bottomBorderW);
    s.btnSides = cur.btnSides;  // changed by dragging the buttons on the bar
    s.btnRanks = cur.btnRanks;
    s.useVariables = GetCheck(h, IDC_USEVARS);
    s.moveCollapsed = GetCheck(h, IDC_MOVECOLLAPSED);
    s.moveReveal = GetCheck(h, IDC_MOVEREVEAL);
    s.diagnostics = GetCheck(h, IDC_DIAG);
    s.language = std::clamp(static_cast<int>(SendDlgItemMessageW(h, IDC_LANG, CB_GETCURSEL, 0, 0)), 0, 10);
    return s;
}

static void SaveFromControls(HWND h) {
    Settings s = ReadControls(h);
    SaveSettings(s);
    LoadSettings();
    ApplySettingsChange();
}

static BOOL CALLBACK DarkenChild(HWND c, LPARAM lp) {
    using SetWindowThemeFn = HRESULT(WINAPI*)(HWND, LPCWSTR, LPCWSTR);
    SetWindowThemeFn fn = reinterpret_cast<SetWindowThemeFn>(lp);
    wchar_t cls[32] = L"";
    GetClassNameW(c, cls, ARRAYSIZE(cls));
    if (_wcsicmp(cls, L"Button") == 0) {
        fn(c, L"DarkMode_Explorer", nullptr);  // Windows 11 look, check boxes included
    } else if (_wcsicmp(cls, L"ComboBox") == 0) {
        fn(c, L"DarkMode_CFD", nullptr);
    } else {
        fn(c, L"DarkMode_Explorer", nullptr);
    }
    return TRUE;
}

static void MakeDark(HWND h) {
    using DwmSetFn = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
    if (HMODULE dwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        if (DwmSetFn f = reinterpret_cast<DwmSetFn>(GetProcAddress(dwm, "DwmSetWindowAttribute"))) {
            BOOL on = TRUE;
            f(h, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &on, sizeof(on));
        }
    }
    if (HMODULE ux = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        auto f = GetProcAddress(ux, "SetWindowTheme");
        if (f) EnumChildWindows(h, DarkenChild, reinterpret_cast<LPARAM>(f));
    }
}

// Windows 11 look of a window: rounded corners and a title bar in the colours of the window itself (the attributes are
// ignored by Windows versions that do not know them).
static void StyleDialog(HWND h, bool dark) {
    using DwmSetFn = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
    HMODULE dwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    DwmSetFn f = dwm ? reinterpret_cast<DwmSetFn>(GetProcAddress(dwm, "DwmSetWindowAttribute")) : nullptr;
    if (!f) return;
    int corner = 2;  // DWMWCP_ROUND
    f(h, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &corner, sizeof(corner));
    COLORREF cap = dark ? RGB(32, 32, 32) : GetSysColor(COLOR_3DFACE);
    COLORREF txt = dark ? RGB(240, 240, 240) : RGB(0, 0, 0);
    f(h, 35 /* DWMWA_CAPTION_COLOR */, &cap, sizeof(cap));
    f(h, 36 /* DWMWA_TEXT_COLOR */, &txt, sizeof(txt));
}

// ---- Windows 11 style push buttons. They are drawn by the mod (owner draw); if one cannot be drawn it is given back to Windows.
constexpr wchar_t kPropDark[] = L"EbbDark", kPropHover[] = L"EbbHover", kPropStyle[] = L"EbbStyle";

static void RevertButton(HWND b) {  // the native push button again
    HANDLE orig = GetPropW(b, kPropStyle);
    if (!orig) return;
    LONG_PTR st = GetWindowLongPtrW(b, GWL_STYLE);
    DWORD type = static_cast<DWORD>(reinterpret_cast<UINT_PTR>(orig)) - 1;
    RemovePropW(b, kPropStyle);
    SendMessageW(b, BM_SETSTYLE, static_cast<WPARAM>((st & 0xFFFF & ~BS_TYPEMASK) | type), TRUE);
    InvalidateRect(b, nullptr, TRUE);
}

static LRESULT CALLBACK BtnHoverProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR) {
    switch (msg) {
        case WM_MOUSEMOVE:
            if (!GetPropW(h, kPropHover)) {
                SetPropW(h, kPropHover, reinterpret_cast<HANDLE>(1));
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, h, 0};
                TrackMouseEvent(&tme);
                InvalidateRect(h, nullptr, FALSE);
            }
            break;
        case WM_MOUSELEAVE:
            RemovePropW(h, kPropHover);
            InvalidateRect(h, nullptr, FALSE);
            break;
        case WM_NCDESTROY:
            RemovePropW(h, kPropHover);
            RemovePropW(h, kPropStyle);
            RemoveWindowSubclass(h, BtnHoverProc, id);
            break;
    }
    return DefSubclassProc(h, msg, wp, lp);
}

static BOOL CALLBACK ModernizeButton(HWND c, LPARAM) {
    wchar_t cls[16] = L"";
    GetClassNameW(c, cls, ARRAYSIZE(cls));
    if (_wcsicmp(cls, L"Button") != 0) return TRUE;
    LONG_PTR st = GetWindowLongPtrW(c, GWL_STYLE);
    DWORD type = static_cast<DWORD>(st) & BS_TYPEMASK;
    if (type != BS_PUSHBUTTON && type != BS_DEFPUSHBUTTON) return TRUE;
    SetPropW(c, kPropStyle, reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(type) + 1));
    if (!SetWindowSubclass(c, BtnHoverProc, 77, 0)) {
        RemovePropW(c, kPropStyle);
        return TRUE;
    }
    SendMessageW(c, BM_SETSTYLE, static_cast<WPARAM>((st & 0xFFFF & ~BS_TYPEMASK) | BS_OWNERDRAW), TRUE);
    return TRUE;
}

// How much of the pixel (x, y) lies inside a rounded rectangle centred at (cx, cy), 0 to 1 (about one pixel of soft edge).
static double RoundedCover(double px, double py, double cx, double cy, double halfW, double halfH, double r) {
    r = std::max(0.0, std::min(r, std::min(halfW, halfH)));
    double qx = std::fabs(px - cx) - (halfW - r), qy = std::fabs(py - cy) - (halfH - r);
    double d = std::sqrt(std::max(qx, 0.0) * std::max(qx, 0.0) + std::max(qy, 0.0) * std::max(qy, 0.0)) + std::min(std::max(qx, qy), 0.0) - r;
    return std::clamp(0.5 - d, 0.0, 1.0);
}

static COLORREF MixColor(COLORREF a, COLORREF b, double t) {
    auto m = [&](int x, int y) { return static_cast<int>(x + (y - x) * t + 0.5); };
    return RGB(m(GetRValue(a), GetRValue(b)), m(GetGValue(a), GetGValue(b)), m(GetBValue(a), GetBValue(b)));
}

// Windows 11 accent for filled buttons (AccentFillColorDefault): a light shade on dark windows, a dark one on light windows.
static COLORREF ButtonAccent(bool dark) {
    BYTE pal[32] = {};
    DWORD psize = sizeof(pal);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent", L"AccentPalette", RRF_RT_REG_BINARY,
                     nullptr, pal, &psize) == ERROR_SUCCESS && psize >= 28) {
        const BYTE* c = pal + (dark ? 1 : 4) * 4;
        return RGB(c[0], c[1], c[2]);
    }
    return dark ? RGB(96, 205, 255) : RGB(0, 103, 192);
}

// Draws one button; false when it cannot (the caller then gives the button back to Windows).
static COLORREF CtlBg(HWND h, bool dark);

static bool DrawModernButton(const DRAWITEMSTRUCT& di, bool dark) {
    int w = di.rcItem.right - di.rcItem.left, h = di.rcItem.bottom - di.rcItem.top;
    if (w < 4 || h < 4 || !di.hDC) return false;
    bool disabled = (di.itemState & ODS_DISABLED) != 0, pressed = (di.itemState & ODS_SELECTED) != 0;
    bool hot = GetPropW(di.hwndItem, kPropHover) != nullptr && !disabled;
    bool focus = (di.itemState & ODS_FOCUS) != 0 && !(di.itemState & ODS_NOFOCUSRECT);
    bool accent = di.CtlID == IDOK;
    COLORREF win = CtlBg(di.hwndItem, dark);  // the page, or the card the button sits in
    COLORREF fill, border, text;
    if (accent && !disabled) {
        COLORREF a = ButtonAccent(dark);
        fill = pressed ? MixColor(a, win, 0.30) : hot ? MixColor(a, win, 0.10) : a;
        border = fill;
        text = dark ? RGB(0, 0, 0) : RGB(255, 255, 255);
        if (pressed) text = dark ? RGB(40, 40, 40) : RGB(220, 220, 220);
    } else if (dark) {
        fill = disabled ? RGB(40, 40, 40) : pressed ? RGB(39, 39, 39) : hot ? RGB(52, 52, 52) : RGB(45, 45, 45);
        border = RGB(62, 62, 62);
        text = disabled ? RGB(120, 120, 120) : pressed ? RGB(190, 190, 190) : RGB(240, 240, 240);
    } else {
        fill = disabled ? RGB(245, 245, 245) : pressed ? RGB(245, 245, 245) : hot ? RGB(246, 246, 246) : RGB(253, 253, 253);
        border = RGB(224, 224, 224);
        text = disabled ? RGB(160, 160, 160) : pressed ? RGB(96, 96, 96) : RGB(27, 27, 27);
    }
    int dpi = GetDeviceCaps(di.hDC, LOGPIXELSX);
    double r = 4.0 * dpi / 96.0, bw = std::max(1.0, std::floor(dpi / 96.0 + 0.5));
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC mdc = CreateCompatibleDC(di.hDC);
    HBITMAP dib = mdc ? CreateDIBSection(di.hDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        if (mdc) DeleteDC(mdc);
        return false;
    }
    HGDIOBJ old = SelectObject(mdc, dib);
    uint32_t* px = static_cast<uint32_t*>(bits);
    double cx = w / 2.0, cy = h / 2.0;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            double X = x + 0.5, Y = y + 0.5;
            double covO = RoundedCover(X, Y, cx, cy, cx, cy, r);
            double covI = RoundedCover(X, Y, cx, cy, cx - bw, cy - bw, r - bw);
            COLORREF c = MixColor(MixColor(win, border, covO), fill, covI);
            if (focus) {
                double covR = RoundedCover(X, Y, cx, cy, cx - 2 * bw, cy - 2 * bw, r - 2 * bw);
                c = MixColor(c, dark ? RGB(255, 255, 255) : RGB(0, 0, 0), std::max(0.0, covO - covR));
            }
            px[static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)] =
                (static_cast<uint32_t>(GetRValue(c)) << 16) | (static_cast<uint32_t>(GetGValue(c)) << 8) | GetBValue(c);
        }
    GdiFlush();
    BitBlt(di.hDC, di.rcItem.left, di.rcItem.top, w, h, mdc, 0, 0, SRCCOPY);
    SelectObject(mdc, old);
    DeleteObject(dib);
    DeleteDC(mdc);
    wchar_t label[128] = L"";
    GetWindowTextW(di.hwndItem, label, ARRAYSIZE(label));
    HGDIOBJ of = SelectObject(di.hDC, reinterpret_cast<HFONT>(SendMessageW(di.hwndItem, WM_GETFONT, 0, 0)));
    SetBkMode(di.hDC, TRANSPARENT);
    SetTextColor(di.hDC, text);
    RECT tr = di.rcItem;
    DrawTextW(di.hDC, label, -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_HIDEPREFIX);
    SelectObject(di.hDC, of);
    return true;
}

constexpr wchar_t kPropFail[] = L"EbbFail", kPropCue[] = L"EbbCue";

static COLORREF WindowColor(bool dark) { return dark ? RGB(32, 32, 32) : GetSysColor(COLOR_3DFACE); }

// The settings window is drawn as WinUI 3 settings pages are: the sections are rounded cards on the page background.
static std::mutex g_cardsMu;  // the settings window and the manager can live on different Explorer threads
static std::map<HWND, std::vector<RECT>> g_cards;  // the cards of each window (settings, bookmark manager), in its client coordinates; guarded by g_cardsMu
static void SetCards(HWND h, std::vector<RECT> v) { std::lock_guard<std::mutex> l(g_cardsMu); g_cards[h] = std::move(v); }
static void EraseCards(HWND h) { std::lock_guard<std::mutex> l(g_cardsMu); g_cards.erase(h); }
static bool GetCards(HWND h, std::vector<RECT>& out) {
    std::lock_guard<std::mutex> l(g_cardsMu);
    auto it = g_cards.find(h);
    if (it == g_cards.end()) return false;
    out = it->second;
    return true;
}
static COLORREF CardColor(bool dark) { return dark ? RGB(43, 43, 43) : RGB(251, 251, 251); }
static COLORREF CardBorder(bool dark) { return dark ? RGB(29, 29, 29) : RGB(229, 229, 229); }
static bool InCard(HWND h) {
    HWND root = GetAncestor(h, GA_ROOT);
    std::vector<RECT> cards;
    if (!root || !GetCards(root, cards)) return false;
    RECT r{};
    if (!GetWindowRect(h, &r)) return false;
    POINT c{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
    ScreenToClient(root, &c);
    for (const RECT& k : cards)
        if (PtInRect(&k, c)) return true;
    return false;
}

// Page background and rounded cards of a window (WM_ERASEBKGND).
static void PaintPage(HWND h, HDC dc, bool dark) {
    RECT cr{};
    GetClientRect(h, &cr);
    HBRUSH page = CreateSolidBrush(WindowColor(dark));
    FillRect(dc, &cr, page);
    DeleteObject(page);
    std::vector<RECT> cards;
    if (!GetCards(h, cards)) return;
    int dpi = static_cast<int>(GetDpiForWindow(h));
    if (dpi <= 0) dpi = 96;
    HBRUSH cardBrush = CreateSolidBrush(CardColor(dark));
    HPEN pen = CreatePen(PS_SOLID, std::max(1, MulDiv(1, dpi, 96)), CardBorder(dark));
    HGDIOBJ ob = SelectObject(dc, cardBrush), op = SelectObject(dc, pen);
    int rad = MulDiv(8, dpi, 96);
    for (const RECT& k : cards) RoundRect(dc, k.left, k.top, k.right, k.bottom, rad, rad);
    SelectObject(dc, op);
    SelectObject(dc, ob);
    DeleteObject(pen);
    DeleteObject(cardBrush);
}
// Colour behind a control: the card's when it sits in one, the window's otherwise.
static COLORREF CtlBg(HWND h, bool dark) { return InCard(h) ? CardColor(dark) : WindowColor(dark); }

// Distance from the point to the segment, for drawing a check mark or a chevron with soft edges.
static double SegDist(double px, double py, double ax, double ay, double bx, double by) {
    double dx = bx - ax, dy = by - ay, l2 = dx * dx + dy * dy;
    double u = l2 > 0 ? std::clamp(((px - ax) * dx + (py - ay) * dy) / l2, 0.0, 1.0) : 0.0;
    double qx = ax + u * dx - px, qy = ay + u * dy - py;
    return std::sqrt(qx * qx + qy * qy);
}

static bool MakeDib(HDC like, int w, int h, HDC& mdc, HBITMAP& dib, uint32_t*& px) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    mdc = CreateCompatibleDC(like);
    dib = mdc ? CreateDIBSection(like, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    px = static_cast<uint32_t*>(bits);
    if (mdc && dib && px) return true;
    if (dib) DeleteObject(dib);
    if (mdc) DeleteDC(mdc);
    mdc = nullptr;
    dib = nullptr;
    return false;
}

static uint32_t PackColor(COLORREF c) {
    return (static_cast<uint32_t>(GetRValue(c)) << 16) | (static_cast<uint32_t>(GetGValue(c)) << 8) | GetBValue(c);
}

// A check box inside a card: the label on the left, "On" / "Off" and the switch on the right (WinUI ToggleSwitch).
static bool PaintToggle(HWND h, HDC dc, bool dark) {
    RECT rc{};
    GetClientRect(h, &rc);
    int dpi = GetDeviceCaps(dc, LOGPIXELSX);
    double sc = dpi / 96.0;
    int tw = static_cast<int>(40 * sc + 0.5), th = std::min(static_cast<int>(20 * sc + 0.5), static_cast<int>(rc.bottom)), bwi = std::max(1, static_cast<int>(sc + 0.5));
    if (rc.right < tw + static_cast<int>(60 * sc) || th < 8) return false;
    bool disabled = !IsWindowEnabled(h), on = SendMessageW(h, BM_GETCHECK, 0, 0) == BST_CHECKED;
    bool pressed = (SendMessageW(h, BM_GETSTATE, 0, 0) & BST_PUSHED) != 0, hot = GetPropW(h, kPropHover) != nullptr && !disabled;
    COLORREF win = CardColor(dark), accent = ButtonAccent(dark), track, border, knob;
    if (on) {
        track = disabled ? (dark ? RGB(90, 90, 90) : RGB(190, 190, 190)) : pressed ? MixColor(accent, win, 0.30) : hot ? MixColor(accent, win, 0.10) : accent;
        border = track;
        knob = disabled ? (dark ? RGB(40, 40, 40) : RGB(250, 250, 250)) : (dark ? RGB(0, 0, 0) : RGB(255, 255, 255));
    } else {
        track = pressed ? (dark ? RGB(36, 36, 36) : RGB(236, 236, 236)) : hot ? (dark ? RGB(52, 52, 52) : RGB(242, 242, 242)) : win;
        border = disabled ? (dark ? RGB(80, 80, 80) : RGB(190, 190, 190)) : (dark ? RGB(160, 160, 160) : RGB(110, 110, 110));
        knob = border;
    }
    HDC mdc;
    HBITMAP dib;
    uint32_t* px;
    if (!MakeDib(dc, tw, th, mdc, dib, px)) return false;
    double cx = tw / 2.0, cy = th / 2.0, r = th / 2.0;
    double kd = (on ? 14.0 : pressed ? 16.0 : hot ? 14.0 : 12.0) * (th / 20.0), kx = on ? tw - th / 2.0 : th / 2.0;
    for (int y = 0; y < th; ++y)
        for (int x = 0; x < tw; ++x) {
            double X = x + 0.5, Y = y + 0.5;
            COLORREF col = MixColor(MixColor(win, border, RoundedCover(X, Y, cx, cy, cx, cy, r)), track, RoundedCover(X, Y, cx, cy, cx - bwi, cy - bwi, r - bwi));
            col = MixColor(col, knob, RoundedCover(X, Y, kx, cy, kd / 2, kd / 2, kd / 2));
            px[static_cast<size_t>(y) * static_cast<size_t>(tw) + static_cast<size_t>(x)] = PackColor(col);
        }
    GdiFlush();
    HBRUSH bg = CreateSolidBrush(win);
    FillRect(dc, &rc, bg);
    DeleteObject(bg);
    int sx = rc.right - tw - static_cast<int>(4 * sc), sy = (rc.bottom - th) / 2;
    HGDIOBJ old = SelectObject(mdc, dib);
    BitBlt(dc, sx, sy, tw, th, mdc, 0, 0, SRCCOPY);
    SelectObject(mdc, old);
    DeleteObject(dib);
    DeleteDC(mdc);
    COLORREF ink = disabled ? (dark ? RGB(120, 120, 120) : RGB(160, 160, 160)) : (dark ? RGB(240, 240, 240) : RGB(27, 27, 27));
    HGDIOBJ of = SelectObject(dc, reinterpret_cast<HFONT>(SendMessageW(h, WM_GETFONT, 0, 0)));
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, ink);
    wchar_t label[256] = L"";
    GetWindowTextW(h, label, ARRAYSIZE(label));
    RECT tr{0, 0, std::max<LONG>(0, sx - static_cast<int>(8 * sc)), rc.bottom};  // the label has all the room left of the switch
    DrawTextW(dc, label, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_HIDEPREFIX | DT_END_ELLIPSIS);
    if (GetFocus() == h && !(SendMessageW(h, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS)) {
        RECT fr{sx - 3, sy - 3, sx + tw + 3, sy + th + 3};
        DrawFocusRect(dc, &fr);
    }
    SelectObject(dc, of);
    return true;
}

static bool PaintCheck(HWND h, HDC dc, bool dark) {
    if (InCard(h)) return PaintToggle(h, dc, dark);
    RECT rc{};
    GetClientRect(h, &rc);
    int dpi = GetDeviceCaps(dc, LOGPIXELSX);
    double sc = dpi / 96.0;
    int bs = static_cast<int>(16 * sc + 0.5), bw = std::max(1, static_cast<int>(sc + 0.5));
    if (rc.right < bs || rc.bottom < bs) return false;
    bool disabled = !IsWindowEnabled(h), checked = SendMessageW(h, BM_GETCHECK, 0, 0) == BST_CHECKED;
    bool pressed = (SendMessageW(h, BM_GETSTATE, 0, 0) & BST_PUSHED) != 0, hot = GetPropW(h, kPropHover) != nullptr && !disabled;
    COLORREF win = CtlBg(h, dark), accent = ButtonAccent(dark), fill, border, mark;
    if (checked) {
        fill = disabled ? (dark ? RGB(90, 90, 90) : RGB(190, 190, 190)) : pressed ? MixColor(accent, win, 0.30) : hot ? MixColor(accent, win, 0.10) : accent;
        border = fill;
        mark = disabled ? (dark ? RGB(40, 40, 40) : RGB(250, 250, 250)) : (dark ? RGB(0, 0, 0) : RGB(255, 255, 255));
    } else {
        fill = dark ? (pressed ? RGB(38, 38, 38) : hot ? RGB(58, 58, 58) : RGB(45, 45, 45)) : (pressed ? RGB(236, 236, 236) : hot ? RGB(243, 243, 243) : RGB(251, 251, 251));
        border = disabled ? (dark ? RGB(80, 80, 80) : RGB(190, 190, 190)) : (dark ? RGB(160, 160, 160) : RGB(110, 110, 110));
        mark = fill;
    }
    HDC mdc;
    HBITMAP dib;
    uint32_t* px;
    if (!MakeDib(dc, bs, bs, mdc, dib, px)) return false;
    double c = bs / 2.0, r = 3.5 * sc, hw = std::max(0.9, bs * 0.065);
    for (int y = 0; y < bs; ++y)
        for (int x = 0; x < bs; ++x) {
            double X = x + 0.5, Y = y + 0.5;
            COLORREF col = MixColor(MixColor(win, border, RoundedCover(X, Y, c, c, c, c, r)), fill, RoundedCover(X, Y, c, c, c - bw, c - bw, r - bw));
            if (checked) {
                double d = std::min(SegDist(X, Y, bs * 0.27, bs * 0.52, bs * 0.42, bs * 0.68), SegDist(X, Y, bs * 0.42, bs * 0.68, bs * 0.74, bs * 0.33));
                col = MixColor(col, mark, std::clamp(hw + 0.5 - d, 0.0, 1.0));
            }
            px[static_cast<size_t>(y) * static_cast<size_t>(bs) + static_cast<size_t>(x)] = PackColor(col);
        }
    GdiFlush();
    HBRUSH bg = CreateSolidBrush(win);
    FillRect(dc, &rc, bg);
    DeleteObject(bg);
    int top = (rc.bottom - bs) / 2;
    HGDIOBJ old = SelectObject(mdc, dib);
    BitBlt(dc, 0, top, bs, bs, mdc, 0, 0, SRCCOPY);
    SelectObject(mdc, old);
    DeleteObject(dib);
    DeleteDC(mdc);
    wchar_t label[256] = L"";
    GetWindowTextW(h, label, ARRAYSIZE(label));
    HGDIOBJ of = SelectObject(dc, reinterpret_cast<HFONT>(SendMessageW(h, WM_GETFONT, 0, 0)));
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, disabled ? (dark ? RGB(120, 120, 120) : RGB(160, 160, 160)) : (dark ? RGB(240, 240, 240) : RGB(27, 27, 27)));
    RECT tr{bs + static_cast<int>(8 * sc), 0, rc.right, rc.bottom};
    DrawTextW(dc, label, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_HIDEPREFIX | DT_END_ELLIPSIS);
    if (GetFocus() == h && !(SendMessageW(h, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS)) {
        RECT fr = tr;
        DrawTextW(dc, label, -1, &fr, DT_LEFT | DT_SINGLELINE | DT_HIDEPREFIX | DT_CALCRECT);
        fr.top = std::max<LONG>(0, (rc.bottom - (fr.bottom - fr.top)) / 2 - 1);
        fr.bottom = std::min<LONG>(rc.bottom, fr.top + (fr.bottom - fr.top) + 2);
        fr.left -= 2;
        fr.right = std::min<LONG>(rc.right, fr.right + 2);
        DrawFocusRect(dc, &fr);
    }
    SelectObject(dc, of);
    return true;
}

static bool PaintCombo(HWND h, HDC dc, bool dark) {
    RECT rc{};
    GetClientRect(h, &rc);
    int w = rc.right, hh = rc.bottom;
    if (w < 20 || hh < 8) return false;
    int dpi = GetDeviceCaps(dc, LOGPIXELSX);
    double sc = dpi / 96.0, bw = std::max(1.0, std::floor(sc + 0.5)), r = 4.0 * sc;
    bool disabled = !IsWindowEnabled(h), dropped = SendMessageW(h, CB_GETDROPPEDSTATE, 0, 0) != 0, focus = GetFocus() == h;
    bool hot = GetPropW(h, kPropHover) != nullptr && !disabled;
    COLORREF win = CtlBg(h, dark), fill, border, text;
    if (dark) {
        fill = disabled ? RGB(40, 40, 40) : dropped ? RGB(39, 39, 39) : hot ? RGB(52, 52, 52) : RGB(45, 45, 45);
        border = RGB(62, 62, 62);
        text = disabled ? RGB(120, 120, 120) : RGB(240, 240, 240);
    } else {
        fill = disabled ? RGB(245, 245, 245) : dropped ? RGB(245, 245, 245) : hot ? RGB(246, 246, 246) : RGB(253, 253, 253);
        border = RGB(224, 224, 224);
        text = disabled ? RGB(160, 160, 160) : RGB(27, 27, 27);
    }
    if (focus && !disabled) border = ButtonAccent(dark);
    HDC mdc;
    HBITMAP dib;
    uint32_t* px;
    if (!MakeDib(dc, w, hh, mdc, dib, px)) return false;
    double cx = w / 2.0, cy = hh / 2.0, ax = w - 16 * sc, ay = hh / 2.0, s4 = 4 * sc, hw = std::max(0.9, sc * 0.9);
    for (int y = 0; y < hh; ++y)
        for (int x = 0; x < w; ++x) {
            double X = x + 0.5, Y = y + 0.5;
            COLORREF col = MixColor(MixColor(win, border, RoundedCover(X, Y, cx, cy, cx, cy, r)), fill, RoundedCover(X, Y, cx, cy, cx - bw, cy - bw, r - bw));
            double d = std::min(SegDist(X, Y, ax - s4, ay - s4 / 2, ax, ay + s4 / 2), SegDist(X, Y, ax, ay + s4 / 2, ax + s4, ay - s4 / 2));
            col = MixColor(col, text, std::clamp(hw + 0.5 - d, 0.0, 1.0));
            px[static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)] = PackColor(col);
        }
    GdiFlush();
    HGDIOBJ old = SelectObject(mdc, dib);
    BitBlt(dc, 0, 0, w, hh, mdc, 0, 0, SRCCOPY);
    SelectObject(mdc, old);
    DeleteObject(dib);
    DeleteDC(mdc);
    wchar_t label[256] = L"";
    LRESULT sel = SendMessageW(h, CB_GETCURSEL, 0, 0);
    if (sel >= 0 && SendMessageW(h, CB_GETLBTEXTLEN, static_cast<WPARAM>(sel), 0) < static_cast<LRESULT>(ARRAYSIZE(label)))
        SendMessageW(h, CB_GETLBTEXT, static_cast<WPARAM>(sel), reinterpret_cast<LPARAM>(label));
    HGDIOBJ of = SelectObject(dc, reinterpret_cast<HFONT>(SendMessageW(h, WM_GETFONT, 0, 0)));
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, text);
    RECT tr{static_cast<int>(10 * sc), 0, static_cast<int>(w - 28 * sc), hh};
    DrawTextW(dc, label, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(dc, of);
    return true;
}

// The frame of a text box (the part Windows draws around the client area): rounded, with a line in the accent colour under
// the box while it has the keyboard focus.
static bool PaintEditFrame(HWND h, bool dark) {
    RECT wr{}, cr{};
    if (!GetWindowRect(h, &wr) || !GetClientRect(h, &cr)) return false;
    int w = wr.right - wr.left, hh = wr.bottom - wr.top;
    POINT o{0, 0};
    ClientToScreen(h, &o);
    int cl = o.x - wr.left, ct = o.y - wr.top;
    if (w < 8 || hh < 8) return false;
    HDC dc = GetWindowDC(h);
    if (!dc) return false;
    HDC mdc;
    HBITMAP dib;
    uint32_t* px;
    if (!MakeDib(dc, w, hh, mdc, dib, px)) {
        ReleaseDC(h, dc);
        return false;
    }
    int dpi = GetDeviceCaps(dc, LOGPIXELSX);
    double sc = dpi / 96.0, bw = std::max(1.0, std::floor(sc + 0.5)), r = 3.0 * sc;
    bool focus = GetFocus() == h, disabled = !IsWindowEnabled(h);
    COLORREF win = CtlBg(h, dark), fill = dark ? RGB(45, 45, 45) : RGB(255, 255, 255);
    COLORREF border = dark ? RGB(70, 70, 70) : RGB(214, 214, 214), accent = ButtonAccent(dark);
    if (disabled) fill = dark ? RGB(40, 40, 40) : RGB(245, 245, 245);
    double cx = w / 2.0, cy = hh / 2.0;
    for (int y = 0; y < hh; ++y)
        for (int x = 0; x < w; ++x) {
            double X = x + 0.5, Y = y + 0.5;
            double covO = RoundedCover(X, Y, cx, cy, cx, cy, r);
            COLORREF col = MixColor(MixColor(win, border, covO), fill, RoundedCover(X, Y, cx, cy, cx - bw, cy - bw, r - bw));
            if (focus && !disabled && Y > hh - 2 * bw - 1) col = MixColor(col, accent, covO);
            px[static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)] = PackColor(col);
        }
    GdiFlush();
    HGDIOBJ old = SelectObject(mdc, dib);
    SaveDC(dc);
    ExcludeClipRect(dc, cl, ct, cl + cr.right, ct + cr.bottom);
    BitBlt(dc, 0, 0, w, hh, mdc, 0, 0, SRCCOPY);
    RestoreDC(dc, -1);
    SelectObject(mdc, old);
    DeleteObject(dib);
    DeleteDC(mdc);
    ReleaseDC(h, dc);
    return true;
}

// The up / down buttons next to a number box: one rounded block with two chevrons; the half under the pointer is lit.
static bool PaintSpin(HWND h, HDC dc, bool dark) {
    RECT rc{};
    GetClientRect(h, &rc);
    int w = rc.right, hh = rc.bottom;
    if (w < 8 || hh < 8) return false;
    int dpi = GetDeviceCaps(dc, LOGPIXELSX);
    double sc = dpi / 96.0, bw = std::max(1.0, std::floor(sc + 0.5)), r = 3.0 * sc;
    bool disabled = !IsWindowEnabled(h);
    INT_PTR half = reinterpret_cast<INT_PTR>(GetPropW(h, kPropHover));
    bool down = half && (GetKeyState(VK_LBUTTON) & 0x8000);
    COLORREF win = CtlBg(h, dark), fill = dark ? RGB(45, 45, 45) : RGB(255, 255, 255), border = dark ? RGB(70, 70, 70) : RGB(214, 214, 214);
    COLORREF lit = dark ? (down ? RGB(36, 36, 36) : RGB(66, 66, 66)) : (down ? RGB(226, 226, 226) : RGB(238, 238, 238));
    COLORREF glyph = disabled ? (dark ? RGB(110, 110, 110) : RGB(170, 170, 170)) : (dark ? RGB(230, 230, 230) : RGB(40, 40, 40));
    HDC mdc;
    HBITMAP dib;
    uint32_t* px;
    if (!MakeDib(dc, w, hh, mdc, dib, px)) return false;
    double cx = w / 2.0, cy = hh / 2.0, up = hh / 4.0, dn = hh * 3 / 4.0, a = 2.6 * sc, b = 1.4 * sc, gw = std::max(0.8, sc * 0.8);
    for (int y = 0; y < hh; ++y)
        for (int x = 0; x < w; ++x) {
            double X = x + 0.5, Y = y + 0.5;
            COLORREF inner = fill;
            if (half == 1 && Y < cy && !disabled) inner = lit;
            if (half == 2 && Y >= cy && !disabled) inner = lit;
            COLORREF col = MixColor(MixColor(win, border, RoundedCover(X, Y, cx, cy, cx, cy, r)), inner, RoundedCover(X, Y, cx, cy, cx - bw, cy - bw, r - bw));
            double d = std::min(std::min(SegDist(X, Y, cx - a, up + b / 2, cx, up - b), SegDist(X, Y, cx, up - b, cx + a, up + b / 2)),
                                std::min(SegDist(X, Y, cx - a, dn - b / 2, cx, dn + b), SegDist(X, Y, cx, dn + b, cx + a, dn - b / 2)));
            col = MixColor(col, glyph, std::clamp(gw + 0.5 - d, 0.0, 1.0));
            px[static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)] = PackColor(col);
        }
    GdiFlush();
    HGDIOBJ old = SelectObject(mdc, dib);
    BitBlt(dc, 0, 0, w, hh, mdc, 0, 0, SRCCOPY);
    SelectObject(mdc, old);
    DeleteObject(dib);
    DeleteDC(mdc);
    return true;
}

static void ControlFailed(HWND h) {
    SetPropW(h, kPropFail, reinterpret_cast<HANDLE>(1));
    RedrawWindow(h, nullptr, nullptr, RDW_FRAME | RDW_INVALIDATE | RDW_ERASE);
}

// Check boxes (kind 1), drop-down lists (kind 2), text boxes (kind 3) and spin buttons (kind 4). They keep every native behaviour; only their
// painting is replaced, and a control that fails to paint is painted by Windows again.
static LRESULT CALLBACK ModernCtlProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR kind) {
    bool failed = GetPropW(h, kPropFail) != nullptr;
    bool dark = GetPropW(GetParent(h), kPropDark) == reinterpret_cast<HANDLE>(2);
    switch (msg) {
        case WM_MOUSEMOVE:
            if (kind == 4) {  // spin buttons: which half is under the pointer
                RECT cr{};
                GetClientRect(h, &cr);
                INT_PTR half = GET_Y_LPARAM(lp) < cr.bottom / 2 ? 1 : 2;
                if (reinterpret_cast<INT_PTR>(GetPropW(h, kPropHover)) != half) {
                    SetPropW(h, kPropHover, reinterpret_cast<HANDLE>(half));
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, h, 0};
                    TrackMouseEvent(&tme);
                    InvalidateRect(h, nullptr, FALSE);
                }
            } else if (kind != 3 && !GetPropW(h, kPropHover)) {
                SetPropW(h, kPropHover, reinterpret_cast<HANDLE>(1));
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, h, 0};
                TrackMouseEvent(&tme);
                InvalidateRect(h, nullptr, FALSE);
            }
            break;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
            if (kind == 4) {
                LRESULT r = DefSubclassProc(h, msg, wp, lp);
                InvalidateRect(h, nullptr, FALSE);
                return r;
            }
            break;
        case WM_MOUSELEAVE:
            RemovePropW(h, kPropHover);
            InvalidateRect(h, nullptr, FALSE);
            break;
        case WM_SETFOCUS:
        case WM_KILLFOCUS: {
            LRESULT r = DefSubclassProc(h, msg, wp, lp);
            RedrawWindow(h, nullptr, nullptr, kind == 3 ? (RDW_FRAME | RDW_INVALIDATE) : RDW_INVALIDATE);
            return r;
        }
        case WM_ERASEBKGND:
            if (!failed && kind != 3) return 1;
            break;
        case WM_PAINT:
            if (!failed && kind == 3 && GetPropW(h, kPropCue)) {  // an edit with a placeholder: drawn by the mod, in a readable colour
                LRESULT r = DefSubclassProc(h, msg, wp, lp);
                if (GetWindowTextLengthW(h) == 0) {
                    RECT er{};
                    SendMessageW(h, EM_GETRECT, 0, reinterpret_cast<LPARAM>(&er));
                    if (HDC dc = GetDC(h)) {
                        HGDIOBJ of = SelectObject(dc, reinterpret_cast<HFONT>(SendMessageW(h, WM_GETFONT, 0, 0)));
                        SetBkMode(dc, TRANSPARENT);
                        SetTextColor(dc, dark ? RGB(200, 200, 200) : RGB(80, 80, 80));
                        DrawTextW(dc, static_cast<const wchar_t*>(GetPropW(h, kPropCue)), -1, &er, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
                        SelectObject(dc, of);
                        ReleaseDC(h, dc);
                    }
                }
                return r;
            }
            if (!failed && kind != 3) {
                PAINTSTRUCT ps;
                HDC dc = BeginPaint(h, &ps);
                bool ok = false;
                try {
                    ok = dc && (kind == 1 ? PaintCheck(h, dc, dark) : kind == 2 ? PaintCombo(h, dc, dark) : PaintSpin(h, dc, dark));
                } catch (...) {
                }
                EndPaint(h, &ps);
                if (!ok) ControlFailed(h);
                return 0;
            }
            break;
        case WM_NCPAINT:
            if (!failed && kind == 3) {
                LRESULT r = DefSubclassProc(h, msg, wp, lp);
                bool ok = false;
                try {
                    ok = PaintEditFrame(h, dark);
                } catch (...) {
                }
                if (!ok) ControlFailed(h);
                return r;
            }
            break;
        case WM_NCDESTROY:
            RemovePropW(h, kPropHover);
            RemovePropW(h, kPropFail);
            RemovePropW(h, kPropCue);
            RemoveWindowSubclass(h, ModernCtlProc, id);
            break;
    }
    return DefSubclassProc(h, msg, wp, lp);
}

static BOOL CALLBACK ModernizeControl(HWND c, LPARAM) {
    wchar_t cls[16] = L"";
    GetClassNameW(c, cls, ARRAYSIZE(cls));
    LONG_PTR st = GetWindowLongPtrW(c, GWL_STYLE);
    DWORD_PTR kind = 0;
    if (_wcsicmp(cls, L"Button") == 0) {
        DWORD type = static_cast<DWORD>(st) & BS_TYPEMASK;
        if (type == BS_AUTOCHECKBOX || type == BS_CHECKBOX) kind = 1;
    } else if (_wcsicmp(cls, L"ComboBox") == 0) {
        if ((static_cast<DWORD>(st) & 3) == CBS_DROPDOWNLIST) kind = 2;
    } else if (_wcsicmp(cls, L"Edit") == 0) {
        kind = 3;
    } else if (_wcsicmp(cls, L"msctls_updown32") == 0) {
        kind = 4;
    }
    if (kind) SetWindowSubclass(c, ModernCtlProc, 78, kind);
    return TRUE;
}

static void ModernButtons(HWND dlg, bool dark) {
    SetPropW(dlg, kPropDark, reinterpret_cast<HANDLE>(dark ? 2 : 1));
    EnumChildWindows(dlg, ModernizeButton, 0);
    EnumChildWindows(dlg, ModernizeControl, 0);
}

static INT_PTR OnDrawItem(HWND dlg, LPARAM lp) {
    const DRAWITEMSTRUCT* di = reinterpret_cast<const DRAWITEMSTRUCT*>(lp);
    if (!di || di->CtlType != ODT_BUTTON) return FALSE;
    bool dark = GetPropW(dlg, kPropDark) == reinterpret_cast<HANDLE>(2);
    bool ok = false;
    try {
        ok = DrawModernButton(*di, dark);
    } catch (...) {
    }
    if (!ok) RevertButton(di->hwndItem);
    return TRUE;
}

struct TipDef {
    int id;
    const wchar_t* text;
};

// One native tooltip window for a whole dialog: hovering a control (or the label of one) explains it. Light or dark
// with the dialog; disabled controls get no mouse messages, so they show none.
static HWND AttachTips(HWND dlg, bool dark, const TipDef* defs, size_t n) {
    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_WIN95_CLASSES};
    InitCommonControlsEx(&icc);
    HWND tip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 0, 0, 0, 0, dlg, nullptr,
                               g_hInst, nullptr);
    if (!tip) return nullptr;
    int dpi = 96;
    if (HDC dc = GetDC(dlg)) {
        dpi = GetDeviceCaps(dc, LOGPIXELSX);
        ReleaseDC(dlg, dc);
    }
    SendMessageW(tip, TTM_SETMAXTIPWIDTH, 0, MulDiv(340, dpi, 96));
    SendMessageW(tip, TTM_SETDELAYTIME, TTDT_INITIAL, 500);
    SendMessageW(tip, TTM_SETDELAYTIME, TTDT_AUTOPOP, 30000);
    if (HMODULE ux = GetModuleHandleW(L"uxtheme.dll")) {
        using Fn = HRESULT(WINAPI*)(HWND, LPCWSTR, LPCWSTR);
        if (Fn f = reinterpret_cast<Fn>(GetProcAddress(ux, "SetWindowTheme"))) f(tip, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
    }
    for (size_t i = 0; i < n; ++i) {
        HWND c = GetDlgItem(dlg, defs[i].id);
        if (!c) continue;
        TTTOOLINFOW ti{};
        ti.cbSize = sizeof(ti);
        ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
        ti.hwnd = dlg;
        ti.uId = reinterpret_cast<UINT_PTR>(c);
        ti.lpszText = const_cast<wchar_t*>(defs[i].text);
        SendMessageW(tip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
    }
    return tip;
}

static void AttachSettingsTips(HWND h, bool dark) {
    const wchar_t* tShow = T(L"Shows or hides the bookmarks bar in every File Explorer window. Bookmarks are kept when it is hidden.");
    const wchar_t* tStar = T(L"Shows the star on the bar (drag it to move it): click it to bookmark or unbookmark the folder you are in. Ctrl+Shift+D does the same, with or without the button.");
    const wchar_t* tGear = T(L"Shows a gear on the bar (drag it to move it) that opens this window. Ctrl+Shift+comma opens it too, and so does the right-click menu of the bar.");
    const wchar_t* tTop = T(L"Thickness of the line the bar draws at its upper edge, in pixels at 100% display scaling (0 to 4). With 0 there is no line: the bar covers the line of the Explorer toolbar with its own background and looks like part of it.");
    const wchar_t* tBottom = T(L"Thickness of the line the bar draws at its lower edge, between the bar and the folder contents, in pixels at 100% display scaling (0 to 4). With 0 there is no line.");
    const wchar_t* tVars = T(L"When you add a bookmark (star, drag and drop) or edit an address, a path that starts with a known folder is saved with its variable: C:\\Users\\You\\Documents becomes %USERPROFILE%\\Documents, so it keeps working if the user name or the drive changes. Bookmarks that already exist are not changed.");
    const wchar_t* tMoveCol = T(L"In the \"Move to\" list of a bookmark's menu, folders that contain other folders start collapsed (click the + box to open them). Turned off, the whole tree starts open.");
    const wchar_t* tMoveRev = T(L"With the folders collapsed, the branch that leads to the folder where the bookmark is now stays open, and that folder is highlighted with the Windows accent colour. Available only while \"Collapse folders in Move to\" is on.");
    const wchar_t* tHeight = T(L"Height of the bar, in pixels at 100% display scaling (20 to 64). It grows with the Windows scaling.");
    const wchar_t* tGap = T(L"Space (in device-independent pixels, 0 to 6) the bar overlaps the Explorer header above it. Raise it if you see a thin gap between the bar and the toolbar; lower it if the bar covers part of the toolbar.");
    const wchar_t* tTheme = T(L"Colours of the bar, its menus and these windows. \"Follow Windows\" uses the system light or dark mode; Light and Dark force one of them.");
    const wchar_t* tAccent = T(L"Paints the star and the coloured part of the menu icons with your Windows accent colour. When off, they use the colour of the text.");
    const wchar_t* tLabels = T(L"Shows only the icon (no name) for the chosen kind of entry on the bar, to fit more of them. The name and address appear in a tooltip when the pointer rests on the icon.");
    const wchar_t* tDbl = T(L"Off: one click opens a bookmark. Only bookmarks on the bar: they need a double click, so a single click can be used to select or drag them. Bar and menus: the double click also applies inside folder menus. Folders always open with one click.");
    const wchar_t* tDrag = T(L"Holding Alt while dragging an entry of the chosen kind out of the bar and dropping it outside deletes it (the dragged entry changes its look while it is over the deletion zone). Ctrl+Shift+Z undoes it. Without Alt, an entry dropped on a folder of File Explorer is copied there, and one dropped on the tab strip or the toolbar opens in a new tab.");
    const wchar_t* tDragStyle = T(L"Compact: a small label with the icon and the name next to the pointer. Windows style: a large icon with the name and, below it, what dropping will do (move, copy, open in a new tab or window, delete). It changes as you move the pointer or press Ctrl, Shift or Alt.");
    const wchar_t* tConfirm = T(L"Asks for confirmation before adding several items by one drop, or opening many bookmarks at once (\"Open all\"), so a slip does not flood the bar or the tabs.");
    const wchar_t* tLimit = T(L"The question above appears when at least this many items (1 to 500) are involved.");
    static wchar_t tShort[3000];  // the tooltip keeps the pointer, so the text must outlive this function
    tShort[0] = 0;
    for (const wchar_t* line : {T(L"Ctrl+Shift+D: bookmark or unbookmark the current folder\n"), T(L"Ctrl+Shift+B: show or hide the bar\n"),
                                T(L"Ctrl+Shift+O: bookmark manager\n"), T(L"Ctrl+Shift+comma: settings window\n"),
                                T(L"Ctrl+Shift+Z: undo the last bookmark change\n"), T(L"Ctrl+Shift+Y: redo it\n"),
                                T(L"Alt+1 to Alt+8: open the 1st to 8th bookmark\n"), T(L"Alt+9: open the last bookmark")})
        wcsncat(tShort, line, ARRAYSIZE(tShort) - wcslen(tShort) - 1);
    wcsncat(tShort, L"\n\n", ARRAYSIZE(tShort) - wcslen(tShort) - 1);  // then the ones with the mouse
    for (const wchar_t* line : {T(L"Ctrl+click or middle click: open in a new tab (folders)\n"),
                                T(L"Shift+click: open in a new window (folders)\n"),
                                T(L"Middle click on a folder: open all its bookmarks in tabs\n"),
                                T(L"Ctrl+drag inside the bar: copy instead of move\n"),
                                T(L"Drop on the tab strip or the toolbar: open in tabs\n"),
                                T(L"Shift+drop on the tab strip or the toolbar: open in a new window\n"),
                                T(L"Ctrl+drop outside the window: open in a new tab\n"),
                                T(L"Shift+drop outside the window: open in a new window\n"),
                                T(L"Drop on a folder of Explorer: copy it there\n"),
                                T(L"Alt+drag out of the bar: delete (if enabled)\n"),
                                T(L"Shift+drop a folder on the bar: import it with its subfolders")})
        wcsncat(tShort, line, ARRAYSIZE(tShort) - wcslen(tShort) - 1);
    const wchar_t* tLang = T(L"Chooses the language of the bar, its menus and these windows. \"Automatic\" follows the display language of Windows.");
    const wchar_t* tDiag = T(L"Writes extra information (self-tests, layout and icon decisions) to the Windhawk log. Only useful to find a problem; leave it off otherwise.");
    const wchar_t* tDefaults = T(L"Puts every option back to its default value in this window. Nothing is saved until you press OK.");
    const wchar_t* tOk = T(L"Saves the settings and closes this window.");
    const wchar_t* tCancel = T(L"Closes this window and discards the changes made here.");
    const TipDef defs[] = {
        {IDC_SHOW, tShow},
        {IDC_STARBTN, tStar},
        {IDC_GEARBTN, tGear},
        {IDC_TOPBORDER + kLabelBase, tTop}, {IDC_TOPBORDER, tTop}, {IDC_TOPBORDER_UD, tTop},
        {IDC_BOTTOMBORDER + kLabelBase, tBottom}, {IDC_BOTTOMBORDER, tBottom}, {IDC_BOTTOMBORDER_UD, tBottom},
        {IDC_USEVARS, tVars},
        {IDC_MOVECOLLAPSED, tMoveCol},
        {IDC_MOVEREVEAL, tMoveRev},
        {IDC_HEIGHT + kLabelBase, tHeight}, {IDC_HEIGHT, tHeight}, {IDC_HEIGHT_UD, tHeight},
        {IDC_GAP + kLabelBase, tGap}, {IDC_GAP, tGap}, {IDC_GAP_UD, tGap},
        {IDC_THEME + kLabelBase, tTheme}, {IDC_THEME, tTheme},
        {IDC_ACCENT, tAccent},
        {IDC_LANG + kLabelBase, tLang}, {IDC_LANG, tLang},
        {IDC_LABELS + kLabelBase, tLabels}, {IDC_LABELS, tLabels},
        {IDC_DBL + kLabelBase, tDbl}, {IDC_DBL, tDbl},
        {IDC_DRAGDEL + kLabelBase, tDrag}, {IDC_DRAGDEL, tDrag},
        {IDC_DRAGSTYLE + kLabelBase, tDragStyle}, {IDC_DRAGSTYLE, tDragStyle},
        {IDC_CONFIRM, tConfirm},
        {IDC_LIMIT + kLabelBase, tLimit}, {IDC_LIMIT, tLimit}, {IDC_LIMIT_UD, tLimit},
        {IDC_SHORTCUTS, tShort},
        {IDC_DIAG, tDiag},
        {IDC_DEFAULTS, tDefaults}, {IDOK, tOk}, {IDCANCEL, tCancel},
    };
    AttachTips(h, dark, defs, ARRAYSIZE(defs));
}

// The card of the page that is showing (dialog units converted to pixels).
static void ComputeCards(HWND h, int tab) {
    RECT r{kPageX, kRowsTop - 8, 410, kRowsTop + g_tabRows[std::clamp(tab, 0, 3)] * kRowH};
    MapDialogRect(h, &r);
    SetCards(h, {r});
}

// Shows the controls of one page and hides the others.
static void ApplyTab(HWND h, int tab) {
    for (const auto& e : g_tabCtl)
        if (HWND c = GetDlgItem(h, e.first)) ShowWindow(c, e.second == tab ? SW_SHOWNA : SW_HIDE);
}

constexpr UINT kMsgSelectTab = WM_APP + 21;  // sent by the navigation pane: wParam = page

static void SelectTab(HWND h, State* st, int tab) {
    tab = std::clamp(tab, 0, 3);
    if (st) st->tab = tab;
    g_lastTab = tab;
    const wchar_t* const names[4] = {T(L"Bar"), T(L"Appearance"), T(L"Behaviour"), T(L"Other")};
    SetDlgItemTextW(h, IDC_TITLE, names[tab]);
    ApplyTab(h, tab);
    ComputeCards(h, tab);
    RedrawWindow(h, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

// The navigation pane: one control that draws its four entries (icon and name), the selected one with a pill and an accent bar.
static const wchar_t* const kNavGlyph[4] = {L"\uE8FD", L"\uE790", L"\uE8AB", L"\uE712"};

static int NavItemAt(HWND h, int y) {
    int dpi = static_cast<int>(GetDpiForWindow(h));
    int ih = MulDiv(36, dpi > 0 ? dpi : 96, 96);
    int i = y / std::max(1, ih);
    return (y >= 0 && i >= 0 && i < 4) ? i : -1;
}

static LRESULT CALLBACK NavProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR) {
    State* st = reinterpret_cast<State*>(GetWindowLongPtrW(GetParent(h), GWLP_USERDATA));
    bool dark = st && st->dark;
    switch (msg) {
        case WM_GETDLGCODE:
            return DLGC_WANTARROWS;
        case WM_ERASEBKGND:
            return 1;
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
            InvalidateRect(h, nullptr, FALSE);
            break;
        case WM_MOUSEMOVE: {
            INT_PTR hv = NavItemAt(h, GET_Y_LPARAM(lp)) + 1;
            if (reinterpret_cast<INT_PTR>(GetPropW(h, L"WHBM_NavHot")) != hv) {
                SetPropW(h, L"WHBM_NavHot", reinterpret_cast<HANDLE>(hv));
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, h, 0};
                TrackMouseEvent(&tme);
                InvalidateRect(h, nullptr, FALSE);
            }
            break;
        }
        case WM_MOUSELEAVE:
            RemovePropW(h, L"WHBM_NavHot");
            InvalidateRect(h, nullptr, FALSE);
            break;
        case WM_LBUTTONDOWN: {
            SetFocus(h);
            int i = NavItemAt(h, GET_Y_LPARAM(lp));
            if (i >= 0) SendMessageW(GetParent(h), kMsgSelectTab, static_cast<WPARAM>(i), 0);
            return 0;
        }
        case WM_KEYDOWN:
            if (st && (wp == VK_UP || wp == VK_DOWN)) {
                int t = std::clamp(st->tab + (wp == VK_DOWN ? 1 : -1), 0, 3);
                if (t != st->tab) SendMessageW(GetParent(h), kMsgSelectTab, static_cast<WPARAM>(t), 0);
                return 0;
            }
            break;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            if (dc) {
                try {
                    RECT rc{};
                    GetClientRect(h, &rc);
                    int dpi = GetDeviceCaps(dc, LOGPIXELSX);
                    double sc = dpi / 96.0;
                    HDC mdc = CreateCompatibleDC(dc);
                    HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
                    if (mdc && bmp) {
                        HGDIOBJ ob = SelectObject(mdc, bmp);
                        HBRUSH bg = CreateSolidBrush(WindowColor(dark));
                        FillRect(mdc, &rc, bg);
                        DeleteObject(bg);
                        SetBkMode(mdc, TRANSPARENT);
                        int ih = static_cast<int>(36 * sc + 0.5), pad = static_cast<int>(4 * sc + 0.5), rad = static_cast<int>(4 * sc + 0.5);
                        int hot = static_cast<int>(reinterpret_cast<INT_PTR>(GetPropW(h, L"WHBM_NavHot"))) - 1;
                        HFONT icons = nullptr;
                        if (HDC sdc = GetDC(nullptr)) {
                            PCWSTR face = FontExists(sdc, L"Segoe Fluent Icons") ? L"Segoe Fluent Icons" : FontExists(sdc, L"Segoe MDL2 Assets") ? L"Segoe MDL2 Assets" : nullptr;
                            ReleaseDC(nullptr, sdc);
                            if (face) icons = CreateFontW(-static_cast<int>(16 * sc + 0.5), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
                        }
                        HFONT text = reinterpret_cast<HFONT>(SendMessageW(h, WM_GETFONT, 0, 0));
                        const wchar_t* const names[4] = {T(L"Bar"), T(L"Appearance"), T(L"Behaviour"), T(L"Other")};
                        COLORREF ink = dark ? RGB(240, 240, 240) : RGB(27, 27, 27), accent = ButtonAccent(dark);
                        COLORREF sel = dark ? RGB(50, 50, 50) : RGB(234, 234, 234), hov = dark ? RGB(44, 44, 44) : RGB(241, 241, 241);
                        for (int i = 0; i < 4; ++i) {
                            RECT it{pad, i * ih + static_cast<int>(2 * sc), rc.right - pad, (i + 1) * ih - static_cast<int>(2 * sc)};
                            bool selected = st && st->tab == i;
                            if (selected || hot == i) {
                                HBRUSH b = CreateSolidBrush(selected ? sel : hov);
                                HGDIOBJ obr = SelectObject(mdc, b), op = SelectObject(mdc, GetStockObject(NULL_PEN));
                                RoundRect(mdc, it.left, it.top, it.right + 1, it.bottom + 1, rad * 2, rad * 2);
                                SelectObject(mdc, op);
                                SelectObject(mdc, obr);
                                DeleteObject(b);
                            }
                            if (selected) {
                                int bh = static_cast<int>(16 * sc + 0.5), bw = std::max(2, static_cast<int>(3 * sc + 0.5));
                                int cy = (it.top + it.bottom) / 2;
                                HBRUSH b = CreateSolidBrush(accent);
                                HGDIOBJ obr = SelectObject(mdc, b), op = SelectObject(mdc, GetStockObject(NULL_PEN));
                                RoundRect(mdc, it.left, cy - bh / 2, it.left + bw + 1, cy + bh / 2 + 1, bw, bw);
                                SelectObject(mdc, op);
                                SelectObject(mdc, obr);
                                DeleteObject(b);
                            }
                            if (st && GetFocus() == h && selected) {  // keyboard focus: a thin accent outline
                                HPEN pen = CreatePen(PS_SOLID, std::max(1, static_cast<int>(sc + 0.5)), accent);
                                HGDIOBJ op = SelectObject(mdc, pen), obr = SelectObject(mdc, GetStockObject(NULL_BRUSH));
                                RoundRect(mdc, it.left, it.top, it.right, it.bottom, rad * 2, rad * 2);
                                SelectObject(mdc, obr);
                                SelectObject(mdc, op);
                                DeleteObject(pen);
                            }
                            SetTextColor(mdc, ink);
                            RECT ir{it.left + static_cast<int>(12 * sc), it.top, it.left + static_cast<int>(36 * sc), it.bottom};
                            if (icons) {
                                HGDIOBJ of = SelectObject(mdc, icons);
                                DrawTextW(mdc, kNavGlyph[i], 1, &ir, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
                                SelectObject(mdc, of);
                            }
                            RECT tr{it.left + static_cast<int>(44 * sc), it.top, it.right - static_cast<int>(6 * sc), it.bottom};
                            HGDIOBJ of = text ? SelectObject(mdc, text) : nullptr;
                            DrawTextW(mdc, names[i], -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
                            if (of) SelectObject(mdc, of);
                        }
                        if (icons) DeleteObject(icons);
                        BitBlt(dc, 0, 0, rc.right, rc.bottom, mdc, 0, 0, SRCCOPY);
                        SelectObject(mdc, ob);
                    }
                    if (bmp) DeleteObject(bmp);
                    if (mdc) DeleteDC(mdc);
                } catch (...) {
                }
            }
            EndPaint(h, &ps);
            return 0;
        }
        case WM_NCDESTROY:
            RemovePropW(h, L"WHBM_NavHot");
            RemoveWindowSubclass(h, NavProc, id);
            break;
    }
    return DefSubclassProc(h, msg, wp, lp);
}

static INT_PTR CALLBACK DlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    State* st = reinterpret_cast<State*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    if (g_msgForceClose && msg == g_msgForceClose) {
        EndDialog(h, IDCANCEL);
        return TRUE;
    }
    switch (msg) {
        case WM_ERASEBKGND: {  // the page and its cards
            PaintPage(h, reinterpret_cast<HDC>(wp), st && st->dark);
            return TRUE;
        }
        case WM_CTLCOLORSTATIC: {  // texts and titles sit directly on the page or the card
            HDC dc = reinterpret_cast<HDC>(wp);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, (st && st->dark) ? RGB(240, 240, 240) : RGB(27, 27, 27));
            return reinterpret_cast<INT_PTR>(GetStockObject(NULL_BRUSH));
        }
        case WM_INITDIALOG: {
            st = reinterpret_cast<State*>(lp);
            SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
            g_dlg = h;
            const wchar_t* const themes[] = {T(L"Follow Windows"), T(L"Light"), T(L"Dark")};
            const wchar_t* const kinds[] = {T(L"Off"), T(L"Individual bookmarks only"), T(L"Folders only"), T(L"Bookmarks and folders")};
            const wchar_t* const dbl[] = {T(L"Off (single click)"), T(L"Only bookmarks on the bar"), T(L"Bar and menus")};
            for (const wchar_t* t : dbl) SendDlgItemMessageW(h, IDC_DBL, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(t));
            for (const wchar_t* t : {T(L"Compact"), T(L"Windows style")}) SendDlgItemMessageW(h, IDC_DRAGSTYLE, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(t));
            for (const wchar_t* t : themes) SendDlgItemMessageW(h, IDC_THEME, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(t));
            for (const wchar_t* t : kinds) {
                SendDlgItemMessageW(h, IDC_LABELS, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(t));
                SendDlgItemMessageW(h, IDC_DRAGDEL, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(t));
            }
            {
                const wchar_t* const langs[] = {T(L"Automatic (system language)"), L"English", L"Espa\u00F1ol", L"Fran\u00E7ais", L"Deutsch", L"Portugu\u00EAs", L"Italiano", L"\u0420\u0443\u0441\u0441\u043A\u0438\u0439", L"\u7B80\u4F53\u4E2D\u6587", L"\u65E5\u672C\u8A9E", L"\uD55C\uAD6D\uC5B4"};
                for (const wchar_t* t : langs) SendDlgItemMessageW(h, IDC_LANG, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(t));
            }
            SendDlgItemMessageW(h, IDC_HEIGHT_UD, UDM_SETRANGE32, 20, 64);
            SendDlgItemMessageW(h, IDC_GAP_UD, UDM_SETRANGE32, 0, 6);
            SendDlgItemMessageW(h, IDC_TOPBORDER_UD, UDM_SETRANGE32, 0, 4);
            SendDlgItemMessageW(h, IDC_BOTTOMBORDER_UD, UDM_SETRANGE32, 0, 4);
            SendDlgItemMessageW(h, IDC_LIMIT_UD, UDM_SETRANGE32, 1, 500);
            FillControls(h, GetSettings());
            if (st && st->dark) MakeDark(h);
            StyleDialog(h, st && st->dark);
            ModernButtons(h, st && st->dark);
            if (st) {  // the page title in a large semi-bold font
                HFONT base = reinterpret_cast<HFONT>(SendMessageW(h, WM_GETFONT, 0, 0));
                LOGFONTW lf{};
                if (base && GetObjectW(base, sizeof(lf), &lf)) {
                    lf.lfWeight = 600;
                    lf.lfHeight = lf.lfHeight * 2;
                    st->head = CreateFontIndirectW(&lf);
                    SendDlgItemMessageW(h, IDC_TITLE, WM_SETFONT, reinterpret_cast<WPARAM>(st->head), TRUE);
                }
            }
            if (HWND nav = GetDlgItem(h, IDC_NAV)) SetWindowSubclass(nav, NavProc, 91, 0);
            SelectTab(h, st, g_lastTab);
            AttachSettingsTips(h, st && st->dark);
            HWND owner = GetWindow(h, GW_OWNER);
            RECT rc{}, orc{};
            GetWindowRect(h, &rc);
            if (owner && GetWindowRect(owner, &orc)) {
                int x = orc.left + ((orc.right - orc.left) - (rc.right - rc.left)) / 2;
                int y = orc.top + ((orc.bottom - orc.top) - (rc.bottom - rc.top)) / 2;
                SetWindowPos(h, nullptr, std::max(x, 0), std::max(y, 0), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
            }
            return TRUE;
        }
        case WM_DRAWITEM:
            return OnDrawItem(h, lp);
        case WM_CTLCOLORDLG:
        case WM_CTLCOLORBTN:
            if (st && st->dark) {
                HDC dc = reinterpret_cast<HDC>(wp);
                SetTextColor(dc, RGB(240, 240, 240));
                SetBkColor(dc, RGB(32, 32, 32));
                return reinterpret_cast<INT_PTR>(st->bg);
            }
            break;
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            if (st && st->dark) {
                HDC dc = reinterpret_cast<HDC>(wp);
                SetTextColor(dc, RGB(240, 240, 240));
                SetBkColor(dc, RGB(45, 45, 45));
                return reinterpret_cast<INT_PTR>(st->field);
            }
            break;
        case kMsgSelectTab:
            SelectTab(h, st, static_cast<int>(wp));
            return TRUE;
        case WM_COMMAND:
            switch (LOWORD(wp)) {
                case IDOK:
                    SaveFromControls(h);
                    EndDialog(h, IDOK);
                    return TRUE;
                case IDCANCEL:
                    EndDialog(h, IDCANCEL);
                    return TRUE;
                case IDC_DEFAULTS:
                    FillControls(h, Settings());
                    return TRUE;
                case IDC_MOVECOLLAPSED:
                    if (HIWORD(wp) == BN_CLICKED) UpdateMoveDeps(h);
                    return FALSE;
            }
            break;
        case WM_DESTROY:
            g_dlg = nullptr;
            EraseCards(h);
            if (st && st->head) {
                DeleteObject(st->head);
                st->head = nullptr;
            }
            break;
    }
    return FALSE;
}

}  // namespace setdlg

static void ShowSettingsDialog(HWND owner) {
    if (setdlg::g_open.exchange(true)) {  // already open (or being built by another Explorer window): bring it forward
        HWND open = setdlg::g_dlg;
        if (open && IsWindow(open)) SetForegroundWindow(open);
        return;
    }
    struct Release { ~Release() { setdlg::g_open = false; } } release;
    try {
        INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_UPDOWN_CLASS | ICC_STANDARD_CLASSES};
        InitCommonControlsEx(&icc);
        setdlg::DlgBuilder b;
        setdlg::State st;
        setdlg::BuildTemplate(b);
        st.dark = ResolveDarkTheme(GetSettings().theme);
        if (st.dark) {
            st.bg = CreateSolidBrush(RGB(32, 32, 32));
            st.field = CreateSolidBrush(RGB(45, 45, 45));
        }
        ModalDialog(b.Finish(), owner, setdlg::DlgProc, reinterpret_cast<LPARAM>(&st));
        if (st.bg) DeleteObject(st.bg);
        if (st.field) DeleteObject(st.field);
    } catch (...) {
        ReportFailure(L"ShowSettingsDialog");
    }
}

// ===== The bookmark manager window =====
// A resizable dialog with a tree of all bookmarks. It edits a working copy; nothing changes until "Save".

// The drag preview of the bar (defined further down) is also the manager's drag preview.
static HWND MgrGhostCreate(const std::wstring& text, HICON icon, bool dark, POINT screenPt, int* w, int* h);
static void MgrGhostMove(HWND ghost, POINT screenPt, int w, int h);

namespace orgdlg {

enum : int {
    IDC_SEARCH = 301, IDC_TREE, IDC_UP, IDC_DOWN, IDC_NEWFOLDER, IDC_DELETE, IDC_NAMELBL, IDC_NAME, IDC_ADDRLBL, IDC_ADDR,
    IDC_IMPORT, IDC_EXPORT, IDC_DUPLICATE, IDC_SORT, IDC_SORTREV, IDC_FOLDERSFIRST, IDC_CHECK, IDC_TOP, IDC_BOTTOM, IDC_HEADER = 340
};

enum DropMode { kDropNone = 0, kDropInto, kDropBefore, kDropAfter };

struct DropTarget {
    bool valid = false;
    HTREEITEM item = nullptr;
    DropMode mode = kDropNone;
    std::vector<int> parent;
    int index = -1;  // -1 = at the end
};

struct State {
    std::vector<core::Bookmark> work, baseline;
    bool dirty = false, dark = false, busy = false;
    std::vector<std::pair<std::wstring, std::wstring>> folderRenames;  // renamed folders (old, new name): their custom icon follows when the list is saved
    HBRUSH bg = nullptr, field = nullptr;
    HFONT head = nullptr;  // font of the title
    HFONT chev = nullptr;  // Segoe Fluent Icons: the chevrons of the tree
    HIMAGELIST il = nullptr;
    std::deque<std::vector<int>> paths;  // tree item lParam = index in here
    std::map<std::wstring, int> iconOf;  // address -> image list index (icons of links are loaded when they are first shown)
    bool dragging = false;
    HWND ghost = nullptr;  // preview that follows the pointer while dragging
    int ghostW = 0, ghostH = 0;
    std::wstring filter;                       // text of the search box: only the entries that match it (and their folders) are listed
    std::set<std::vector<int>> visible, anc;   // listed entries; folders opened to show a match below them
    std::set<std::vector<int>> savedExp;       // the folders that were open before the search started
    std::vector<int> dragPath;
    DropTarget drop;
};

static std::atomic<HWND> g_dlg{nullptr};  // only one manager window at a time (read from other Explorer threads)
static std::atomic<bool> g_open{false};   // claimed for the whole life of the window

static void BuildTemplate(setdlg::DlgBuilder& d) {
    d.Begin(T(L"Bookmark manager"), 380, 270, DS_MODALFRAME | DS_SETFONT | WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MAXIMIZEBOX);
    const DWORD tab = WS_TABSTOP;
    d.Item(setdlg::kAtomStatic, SS_LEFT, 0, 0, 0, 10, 10, IDC_HEADER, T(L"Bookmark manager"));
    d.Item(setdlg::kAtomEdit, ES_AUTOHSCROLL | tab, WS_EX_CLIENTEDGE, 0, 0, 10, 10, IDC_SEARCH, L"");
    d.ItemClass(L"SysTreeView32", TVS_HASLINES | TVS_LINESATROOT | TVS_SHOWSELALWAYS | TVS_EDITLABELS | tab,  // the chevrons and branches are drawn by the mod
                
                0, 0, 0, 10, 10, IDC_TREE);
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_UP, T(L"Up"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_DOWN, T(L"Down"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_TOP, T(L"Top"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_BOTTOM, T(L"Bottom"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_NEWFOLDER, T(L"New \x25BE"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_DUPLICATE, T(L"Duplicate"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_DELETE, T(L"Delete"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_SORT, T(L"Sort \x25BE"));
    d.Item(setdlg::kAtomButton, BS_AUTOCHECKBOX | tab, 0, 0, 0, 10, 10, IDC_SORTREV, T(L"Reverse order"));
    d.Item(setdlg::kAtomButton, BS_AUTOCHECKBOX | tab, 0, 0, 0, 10, 10, IDC_FOLDERSFIRST, T(L"Folders first"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_CHECK, T(L"Check links \x25BE"));
    d.Item(setdlg::kAtomStatic, SS_LEFT | SS_NOTIFY, 0, 0, 0, 10, 10, IDC_NAMELBL, T(L"Name"));
    d.Item(setdlg::kAtomEdit, ES_AUTOHSCROLL | tab, WS_EX_CLIENTEDGE, 0, 0, 10, 10, IDC_NAME, L"");
    d.Item(setdlg::kAtomStatic, SS_LEFT | SS_NOTIFY, 0, 0, 0, 10, 10, IDC_ADDRLBL, T(L"Address"));
    d.Item(setdlg::kAtomEdit, ES_AUTOHSCROLL | tab, WS_EX_CLIENTEDGE, 0, 0, 10, 10, IDC_ADDR, L"");
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_IMPORT, T(L"Import…"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDC_EXPORT, T(L"Export…"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDOK, T(L"OK"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 0, 0, 10, 10, IDCANCEL, T(L"Cancel"));
}

static void ThemeWindow(HWND w, const wchar_t* name) {
    using Fn = HRESULT(WINAPI*)(HWND, LPCWSTR, LPCWSTR);
    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    if (!ux) ux = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (ux) {
        if (Fn f = reinterpret_cast<Fn>(GetProcAddress(ux, "SetWindowTheme"))) f(w, name, nullptr);
    }
}

static HWND TreeOf(HWND h) { return GetDlgItem(h, IDC_TREE); }

static std::wstring ItemText(const core::Bookmark& b) {
    if (IsSeparator(b)) return T(L"\x2014\x2014\x2014  Separator  \x2014\x2014\x2014");
    return (!b.isFolder && b.name.empty()) ? b.target : b.name;
}

// 0 = bookmark folder, 1 = web link (the same icons the menus use), 2 = placeholder; any other link asks for its own
// icon the first time it is drawn (I_IMAGECALLBACK).
static int ItemIcon(const core::Bookmark& b) {
    if (IsSeparator(b)) return 2;
    if (b.isFolder && !HasCustomIcon(true, b.name, b.target)) return 0;
    if (HasCustomIcon(b.isFolder, b.name, b.target)) return I_IMAGECALLBACK;
    if (core::ClassifyLink(b.target).kind == core::LinkKind::Url) return 1;
    return I_IMAGECALLBACK;
}

static int LinkIconIndex(State* st, const core::Bookmark& b) {
    std::wstring ik = HasCustomIcon(b.isFolder, b.name, b.target) ? L"\x01" + CustomIconKey(b.isFolder, b.name, b.target) : b.target;
    auto it = st->iconOf.find(ik);
    if (it != st->iconOf.end()) return it->second;
    int idx = 2;
    if (st->il) {
        if (HICON ic = LoadBookmarkIcon(b)) {  // the same icon the bar shows; never waits for the network
            int r = ImageList_ReplaceIcon(st->il, -1, ic);
            DestroyIcon(ic);
            if (r >= 0) idx = r;
        }
    }
    st->iconOf[ik] = idx;
    return idx;
}

static bool SameTree(const std::vector<core::Bookmark>& a, const std::vector<core::Bookmark>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i].isFolder != b[i].isFolder || a[i].name != b[i].name || a[i].target != b[i].target || !SameTree(a[i].children, b[i].children))
            return false;
    }
    return true;
}

static const std::vector<int>* PathOf(State* st, HWND tree, HTREEITEM it) {
    if (!it) return nullptr;
    TVITEMW tv{};
    tv.mask = TVIF_PARAM;
    tv.hItem = it;
    if (!SendMessageW(tree, TVM_GETITEMW, 0, reinterpret_cast<LPARAM>(&tv))) return nullptr;
    size_t i = static_cast<size_t>(tv.lParam);
    return i < st->paths.size() ? &st->paths[i] : nullptr;
}

static HTREEITEM Next(HWND tree, UINT code, HTREEITEM from) {
    return reinterpret_cast<HTREEITEM>(SendMessageW(tree, TVM_GETNEXTITEM, code, reinterpret_cast<LPARAM>(from)));
}

static bool ContainsNoCase(const std::wstring& hay, const std::wstring& needle);

// Which entries the search lists: the matches (name or address), the folders that hold them, and everything inside a folder
// whose own name matches.
static int VisWalk(const std::vector<core::Bookmark>& v, std::vector<int>& path, const std::wstring& needle, std::set<std::vector<int>>& vis,
                   std::set<std::vector<int>>& anc, bool all) {
    int ret = 0;
    for (size_t i = 0; i < v.size(); ++i) {
        const core::Bookmark& b = v[i];
        path.push_back(static_cast<int>(i));
        bool m = !IsSeparator(b) && (ContainsNoCase(b.name, needle) || (!b.isFolder && ContainsNoCase(b.target, needle)));
        int sub = b.isFolder ? VisWalk(b.children, path, needle, vis, anc, all || m) : 0;
        bool shown = all || m || (sub & 1);
        if (shown) vis.insert(path);
        if (sub & 2) anc.insert(path);
        ret |= (shown ? 1 : 0) | ((m || (sub & 2)) ? 2 : 0);
        path.pop_back();
    }
    return ret;
}

static void ComputeVisible(State* st) {
    st->visible.clear();
    st->anc.clear();
    if (st->filter.empty()) return;
    std::vector<int> path;
    VisWalk(st->work, path, st->filter, st->visible, st->anc, false);
}

static void InsertChildren(State* st, HWND tree, HTREEITEM parent, const std::vector<core::Bookmark>& list, const std::vector<int>& path) {
    bool filtering = !st->filter.empty();
    for (size_t i = 0; i < list.size(); ++i) {
        const core::Bookmark& b = list[i];
        if (filtering) {
            std::vector<int> q = path;
            q.push_back(static_cast<int>(i));
            if (st->visible.find(q) == st->visible.end()) continue;
        }
        std::wstring text = ItemText(b);
        TVINSERTSTRUCTW is{};
        is.hParent = parent;
        is.hInsertAfter = TVI_LAST;
        is.item.mask = TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_CHILDREN;
        is.item.pszText = const_cast<wchar_t*>(text.c_str());
        is.item.iImage = is.item.iSelectedImage = ItemIcon(b);  // I_IMAGECALLBACK: answered in TVN_GETDISPINFO
        is.item.cChildren = (b.isFolder && !b.children.empty()) ? 1 : 0;
        if (filtering && b.isFolder) {  // only the entries the search lists count
            is.item.cChildren = 0;
            for (size_t j = 0; j < b.children.size() && !is.item.cChildren; ++j) {
                std::vector<int> q = path;
                q.push_back(static_cast<int>(i));
                q.push_back(static_cast<int>(j));
                if (st->visible.find(q) != st->visible.end()) is.item.cChildren = 1;
            }
        }
        std::vector<int> p = path;
        p.push_back(static_cast<int>(i));
        is.item.lParam = static_cast<LPARAM>(st->paths.size());
        st->paths.push_back(std::move(p));
        SendMessageW(tree, TVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&is));
    }
}

// Children are added to the tree the first time a folder is expanded.
static void Populate(State* st, HWND tree, HTREEITEM item) {
    if (Next(tree, TVGN_CHILD, item)) return;
    const std::vector<int>* p = PathOf(st, tree, item);
    if (!p) return;
    std::vector<int> path = *p;
    core::Bookmark* n = NodeAt(st->work, path);
    if (n && n->isFolder) InsertChildren(st, tree, item, n->children, path);
}

static void CollectExpanded(State* st, HWND tree, HTREEITEM first, std::set<std::vector<int>>& out) {
    for (HTREEITEM it = first; it; it = Next(tree, TVGN_NEXT, it)) {
        if (!(SendMessageW(tree, TVM_GETITEMSTATE, reinterpret_cast<WPARAM>(it), TVIS_EXPANDED) & TVIS_EXPANDED)) continue;
        if (const std::vector<int>* p = PathOf(st, tree, it)) out.insert(*p);
        CollectExpanded(st, tree, Next(tree, TVGN_CHILD, it), out);
    }
}

static void RestoreExpanded(State* st, HWND tree, HTREEITEM first, const std::set<std::vector<int>>& exp) {
    for (HTREEITEM it = first; it; it = Next(tree, TVGN_NEXT, it)) {
        const std::vector<int>* p = PathOf(st, tree, it);
        if (!p || exp.find(*p) == exp.end()) continue;
        SendMessageW(tree, TVM_EXPAND, TVE_EXPAND, reinterpret_cast<LPARAM>(it));  // fills the folder in (TVN_ITEMEXPANDING)
        RestoreExpanded(st, tree, Next(tree, TVGN_CHILD, it), exp);
    }
}

static HTREEITEM ItemAtPath(State* st, HWND tree, const std::vector<int>& path, bool select) {
    HTREEITEM cur = nullptr;
    for (size_t k = 0; k < path.size(); ++k) {  // by the entry's own path: the list may show only some of the siblings
        HTREEITEM child = k == 0 ? Next(tree, TVGN_ROOT, nullptr) : Next(tree, TVGN_CHILD, cur);
        for (; child; child = Next(tree, TVGN_NEXT, child)) {
            const std::vector<int>* p = PathOf(st, tree, child);
            if (p && p->size() == k + 1 && std::equal(p->begin(), p->end(), path.begin())) break;
        }
        if (!child) return nullptr;
        cur = child;
        if (k + 1 < path.size()) SendMessageW(tree, TVM_EXPAND, TVE_EXPAND, reinterpret_cast<LPARAM>(cur));
    }
    if (cur && select) {
        SendMessageW(tree, TVM_SELECTITEM, TVGN_CARET, reinterpret_cast<LPARAM>(cur));
        SendMessageW(tree, TVM_ENSUREVISIBLE, 0, reinterpret_cast<LPARAM>(cur));
    }
    return cur;
}

static void UpdateTitleAndButtons(HWND h, State* st);

static void Rebuild(HWND h, State* st, const std::vector<int>* select, const std::set<std::vector<int>>* forceExp = nullptr) {
    HWND tree = TreeOf(h);
    st->busy = true;
    ComputeVisible(st);
    std::set<std::vector<int>> exp;
    if (forceExp) exp = *forceExp;
    else CollectExpanded(st, tree, Next(tree, TVGN_ROOT, nullptr), exp);
    SendMessageW(tree, WM_SETREDRAW, FALSE, 0);
    SendMessageW(tree, TVM_DELETEITEM, 0, reinterpret_cast<LPARAM>(TVI_ROOT));
    st->paths.clear();
    InsertChildren(st, tree, TVI_ROOT, st->work, std::vector<int>());
    RestoreExpanded(st, tree, Next(tree, TVGN_ROOT, nullptr), exp);
    if (select) ItemAtPath(st, tree, *select, true);
    SendMessageW(tree, WM_SETREDRAW, TRUE, 0);
    st->busy = false;
    UpdateTitleAndButtons(h, st);
}

static bool SelectedPath(HWND h, State* st, std::vector<int>& out) {
    HWND tree = TreeOf(h);
    const std::vector<int>* p = PathOf(st, tree, Next(tree, TVGN_CARET, nullptr));
    if (!p) return false;
    out = *p;
    return true;
}

static std::wstring GetText(HWND h, int id) {
    wchar_t buf[2200] = L"";
    GetDlgItemTextW(h, id, buf, ARRAYSIZE(buf));
    return buf;
}

static void UpdateTitleAndButtons(HWND h, State* st) {
    SetWindowTextW(h, st->dirty ? T(L"Bookmark manager - unsaved changes") : T(L"Bookmark manager"));
    SetDlgItemTextW(h, IDC_HEADER, st->dirty ? T(L"Bookmark manager - unsaved changes") : T(L"Bookmark manager"));
    if (HWND hd = GetDlgItem(h, IDC_HEADER)) {  // the title is transparent: the page behind it is repainted with it
        RECT r{};
        GetWindowRect(hd, &r);
        MapWindowPoints(nullptr, h, reinterpret_cast<POINT*>(&r), 2);
        InvalidateRect(h, &r, TRUE);
    }
    std::vector<int> p;
    bool has = SelectedPath(h, st, p);
    bool folder = false, isSep = false;
    bool canUp = false, canDown = false;
    if (has) {
        core::Bookmark* n = NodeAt(st->work, p);
        folder = n && n->isFolder;
        isSep = n && IsSeparator(*n);
        std::vector<int> parent(p.begin(), p.end() - 1);
        std::vector<core::Bookmark>* v = ChildrenAt(st->work, parent);
        canUp = p.back() > 0;
        canDown = v && static_cast<size_t>(p.back()) + 1 < v->size();
        SetDlgItemTextW(h, IDC_NAME, (n && !isSep) ? n->name.c_str() : L"");
        SetDlgItemTextW(h, IDC_ADDR, (n && !n->isFolder && !isSep) ? n->target.c_str() : L"");
    } else {
        SetDlgItemTextW(h, IDC_NAME, L"");
        SetDlgItemTextW(h, IDC_ADDR, L"");
    }
    EnableWindow(GetDlgItem(h, IDC_UP), canUp);
    EnableWindow(GetDlgItem(h, IDC_DOWN), canDown);
    EnableWindow(GetDlgItem(h, IDC_TOP), canUp);
    EnableWindow(GetDlgItem(h, IDC_BOTTOM), canDown);
    EnableWindow(GetDlgItem(h, IDC_DELETE), has);
    EnableWindow(GetDlgItem(h, IDC_DUPLICATE), has);
    EnableWindow(GetDlgItem(h, IDC_NAME), has && !isSep);
    EnableWindow(GetDlgItem(h, IDC_ADDR), has && !folder && !isSep);
}

static constexpr int kColW[10] = {124, 150, 164, 188, 158, 150, 190, 124, 136, 136};  // button column by language: en es fr de pt it ru zh ja ko

static void Layout(HWND h) {
    RECT rc{};
    GetClientRect(h, &rc);
    int W = rc.right, H = rc.bottom;
    HDC dc = GetDC(h);
    int dpi = dc ? GetDeviceCaps(dc, LOGPIXELSX) : 96;
    if (dc) ReleaseDC(h, dc);
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    int m = S(12), eh = S(24), bw = S(kColW[std::clamp(g_lang.load(), 0, 9)]), lw = S(56), g = S(6), pad = S(12);
    int titleH = S(34), searchY = m + titleH + g;
    int colX = W - m - pad - bw;
    int bottomY = H - m - eh;                 // Import / Export / Save / Close row
    int cardH = 2 * pad + 2 * eh + g;         // the card with the name and the address
    int cardTop = bottomY - g - cardH;
    int nameY = cardTop + pad;                // name row
    int addrY = nameY + eh + g;               // address row
    int treeY = searchY + eh + g, treeBottom = cardTop - g, colY = treeY + pad;
    auto put = [&](int id, int x, int y, int w, int hh) { SetWindowPos(GetDlgItem(h, id), nullptr, x, y, std::max(w, 1), std::max(hh, 1), SWP_NOZORDER | SWP_NOACTIVATE); };
    {  // the cards: the list and the details of the selected entry
        RECT tr{m, treeY, colX - pad - g, treeBottom}, cr{colX - pad, treeY, W - m, treeBottom}, dr{m, cardTop, W - m, cardTop + cardH};
        setdlg::SetCards(h, {tr, cr, dr});
    }
    put(IDC_HEADER, m, m, W - 2 * m, titleH);
    put(IDC_SEARCH, m, searchY, W - 2 * m, eh);
    put(IDC_TREE, m + S(3), treeY + S(3), colX - pad - g - m - S(6), treeBottom - treeY - S(6));  // inside its card
    int hw = (bw - g) / 2;  // Up | Down, then Top | Bottom
    put(IDC_UP, colX, colY, hw, eh);
    put(IDC_DOWN, colX + hw + g, colY, hw, eh);
    put(IDC_TOP, colX, colY + (eh + g), hw, eh);
    put(IDC_BOTTOM, colX + hw + g, colY + (eh + g), hw, eh);
    put(IDC_NEWFOLDER, colX, colY + 2 * (eh + g), bw, eh);
    put(IDC_DUPLICATE, colX, colY + 3 * (eh + g), bw, eh);
    put(IDC_DELETE, colX, colY + 4 * (eh + g), bw, eh);
    put(IDC_SORT, colX, colY + 5 * (eh + g), bw, eh);
    put(IDC_SORTREV, colX - S(6), colY + 6 * (eh + g) - g / 2, bw + S(12), eh);  // the switches use the margin of the card
    put(IDC_FOLDERSFIRST, colX - S(6), colY + 6 * (eh + g) - g / 2 + eh, bw + S(12), eh);
    put(IDC_CHECK, colX, colY + 6 * (eh + g) - g / 2 + 2 * eh + g, bw, eh);
    put(IDC_NAMELBL, m + pad, nameY + S(4), lw, eh - S(4));
    put(IDC_NAME, m + pad + lw, nameY, W - 2 * m - 2 * pad - lw, eh);
    put(IDC_ADDRLBL, m + pad, addrY + S(4), lw, eh - S(4));
    put(IDC_ADDR, m + pad + lw, addrY, W - 2 * m - 2 * pad - lw, eh);
    InvalidateRect(h, nullptr, TRUE);
    put(IDC_IMPORT, m, bottomY, S(90), eh);
    put(IDC_EXPORT, m + S(90) + g, bottomY, S(90), eh);
    put(IDOK, W - m - 2 * bw - g, bottomY, bw, eh);
    put(IDCANCEL, W - m - bw, bottomY, bw, eh);
}

// Moves `src` into the folder `destParent` at `destIndex` (-1: at the end). Returns false when nothing changed.
static bool MoveTo(std::vector<core::Bookmark>& tree, const std::vector<int>& src, std::vector<int> destParent, int destIndex,
                   std::vector<int>* newPath) {
    if (src.empty()) return false;
    core::Bookmark* n = NodeAt(tree, src);
    if (!n) return false;
    if (n->isFolder && IsPrefixPath(src, destParent)) return false;  // a folder cannot go into itself
    std::vector<int> sp(src.begin(), src.end() - 1);
    int si = src.back();
    std::vector<core::Bookmark>* pv = ChildrenAt(tree, sp);
    std::vector<core::Bookmark>* dv0 = ChildrenAt(tree, destParent);
    if (!pv || !dv0) return false;
    if (destIndex < 0 || static_cast<size_t>(destIndex) > dv0->size()) destIndex = static_cast<int>(dv0->size());
    if (destParent == sp && (destIndex == si || destIndex == si + 1)) return false;  // already there
    if (destParent == sp && destIndex > si) --destIndex;
    if (destParent.size() > sp.size() && std::equal(sp.begin(), sp.end(), destParent.begin()) && destParent[sp.size()] > si)
        destParent[sp.size()]--;  // removing the node shifts its later siblings
    core::Bookmark moved = std::move((*pv)[static_cast<size_t>(si)]);
    pv->erase(pv->begin() + si);
    std::vector<core::Bookmark>* dv = ChildrenAt(tree, destParent);
    if (!dv) {  // cannot happen, but never lose a bookmark
        pv->insert(pv->begin() + si, std::move(moved));
        return false;
    }
    dv->insert(dv->begin() + std::min<size_t>(static_cast<size_t>(destIndex), dv->size()), std::move(moved));
    if (newPath) {
        *newPath = destParent;
        newPath->push_back(destIndex);
    }
    return true;
}

static void DoMoveStep(HWND h, State* st, int delta) {
    std::vector<int> p;
    if (!SelectedPath(h, st, p)) return;
    std::vector<int> parent(p.begin(), p.end() - 1);
    std::vector<core::Bookmark>* v = ChildrenAt(st->work, parent);
    int j = p.back() + delta;
    if (!v || j < 0 || static_cast<size_t>(j) >= v->size()) return;
    std::swap((*v)[static_cast<size_t>(p.back())], (*v)[static_cast<size_t>(j)]);
    std::vector<int> np = parent;
    np.push_back(j);
    st->dirty = true;
    Rebuild(h, st, &np);
}

// Moves the selected entry to the first (toTop) or the last place of its folder.
static void DoMoveEnd(HWND h, State* st, bool toTop) {
    std::vector<int> p;
    if (!SelectedPath(h, st, p)) return;
    std::vector<int> parent(p.begin(), p.end() - 1);
    std::vector<core::Bookmark>* v = ChildrenAt(st->work, parent);
    if (!v) return;
    size_t i = static_cast<size_t>(p.back());
    if (i >= v->size() || (toTop ? i == 0 : i + 1 == v->size())) return;
    core::Bookmark moved = std::move((*v)[i]);
    v->erase(v->begin() + static_cast<std::ptrdiff_t>(i));
    size_t to = toTop ? 0 : v->size();
    v->insert(v->begin() + static_cast<std::ptrdiff_t>(to), std::move(moved));
    std::vector<int> np = parent;
    np.push_back(static_cast<int>(to));
    st->dirty = true;
    Rebuild(h, st, &np);
}

static void DoNewFolder(HWND h, State* st) {
    std::vector<int> p, parent;
    if (SelectedPath(h, st, p)) {
        core::Bookmark* n = NodeAt(st->work, p);
        parent = p;
        if (!n || !n->isFolder) parent.pop_back();
    }
    std::wstring name = T(L"New folder");
    if (!PromptText(h, T(L"New folder"), T(L"Folder name:"), name)) return;
    std::vector<core::Bookmark>* v = ChildrenAt(st->work, parent);
    if (!v) return;
    core::Bookmark f;
    f.isFolder = true;
    f.name = name;
    v->push_back(std::move(f));
    std::vector<int> np = parent;
    np.push_back(static_cast<int>(v->size()) - 1);
    st->dirty = true;
    Rebuild(h, st, &np);
}

static void DoNewSeparator(HWND h, State* st) {
    std::vector<int> p;
    std::vector<int> np;
    if (SelectedPath(h, st, p)) {  // right after the selected entry
        std::vector<int> parent(p.begin(), p.end() - 1);
        std::vector<core::Bookmark>* v = ChildrenAt(st->work, parent);
        if (!v) return;
        v->insert(v->begin() + p.back() + 1, MakeSeparator());
        np = parent;
        np.push_back(p.back() + 1);
    } else {
        st->work.push_back(MakeSeparator());
        np.push_back(static_cast<int>(st->work.size()) - 1);
    }
    st->dirty = true;
    Rebuild(h, st, &np);
}

// "New" button: a folder or a separator.
static void DoNew(HWND h, State* st) {
    HMENU m = CreatePopupMenu();
    if (!m) return;
    AppendMenuW(m, MF_STRING, 1, T(L"Folder…"));
    AppendMenuW(m, MF_STRING, 2, T(L"Separator"));
    RECT rc{};
    GetWindowRect(GetDlgItem(h, IDC_NEWFOLDER), &rc);
    int cmd = ModalTrackPopup(m, rc.left, rc.bottom, h);
    DestroyMenu(m);
    if (cmd == 1) DoNewFolder(h, st);
    else if (cmd == 2) DoNewSeparator(h, st);
}

// A copy (folders with everything inside) right after the original, which keeps the same name.
static void DoDuplicate(HWND h, State* st) {
    std::vector<int> p;
    if (!SelectedPath(h, st, p)) return;
    core::Bookmark* n = NodeAt(st->work, p);
    if (!n) return;
    core::Bookmark copy = *n;
    std::vector<int> parent(p.begin(), p.end() - 1);
    std::vector<core::Bookmark>* v = ChildrenAt(st->work, parent);
    if (!v) return;
    v->insert(v->begin() + p.back() + 1, std::move(copy));
    std::vector<int> np = parent;
    np.push_back(p.back() + 1);
    st->dirty = true;
    Rebuild(h, st, &np);
}

static bool CommitEdits(HWND h, State* st, bool loud);

enum SortKey : int { kKeyName = 1, kKeyAddress, kKeyType, kKeyCurrent };

struct SortOpts {
    int key = kKeyName;
    bool desc = false;
    bool foldersFirst = true;
};

// The host of a web address without "www." ("https://user@www.Example.com:8080/a" -> "example.com").
static std::wstring HostOf(const std::wstring& url) {
    size_t a = url.find(L"://");
    a = a == std::wstring::npos ? 0 : a + 3;
    size_t z = url.find_first_of(L"/?#", a);
    std::wstring host = url.substr(a, z == std::wstring::npos ? std::wstring::npos : z - a);
    size_t at = host.rfind(L'@');
    if (at != std::wstring::npos) host.erase(0, at + 1);
    size_t colon = host.find(L':');
    if (colon != std::wstring::npos) host.erase(colon);
    for (wchar_t& c : host) c = static_cast<wchar_t>(towlower(c));
    if (host.compare(0, 4, L"www.") == 0) host.erase(0, 4);
    return host;
}

struct SortEntry {
    core::Bookmark b;
    std::wstring name, key;
    int rank = 0;
};

// Sorts one run of entries (a separator ends a run, so the groups the user made stay where they are).
static void SortRun(std::vector<core::Bookmark>& v, const SortOpts& o) {
    std::vector<SortEntry> e;
    e.reserve(v.size());
    for (core::Bookmark& b : v) {
        SortEntry x;
        x.name = ItemText(b);
        if (!b.isFolder) {
            bool url = core::ClassifyLink(b.target).kind == core::LinkKind::Url;
            if (o.key == kKeyAddress) x.key = url ? HostOf(b.target) : b.target;
            if (o.key == kKeyType) x.rank = url ? 2 : (LinkPointsToFolder(b) ? 1 : 3);  // folders (rank 0) come first
        }
        x.b = std::move(b);
        e.push_back(std::move(x));
    }
    if (o.key == kKeyCurrent) {
        if (o.desc) std::reverse(e.begin(), e.end());
        if (o.foldersFirst)
            std::stable_partition(e.begin(), e.end(), [](const SortEntry& x) { return x.b.isFolder; });
    } else {
        std::stable_sort(e.begin(), e.end(), [&o](const SortEntry& a, const SortEntry& b) {
            if (o.foldersFirst && a.b.isFolder != b.b.isFolder) return a.b.isFolder;
            int c = a.rank - b.rank;
            if (!c && o.key == kKeyAddress) {
                c = StrCmpLogicalW(a.key.c_str(), b.key.c_str());
                if (!c) c = StrCmpLogicalW(a.b.target.c_str(), b.b.target.c_str());
            }
            if (!c) c = StrCmpLogicalW(a.name.c_str(), b.name.c_str());
            return o.desc ? c > 0 : c < 0;
        });
    }
    v.clear();
    for (SortEntry& x : e) v.push_back(std::move(x.b));
}

// Sorts one list (and, with `recursive`, every folder below it).
static void SortList(std::vector<core::Bookmark>& v, bool recursive, const SortOpts& o) {
    std::vector<core::Bookmark> out, run;
    out.reserve(v.size());
    for (core::Bookmark& b : v) {
        if (IsSeparator(b)) {
            SortRun(run, o);
            for (core::Bookmark& x : run) out.push_back(std::move(x));
            run.clear();
            out.push_back(std::move(b));
        } else {
            run.push_back(std::move(b));
        }
    }
    SortRun(run, o);
    for (core::Bookmark& x : run) out.push_back(std::move(x));
    v = std::move(out);
    if (recursive)
        for (core::Bookmark& b : v)
            if (b.isFolder) SortList(b.children, true, o);
}

static bool SameNode(const core::Bookmark& a, const core::Bookmark& b) {
    return a.isFolder == b.isFolder && a.name == b.name && a.target == b.target && SameTree(a.children, b.children);
}

static bool FindNodePath(const std::vector<core::Bookmark>& v, const core::Bookmark& n, std::vector<int>& path) {
    for (size_t i = 0; i < v.size(); ++i) {
        path.push_back(static_cast<int>(i));
        if (SameNode(v[i], n)) return true;
        if (v[i].isFolder && FindNodePath(v[i].children, n, path)) return true;
        path.pop_back();
    }
    return false;
}

// Menu commands: key * 10 + scope. Scope 1 = this folder, 2 = with its subfolders, 3 = everything.
static void DoSort(HWND h, State* st) {
    CommitEdits(h, st, false);
    std::vector<int> p, folder;  // folder = the one whose entries are sorted ({} is the top level)
    core::Bookmark selected;
    bool has = SelectedPath(h, st, p);
    if (has) {
        core::Bookmark* n = NodeAt(st->work, p);
        if (n) selected = *n;
        folder = p;
        if (!n || !n->isFolder) folder.pop_back();
    }
    bool top = folder.empty();
    HMENU m = CreatePopupMenu();
    if (!m) return;
    const wchar_t* const keyNames[] = {T(L"By name"), T(L"By address (site or path)"), T(L"By type"), T(L"Keep the current order")};
    for (int k = 1; k <= 4; ++k) {
        HMENU sub = CreatePopupMenu();
        if (!sub) continue;
        AppendMenuW(sub, MF_STRING, k * 10 + 1, top ? T(L"Top level") : T(L"This folder"));
        AppendMenuW(sub, MF_STRING, k * 10 + 2, top ? T(L"Top level and every folder") : T(L"This folder and its subfolders"));
        if (!top) AppendMenuW(sub, MF_STRING, k * 10 + 3, T(L"Everything"));
        AppendMenuW(m, MF_POPUP, reinterpret_cast<UINT_PTR>(sub), keyNames[k - 1]);
    }
    RECT rc{};
    GetWindowRect(GetDlgItem(h, IDC_SORT), &rc);
    int cmd = ModalTrackPopup(m, rc.left, rc.bottom, h);
    DestroyMenu(m);  // also destroys the submenus
    if (cmd == 0) return;
    SortOpts o;
    o.key = cmd / 10;
    o.desc = IsDlgButtonChecked(h, IDC_SORTREV) == BST_CHECKED;
    o.foldersFirst = IsDlgButtonChecked(h, IDC_FOLDERSFIRST) == BST_CHECKED;
    int scope = cmd % 10;
    std::vector<core::Bookmark> before = st->work;
    if (scope == 3) {
        SortList(st->work, true, o);
    } else {
        std::vector<core::Bookmark>* v = ChildrenAt(st->work, folder);
        if (!v) return;
        SortList(*v, scope == 2, o);
    }
    if (SameTree(before, st->work)) return;  // nothing moved
    st->dirty = true;
    std::vector<int> np;
    bool found = has && FindNodePath(st->work, selected, np);  // keep the same entry selected
    Rebuild(h, st, found ? &np : (folder.empty() ? nullptr : &folder));
}

// ---- Check links: duplicate and broken bookmarks ----

struct Finding {
    std::vector<int> path;  // position in the manager's working copy (kept up to date while entries are deleted)
    std::wstring last;      // last column: "Set 3" or the problem
    bool preselect = false;
    bool alive = true;
};

struct FindState {
    State* mgr = nullptr;
    HWND mgrDlg = nullptr;
    std::vector<Finding> items;
    bool dups = true, dark = false;
    HBRUSH bg = nullptr, field = nullptr;
    std::wstring info, note;
};

static std::wstring LowerCopy(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(s.data(), static_cast<DWORD>(s.size()));
    return s;
}

// Two addresses that open the same thing give the same key: case, "/" or "\" at the end, "www." and the
// slash direction of paths do not matter.
static std::wstring DuplicateKey(const std::wstring& target) {
    core::LinkSyntax ls = core::ClassifyLink(target);
    if (ls.kind == core::LinkKind::Invalid) return LowerCopy(target);
    std::wstring t = ls.text;
    if (ls.kind == core::LinkKind::Url) {
        size_t p = t.find(L"://");
        size_t hostStart = p == std::wstring::npos ? ls.scheme.size() + 1 : p + 3;
        size_t hostEnd = t.find_first_of(L"/?#", hostStart);
        if (hostEnd == std::wstring::npos) hostEnd = t.size();
        std::wstring head = LowerCopy(t.substr(0, hostEnd));
        if (head.compare(hostStart, 4, L"www.") == 0) head.erase(hostStart, 4);
        std::wstring tail = t.substr(hostEnd);
        while (tail.size() > 1 && tail.back() == L'/') tail.pop_back();
        if (tail == L"/") tail.clear();
        return head + tail;
    }
    if (ls.kind == core::LinkKind::FilePath) t = ExpandVars(t);
    for (wchar_t& c : t)
        if (c == L'/') c = L'\\';
    t = LowerCopy(t);
    while (t.size() > 3 && t.back() == L'\\') t.pop_back();
    return t;
}

using LinkList = std::vector<std::pair<std::vector<int>, core::Bookmark*>>;

static void CollectLinks(std::vector<core::Bookmark>& list, std::vector<int>& path, LinkList& out) {
    for (size_t i = 0; i < list.size(); ++i) {
        path.push_back(static_cast<int>(i));
        if (list[i].isFolder) CollectLinks(list[i].children, path, out);
        else if (!IsSeparator(list[i])) out.emplace_back(path, &list[i]);
        path.pop_back();
    }
}

static std::wstring FolderText(State* st, const std::vector<int>& path) {
    std::wstring r;
    std::vector<int> pre;
    for (size_t k = 0; k + 1 < path.size(); ++k) {
        pre.push_back(path[k]);
        core::Bookmark* n = NodeAt(st->work, pre);
        if (!n) break;
        if (!r.empty()) r += L" \\ ";
        r += n->name;
    }
    return r.empty() ? std::wstring(T(L"(top level)")) : r;
}

static void FindDuplicates(State* st, FindState& fs) {
    LinkList links;
    std::vector<int> path;
    CollectLinks(st->work, path, links);
    std::map<std::wstring, std::vector<size_t>> byKey;
    std::vector<const std::wstring*> order;
    for (size_t i = 0; i < links.size(); ++i) {
        auto ins = byKey.try_emplace(DuplicateKey(links[i].second->target));
        if (ins.second) order.push_back(&ins.first->first);
        ins.first->second.push_back(i);
    }
    int set = 0, extra = 0;
    for (const std::wstring* k : order) {
        const std::vector<size_t>& g = byKey[*k];
        if (g.size() < 2) continue;
        ++set;
        for (size_t j = 0; j < g.size(); ++j) {
            Finding f;
            f.path = links[g[j]].first;
            wchar_t b[32];
            swprintf(b, ARRAYSIZE(b), T(L"Set %d"), set);
            f.last = b;
            f.preselect = j > 0;
            if (j > 0) ++extra;
            fs.items.push_back(std::move(f));
        }
    }
    {
        wchar_t ib[600];
        swprintf(ib, ARRAYSIZE(ib), T(L"%d set(s) of duplicates found. The extra copies are selected: \"Delete selected\" removes them and keeps the first of each set."), set);
        fs.info = ib;
    }
    fs.note = T(L"Compared ignoring capital letters, a final slash and \"www.\". Web pages that differ in the part after the address are not duplicates.");
    (void)extra;
}

static void FindBroken(State* st, FindState& fs, int* skipped) {
    LinkList links;
    std::vector<int> path;
    CollectLinks(st->work, path, links);
    std::map<wchar_t, UINT> driveType;
    *skipped = 0;
    for (auto& l : links) {
        core::LinkSyntax ls = core::ClassifyLink(l.second->target);
        if (ls.kind == core::LinkKind::UncPath) { ++*skipped; continue; }
        if (ls.kind != core::LinkKind::FilePath) continue;  // web links, shell items and file: addresses are not checked
        std::wstring p = ExpandVars(ls.text);
        const wchar_t* problem = nullptr;
        if (p.find(L'%') != std::wstring::npos && ls.text.find(L'%') != std::wstring::npos) {
            problem = T(L"An environment variable in the address is not defined");
        } else if (p.size() >= 3 && p[1] == L':') {
            wchar_t d = static_cast<wchar_t>(towupper(p[0]));
            auto it = driveType.find(d);
            if (it == driveType.end()) {
                wchar_t root[4] = {d, L':', L'\\', 0};
                it = driveType.emplace(d, GetDriveTypeW(root)).first;
            }
            if (it->second != DRIVE_FIXED) { ++*skipped; continue; }  // network, removable or absent drive: may be just offline
            if (GetFileAttributesW(p.c_str()) == INVALID_FILE_ATTRIBUTES) problem = T(L"Does not exist");
        } else {
            ++*skipped;
            continue;
        }
        if (!problem) continue;
        Finding f;
        f.path = l.first;
        f.last = problem;
        fs.items.push_back(std::move(f));
    }
    {
        wchar_t ib[300];
        swprintf(ib, ARRAYSIZE(ib), T(L"%d link(s) point to something that does not exist."), static_cast<int>(fs.items.size()));
        fs.info = ib;
    }
    wchar_t b[200];
    swprintf(b, ARRAYSIZE(b), T(L"Not checked: web links, shell items and %d link(s) on network or removable drives (they may only be offline)."), *skipped);
    fs.note = b;
}

enum : int { IDC_FG_INFO = 401, IDC_FG_LIST, IDC_FG_NOTE, IDC_FG_GOTO, IDC_FG_DELETE };

static void BuildFindTemplate(setdlg::DlgBuilder& d, bool dups) {
    d.Begin(dups ? T(L"Duplicate bookmarks") : T(L"Broken links"), 380, 236, DS_MODALFRAME | DS_SETFONT | WS_POPUP | WS_CAPTION | WS_SYSMENU);
    const DWORD tab = WS_TABSTOP;
    d.Item(setdlg::kAtomStatic, SS_LEFT, 0, 10, 8, 360, 20, IDC_FG_INFO, L"");
    d.ItemClass(L"SysListView32", LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SHAREIMAGELISTS | WS_BORDER | tab, 0, 10, 32, 360, 150, IDC_FG_LIST);
    d.Item(setdlg::kAtomStatic, SS_LEFT, 0, 10, 186, 360, 20, IDC_FG_NOTE, L"");
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 10, 214, 60, 14, IDC_FG_GOTO, T(L"Go to"));
    d.Item(setdlg::kAtomButton, BS_PUSHBUTTON | tab, 0, 76, 214, 80, 14, IDC_FG_DELETE, T(L"Delete selected"));
    d.Item(setdlg::kAtomButton, BS_DEFPUSHBUTTON | tab, 0, 320, 214, 50, 14, IDCANCEL, T(L"Close"));
}

static void FindFill(HWND h, FindState* fs) {
    HWND lv = GetDlgItem(h, IDC_FG_LIST);
    SendMessageW(lv, LVM_DELETEALLITEMS, 0, 0);
    int row = 0;
    for (size_t i = 0; i < fs->items.size(); ++i) {
        Finding& f = fs->items[i];
        if (!f.alive) continue;
        core::Bookmark* n = NodeAt(fs->mgr->work, f.path);
        if (!n) continue;
        std::wstring name = ItemText(*n), folder = FolderText(fs->mgr, f.path);
        LVITEMW it{};
        it.mask = LVIF_TEXT | LVIF_PARAM;
        it.iItem = row;
        it.lParam = static_cast<LPARAM>(i);
        it.pszText = name.data();
        SendMessageW(lv, LVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&it));
        LVITEMW sub{};
        sub.iSubItem = 1;
        sub.pszText = const_cast<wchar_t*>(n->target.c_str());
        SendMessageW(lv, LVM_SETITEMTEXTW, row, reinterpret_cast<LPARAM>(&sub));
        sub.iSubItem = 2;
        sub.pszText = folder.data();
        SendMessageW(lv, LVM_SETITEMTEXTW, row, reinterpret_cast<LPARAM>(&sub));
        sub.iSubItem = 3;
        sub.pszText = f.last.data();
        SendMessageW(lv, LVM_SETITEMTEXTW, row, reinterpret_cast<LPARAM>(&sub));
        if (f.preselect) {
            LVITEMW s{};
            s.stateMask = s.state = LVIS_SELECTED;
            SendMessageW(lv, LVM_SETITEMSTATE, row, reinterpret_cast<LPARAM>(&s));
        }
        ++row;
    }
}

static std::vector<int> FindSelected(HWND h) {
    HWND lv = GetDlgItem(h, IDC_FG_LIST);
    std::vector<int> r;
    for (int i = static_cast<int>(SendMessageW(lv, LVM_GETNEXTITEM, static_cast<WPARAM>(-1), LVNI_SELECTED)); i >= 0;
         i = static_cast<int>(SendMessageW(lv, LVM_GETNEXTITEM, static_cast<WPARAM>(i), LVNI_SELECTED)))
        r.push_back(i);
    return r;
}

static size_t FindIndexOfRow(HWND h, int row) {
    LVITEMW it{};
    it.mask = LVIF_PARAM;
    it.iItem = row;
    SendMessageW(GetDlgItem(h, IDC_FG_LIST), LVM_GETITEMW, 0, reinterpret_cast<LPARAM>(&it));
    return static_cast<size_t>(it.lParam);
}

static void FindDeleteSelected(HWND h, FindState* fs) {
    std::vector<int> rows = FindSelected(h);
    if (rows.empty()) return;
    std::map<std::vector<int>, std::vector<int>> deleted;  // parent -> deleted indexes
    for (int r : rows) {
        Finding& f = fs->items[FindIndexOfRow(h, r)];
        std::vector<int> parent(f.path.begin(), f.path.end() - 1);
        deleted[parent].push_back(f.path.back());
        f.alive = false;
    }
    // Deepest folders first: erasing in a folder renumbers its later siblings, which would break the paths (old numbering)
    // of the folders still to be processed if a shallower one went before.
    std::vector<std::vector<int>> order;
    for (auto& kv : deleted) order.push_back(kv.first);
    std::stable_sort(order.begin(), order.end(), [](const std::vector<int>& x, const std::vector<int>& y) { return x.size() > y.size(); });
    for (const auto& key : order) {
        auto& idxs = deleted[key];
        std::sort(idxs.begin(), idxs.end());
        idxs.erase(std::unique(idxs.begin(), idxs.end()), idxs.end());
        std::vector<core::Bookmark>* v = ChildrenAt(fs->mgr->work, key);
        if (!v) continue;
        for (auto it = idxs.rbegin(); it != idxs.rend(); ++it)
            if (*it >= 0 && static_cast<size_t>(*it) < v->size()) v->erase(v->begin() + *it);
    }
    int left = 0;
    // Every level of a path can move: an entry after a deleted one moved up, whatever folder the deletion happened in
    // (a finding in a later sibling folder of a deleted entry has that folder's index shifted). The keys of `deleted`
    // are in the old numbering, so each level is looked up with the old prefix. A finding inside a deleted folder is gone.
    for (Finding& f : fs->items) {
        if (!f.alive) continue;
        const std::vector<int> orig = f.path;
        for (size_t k = 0; k < orig.size() && f.alive; ++k) {
            std::vector<int> parent(orig.begin(), orig.begin() + static_cast<std::ptrdiff_t>(k));
            auto it = deleted.find(parent);
            if (it == deleted.end()) continue;
            if (std::binary_search(it->second.begin(), it->second.end(), orig[k])) {
                f.alive = false;  // this entry, or the folder that holds it, was deleted
                break;
            }
            f.path[k] -= static_cast<int>(std::lower_bound(it->second.begin(), it->second.end(), orig[k]) - it->second.begin());
        }
        if (f.alive) ++left;
    }
    fs->mgr->dirty = true;
    Rebuild(fs->mgrDlg, fs->mgr, nullptr);
    if (fs->dups) {  // a set with one entry left is no longer a duplicate
        std::map<std::wstring, int> perSet;
        for (Finding& f : fs->items)
            if (f.alive) ++perSet[f.last];
        for (Finding& f : fs->items)
            if (f.alive && perSet[f.last] < 2) { f.alive = false; --left; }
    }
    if (left <= 0) {
        EndDialog(h, IDCANCEL);
        return;
    }
    FindFill(h, fs);
    for (Finding& f : fs->items) f.preselect = false;
}

static void FindGoTo(HWND h, FindState* fs) {
    std::vector<int> rows = FindSelected(h);
    if (rows.empty()) return;
    std::vector<int> path = fs->items[FindIndexOfRow(h, rows[0])].path;
    EndDialog(h, IDCANCEL);
    if (!fs->mgr->filter.empty()) SetDlgItemTextW(fs->mgrDlg, IDC_SEARCH, L"");  // the entry may be hidden by the search
    ItemAtPath(fs->mgr, TreeOf(fs->mgrDlg), path, true);
    SetFocus(TreeOf(fs->mgrDlg));
}

// The header of a list is drawn by the system theme, which leaves its text black in dark mode: the list asks its
// parent (here: itself) before drawing each title, so only the text colour is changed.
static LRESULT CALLBACK DarkHeaderSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR) {
    if (msg == WM_NOTIFY) {
        NMHDR* nh = reinterpret_cast<NMHDR*>(lp);
        if (nh->code == static_cast<UINT>(NM_CUSTOMDRAW) && nh->hwndFrom == reinterpret_cast<HWND>(SendMessageW(hwnd, LVM_GETHEADER, 0, 0))) {
            NMCUSTOMDRAW* cd = reinterpret_cast<NMCUSTOMDRAW*>(lp);
            if (cd->dwDrawStage == CDDS_PREPAINT) return CDRF_NOTIFYITEMDRAW;
            if (cd->dwDrawStage == CDDS_ITEMPREPAINT) {
                SetTextColor(cd->hdc, RGB(240, 240, 240));
                return CDRF_NEWFONT;
            }
        }
    } else if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, DarkHeaderSubclass, id);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

static INT_PTR CALLBACK FindDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    FindState* fs = reinterpret_cast<FindState*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    if (g_msgForceClose && msg == g_msgForceClose) {
        EndDialog(h, IDCANCEL);
        return TRUE;
    }
    switch (msg) {
        case WM_INITDIALOG: {
            fs = reinterpret_cast<FindState*>(lp);
            SetWindowLongPtrW(h, GWLP_USERDATA, lp);
            HWND lv = GetDlgItem(h, IDC_FG_LIST);
            SendMessageW(lv, LVM_SETEXTENDEDLISTVIEWSTYLE, 0, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_LABELTIP);
            SetDlgItemTextW(h, IDC_FG_INFO, fs->info.c_str());
            SetDlgItemTextW(h, IDC_FG_NOTE, fs->note.c_str());
            RECT rc{};
            GetClientRect(lv, &rc);
            int w = rc.right - GetSystemMetrics(SM_CXVSCROLL);
            const wchar_t* heads[4] = {T(L"Name"), T(L"Address"), T(L"Folder"), fs->dups ? T(L"Set") : T(L"Problem")};
            const int pct[4] = {24, 36, 22, 18};
            for (int c = 0; c < 4; ++c) {
                LVCOLUMNW col{};
                col.mask = LVCF_TEXT | LVCF_WIDTH;
                col.pszText = const_cast<wchar_t*>(heads[c]);
                col.cx = w * pct[c] / 100;
                SendMessageW(lv, LVM_INSERTCOLUMNW, c, reinterpret_cast<LPARAM>(&col));
            }
            FindFill(h, fs);
            setdlg::StyleDialog(h, fs->dark);
            setdlg::ModernButtons(h, fs->dark);
            if (fs->dark) {
                setdlg::MakeDark(h);
                SendMessageW(lv, LVM_SETBKCOLOR, 0, RGB(45, 45, 45));
                SendMessageW(lv, LVM_SETTEXTBKCOLOR, 0, RGB(45, 45, 45));
                SendMessageW(lv, LVM_SETTEXTCOLOR, 0, RGB(240, 240, 240));
                ThemeWindow(reinterpret_cast<HWND>(SendMessageW(lv, LVM_GETHEADER, 0, 0)), L"DarkMode_ItemsView");
                SetWindowSubclass(lv, DarkHeaderSubclass, 1, 0);
            } else {
                ThemeWindow(lv, L"Explorer");
            }
            const setdlg::TipDef defs[] = {
                {IDC_FG_LIST, T(L"Select one or more entries. Double-click or Go to shows the first selected one in the manager.")},
                {IDC_FG_GOTO, T(L"Closes this window and selects the first selected entry in the manager tree.")},
                {IDC_FG_DELETE, T(L"Removes the selected entries from the manager. Nothing is final until you press OK in the manager; Cancel there discards it.")},
                {IDCANCEL, T(L"Closes this window.")},
            };
            setdlg::AttachTips(h, fs->dark, defs, ARRAYSIZE(defs));
            HWND owner = GetWindow(h, GW_OWNER);
            RECT wr{}, orc{};
            GetWindowRect(h, &wr);
            if (owner && GetWindowRect(owner, &orc)) {
                int x = orc.left + ((orc.right - orc.left) - (wr.right - wr.left)) / 2;
                int y = orc.top + ((orc.bottom - orc.top) - (wr.bottom - wr.top)) / 2;
                SetWindowPos(h, nullptr, std::max(x, 0), std::max(y, 0), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
            }
            return TRUE;
        }
        case WM_DRAWITEM:
            return setdlg::OnDrawItem(h, lp);
        case WM_CTLCOLORDLG:
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN:
            if (fs && fs->dark) {
                HDC dc = reinterpret_cast<HDC>(wp);
                SetTextColor(dc, RGB(240, 240, 240));
                SetBkColor(dc, RGB(32, 32, 32));
                return reinterpret_cast<INT_PTR>(fs->bg);
            }
            break;
        case WM_NOTIFY: {
            NMHDR* nh = reinterpret_cast<NMHDR*>(lp);
            if (fs && nh->idFrom == IDC_FG_LIST && nh->code == static_cast<UINT>(NM_DBLCLK)) {
                FindGoTo(h, fs);
                return TRUE;
            }
            break;
        }
        case WM_COMMAND:
            if (!fs) break;
            switch (LOWORD(wp)) {
                case IDC_FG_GOTO: FindGoTo(h, fs); return TRUE;
                case IDC_FG_DELETE: FindDeleteSelected(h, fs); return TRUE;
                case IDOK:
                case IDCANCEL: EndDialog(h, IDCANCEL); return TRUE;
            }
            break;
    }
    return FALSE;
}

static void DoCheck(HWND h, State* st) {
    CommitEdits(h, st, false);
    HMENU m = CreatePopupMenu();
    if (!m) return;
    AppendMenuW(m, MF_STRING, 1, T(L"Find duplicate bookmarks…"));
    AppendMenuW(m, MF_STRING, 2, T(L"Find broken links…"));
    RECT rc{};
    GetWindowRect(GetDlgItem(h, IDC_CHECK), &rc);
    int cmd = ModalTrackPopup(m, rc.left, rc.bottom, h);
    DestroyMenu(m);
    if (cmd == 0) return;
    FindState fs;
    fs.mgr = st;
    fs.mgrDlg = h;
    fs.dups = cmd == 1;
    fs.dark = st->dark;
    int skipped = 0;
    HCURSOR oldCursor = SetCursor(LoadCursorW(nullptr, IDC_WAIT));
    if (fs.dups) FindDuplicates(st, fs);
    else FindBroken(st, fs, &skipped);
    SetCursor(oldCursor);
    if (fs.items.empty()) {
        std::wstring t = fs.dups ? T(L"No duplicate bookmarks found.") : T(L"No broken links found.");
        if (!fs.dups && skipped > 0) t += L"\n\n" + fs.note;
        ModalMsgBox(h, t.c_str(), T(L"Check links"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    if (fs.dark) {
        fs.bg = CreateSolidBrush(RGB(32, 32, 32));
        fs.field = CreateSolidBrush(RGB(45, 45, 45));
    }
    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);
    setdlg::DlgBuilder b;
    BuildFindTemplate(b, fs.dups);
    ModalDialog(b.Finish(), h, FindDlgProc, reinterpret_cast<LPARAM>(&fs));
    if (fs.bg) DeleteObject(fs.bg);
    if (fs.field) DeleteObject(fs.field);
    UpdateTitleAndButtons(h, st);
}

static void DoDelete(HWND h, State* st) {
    std::vector<int> p;
    if (!SelectedPath(h, st, p)) return;
    core::Bookmark* n = NodeAt(st->work, p);
    if (!n) return;
    if (n->isFolder) {
        int links = CountLinks(*n);
        wchar_t msg[300];
        swprintf(msg, ARRAYSIZE(msg), T(L"Delete the folder \"%.100ls\" and the %d bookmark(s) in it?"), n->name.c_str(), links);
        if (links > 0 && ModalMsgBox(h, msg, T(L"Delete folder"), MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES) return;
    }
    std::vector<int> parent(p.begin(), p.end() - 1);
    std::vector<core::Bookmark>* v = ChildrenAt(st->work, parent);
    if (!v) return;
    v->erase(v->begin() + p.back());
    std::vector<int> np = parent;
    if (!v->empty()) np.push_back(std::min<int>(p.back(), static_cast<int>(v->size()) - 1));
    st->dirty = true;
    Rebuild(h, st, np.empty() ? nullptr : &np);
}

static std::wstring Trimmed(std::wstring t) {
    size_t a = t.find_first_not_of(L" \t"), z = t.find_last_not_of(L" \t");
    return a == std::wstring::npos ? std::wstring() : t.substr(a, z - a + 1);
}

// Applies what is typed in the Name / Address boxes to the selected entry (nothing happens when it is unchanged).
// An address that cannot be used is refused: `loud` says whether to tell the user. Returns false when refused.
static bool CommitEdits(HWND h, State* st, bool loud) {
    if (st->busy) return true;
    std::vector<int> p;
    if (!SelectedPath(h, st, p)) return true;
    core::Bookmark* n = NodeAt(st->work, p);
    if (!n || IsSeparator(*n)) return true;
    std::wstring name = Trimmed(ClampName(GetText(h, IDC_NAME)));
    std::wstring target = n->target;
    if (n->isFolder) {
        if (name.empty()) {
            if (loud) ModalMsgBox(h, T(L"A folder needs a name."), T(L"Bookmark manager"), MB_OK | MB_ICONINFORMATION);
            return false;
        }
    } else {
        std::wstring addr = Trimmed(GetText(h, IDC_ADDR));
        if (addr != n->target) {
            LinkCheck lc = ValidateLink(addr);
            if (!lc.ok) {
                if (loud) {
                    std::wstring msg = std::wstring(T(L"This address cannot be used: ")) + T(lc.reason);
                    ModalMsgBox(h, msg.c_str(), T(L"Bookmark manager"), MB_OK | MB_ICONINFORMATION);
                    SetFocus(GetDlgItem(h, IDC_ADDR));
                }
                return false;
            }
            target = StoredForm(lc.normalized);
        }
    }
    if (name == n->name && target == n->target) return true;
    if (n->isFolder && name != n->name) st->folderRenames.emplace_back(n->name, name);
    n->name = name;
    n->target = target;
    st->dirty = true;
    HWND tree = TreeOf(h);
    HTREEITEM it = Next(tree, TVGN_CARET, nullptr);
    if (it) {  // update the row in place (no rebuild: this also runs while the selection is changing)
        std::wstring text = ItemText(*n);
        TVITEMW tv{};
        tv.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
        tv.hItem = it;
        tv.pszText = const_cast<wchar_t*>(text.c_str());
        tv.iImage = tv.iSelectedImage = ItemIcon(*n);
        SendMessageW(tree, TVM_SETITEMW, 0, reinterpret_cast<LPARAM>(&tv));
    }
    SetWindowTextW(h, T(L"Bookmark manager - unsaved changes"));
    return true;
}

static bool DoSave(HWND h, State* st) {
    if (!g_store) return false;
    g_store->RefreshIfChanged();
    if (!SameTree(g_store->Snapshot(), st->baseline)) {
        if (ModalMsgBox(h, T(L"The bookmarks were changed elsewhere (another window or the star button) while this window was open.\n\nSaving will replace those changes with what you see here. Save anyway?"),
                        T(L"Bookmark manager"), MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES)
            return false;
    }
    std::vector<core::Bookmark> data = st->work;
    bool ok = g_store->Mutate([&](std::vector<core::Bookmark>& t) {
        t = std::move(data);
        return true;
    });
    if (!ok) {
        ModalMsgBox(h, T(L"The bookmarks could not be saved: the list is too large. Delete some bookmarks and try again."), T(L"Bookmark manager"), MB_OK | MB_ICONERROR);
        return false;
    }
    for (const auto& r : st->folderRenames) CustomIconRenameFolder(r.first, r.second);
    st->folderRenames.clear();
    st->baseline = st->work;
    st->dirty = false;
    BroadcastBars(kBarRebuild | kBarStar);
    UpdateTitleAndButtons(h, st);
    return true;
}

// Returns false when the user cancels.
static bool AskSaveIfDirty(HWND h, State* st, const wchar_t* text) {
    if (!st->dirty) return true;
    int r = ModalMsgBox(h, text, T(L"Bookmark manager"), MB_YESNOCANCEL | MB_ICONQUESTION);
    if (r == IDCANCEL) return false;
    if (r == IDYES) return DoSave(h, st);
    return true;
}

static void ReloadFromStore(HWND h, State* st) {
    if (g_store) {
        g_store->RefreshIfChanged();
        st->work = g_store->Snapshot();
    }
    st->baseline = st->work;
    st->dirty = false;
    st->folderRenames.clear();
    Rebuild(h, st, nullptr);
}

static bool ContainsNoCase(const std::wstring& hay, const std::wstring& needle) {
    auto eq = [](wchar_t a, wchar_t b) { return towlower(a) == towlower(b); };
    return std::search(hay.begin(), hay.end(), needle.begin(), needle.end(), eq) != hay.end();
}

struct FindCtx {
    const std::wstring* needle;
    long cur;      // index (depth-first) of the current selection, -1 if none
    bool inclusive;
    long counter = 0;
    std::vector<int> firstHit, nextHit;
    bool haveFirst = false, haveNext = false;
};

static void FindWalk(const std::vector<core::Bookmark>& v, std::vector<int>& path, FindCtx& c) {
    for (size_t i = 0; i < v.size(); ++i) {
        const core::Bookmark& b = v[i];
        path.push_back(static_cast<int>(i));
        long idx = c.counter++;
        if (!IsSeparator(b) && (ContainsNoCase(b.name, *c.needle) || (!b.isFolder && ContainsNoCase(b.target, *c.needle)))) {
            if (!c.haveFirst) {
                c.firstHit = path;
                c.haveFirst = true;
            }
            if (!c.haveNext && (c.inclusive ? idx >= c.cur : idx > c.cur)) {
                c.nextHit = path;
                c.haveNext = true;
            }
        }
        if (b.isFolder) FindWalk(b.children, path, c);
        path.pop_back();
        if (c.haveNext) return;
    }
}

static long DfsIndexOf(const std::vector<core::Bookmark>& v, const std::vector<int>& target, std::vector<int>& path, long& counter) {
    for (size_t i = 0; i < v.size(); ++i) {
        path.push_back(static_cast<int>(i));
        long idx = counter++;
        if (path == target) return idx;
        if (v[i].isFolder) {
            long r = DfsIndexOf(v[i].children, target, path, counter);
            if (r >= 0) return r;
        }
        path.pop_back();
    }
    return -1;
}

static void DoFind(HWND h, State* st, bool inclusive, bool quiet = false) {
    std::wstring needle = GetText(h, IDC_SEARCH);
    if (needle.empty()) return;
    FindCtx c;
    c.needle = &needle;
    c.inclusive = inclusive;
    c.cur = -1;
    std::vector<int> sel;
    if (SelectedPath(h, st, sel)) {
        std::vector<int> path;
        long counter = 0;
        c.cur = DfsIndexOf(st->work, sel, path, counter);
    }
    std::vector<int> path;
    FindWalk(st->work, path, c);
    const std::vector<int>* hit = c.haveNext ? &c.nextHit : c.haveFirst ? &c.firstHit : nullptr;
    if (!hit) {
        if (!quiet) MessageBeep(MB_ICONEXCLAMATION);
        return;
    }
    ItemAtPath(st, TreeOf(h), *hit, true);
}

// The search box was edited: the list shows only what matches, inside the folders that hold it.
static void ApplyFilter(HWND h, State* st) {
    std::wstring needle = GetText(h, IDC_SEARCH);
    size_t a = needle.find_first_not_of(L" \t"), z = needle.find_last_not_of(L" \t");
    needle = a == std::wstring::npos ? L"" : needle.substr(a, z - a + 1);
    if (needle == st->filter) return;
    HWND tree = TreeOf(h);
    std::vector<int> sel;
    bool hasSel = SelectedPath(h, st, sel);
    if (st->filter.empty() && !needle.empty()) {
        st->savedExp.clear();
        CollectExpanded(st, tree, Next(tree, TVGN_ROOT, nullptr), st->savedExp);
    }
    bool clearing = needle.empty();
    st->filter = needle;
    ComputeVisible(st);
    std::set<std::vector<int>> exp = clearing ? st->savedExp : st->anc;
    Rebuild(h, st, hasSel ? &sel : nullptr, &exp);
    if (!clearing) DoFind(h, st, true, true);
}

// ---- Drag and drop inside the tree ----

static void ClearDropVisuals(HWND tree) {
    SendMessageW(tree, TVM_SELECTITEM, TVGN_DROPHILITE, 0);
    SendMessageW(tree, TVM_SETINSERTMARK, FALSE, 0);
}

static DropTarget ComputeDrop(HWND h, State* st, POINT ptTree) {
    HWND tree = TreeOf(h);
    DropTarget d;
    TVHITTESTINFO ht{};
    ht.pt = ptTree;
    HTREEITEM item = reinterpret_cast<HTREEITEM>(SendMessageW(tree, TVM_HITTEST, 0, reinterpret_cast<LPARAM>(&ht)));
    RECT rc{};
    GetClientRect(tree, &rc);
    if (!PtInRect(&rc, ptTree)) return d;
    if (!item || !(ht.flags & (TVHT_ONITEM | TVHT_ONITEMRIGHT | TVHT_ONITEMINDENT | TVHT_ONITEMBUTTON))) {
        d.valid = true;  // empty area: the end of the top level
        d.mode = kDropNone;
        return d;
    }
    const std::vector<int>* p = PathOf(st, tree, item);
    if (!p || p->empty()) return d;
    RECT ir{};
    *reinterpret_cast<HTREEITEM*>(&ir) = item;
    if (!SendMessageW(tree, TVM_GETITEMRECT, TRUE, reinterpret_cast<LPARAM>(&ir))) return d;
    core::Bookmark* n = NodeAt(st->work, *p);
    if (!n) return d;
    int hgt = ir.bottom - ir.top, q = std::max(hgt / 4, 2);
    DropMode mode;
    if (ptTree.y < ir.top + q) mode = kDropBefore;
    else if (ptTree.y > ir.bottom - q) mode = kDropAfter;
    else mode = n->isFolder ? kDropInto : (ptTree.y < ir.top + hgt / 2 ? kDropBefore : kDropAfter);
    std::vector<int> parent(p->begin(), p->end() - 1);
    bool expanded = (SendMessageW(tree, TVM_GETITEMSTATE, reinterpret_cast<WPARAM>(item), TVIS_EXPANDED) & TVIS_EXPANDED) != 0;
    d.item = item;
    d.mode = mode;
    if (mode == kDropInto) {
        d.parent = *p;
        d.index = -1;
    } else if (mode == kDropAfter && n->isFolder && expanded && !n->children.empty()) {
        d.parent = *p;  // right under an open folder = its first entry
        d.index = 0;
    } else if (mode == kDropBefore) {
        d.parent = parent;
        d.index = p->back();
    } else {
        d.parent = parent;
        d.index = p->back() + 1;
    }
    d.valid = !(!st->dragPath.empty() && IsPrefixPath(st->dragPath, d.parent) && NodeAt(st->work, st->dragPath) &&
                NodeAt(st->work, st->dragPath)->isFolder);
    return d;
}

static void ShowDrop(HWND h, State* st, const DropTarget& d) {
    HWND tree = TreeOf(h);
    ClearDropVisuals(tree);
    if (d.valid && d.item) {
        if (d.mode == kDropInto) SendMessageW(tree, TVM_SELECTITEM, TVGN_DROPHILITE, reinterpret_cast<LPARAM>(d.item));
        else SendMessageW(tree, TVM_SETINSERTMARK, d.mode == kDropAfter ? TRUE : FALSE, reinterpret_cast<LPARAM>(d.item));
    }
    UpdateWindow(tree);
    st->drop = d;
}

static void UpdateDrag(HWND h, State* st) {
    HWND tree = TreeOf(h);
    POINT pt;
    GetCursorPos(&pt);
    MgrGhostMove(st->ghost, pt, st->ghostW, st->ghostH);
    ScreenToClient(tree, &pt);
    DropTarget d = ComputeDrop(h, st, pt);
    if (d.valid != st->drop.valid || d.item != st->drop.item || d.mode != st->drop.mode) ShowDrop(h, st, d);
    else st->drop = d;
}

static void EndDrag(HWND h, State* st, bool commit) {
    if (!st->dragging) return;
    HWND tree = TreeOf(h);
    st->dragging = false;
    KillTimer(h, 1);
    if (st->ghost) DestroyWindow(st->ghost);
    st->ghost = nullptr;
    ReleaseCapture();
    ClearDropVisuals(tree);
    InvalidateRect(tree, nullptr, TRUE);  // wipe anything the drag image left behind
    UpdateWindow(tree);
    DropTarget d = st->drop;
    std::vector<int> src = st->dragPath;
    st->drop = DropTarget();
    st->dragPath.clear();
    if (!commit || !d.valid) return;
    std::vector<int> np;
    if (MoveTo(st->work, src, d.parent, d.index, &np)) {
        st->dirty = true;
        Rebuild(h, st, &np);
    }
}

static void BeginDrag(HWND h, State* st, HTREEITEM item) {
    HWND tree = TreeOf(h);
    const std::vector<int>* p = PathOf(st, tree, item);
    if (!p) return;
    st->dragPath = *p;
    SendMessageW(tree, TVM_SELECTITEM, TVGN_CARET, reinterpret_cast<LPARAM>(item));
    core::Bookmark* n = NodeAt(st->work, st->dragPath);
    if (!n) return;
    int idx = ItemIcon(*n);
    if (idx == I_IMAGECALLBACK) idx = LinkIconIndex(st, *n);
    HICON icon = st->il ? ImageList_GetIcon(st->il, idx, ILD_NORMAL) : nullptr;
    POINT pt;
    GetCursorPos(&pt);
    st->ghost = MgrGhostCreate(ItemText(*n), icon, st->dark, pt, &st->ghostW, &st->ghostH);
    if (icon) DestroyIcon(icon);
    st->dragging = true;
    st->drop = DropTarget();
    SetCapture(h);
    SetTimer(h, 1, 60, nullptr);
}

static void DragTick(HWND h, State* st) {
    if (!st->dragging) return;
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        EndDrag(h, st, false);
        return;
    }
    HWND tree = TreeOf(h);
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(tree, &pt);
    RECT rc{};
    GetClientRect(tree, &rc);
    int e = 18;
    if (pt.x >= rc.left && pt.x < rc.right && (pt.y < rc.top + e || pt.y > rc.bottom - e)) {
        SendMessageW(tree, WM_VSCROLL, pt.y < rc.top + e ? SB_LINEUP : SB_LINEDOWN, 0);
        UpdateWindow(tree);
    }
    UpdateDrag(h, st);
}

static void DoImportExport(HWND h, State* st, bool import) {
    if (!CommitEdits(h, st, true)) return;
    if (!AskSaveIfDirty(h, st, import ? T(L"Import adds to the saved bookmarks. Save your changes first?") : T(L"Export writes the saved bookmarks. Save your changes first?")))
        return;
    if (st->dirty && import) return;  // answered "No": keep the unsaved changes untouched
    if (import) {
        ImportBookmarks(h);
        ReloadFromStore(h, st);
    } else {
        ExportBookmarks(h);
    }
}

static void AttachManagerTips(HWND h, bool dark) {
    const setdlg::TipDef defs[] = {
        {IDC_SEARCH, T(L"Type part of a name or address: the list shows only the matching bookmarks, inside the folders that hold them (a folder whose name matches shows all its content). Press Enter to jump to the next match. Empty the box to see everything again.")},
        {IDC_UP, T(L"Moves the selected entry one place up inside its folder.")},
        {IDC_DOWN, T(L"Moves the selected entry one place down inside its folder.")},
        {IDC_TOP, T(L"Moves the selected entry to the first place of its folder.")},
        {IDC_BOTTOM, T(L"Moves the selected entry to the last place of its folder.")},
        {IDC_NEWFOLDER, T(L"New folder: created inside the selected folder, or next to the selected bookmark, and named by you. New separator: a thin line right after the selected entry, to group bookmarks on the bar and in menus. F2 renames the selected entry.")},
        {IDC_DUPLICATE, T(L"Makes a copy of the selected bookmark or folder (with everything inside it) right after it.")},
        {IDC_DELETE, T(L"Deletes the selected bookmark or folder (Delete key), with everything inside it. Nothing is final until you press OK.")},
        {IDC_SORT, T(L"Sorts by name, address or type, in this folder, in it and its subfolders, or everywhere. \"Keep the current order\" only applies the two boxes below.")},
        {IDC_SORTREV, T(L"Reverses the order chosen in Sort (Z-A, last to first). With \"Keep the current order\" it turns the list around.")},
        {IDC_CHECK, T(L"Looks for duplicate bookmarks (same address) or for links to files and folders that no longer exist, and lets you delete them or jump to them.")},
        {IDC_FOLDERSFIRST, T(L"Puts folders before bookmarks when sorting. Turn it off to mix them by the chosen criterion.")},
        {IDC_NAMELBL, T(L"The text shown on the bar and in menus. A bookmark with an empty name shows its address.")},
        {IDC_NAME, T(L"The text shown on the bar and in menus. A bookmark with an empty name shows its address. Applied when you leave the box or press Enter.")},
        {IDC_ADDRLBL, T(L"Web address, folder path, file or program the bookmark opens. Folders do not have one.")},
        {IDC_ADDR, T(L"Web address, folder path, file or program the bookmark opens. Applied when you leave the box or press Enter; an address that cannot be used is refused.")},
        {IDC_IMPORT, T(L"Adds bookmarks from an HTML file (Firefox, Chrome, Edge) inside a new folder \"Imported bookmarks\".")},
        {IDC_EXPORT, T(L"Writes all saved bookmarks to an HTML file that browsers can import.")},
        {IDOK, T(L"Saves every change made in this window and closes it.")},
        {IDCANCEL, T(L"Closes this window and discards the changes (it asks first if there are unsaved ones).")},
    };
    setdlg::AttachTips(h, dark, defs, ARRAYSIZE(defs));
}

static void ApplyDark(HWND h, State* st) {
    setdlg::MakeDark(h);
    HWND tree = TreeOf(h);
    SendMessageW(tree, TVM_SETBKCOLOR, 0, static_cast<LPARAM>(setdlg::CardColor(true)));
    SendMessageW(tree, TVM_SETTEXTCOLOR, 0, RGB(240, 240, 240));
    SendMessageW(tree, TVM_SETLINECOLOR, 0, RGB(120, 120, 120));
    (void)st;
}

static INT_PTR Done(HWND h, LONG_PTR v) {
    SetWindowLongPtrW(h, DWLP_MSGRESULT, v);
    return TRUE;
}

// ---- Branches of the tree: the same look as the "Move to" list of the bookmark menus (a chevron before the folder icon with its
// own space, dotted branches that stop short of it). The tree has no buttons of its own: the chevrons are drawn after each item
// and a click on one opens or closes the folder.
struct TreeGeo {
    int level = 0, iconLeft = 0, iconW = 0, step = 0;
    RECT row{}, chev{};
    bool kids = false, open = false;
};

static bool TreeGeometry(HWND tree, HTREEITEM hi, TreeGeo& g) {
    int dpi = static_cast<int>(GetDpiForWindow(tree));
    RECT row{}, txt{};
    *reinterpret_cast<HTREEITEM*>(&row) = hi;
    *reinterpret_cast<HTREEITEM*>(&txt) = hi;
    if (!SendMessageW(tree, TVM_GETITEMRECT, FALSE, reinterpret_cast<LPARAM>(&row))) return false;
    if (!SendMessageW(tree, TVM_GETITEMRECT, TRUE, reinterpret_cast<LPARAM>(&txt))) return false;
    g.row = row;
    g.iconW = GetSystemMetrics(SM_CXSMICON);
    g.step = MulDiv(20, dpi, 96);
    g.iconLeft = txt.left - g.iconW - MulDiv(2, dpi, 96);
    g.level = 0;
    for (HTREEITEM p = reinterpret_cast<HTREEITEM>(SendMessageW(tree, TVM_GETNEXTITEM, TVGN_PARENT, reinterpret_cast<LPARAM>(hi))); p;
         p = reinterpret_cast<HTREEITEM>(SendMessageW(tree, TVM_GETNEXTITEM, TVGN_PARENT, reinterpret_cast<LPARAM>(p))))
        ++g.level;
    TVITEMW tv{};
    tv.mask = TVIF_HANDLE | TVIF_CHILDREN | TVIF_STATE;
    tv.hItem = hi;
    tv.stateMask = TVIS_EXPANDED;
    if (SendMessageW(tree, TVM_GETITEMW, 0, reinterpret_cast<LPARAM>(&tv))) {
        g.kids = tv.cChildren != 0;
        g.open = (tv.state & TVIS_EXPANDED) != 0;
    }
    int sz = MulDiv(9, dpi, 96) | 1, cx = g.iconLeft - MulDiv(11, dpi, 96), cy = (row.top + row.bottom) / 2;
    g.chev = RECT{cx - sz / 2, cy - sz / 2, cx - sz / 2 + sz, cy - sz / 2 + sz};
    return true;
}

static HTREEITEM TreeNext(HWND tree, UINT code, HTREEITEM hi) {
    return reinterpret_cast<HTREEITEM>(SendMessageW(tree, TVM_GETNEXTITEM, code, reinterpret_cast<LPARAM>(hi)));
}

static void DrawTreeBranches(State* st, HWND tree, HDC dc, HTREEITEM hi) {
    TreeGeo g;
    if (!TreeGeometry(tree, hi, g)) return;
    int dpi = static_cast<int>(GetDpiForWindow(tree)), lw = std::max(1, MulDiv(1, dpi, 96));
    COLORREF bk = static_cast<COLORREF>(SendMessageW(tree, TVM_GETBKCOLOR, 0, 0));
    COLORREF tx = static_cast<COLORREF>(SendMessageW(tree, TVM_GETTEXTCOLOR, 0, 0));
    if (bk == static_cast<COLORREF>(-1)) bk = GetSysColor(COLOR_WINDOW);
    if (tx == static_cast<COLORREF>(-1)) tx = GetSysColor(COLOR_WINDOWTEXT);
    HBRUSH br = CreateSolidBrush(setdlg::MixColor(bk, tx, 0.5));
    auto dot = [&](int x0, int y0, int x1, int y1) {
        RECT r{x0, y0, x1, y1};
        FillRect(dc, &r, br);
    };
    auto vline = [&](int lx, int y0, int y1) {  // dotted
        y0 = std::max<int>(y0, g.row.top);
        y1 = std::min<int>(y1, g.row.bottom);
        for (int yy = y0; yy < y1; yy += 2 * lw) dot(lx, yy, lx + lw, std::min(yy + lw, y1));
    };
    auto hline = [&](int x0, int x1, int ly) {
        for (int xx = x0; xx < x1; xx += 2 * lw) dot(xx, ly, std::min(xx + lw, x1), ly + lw);
    };
    if (g.level >= 1) {
        int a = g.level - 1;
        for (HTREEITEM anc = TreeNext(tree, TVGN_PARENT, hi); anc && a >= 1; anc = TreeNext(tree, TVGN_PARENT, anc), --a)
            if (TreeNext(tree, TVGN_NEXT, anc)) vline(g.iconLeft - (g.level - a + 1) * g.step + g.iconW / 2, g.row.top, g.row.bottom);
        bool last = TreeNext(tree, TVGN_NEXT, hi) == nullptr;
        int lx = g.iconLeft - g.step + g.iconW / 2, my = (g.row.top + g.row.bottom) / 2;
        int vEnd = last ? my + lw : static_cast<int>(g.row.bottom), gap = MulDiv(2, dpi, 96), hEnd = g.iconLeft - MulDiv(2, dpi, 96);
        if (g.kids) {  // the branch stops short of the chevron, which keeps its own space
            vline(lx, g.row.top, std::min<int>(vEnd, g.chev.top - gap));
            if (vEnd > g.chev.bottom + gap) vline(lx, g.chev.bottom + gap, vEnd);
            hline(g.chev.right + gap, hEnd, my);
        } else {
            vline(lx, g.row.top, vEnd);
            hline(lx, hEnd, my);
        }
    }
    DeleteObject(br);
    if (g.kids) {
        HGDIOBJ old = st->chev ? SelectObject(dc, st->chev) : nullptr;
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, tx);
        RECT r = g.chev;
        DrawTextW(dc, st->chev ? (g.open ? L"\uE70D" : L"\uE76C") : (g.open ? L"v" : L"›"), 1, &r,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
        if (old) SelectObject(dc, old);
    }
}

static INT_PTR HandleNotify(HWND h, State* st, NMHDR* nh) {
    if (nh->idFrom != IDC_TREE) return FALSE;
    HWND tree = TreeOf(h);
    if (nh->code == static_cast<UINT>(NM_CUSTOMDRAW)) {
        auto* cd = reinterpret_cast<NMTVCUSTOMDRAW*>(nh);
        switch (cd->nmcd.dwDrawStage) {
            case CDDS_PREPAINT: return Done(h, CDRF_NOTIFYITEMDRAW);
            case CDDS_ITEMPREPAINT: return Done(h, CDRF_NOTIFYPOSTPAINT);
            case CDDS_ITEMPOSTPAINT: DrawTreeBranches(st, tree, cd->nmcd.hdc, reinterpret_cast<HTREEITEM>(cd->nmcd.dwItemSpec)); return Done(h, CDRF_DODEFAULT);
        }
        return Done(h, CDRF_DODEFAULT);
    }
    if (nh->code == static_cast<UINT>(NM_CLICK)) {  // a click on a chevron opens or closes the folder
        DWORD pos = GetMessagePos();
        POINT pt{static_cast<short>(LOWORD(pos)), static_cast<short>(HIWORD(pos))};
        ScreenToClient(tree, &pt);
        TVHITTESTINFO ht{};
        ht.pt = pt;
        HTREEITEM hi = reinterpret_cast<HTREEITEM>(SendMessageW(tree, TVM_HITTEST, 0, reinterpret_cast<LPARAM>(&ht)));
        if (!hi) {  // left of the icon the tree may report no item: look at the same row further right
            ht.pt.x = pt.x + MulDiv(60, static_cast<int>(GetDpiForWindow(tree)), 96);
            hi = reinterpret_cast<HTREEITEM>(SendMessageW(tree, TVM_HITTEST, 0, reinterpret_cast<LPARAM>(&ht)));
        }
        TreeGeo g;
        if (hi && TreeGeometry(tree, hi, g) && g.kids) {
            int pad = MulDiv(3, static_cast<int>(GetDpiForWindow(tree)), 96);
            RECT hit{g.chev.left - pad, g.row.top, g.chev.right + pad, g.row.bottom};
            if (PtInRect(&hit, pt)) {
                SendMessageW(tree, TVM_EXPAND, TVE_TOGGLE, reinterpret_cast<LPARAM>(hi));
                return Done(h, TRUE);
            }
        }
        return Done(h, FALSE);
    }
    switch (nh->code) {
        case TVN_ITEMEXPANDINGW: {
            NMTREEVIEWW* nm = reinterpret_cast<NMTREEVIEWW*>(nh);
            if (nm->action == TVE_EXPAND) Populate(st, tree, nm->itemNew.hItem);
            return Done(h, FALSE);
        }
        case TVN_SELCHANGINGW:
            if (!st->busy && !CommitEdits(h, st, true)) return Done(h, TRUE);  // keep the selection until the address is fixed
            return Done(h, FALSE);
        case TVN_GETDISPINFOW: {
            NMTVDISPINFOW* di = reinterpret_cast<NMTVDISPINFOW*>(nh);
            if (di->item.mask & (TVIF_IMAGE | TVIF_SELECTEDIMAGE)) {
                size_t i = static_cast<size_t>(di->item.lParam);
                core::Bookmark* n = i < st->paths.size() ? NodeAt(st->work, st->paths[i]) : nullptr;
                int idx = (n && !IsSeparator(*n) && (!n->isFolder || HasCustomIcon(true, n->name, n->target))) ? LinkIconIndex(st, *n) : 2;
                di->item.iImage = di->item.iSelectedImage = idx;
                di->item.mask |= TVIF_DI_SETITEM;  // remembered by the tree: asked only once
            }
            return TRUE;
        }
        case TVN_SELCHANGEDW:
            if (!st->busy) UpdateTitleAndButtons(h, st);
            return TRUE;
        case TVN_BEGINDRAGW:
            BeginDrag(h, st, reinterpret_cast<NMTREEVIEWW*>(nh)->itemNew.hItem);
            return TRUE;
        case TVN_BEGINLABELEDITW: {
            {
                NMTVDISPINFOW* bd = reinterpret_cast<NMTVDISPINFOW*>(nh);
                size_t bi = static_cast<size_t>(bd->item.lParam);
                core::Bookmark* bn = bi < st->paths.size() ? NodeAt(st->work, st->paths[bi]) : nullptr;
                if (bn && IsSeparator(*bn)) return Done(h, TRUE);  // nothing to rename
            }
            HWND ed = reinterpret_cast<HWND>(SendMessageW(tree, TVM_GETEDITCONTROL, 0, 0));
            if (ed) SendMessageW(ed, EM_LIMITTEXT, 512, 0);
            return Done(h, FALSE);
        }
        case TVN_ENDLABELEDITW: {
            NMTVDISPINFOW* di = reinterpret_cast<NMTVDISPINFOW*>(nh);
            if (!di->item.pszText || !*di->item.pszText) return Done(h, FALSE);
            const std::vector<int>* p = PathOf(st, tree, di->item.hItem);
            core::Bookmark* n = p ? NodeAt(st->work, *p) : nullptr;
            if (!n) return Done(h, FALSE);
            if (n->isFolder && n->name != ClampName(di->item.pszText)) st->folderRenames.emplace_back(n->name, ClampName(di->item.pszText));
            n->name = ClampName(di->item.pszText);
            st->dirty = true;
            PostMessageW(h, WM_APP + 1, 0, 0);  // refresh the edit boxes once the label editing is over
            return Done(h, TRUE);
        }
        case TVN_KEYDOWN: {
            NMTVKEYDOWN* kd = reinterpret_cast<NMTVKEYDOWN*>(nh);
            if (kd->wVKey == VK_DELETE) DoDelete(h, st);
            else if (kd->wVKey == VK_F2) {
                HTREEITEM it = Next(tree, TVGN_CARET, nullptr);
                if (it) SendMessageW(tree, TVM_EDITLABELW, 0, reinterpret_cast<LPARAM>(it));
            }
            return TRUE;
        }
    }
    return FALSE;
}

static INT_PTR CALLBACK DlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    State* st = reinterpret_cast<State*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    if (g_msgForceClose && msg == g_msgForceClose) {  // the mod unloads: leave without asking about unsaved changes
        EndDialog(h, IDCANCEL);
        return TRUE;
    }
    switch (msg) {
        case WM_INITDIALOG: {
            st = reinterpret_cast<State*>(lp);
            SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
            g_dlg = h;
            HWND tree = TreeOf(h);
            int sz = GetSystemMetrics(SM_CXSMICON);
            st->il = ImageList_Create(sz, sz, ILC_COLOR32 | ILC_MASK, 3, 32);
            if (st->il) {
                HICON folder = SharedFolderIcon(), url = SharedUrlIcon();
                HICON file = GenericIcon(L"file.dat", FILE_ATTRIBUTE_NORMAL);
                HICON icons[3] = {folder, url, file ? file : url};
                for (HICON ic : icons) ImageList_ReplaceIcon(st->il, -1, ic ? ic : LoadIconW(nullptr, IDI_APPLICATION));
                if (file) DestroyIcon(file);
                SendMessageW(tree, TVM_SETIMAGELIST, TVSIL_NORMAL, reinterpret_cast<LPARAM>(st->il));
            }
            SendMessageW(tree, TVM_SETEXTENDEDSTYLE, TVS_EX_DOUBLEBUFFER | TVS_EX_FADEINOUTEXPANDOS, TVS_EX_DOUBLEBUFFER | TVS_EX_FADEINOUTEXPANDOS);
            {
                int dpi = static_cast<int>(GetDpiForWindow(h));
                SendMessageW(tree, TVM_SETINDENT, static_cast<WPARAM>(MulDiv(20, dpi, 96)), 0);  // the same indent as the "Move to" list
                if (HDC fdc = GetDC(h)) {
                    PCWSTR face = FontExists(fdc, L"Segoe Fluent Icons") ? L"Segoe Fluent Icons" : FontExists(fdc, L"Segoe MDL2 Assets") ? L"Segoe MDL2 Assets" : nullptr;
                    if (face)
                        st->chev = CreateFontW(-MulDiv(12, dpi, 96), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                               CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
                    ReleaseDC(h, fdc);
                }
            }
            if (!st->dark) ThemeWindow(tree, L"Explorer");
            SetPropW(GetDlgItem(h, IDC_SEARCH), setdlg::kPropCue, const_cast<wchar_t*>(T(L"Search bookmarks (name or address)")));  // drawn by the mod (see ModernCtlProc)
            CheckDlgButton(h, IDC_FOLDERSFIRST, BST_CHECKED);
            SendDlgItemMessageW(h, IDC_NAME, EM_LIMITTEXT, 512, 0);
            SendDlgItemMessageW(h, IDC_ADDR, EM_LIMITTEXT, 2083, 0);
            if (st->dark) ApplyDark(h, st);
            else SendMessageW(tree, TVM_SETBKCOLOR, 0, static_cast<LPARAM>(setdlg::CardColor(false)));
            setdlg::StyleDialog(h, st->dark);
            setdlg::ModernButtons(h, st->dark);
            {  // the title in a large semi-bold font
                HFONT base = reinterpret_cast<HFONT>(SendMessageW(h, WM_GETFONT, 0, 0));
                LOGFONTW lf{};
                if (base && GetObjectW(base, sizeof(lf), &lf)) {
                    lf.lfWeight = 600;
                    lf.lfHeight = lf.lfHeight * 2;
                    st->head = CreateFontIndirectW(&lf);
                    SendDlgItemMessageW(h, IDC_HEADER, WM_SETFONT, reinterpret_cast<WPARAM>(st->head), TRUE);
                }
            }
            AttachManagerTips(h, st->dark);
            // the line that shows where a dragged entry lands: accent colour (or the text colour with the accent off)
            SendMessageW(tree, TVM_SETINSERTMARKCOLOR, 0,
                         static_cast<LPARAM>(GetSettings().useAccent ? GetAccentColor(st->dark) : (st->dark ? RGB(240, 240, 240) : RGB(28, 28, 28))));
            Layout(h);
            ReloadFromStore(h, st);
            HWND owner = GetWindow(h, GW_OWNER);
            RECT rc{}, orc{};
            GetWindowRect(h, &rc);
            if (owner && GetWindowRect(owner, &orc)) {
                int x = orc.left + ((orc.right - orc.left) - (rc.right - rc.left)) / 2;
                int y = orc.top + ((orc.bottom - orc.top) - (rc.bottom - rc.top)) / 2;
                SetWindowPos(h, nullptr, std::max(x, 0), std::max(y, 0), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
            }
            SetFocus(tree);
            return FALSE;  // we set the focus ourselves
        }
        case WM_ERASEBKGND:  // the page and its cards
            setdlg::PaintPage(h, reinterpret_cast<HDC>(wp), st && st->dark);
            return TRUE;
        case WM_SIZE:
            Layout(h);
            return TRUE;
        case WM_GETMINMAXINFO: {
            MINMAXINFO* mm = reinterpret_cast<MINMAXINFO*>(lp);
            mm->ptMinTrackSize.x = 560;
            mm->ptMinTrackSize.y = std::max(440, MulDiv(500, static_cast<int>(GetDpiForWindow(h)), 96));  // the whole column of buttons must fit
            return TRUE;
        }
        case WM_DRAWITEM:
            return setdlg::OnDrawItem(h, lp);
        case WM_CTLCOLORSTATIC: {  // the labels sit directly on the page or the card
            HDC dc = reinterpret_cast<HDC>(wp);
            {
                int cid = GetDlgCtrlID(reinterpret_cast<HWND>(lp));
                if (cid == IDC_NAME || cid == IDC_ADDR || cid == IDC_SEARCH) {  // a disabled edit box is also asked for here
                    if (!(st && st->dark)) break;
                    SetTextColor(dc, IsWindowEnabled(reinterpret_cast<HWND>(lp)) ? RGB(240, 240, 240) : RGB(130, 130, 130));
                    SetBkColor(dc, RGB(45, 45, 45));
                    return reinterpret_cast<INT_PTR>(st->field);
                }
            }
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, (st && st->dark) ? RGB(240, 240, 240) : RGB(27, 27, 27));
            return reinterpret_cast<INT_PTR>(GetStockObject(NULL_BRUSH));
        }
        case WM_CTLCOLORDLG:
        case WM_CTLCOLORBTN:
            if (st && st->dark) {
                HDC dc = reinterpret_cast<HDC>(wp);
                SetTextColor(dc, RGB(240, 240, 240));
                SetBkColor(dc, RGB(32, 32, 32));
                return reinterpret_cast<INT_PTR>(st->bg);
            }
            break;
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            if (st && st->dark) {
                HDC dc = reinterpret_cast<HDC>(wp);
                SetTextColor(dc, RGB(240, 240, 240));
                SetBkColor(dc, RGB(45, 45, 45));
                return reinterpret_cast<INT_PTR>(st->field);
            }
            break;
        case WM_NOTIFY:
            if (st) return HandleNotify(h, st, reinterpret_cast<NMHDR*>(lp));
            break;
        case WM_APP + 1:
            if (st) UpdateTitleAndButtons(h, st);
            return TRUE;
        case WM_MOUSEMOVE:
            if (st && st->dragging) UpdateDrag(h, st);
            return TRUE;
        case WM_LBUTTONUP:
            if (st && st->dragging) EndDrag(h, st, true);
            return TRUE;
        case WM_CAPTURECHANGED:
            if (st && st->dragging && reinterpret_cast<HWND>(lp) != h) EndDrag(h, st, false);
            return TRUE;
        case WM_TIMER:
            if (st && wp == 1) DragTick(h, st);
            return TRUE;
        case WM_COMMAND:
            if (!st) break;
            if (HIWORD(wp) == EN_CHANGE && LOWORD(wp) == IDC_SEARCH) {
                ApplyFilter(h, st);
                InvalidateRect(GetDlgItem(h, IDC_SEARCH), nullptr, TRUE);  // the placeholder text goes away / comes back
                return TRUE;
            }
            if (HIWORD(wp) == EN_KILLFOCUS && (LOWORD(wp) == IDC_NAME || LOWORD(wp) == IDC_ADDR)) {
                CommitEdits(h, st, false);  // leaving a box applies it
                return TRUE;
            }
            switch (LOWORD(wp)) {
                case IDOK: {  // Enter in a box does what that box is for; the OK button saves and closes
                    HWND f = GetFocus();
                    if (f == GetDlgItem(h, IDC_SEARCH)) DoFind(h, st, false);
                    else if (f == GetDlgItem(h, IDC_NAME) || f == GetDlgItem(h, IDC_ADDR)) CommitEdits(h, st, true);
                    else if (f != TreeOf(h) && CommitEdits(h, st, true) && (!st->dirty || DoSave(h, st))) EndDialog(h, IDOK);
                    return TRUE;
                }
                case IDCANCEL:
                    if (st->dragging) {
                        EndDrag(h, st, false);
                        return TRUE;
                    }
                    if (st->dirty && ModalMsgBox(h, T(L"Discard your changes?"), T(L"Bookmark manager"), MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES)
                        return TRUE;
                    EndDialog(h, IDCANCEL);
                    return TRUE;
                // After a button changed the tree, the focus goes back to it so that the selection stays highlighted.
                case IDC_UP: DoMoveStep(h, st, -1); SetFocus(TreeOf(h)); return TRUE;
                case IDC_DOWN: DoMoveStep(h, st, 1); SetFocus(TreeOf(h)); return TRUE;
                case IDC_TOP: DoMoveEnd(h, st, true); SetFocus(TreeOf(h)); return TRUE;
                case IDC_BOTTOM: DoMoveEnd(h, st, false); SetFocus(TreeOf(h)); return TRUE;
                case IDC_NEWFOLDER: DoNew(h, st); SetFocus(TreeOf(h)); return TRUE;
                case IDC_DELETE: DoDelete(h, st); SetFocus(TreeOf(h)); return TRUE;
                case IDC_DUPLICATE: DoDuplicate(h, st); SetFocus(TreeOf(h)); return TRUE;
                case IDC_SORT: DoSort(h, st); SetFocus(TreeOf(h)); return TRUE;
                case IDC_CHECK: DoCheck(h, st); SetFocus(TreeOf(h)); return TRUE;
                case IDC_IMPORT: DoImportExport(h, st, true); return TRUE;
                case IDC_EXPORT: DoImportExport(h, st, false); return TRUE;
            }
            break;
        case WM_DESTROY:
            setdlg::EraseCards(h);
            if (st && st->head) {
                DeleteObject(st->head);
                st->head = nullptr;
            }
            if (st && st->chev) {
                DeleteObject(st->chev);
                st->chev = nullptr;
            }
            if (st && st->ghost) DestroyWindow(st->ghost);
            if (st) st->ghost = nullptr;
            g_dlg = nullptr;
            break;
    }
    return FALSE;
}

}  // namespace orgdlg

static void ShowManagerDialog(HWND owner) {
    if (!g_store) return;
    if (orgdlg::g_open.exchange(true)) {
        HWND open = orgdlg::g_dlg;
        if (open && IsWindow(open)) SetForegroundWindow(open);
        return;
    }
    struct Release { ~Release() { orgdlg::g_open = false; } } release;
    try {
        INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_TREEVIEW_CLASSES | ICC_STANDARD_CLASSES};
        InitCommonControlsEx(&icc);
        setdlg::DlgBuilder b;
        orgdlg::BuildTemplate(b);
        orgdlg::State st;
        st.dark = ResolveDarkTheme(GetSettings().theme);
        if (st.dark) {
            st.bg = CreateSolidBrush(RGB(32, 32, 32));
            st.field = CreateSolidBrush(RGB(45, 45, 45));
        }
        ModalDialog(b.Finish(), owner, orgdlg::DlgProc, reinterpret_cast<LPARAM>(&st));
        if (st.il) ImageList_Destroy(st.il);
        if (st.bg) DeleteObject(st.bg);
        if (st.field) DeleteObject(st.field);
    } catch (...) {
        ReportFailure(L"ShowManagerDialog");
    }
}

static void ExecuteAction(BarState* s, const Action& a) {
    if (!s->fc || !s->hwnd || !g_store) return;
    HWND frame = s->fc->frame;
    HWND self = s->hwnd;
    bool ok = false;
    switch (a.kind) {
        case ActKind::Navigate: {
            ok = NavigateToTarget(frame, self, a.node.target, a.openMode);
            if (GetSettings().diagnostics)
                Wh_Log(L"Navigate to %s (%s): %s", a.node.target.c_str(),
                       a.openMode == 1 ? L"new tab" : a.openMode == 2 ? L"new window" : L"this tab",
                       ok ? L"started" : L"failed");
            if (!ok) MessageBeep(MB_ICONEXCLAMATION);
            return;
        }
        case ActKind::Rename: {
            std::wstring name = a.node.name.empty() ? a.node.target : a.node.name;
            if (!PromptText(frame, T(L"Rename"), a.node.folder ? T(L"Folder name:") : T(L"Bookmark name:"), name)) return;
            ok = g_store->Mutate([&](std::vector<core::Bookmark>& t) { return RenameNode(t, a.node, name); });
            if (ok && a.node.folder && name != a.node.name) CustomIconRenameFolder(a.node.name, name);  // its icon follows
            break;
        }
        case ActKind::Delete: {
            if (a.node.folder) {
                std::vector<core::Bookmark> snap = g_store->Snapshot();
                core::Bookmark* n = FindExpected(snap, a.node);
                int count = n ? CountLinks(*n) : 0;
                if (count > 0) {
                    wchar_t msg[1200];
                    swprintf(msg, 1200, T(L"Delete the folder \"%ls\" and the %d bookmark(s) inside it?"),
                             ClampName(a.node.name).c_str(), count);
                    if (ModalMsgBox(frame, msg, T(L"Delete folder"), MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES)
                        return;
                }
            }
            ok = g_store->Mutate([&](std::vector<core::Bookmark>& t) { return DeleteNode(t, a.node); });
            if (ok && !a.reopen.empty() && IsWindow(self) && s->hwnd) {  // stay in the menu, as a browser does
                BroadcastBars(kBarRebuild | kBarStar);
                HandleBarFlags(s, kBarRebuild | kBarStar);  // this bar needs the new list before its menus are rebuilt
                ReopenMenus(s, a.reopen);
                return;
            }
            break;
        }
        case ActKind::NewFolder: {
            std::wstring name = T(L"New folder");
            if (!PromptText(frame, T(L"New folder"), T(L"Folder name:"), name)) return;
            ok = g_store->Mutate(
                [&](std::vector<core::Bookmark>& t) { return AddFolder(t, a.hasNode ? &a.node : nullptr, name); });
            break;
        }
        case ActKind::NewSeparator:
            ok = g_store->Mutate([&](std::vector<core::Bookmark>& t) { return AddSeparator(t, a.hasNode ? &a.node : nullptr); });
            break;
        case ActKind::ChangeIcon: {
            if (!a.hasNode) return;
            std::wstring spec;
            if (!ChooseIconSpec(frame, CustomIconSpec(a.node.folder, a.node.name, a.node.target), spec)) return;
            if (!IsWindow(self) || !s->hwnd || !s->fc) return;
            if (!CustomIconSet(a.node.folder, a.node.name, a.node.target, spec)) {
                ModalMsgBox(frame, T(L"There is no room for more custom icons. Reset some of them first."), T(L"Change icon"), MB_OK | MB_ICONINFORMATION);
                return;
            }
            ok = true;  // the bars are rebuilt below and load the new icon
            break;
        }
        case ActKind::ResetIcon:
            if (!a.hasNode) return;
            CustomIconReset(a.node.folder, a.node.name, a.node.target);
            ok = true;
            break;
        case ActKind::SaveTabs: {
            int tabCount = 0;
            std::vector<std::pair<std::wstring, std::wstring>> tabs = CollectFrameTabs(frame, &tabCount);
            if (!IsWindow(self) || !s->hwnd || !s->fc) return;  // the window went away while the shell was asked
            if (GetSettings().diagnostics) Wh_Log(L"Save open tabs: %d tab(s) found, %d bookmarkable", tabCount, static_cast<int>(tabs.size()));
            if (tabs.empty()) {
                ModalMsgBox(frame, T(L"None of the open tabs shows a location that can be bookmarked."), T(L"Save open tabs"), MB_OK | MB_ICONINFORMATION);
                return;
            }
            SYSTEMTIME st{};
            GetLocalTime(&st);
            wchar_t def[80];
            swprintf(def, ARRAYSIZE(def), T(L"Tabs %04d-%02d-%02d %02d:%02d:%02d"), st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
            std::wstring name = def;
            wchar_t label[96];
            swprintf(label, ARRAYSIZE(label), T(L"Folder name (%d tab(s) will be saved):"), static_cast<int>(tabs.size()));
            if (!PromptText(frame, T(L"Save open tabs"), label, name)) return;
            if (!IsWindow(self) || !s->hwnd || !s->fc) return;
            name = ClampName(name);
            ok = g_store->Mutate([&](std::vector<core::Bookmark>& t) {
                core::Bookmark f;
                f.isFolder = true;
                f.name = name;
                for (const auto& e : tabs) {
                    core::Bookmark b;
                    b.name = e.second;
                    b.target = e.first;
                    f.children.push_back(std::move(b));
                }
                t.push_back(std::move(f));
                return true;
            });
            break;
        }
        case ActKind::MoveTo:
            ok = g_store->Mutate([&](std::vector<core::Bookmark>& t) { return MoveNode(t, a.node, a.dest); });
            break;
        case ActKind::Duplicate: {  // a copy right after the original (a folder is copied with everything inside)
            if (a.node.path.empty()) return;
            std::vector<int> parent(a.node.path.begin(), a.node.path.end() - 1);
            int at = a.node.path.back() + 1;
            ok = g_store->Mutate([&](std::vector<core::Bookmark>& t) { return MoveNodeAt(t, a.node, parent, at, true); });
            break;
        }
        case ActKind::Import:
            ImportBookmarks(frame);
            return;
        case ActKind::Export:
            ExportBookmarks(frame);
            return;
        case ActKind::Settings:
            ShowSettingsDialog(frame);
            return;
        case ActKind::Manager:
            ShowManagerDialog(frame);
            return;
        case ActKind::Undo:
        case ActKind::Redo:
            if (g_store && (a.kind == ActKind::Undo ? g_store->Undo() : g_store->Redo())) BroadcastBars(kBarRebuild | kBarStar);
            else MessageBeep(MB_ICONEXCLAMATION);
            return;
        case ActKind::OpenAll: {
            std::vector<core::Bookmark> snap = g_store->Snapshot();
            core::Bookmark* n = FindExpected(snap, a.node);
            std::vector<std::wstring> targets;
            if (n && n->isFolder)
                for (const core::Bookmark& c : n->children)
                    if (!c.isFolder && !IsSeparator(c)) targets.push_back(c.target);
            if (targets.empty()) {
                MessageBeep(MB_ICONEXCLAMATION);
                return;
            }
            Settings st = GetSettings();
            int allMode = a.openMode == 2 ? 2 : 1;  // new windows, or new tabs
            if (st.confirmDrop && static_cast<int>(targets.size()) >= st.confirmDropLimit) {
                wchar_t msg[600];
                swprintf(msg, 600, allMode == 2 ? T(L"Open the %d bookmarks of \"%ls\" in new windows?") : T(L"Open the %d bookmarks of \"%ls\" in new tabs?"),
                         static_cast<int>(targets.size()), ClampName(a.node.name).c_str());
                if (ModalMsgBox(frame, msg, allMode == 2 ? T(L"Open all in a new window") : T(L"Open all in tabs"), MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES) return;
                if (!IsWindow(self) || !s->hwnd || !s->fc) return;
            }
            if (st.diagnostics) Wh_Log(L"Open all: %d bookmark(s) of \"%ls\"", static_cast<int>(targets.size()), a.node.name.c_str());
            s->openQueue = std::move(targets);
            s->queueMode = allMode;
            PumpOpenQueue(s);
            return;
        }
    }
    if (!ok) {
        Wh_Log(L"The change was not saved (the list changed elsewhere, or it is full)");
        MessageBeep(MB_ICONHAND);
    }
    BroadcastBars(kBarRebuild | kBarStar);
}

// ---- Drag and drop: shared types ----
//
// Two kinds of drags end up here. Bookmarks dragged inside the bar or its menus are handled by our own loop (the
// bar or the top menu holds the mouse capture and reports moves). Things dragged in from other windows (files,
// folders, links) arrive through OLE: the bar and every bookmark menu window is a drop target. Both feed the same
// "where would it land" computation (DropDest), which also drives the indicator that is drawn.

struct DropDest {
    bool valid = false;
    std::vector<int> folder;  // destination folder ({} = the bar itself)
    int index = -1;           // position inside that folder, -1 = at the end
    enum Vis { None, Line, Box } vis = None;
    bool onBar = true;
    int itemIdx = -1;  // bar item or menu entry the pointer is over
    int part = 1;      // 0 before, 1 into, 2 after
    const void* menu = nullptr;  // the MenuWnd, when not on the bar
    RECT rc{};                   // indicator, in client coordinates of the bar or the menu window
    bool opensOnRest = false;    // hovering opens this folder's menu
};

struct DragState {  // a bookmark being dragged inside the bar or its menus
    bool active = false;
    NodeRef src;
    HWND bar = nullptr;
    POINT downPt{};
    HWND ghost = nullptr;   // the preview that follows the pointer
    bool outside = false;   // the pointer is away from the bar and its menus
    bool deleting = false;  // ... and dropping here would delete the bookmark
    bool openTab = false;   // ... or open it in a new tab (over Explorer's tab strip, or Ctrl held outside the window)
    int openMode = 1;       // 1 new tab, 2 new window
    int srcFolder = -1;     // the dragged bookmark points to a folder (1), does not (0), not checked yet (-1)
    bool copyOut = false;   // ... or it is over a folder view of Explorer: dropping copies it there
    int gw = 0, gh = 0;
    bool deletingShown = false;   // the preview is painted in its deletion look
    // Windows-style preview: what is drawn, kept for the whole drag so a repaint never loads anything again
    int style = 0;                // 0 compact, 1 Windows style
    HICON iconSmall = nullptr;    // owned
    HICON iconBig = nullptr;      // owned, may stay null (the small one is then scaled)
    std::wstring name;            // the dragged entry
    std::wstring action;          // what dropping here does ("" = nothing to say)
    std::wstring glyph;           // Segoe Fluent Icons glyph that goes with it
    std::vector<int> destFolder;  // the folder `destName` belongs to
    std::wstring destName;
    bool destKnown = false;
    std::wstring outName;         // name of the Explorer folder under the pointer (copy out), refreshed a few times a second
    DWORD outTick = 0;
};
constexpr PCWSTR kGhostClass = L"WHBM_DragImage";
static bool g_ghostClassRegistered = false;

constexpr UINT_PTR kDragTimerId = 5;    // bar timer while a bookmark is dragged: Esc and pointer polling
constexpr UINT_PTR kExtTimerId = 7;     // bar timer while something is dragged in from outside: leave detection
constexpr DWORD kRestOpenMs = 500;      // resting on a folder this long opens it
constexpr size_t kMaxDropItems = 500;

static thread_local DragState tl_drag;
static thread_local DropDest tl_drop;  // what is drawn as the drop indicator (bar and menus read it while painting)
static thread_local bool tl_extActive = false;  // an OLE drag from another window is over our windows
static thread_local DWORD tl_extTick = 0;

struct DropItem {
    std::wstring target, name;
};
struct PendingDrop {
    bool importTree = false;  // Shift: a dropped folder becomes a folder of bookmarks with its shortcuts
    std::vector<DropItem> items;
    std::vector<int> folder;
    int index = -1;
};
static thread_local PendingDrop tl_pendingDrop;
static thread_local bool tl_hasPendingDrop = false;

static void DragUpdate(POINT screenPt);
static void DragEnd(bool commit);
static void DragCancel();
static HWND DefViewAt(POINT pt);
static bool ResolveDropFolder(POINT pt, std::wstring& path);
static void StartCopyOut(BarState* s, const NodeRef& src, POINT pt);
static void DragTick();
static void BeginDragFromMenu(struct MenuMgr* m, const NodeRef& src, POINT pt);
static void RegisterDropWindow(HWND h, bool isBar);
static void DrawDropMark(HDC dc, const DropDest& d, COLORREF col, int thick, int radius);
static void RevokeDropWindow(HWND h);

// ---- Menus: drawn by the mod, so they stack like Firefox's (a context menu opens over the folder menu) ----
//
// Native popup menus cannot be stacked reliably, so bookmark menus are small owner-managed popup windows
// (never activated, so Explorer keeps the focus). One manager per UI thread owns the stack of open menus, takes the
// mouse capture and watches the keyboard with a thread hook while menus are open. Choosing an entry closes every
// menu and then posts the action to the bar, which runs it (rename dialogs and navigation never run inside the
// menu code).

constexpr wchar_t kMenuClass[] = L"WHBM_Menu";
static bool g_menuClassRegistered = false;
constexpr UINT_PTR kMenuHoverTimer = 1;  // timer on the root menu: open a submenu after hovering
constexpr UINT_PTR kMenuFocusTimer = 2;  // timer on the root menu: close everything when Explorer loses focus

static void FillRectColor(HDC dc, const RECT& rc, COLORREF c);
static void DrawRoundedBg(HDC dc, const RECT& rc, COLORREF c, int radius);

struct MItem {
    enum Kind { Link, Folder, Cmd, Sep } kind = Cmd;
    int depth = -1;       // "Move to" list: level in the folder tree (0 = the bar itself), -1 for any other entry
    bool treeKids = false, collapsed = false, hidden = false;  // "Move to" list: has sub-folders / they are folded away / this entry is folded away
    std::vector<char> cont;  // "Move to" list: for the levels 1..depth, whether that folder has a following sibling (tree lines)
    std::wstring text;
    HICON icon = nullptr;
    bool enabled = true;
    bool checked = false;
    bool hasAction = false;
    Action act;
    bool hasRef = false;  // bookmark entries: the context menu can act on them
    NodeRef ref;
    std::vector<MItem> sub;
    bool hasSub = false;
    bool lazy = false;  // a bookmark folder (or a "More…" entry) whose entries are built when its submenu opens
    bool iconShared = false;  // the icon belongs to the shared cache: never destroyed with the entry
    bool iconOnly = false;    // a button of the row of icons at the top of a context menu (its text is the tooltip)
    size_t moreFrom = static_cast<size_t>(-1);  // "More…": index of the first entry it continues with, inside folder morePath
    std::vector<int> morePath;
};

struct MenuModel {
    std::vector<MItem> items;
    std::vector<core::Bookmark> tree;  // the list this menu was built from (submenus are built from it when they open)
    bool hasDrop = false;  // a drop on empty space of this menu appends to dropFolder
    std::vector<int> dropFolder;
    static void Destroy(std::vector<MItem>& v) {
        for (MItem& it : v) {
            if (it.icon && !it.iconShared) DestroyIcon(it.icon);
            Destroy(it.sub);
        }
    }
    ~MenuModel() { Destroy(items); }
};

// One level of a menu. The limits apply to each menu on its own (a folder opens its own budget), so a big folder does not
// take the icons or the entries of the ones next to it. Folder and web-link icons are cheap; local items ask the shell.
constexpr size_t kMenuLevelEntries = 600;
constexpr int kMenuLevelShellIcons = 150;

static void BuildBookmarkItems(MenuModel& m, std::vector<MItem>& out, const std::vector<core::Bookmark>& nodes,
                               std::vector<int>& path, size_t from) {
    size_t entries = 0;
    int shellIcons = kMenuLevelShellIcons;
    for (size_t i = from; i < nodes.size(); ++i) {
        if (entries >= kMenuLevelEntries) {  // the rest goes into a submenu of its own
            MItem more;
            wchar_t label[48];
            swprintf(label, ARRAYSIZE(label), T(L"More… (%u)"), static_cast<unsigned>(nodes.size() - i));
            more.text = label;
            more.hasSub = true;
            more.lazy = true;
            more.moreFrom = i;
            more.morePath = path;
            out.push_back(std::move(more));
            break;
        }
        ++entries;
        const core::Bookmark& b = nodes[i];
        path.push_back(static_cast<int>(i));
        if (IsSeparator(b)) {  // a line; the context menu and dragging still reach it through its reference
            MItem sp;
            sp.kind = MItem::Sep;
            sp.hasRef = true;
            sp.ref = MakeRef(b, path);
            out.push_back(std::move(sp));
            path.pop_back();
            continue;
        }
        MItem it;
        it.text = b.name.empty() ? b.target : b.name;
        for (wchar_t& c : it.text)
            if (c < 32) c = L' ';
        it.hasRef = true;
        it.ref = MakeRef(b, path);
        HICON customIcon = nullptr;
        if (shellIcons > 0 && HasCustomIcon(b.isFolder, b.name, b.target)) {
            --shellIcons;
            customIcon = LoadBookmarkIcon(b);
        }
        if (customIcon) {
            it.icon = customIcon;
        } else if (b.isFolder) {
            it.icon = SharedFolderIcon();
            it.iconShared = it.icon != nullptr;
        } else if (core::ClassifyLink(b.target).kind == core::LinkKind::Url) {
            it.icon = SharedUrlIcon();
            it.iconShared = it.icon != nullptr;
        } else if (shellIcons > 0) {
            --shellIcons;
            it.icon = LoadBookmarkIcon(b);
        }
        if (b.isFolder) {
            it.kind = MItem::Folder;
            it.hasSub = true;
            if (b.children.empty()) {
                MItem e;
                e.text = T(L"(Empty)");
                e.enabled = false;
                it.sub.push_back(std::move(e));
            } else {
                it.lazy = true;
            }
        } else {
            it.kind = MItem::Link;
            it.hasAction = true;
            it.act.kind = ActKind::Navigate;
            it.act.hasNode = true;
            it.act.node = it.ref;
        }
        out.push_back(std::move(it));
        path.pop_back();
    }
}

// Builds the entries of a folder entry the first time its submenu is needed.
static void EnsureSub(MenuModel& m, MItem& it) {
    if (!it.lazy) return;
    it.lazy = false;
    if (it.moreFrom != static_cast<size_t>(-1)) {  // "More…": the next part of the same folder
        std::vector<int> mp = it.morePath;
        std::vector<core::Bookmark>* all = ChildrenAt(m.tree, mp);
        if (all && it.moreFrom < all->size()) BuildBookmarkItems(m, it.sub, *all, mp, it.moreFrom);
        if (it.sub.empty()) {
            MItem e;
            e.text = T(L"(Empty)");
            e.enabled = false;
            it.sub.push_back(std::move(e));
        }
        return;
    }
    std::vector<int> path = it.ref.path;
    std::vector<core::Bookmark>* ch = ChildrenAt(m.tree, path);
    if (!ch || ch->empty()) {
        MItem e;
        e.text = T(L"(Empty)");
        e.enabled = false;
        it.sub.push_back(std::move(e));
        return;
    }
    BuildBookmarkItems(m, it.sub, *ch, path, 0);
}

// Folders as a tree with connectors. Folders right after the bar all use "├─"; inside a folder the last entry uses
// "└─". Entries where the item already is (or that are inside the moved folder) are disabled.
static void BuildMoveItems(std::vector<MItem>& out, const std::vector<core::Bookmark>& nodes, std::vector<int>& path,
                           const std::vector<char>& cont, bool topLevel, const NodeRef& moving, int& count) {
    std::vector<int> parent(moving.path.begin(), moving.path.end() - 1);
    size_t lastFolder = nodes.size();
    for (size_t i = 0; i < nodes.size(); ++i)
        if (nodes[i].isFolder) lastFolder = i;
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (!nodes[i].isFolder) continue;
        if (count >= 100) break;
        ++count;
        bool last = i == lastFolder;
        (void)topLevel;
        path.push_back(static_cast<int>(i));
        MItem it;
        it.depth = static_cast<int>(cont.size()) + 1;
        for (const core::Bookmark& c : nodes[i].children)
            if (c.isFolder) it.treeKids = path.size() < 8;
        it.cont = cont;
        it.cont.push_back(last ? 0 : 1);
        it.text = nodes[i].name.empty() ? T(L"(unnamed)") : nodes[i].name;
        for (wchar_t& c : it.text)
            if (c < 32) c = L' ';
        it.checked = (path == parent);
        it.enabled = !((moving.folder && IsPrefixPath(moving.path, path)) || path == parent);
        it.hasAction = true;
        it.act.kind = ActKind::MoveTo;
        it.act.hasNode = true;
        it.act.node = moving;
        it.act.dest = path;
        out.push_back(std::move(it));
        if (path.size() < 8) {
            // A copy: `out` grows inside the call, and a reference to an element of it would dangle.
            std::vector<char> childCont = out.back().cont;
            BuildMoveItems(out, nodes[i].children, path, childCont, false, moving, count);
        }
        path.pop_back();
    }
}

static bool TargetIsFolder(const std::wstring& target) {
    core::Bookmark b;
    b.target = target;
    return LinkPointsToFolder(b);
}

// "Undo" / "Redo" entries (greyed when there is nothing to undo / redo).
static void AddUndoRedoItems(MenuModel& m) {
    size_t u = g_store ? g_store->UndoCount() : 0, r = g_store ? g_store->RedoCount() : 0;
    for (int i = 0; i < 2; ++i) {
        MItem it;
        size_t n = i == 0 ? u : r;
        wchar_t t[64];
        if (n) swprintf(t, ARRAYSIZE(t), i == 0 ? T(L"Undo bookmark change (%u)") : T(L"Redo bookmark change (%u)"), static_cast<unsigned>(n));
        else wcscpy(t, i == 0 ? T(L"Undo bookmark change") : T(L"Redo bookmark change"));
        it.text = t;
        it.hasAction = n > 0;
        it.enabled = n > 0;
        it.act.kind = i == 0 ? ActKind::Undo : ActKind::Redo;
        m.items.push_back(std::move(it));
    }
}

static void ApplyMoveFolding(std::vector<MItem>& items);

// ref == nullptr: the empty part of the bar.
static std::shared_ptr<MenuModel> BuildContextModel(const NodeRef* ref) {
    auto m = std::make_shared<MenuModel>();
    auto cmd = [&](PCWSTR text, ActKind k) {
        MItem it;
        it.text = text;
        it.hasAction = true;
        it.act.kind = k;
        if (ref) {
            it.act.hasNode = true;
            it.act.node = *ref;
        }
        m->items.push_back(std::move(it));
    };
    auto iconCmd = [&](PCWSTR text, ActKind k) {  // a button of the row of icons at the top
        cmd(text, k);
        m->items.back().iconOnly = true;
    };
    auto sep = [&] {
        MItem it;
        it.kind = MItem::Sep;
        m->items.push_back(std::move(it));
    };
    auto addUndoRedo = [&] { tl_step = "model: undo/redo"; AddUndoRedoItems(*m); };
    tl_step = "model: icons";
    if (!ref) {
        iconCmd(T(L"New folder…"), ActKind::NewFolder);  // the row of icons: what an icon alone says clearly
        addUndoRedo();
        m->items[m->items.size() - 2].iconOnly = true;
        m->items[m->items.size() - 1].iconOnly = true;
        sep();
        cmd(T(L"New separator"), ActKind::NewSeparator);
        cmd(T(L"Save open tabs as a folder…"), ActKind::SaveTabs);
        sep();
        cmd(T(L"Import bookmarks…"), ActKind::Import);
        cmd(T(L"Export bookmarks…"), ActKind::Export);
        sep();
        cmd(T(L"Bookmark manager…"), ActKind::Manager);
        cmd(T(L"Settings…"), ActKind::Settings);
        return m;
    }
    bool isSep = !ref->folder && IsSeparatorTarget(ref->target);
    if (isSep) {  // like the Explorer menu: the most used commands as a row of icons on top
        iconCmd(T(L"Duplicate"), ActKind::Duplicate);
        iconCmd(T(L"Delete"), ActKind::Delete);
        addUndoRedo();
        m->items[m->items.size() - 2].iconOnly = true;
        m->items[m->items.size() - 1].iconOnly = true;
    } else {
        iconCmd(T(L"Rename…"), ActKind::Rename);
        iconCmd(T(L"Duplicate"), ActKind::Duplicate);
        iconCmd(T(L"Change icon…"), ActKind::ChangeIcon);
        iconCmd(T(L"Delete"), ActKind::Delete);
        addUndoRedo();
        m->items[m->items.size() - 2].iconOnly = true;
        m->items[m->items.size() - 1].iconOnly = true;
        sep();
    }
    tl_step = "model: commands";
    if (isSep) {
    } else if (!ref->folder) {
        cmd(T(L"Open"), ActKind::Navigate);
        if (TargetIsFolder(ref->target)) {  // tabs and windows only make sense for folders
            cmd(T(L"Open in new tab"), ActKind::Navigate);
            m->items.back().act.openMode = 1;
            cmd(T(L"Open in new window"), ActKind::Navigate);
            m->items.back().act.openMode = 2;
        }
        sep();
    } else {
        cmd(T(L"Open all in tabs"), ActKind::OpenAll);
        m->items.back().act.openMode = 1;
        size_t tabsItem = m->items.size() - 1;
        cmd(T(L"Open all in a new window"), ActKind::OpenAll);
        m->items.back().act.openMode = 2;
        int links = 0;
        if (g_store) {
            std::vector<core::Bookmark> snap = g_store->Snapshot();
            if (core::Bookmark* n = FindExpected(snap, *ref))
                for (const core::Bookmark& c : n->children)
                    if (!c.isFolder && !IsSeparator(c)) ++links;
        }
        m->items[tabsItem].enabled = links > 0;
        m->items.back().enabled = links > 0;
        sep();
    }
    if (!isSep) {
        if (HasCustomIcon(ref->folder, ref->name, ref->target)) cmd(T(L"Reset icon"), ActKind::ResetIcon);
        if (ref->folder) cmd(T(L"New folder inside…"), ActKind::NewFolder);
        cmd(T(L"Add separator after"), ActKind::NewSeparator);
    }
    tl_step = "model: move-to";
    if (g_store) {
        sep();
        MItem mv;
        mv.text = T(L"Move to");
        mv.hasSub = true;
        bool atRoot = ref->path.size() == 1;
        MItem root;
        root.text = T(L"Bookmarks bar");
        root.checked = atRoot;
        root.depth = 0;
        root.enabled = !atRoot;
        root.hasAction = true;
        root.act.kind = ActKind::MoveTo;
        root.act.hasNode = true;
        root.act.node = *ref;
        mv.sub.push_back(std::move(root));
        std::vector<core::Bookmark> tree = g_store->Snapshot();
        std::vector<int> p;
        int count = 0;
        tl_step = "model: move-to tree";
        BuildMoveItems(mv.sub, tree, p, std::vector<char>(), true, *ref, count);
        if (GetSettings().moveCollapsed) {  // folders with sub-folders start folded (the + box opens them)
            for (MItem& e : mv.sub)
                if (e.treeKids) e.collapsed = true;
            if (GetSettings().moveReveal) {  // open the branch that leads to where the bookmark is now
                for (size_t j = 0; j < mv.sub.size(); ++j) {
                    if (!mv.sub[j].checked) continue;
                    int d = mv.sub[j].depth;
                    for (size_t k = j; k-- > 0 && d > 1;)
                        if (mv.sub[k].depth < d) {
                            mv.sub[k].collapsed = false;
                            d = mv.sub[k].depth;
                        }
                }
            }
            ApplyMoveFolding(mv.sub);
        }
        tl_step = "model: done";
        m->items.push_back(std::move(mv));
    }
    return m;
}

struct MenuTheme {
    bool dark = true;
    COLORREF bg = 0, border = 0, text = 0, gray = 0, hover = 0, accent = 0;
};

struct MenuWnd {
    HWND hwnd = nullptr;
    std::shared_ptr<MenuModel> model;
    const std::vector<MItem>* items = nullptr;
    bool isContext = false;
    int w = 0, h = 0, contentH = 0, scroll = 0;
    std::vector<int> top, hgt;  // per entry, in content coordinates
    int ctxItem = -1;  // the entry whose context menu is open above this menu
    std::vector<int> left, wid; // per entry, in client coordinates: the whole width, or the cell of an icon button
    int hot = -1;
    int openSub = -1;  // entry that owns the menu opened above this one
    bool hasDrop = false;
    std::vector<int> dropFolder;
    size_t moreFrom = static_cast<size_t>(-1);  // a "More…" continuation of dropFolder starting at this entry
    RECT screenRc{};
};

// A menu glyph rendered once into masks: how much of each pixel the glyph covers, and how much of it takes the accent
// colour (whole separate parts of the glyph, so no rectangle edge ever cuts through a stroke).
struct GlyphMask {
    int cw = 0, pad = 0;  // the masks are cw x cw pixels; the 16 px square of the glyph sits in the middle
    std::vector<uint8_t> cov, acc;
};

struct MenuMgr {
    HWND bar = nullptr, frame = nullptr;
    int dpi = 96;
    bool dwmBorder = false;  // Windows draws the (rounded) border of the menu windows itself
    MenuTheme th;
    HFONT font = nullptr, iconFont = nullptr, glyphFont = nullptr;  // glyphFont: the 16 px icons of command entries
    int rowH = 0;
    std::vector<std::unique_ptr<MenuWnd>> stack;  // [0] is the root
    HHOOK kbd = nullptr, mouse = nullptr;
    bool closing = false;
    bool switching = false;  // capture is being moved between our own windows
    int pendMenu = -1, pendItem = -1;
    int pressMenu = -1, pressItem = -1;
    POINT downPt{};
    int hoverMenu = -1, hoverItem = -1;  // entry under the pointer, seen by the polling tick
    DWORD hoverSince = 0;
    int supMenu = -1, supItem = -1;  // submenu entry closed by the user (Esc / Left): do not reopen until the pointer leaves it
    POINT lastPt{-32768, -32768};  // last pointer position that was processed: repeated/synthetic moves are ignored
    bool keyMode = false;          // the keyboard drives the highlight until the pointer really moves
    HWND tip = nullptr;            // tooltip of the entry under the pointer (name and address), shown by hand
    std::wstring tipText;
    int tipMenu = -1, tipItem = -1;
    std::map<std::wstring, GlyphMask> glyphMasks;  // per glyph: coverage and accent weight (see PaintMenu)
    DWORD tipSince = 0;
    bool tipShown = false;
    ~MenuMgr() {
        if (font) DeleteObject(font);
        if (iconFont) DeleteObject(iconFont);
        if (glyphFont) DeleteObject(glyphFont);
    }
};

static thread_local MenuMgr* tl_mgr = nullptr;
static thread_local Action tl_pendingAction;
static thread_local bool tl_hasPending = false;

static int MPx(const MenuMgr* m, int v) { return MulDiv(v, m->dpi, 96); }
static bool Selectable(const MItem& it) { return it.kind != MItem::Sep && it.enabled && !it.hidden; }

static void MenuFinish(MenuMgr* m);
static BarState* BarOf(HWND h);
static int HitTest(const BarState* s, int x, int y);
static void MenuCloseAbove(MenuMgr* m, size_t k);
static RECT WorkAreaAt(POINT pt);
// "Move to" tree: the indent of one level (the folder icon of a level starts this far right of its parent's).
static int MoveStep(const MenuMgr* m) { return MPx(m, 20); }

static void MeasureMenu(MenuMgr* m, MenuWnd* w);

static void MenuCloseAll() {
    if (tl_mgr) MenuFinish(tl_mgr);
}

static void DestroyTopWindow(MenuMgr* m) {
    MenuWnd* w = m->stack.back().get();
    HWND h = w->hwnd;
    w->hwnd = nullptr;
    m->switching = true;
    if (h) {
        RevokeDropWindow(h);
        SetWindowLongPtrW(h, GWLP_USERDATA, 0);
        DestroyWindow(h);
    }
    m->stack.pop_back();
    m->switching = false;
}

static void MenuFinish(MenuMgr* m) {
    if (m->closing) return;
    m->closing = true;
    if (m->kbd) UnhookWindowsHookEx(m->kbd);
    if (m->mouse) UnhookWindowsHookEx(m->mouse);
    m->kbd = m->mouse = nullptr;
    m->switching = true;
    if (m->tip) {
        DestroyWindow(m->tip);
        m->tip = nullptr;
    }
    while (!m->stack.empty()) DestroyTopWindow(m);
    ReleaseCapture();
    HWND bar = m->bar;
    if (tl_mgr == m) tl_mgr = nullptr;
    delete m;
    if (bar && IsWindow(bar)) {  // the bar entry that opened the menu stops looking pressed
        auto* s = reinterpret_cast<BarState*>(GetWindowLongPtrW(bar, GWLP_USERDATA));
        if (s) {
            s->menuIdx = -1;
            InvalidateRect(bar, nullptr, FALSE);
        }
    }
}

static void MenuCloseAbove(MenuMgr* m, size_t k) {
    while (m->stack.size() > k + 1) DestroyTopWindow(m);
    if (m->stack.empty()) return;
    m->stack[k]->openSub = -1;
    if (m->stack[k]->hwnd) InvalidateRect(m->stack[k]->hwnd, nullptr, FALSE);  // what the menus above showed (accent of a context menu owner)
    if (!tl_extActive) {  // an OLE drag from another window owns the mouse: never take the capture from it
        m->switching = true;
        SetCapture(m->stack[k]->hwnd);
        m->switching = false;
    }
}

static void MenuCloseTop(MenuMgr* m) {
    if (m->stack.size() <= 1) {
        MenuFinish(m);
        return;
    }
    size_t pk = m->stack.size() - 2;
    m->supMenu = static_cast<int>(pk);
    m->supItem = m->stack[pk]->openSub;
    if (m->supItem >= 0) m->stack[pk]->hot = m->supItem;  // back on the entry that owned the submenu
    MenuCloseAbove(m, pk);
}

static RECT WorkAreaAt(POINT pt) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (mon && GetMonitorInfoW(mon, &mi)) return mi.rcWork;
    return RECT{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
}

static void MeasureMenu(MenuMgr* m, MenuWnd* w) {
    HDC dc = GetDC(nullptr);
    HGDIOBJ old = (dc && m->font) ? SelectObject(dc, m->font) : nullptr;
    int y = MPx(m, 4), widest = 0, runTop = 0;
    bool prevIcon = false;
    w->top.clear();
    w->hgt.clear();
    for (const MItem& it : *w->items) {
        w->top.push_back(y);
        if (it.hidden) {  // folded away in the "Move to" tree
            w->hgt.push_back(0);
            continue;
        }
        if (it.iconOnly) {  // icon buttons next to each other share one row
            int rh = m->rowH + MPx(m, 4);
            if (!prevIcon) {
                runTop = y;
                y += rh;
            }
            w->top.back() = runTop;
            w->hgt.push_back(rh);
            prevIcon = true;
            continue;
        }
        prevIcon = false;
        if (it.kind == MItem::Sep) {
            w->hgt.push_back(MPx(m, 9));
            y += MPx(m, 9);
            continue;
        }
        w->hgt.push_back(m->rowH);
        y += m->rowH;
        SIZE a{}, b{};
        if (dc) {
            if (it.depth >= 0) a.cx = it.depth * MoveStep(m) + MPx(m, 22);  // tree lines and the folder icon
            GetTextExtentPoint32W(dc, it.text.c_str(), static_cast<int>(it.text.size()), &b);
        }
        widest = std::max(widest, MPx(m, 36) + static_cast<int>(a.cx + b.cx) + MPx(m, 40));
    }
    if (old) SelectObject(dc, old);
    if (dc) ReleaseDC(nullptr, dc);
    w->contentH = y + MPx(m, 4);
    w->w = std::min(std::max(widest, MPx(m, 190)), MPx(m, 440));
    size_t n = w->items->size();
    w->left.assign(n, 0);
    w->wid.assign(n, w->w);
    for (size_t i = 0; i < n;) {  // the cells of each row of icon buttons
        if (!(*w->items)[i].iconOnly) {
            ++i;
            continue;
        }
        size_t j = i;
        while (j < n && (*w->items)[j].iconOnly) ++j;
        int cnt = static_cast<int>(j - i), avail = w->w - 2 * MPx(m, 4);
        for (int k = 0; k < cnt; ++k) {
            w->left[i + static_cast<size_t>(k)] = MPx(m, 4) + avail * k / cnt;
            w->wid[i + static_cast<size_t>(k)] = avail * (k + 1) / cnt - avail * k / cnt;
        }
        i = j;
    }
}

static bool RoundMenuCorners(HWND h, COLORREF border) {
    using Fn = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
    static Fn fn = [] {
        HMODULE dwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return dwm ? reinterpret_cast<Fn>(GetProcAddress(dwm, "DwmSetWindowAttribute")) : nullptr;
    }();
    DWORD pref = 2;  // DWMWCP_ROUND (Windows 11 only; ignored elsewhere)
    if (!fn) return false;
    bool rounded = SUCCEEDED(fn(h, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &pref, sizeof(pref)));
    COLORREF bc = border;
    // DWMWA_BORDER_COLOR: the border follows the rounded corners (a painted square border would be cut at them).
    return rounded && SUCCEEDED(fn(h, 34, &bc, sizeof(bc)));
}

static LRESULT CALLBACK MenuWndProc(HWND, UINT, WPARAM, LPARAM);

// Creates the window for `w` at (x, y), already clamped by the caller, and makes it the top of the stack.
static bool CreateMenuWindow(MenuMgr* m, std::unique_ptr<MenuWnd> w, int x, int y) {
    MenuWnd* raw = w.get();
    raw->screenRc = RECT{x, y, x + raw->w, y + raw->h};
    HWND h = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST, kMenuClass, L"", WS_POPUP, x, y,
                             raw->w, raw->h, m->frame, nullptr, g_hInst, raw);
    if (!h) return false;
    raw->hwnd = h;
    m->dwmBorder = RoundMenuCorners(h, m->th.border);
    RegisterDropWindow(h, false);
    m->stack.push_back(std::move(w));
    // A short fade-in, like the Windows 11 flyouts; skipped when Windows animations are off. Where it cannot run, the
    // window just appears.
    constexpr DWORD kMenuFadeMs = 110;  // 0 = no animation
    BOOL menuAnim = FALSE, clientAnim = TRUE;
    SystemParametersInfoW(SPI_GETMENUANIMATION, 0, &menuAnim, 0);
    SystemParametersInfoW(0x1042 /* SPI_GETCLIENTAREAANIMATION */, 0, &clientAnim, 0);
    bool animated = kMenuFadeMs > 0 && menuAnim && clientAnim && AnimateWindow(h, kMenuFadeMs, AW_BLEND);
    if (!animated || !IsWindowVisible(h)) ShowWindow(h, SW_SHOWNOACTIVATE);
    if (!tl_extActive) {
        m->switching = true;
        SetCapture(h);
        m->switching = false;
    }
    return true;
}

static void EnsureVisible(MenuWnd* w, int i) {
    if (i < 0 || i >= static_cast<int>(w->top.size()) || w->contentH <= w->h) return;
    if (w->top[static_cast<size_t>(i)] < w->scroll) w->scroll = w->top[static_cast<size_t>(i)];
    int bottom = w->top[static_cast<size_t>(i)] + w->hgt[static_cast<size_t>(i)];
    if (bottom > w->scroll + w->h) w->scroll = bottom - w->h;
    w->scroll = std::max(0, std::min(w->scroll, w->contentH - w->h));
}

static void ScrollMenu(MenuWnd* w, int dy) {
    if (w->contentH <= w->h) return;
    w->scroll = std::max(0, std::min(w->scroll + dy, w->contentH - w->h));
    InvalidateRect(w->hwnd, nullptr, FALSE);
}

static int MenuAtPoint(const MenuMgr* m, POINT pt) {
    for (int k = static_cast<int>(m->stack.size()) - 1; k >= 0; --k)
        if (PtInRect(&m->stack[static_cast<size_t>(k)]->screenRc, pt)) return k;
    return -1;
}

static int ItemAtPoint(const MenuWnd* w, POINT pt) {
    int y = pt.y - w->screenRc.top + w->scroll, x = pt.x - w->screenRc.left;
    for (size_t i = 0; i < w->top.size(); ++i) {
        if (y < w->top[i] || y >= w->top[i] + w->hgt[i]) continue;
        if (i < w->wid.size() && w->wid[i] < w->w && (x < w->left[i] || x >= w->left[i] + w->wid[i])) continue;  // another button of the row
        return static_cast<int>(i);
    }
    return -1;
}

static void OpenChild(MenuMgr* m, size_t k, int it, bool keyboard) {
    if (k >= m->stack.size()) return;
    if (k + 1 < m->stack.size()) MenuCloseAbove(m, k);
    MenuWnd* parent = m->stack[k].get();
    MItem& item = const_cast<MItem&>((*parent->items)[static_cast<size_t>(it)]);
    if (!item.hasSub || !item.enabled) return;
    if (item.lazy && parent->model) EnsureSub(*parent->model, item);
    auto w = std::make_unique<MenuWnd>();
    w->model = parent->model;
    w->items = &item.sub;
    if (item.hasRef && item.ref.folder) {
        w->hasDrop = true;
        w->dropFolder = item.ref.path;
    } else if (item.moreFrom != static_cast<size_t>(-1)) {  // continuation of a folder: a drop on empty space still goes to the folder
        w->hasDrop = true;
        w->dropFolder = item.morePath;
        w->moreFrom = item.moreFrom;
    }
    MeasureMenu(m, w.get());
    int rowTop = parent->screenRc.top + parent->top[static_cast<size_t>(it)] - parent->scroll;
    RECT work = WorkAreaAt(POINT{parent->screenRc.right, rowTop});
    w->h = std::min<int>(w->contentH, static_cast<int>(work.bottom - work.top) - MPx(m, 16));
    int x = parent->screenRc.right - MPx(m, 3);
    int y = rowTop - MPx(m, 4);
    if (x + w->w > work.right) x = parent->screenRc.left - w->w + MPx(m, 3);  // no room on the right: open to the left
    if (x < work.left) x = work.left;
    if (y + w->h > work.bottom) y = work.bottom - w->h;
    if (y < work.top) y = work.top;
    if (keyboard)
        for (size_t i = 0; i < item.sub.size(); ++i)
            if (Selectable(item.sub[i])) {
                w->hot = static_cast<int>(i);
                break;
            }
    parent->openSub = it;
    if (!CreateMenuWindow(m, std::move(w), x, y)) parent->openSub = -1;
    if (parent->hwnd) InvalidateRect(parent->hwnd, nullptr, FALSE);
}

static void PlaceAtPoint(const MenuMgr* m, MenuWnd* w, POINT pt, int& x, int& y) {
    RECT work = WorkAreaAt(pt);
    w->h = std::min<int>(w->contentH, static_cast<int>(work.bottom - work.top) - MPx(m, 16));
    x = pt.x;
    y = pt.y;
    if (x + w->w > work.right) x = work.right - w->w;
    if (x < work.left) x = work.left;
    if (y + w->h > work.bottom) y = (pt.y - w->h >= work.top) ? pt.y - w->h : work.bottom - w->h;  // flip above
    if (y < work.top) y = work.top;
}

// Right click on a bookmark entry: the context menu opens on top, the menus below stay open.
static void OpenContext(MenuMgr* m, POINT pt, const NodeRef& ref) {
    auto w = std::make_unique<MenuWnd>();
    w->model = BuildContextModel(&ref);
    w->items = &w->model->items;
    w->isContext = true;
    MeasureMenu(m, w.get());
    int x = 0, y = 0;
    PlaceAtPoint(m, w.get(), pt, x, y);
    CreateMenuWindow(m, std::move(w), x, y);
}

// Rebuilds the entries of every open menu from the stored list, in place: the menus stay where they are. The folder path
// of each menu (dropFolder) must already be right for the new list; menus whose folder is gone are closed.
static bool RebuildOpenMenus(MenuMgr* m, BarState* s) {
    auto nm = std::make_shared<MenuModel>();
    nm->tree = g_store->Snapshot();
    std::vector<core::Bookmark>& tree = nm->tree;
    nm->hasDrop = true;
    nm->dropFolder = m->stack[0]->dropFolder;
    std::vector<int> path = nm->dropFolder;
    if (path.empty()) {  // the "»" menu
        if (s->overflowFrom < 0) {
            MenuFinish(m);
            return true;
        }
        BuildBookmarkItems(*nm, nm->items, tree, path, static_cast<size_t>(s->overflowFrom));
        if (nm->items.empty()) {
            MenuFinish(m);
            return true;
        }
    } else {
        std::vector<core::Bookmark>* ch = ChildrenAt(tree, path);
        if (!ch) {
            MenuFinish(m);
            return true;
        }
        if (ch->empty()) {
            MItem e;
            e.text = T(L"(Empty)");
            e.enabled = false;
            nm->items.push_back(std::move(e));
        } else {
            BuildBookmarkItems(*nm, nm->items, *ch, path, 0);
        }
    }

    // Point every open menu at the new entries.
    const std::vector<MItem>* items = &nm->items;
    for (size_t i = 0; i < m->stack.size(); ++i) {
        MenuWnd* w = m->stack[i].get();
        if (i > 0) {
            MenuWnd* parent = m->stack[i - 1].get();
            int found = -1;
            for (size_t j = 0; j < parent->items->size(); ++j) {
                const MItem& e = (*parent->items)[j];
                bool match = (w->moreFrom != static_cast<size_t>(-1))
                                 ? (e.moreFrom == w->moreFrom && e.morePath == w->dropFolder)
                                 : (e.hasRef && e.hasSub && e.ref.path == w->dropFolder);
                if (match) {
                    found = static_cast<int>(j);
                    break;
                }
            }
            if (found < 0) {  // that folder is not there any more
                MenuCloseAbove(m, i - 1);
                break;
            }
            MItem& owner = const_cast<MItem&>((*parent->items)[static_cast<size_t>(found)]);
            EnsureSub(*nm, owner);
            items = &owner.sub;
            parent->openSub = found;
        }
        w->model = nm;
        w->items = items;
        MeasureMenu(m, w);
        POINT anchor{w->screenRc.left, w->screenRc.top};
        RECT work = WorkAreaAt(anchor);
        // The root menu hangs from its anchor; a submenu gets the height it was opened with (the work area minus a margin),
        // never "what is left below its current top": that one shrinks every time the menu was moved up to fit.
        w->h = i == 0 ? std::max(MPx(m, 8), std::min<int>(w->contentH, static_cast<int>(work.bottom) - w->screenRc.top - MPx(m, 8)))
                      : std::max(MPx(m, 8), std::min<int>(w->contentH, static_cast<int>(work.bottom - work.top) - MPx(m, 16)));
        w->scroll = std::max(0, std::min(w->scroll, std::max(0, w->contentH - w->h)));
        if (w->hot >= static_cast<int>(items->size())) w->hot = static_cast<int>(items->size()) - 1;
        if (w->hot >= 0 && !Selectable((*items)[static_cast<size_t>(w->hot)])) w->hot = -1;
        int x = w->screenRc.left, y = w->screenRc.top;
        if (i > 0) {  // a submenu stays next to the entry that owns it
            MenuWnd* parent = m->stack[i - 1].get();
            if (w->screenRc.left > parent->screenRc.left) x = parent->screenRc.right - MPx(m, 3);
            y = parent->screenRc.top + parent->top[static_cast<size_t>(parent->openSub)] - parent->scroll - MPx(m, 4);
            if (y + w->h > work.bottom) y = work.bottom - w->h;
            if (y < work.top) y = work.top;
        }
        w->screenRc = RECT{x, y, x + w->w, y + w->h};
        if (w->hwnd) {
            SetWindowPos(w->hwnd, nullptr, x, y, w->w, w->h, SWP_NOZORDER | SWP_NOACTIVATE);
            InvalidateRect(w->hwnd, nullptr, FALSE);
        }
    }
    return true;
}

// Deletes a bookmark chosen from a context menu and updates the open menus where they are, without closing them.
// Returns false when the normal path must be used instead (nothing was changed then).
static bool DeleteInPlace(MenuMgr* m, const Action& a) {
    BarState* s = IsWindow(m->bar) ? BarOf(m->bar) : nullptr;
    if (!s || !s->fc || !s->hwnd || !g_store) return false;
    {
        std::vector<core::Bookmark> snap = g_store->Snapshot();
        core::Bookmark* n = FindExpected(snap, a.node);
        if (!n || (n->isFolder && CountLinks(*n) > 0)) return false;
    }
    MenuCloseAbove(m, m->stack.size() - 2);  // the context menu goes away
    if (!g_store->Mutate([&](std::vector<core::Bookmark>& t) { return DeleteNode(t, a.node); })) {
        MessageBeep(MB_ICONHAND);
        return true;
    }
    BroadcastBars(kBarRebuild | kBarStar);
    HandleBarFlags(s, kBarRebuild | kBarStar);  // this bar needs the new list before its menus are rebuilt
    m->pendMenu = m->pendItem = m->pressMenu = m->pressItem = -1;
    m->hoverMenu = m->hoverItem = -1;
    m->supMenu = m->supItem = -1;

    // Folder paths of the open menus, corrected for the entry that is gone.
    const std::vector<int>& P = a.node.path;
    size_t keep = m->stack.size();
    for (size_t i = 0; i < m->stack.size(); ++i) {
        std::vector<int>& F = m->stack[i]->dropFolder;
        if (F.size() >= P.size() && std::equal(P.begin(), P.end(), F.begin())) {  // that folder was the deleted one
            keep = i;
            break;
        }
        if (F.size() >= P.size() && std::equal(P.begin(), P.end() - 1, F.begin()) && F[P.size() - 1] > P.back()) --F[P.size() - 1];
    }
    if (keep == 0) {
        MenuFinish(m);
        return true;
    }
    if (keep < m->stack.size()) MenuCloseAbove(m, keep - 1);

    return RebuildOpenMenus(m, s);
}

// A bookmark was dropped into a folder of an open menu: the menus stay open and show the result.
static void MoveInPlace(MenuMgr* m, BarState* s, const NodeRef& src, const DropDest& d, bool copy, bool addSeparator = false) {
    std::vector<int> D = d.folder;
    int pos = 0;
    {
        std::vector<core::Bookmark> snap = g_store->Snapshot();
        std::vector<core::Bookmark>* dv = ChildrenAt(snap, D);
        int size = dv ? static_cast<int>(dv->size()) : 0;
        pos = (d.index < 0 || d.index > size) ? size : d.index;
    }
    bool ok = g_store->Mutate([&](std::vector<core::Bookmark>& t) {
        return addSeparator ? AddSeparator(t, &src) : MoveNodeAt(t, src, d.folder, d.index, copy);
    });
    if (!ok) {
        Wh_Log(L"The drag was not saved (the list changed elsewhere, or it is full)");
        MessageBeep(MB_ICONHAND);
        return;  // the menus stay as they were
    }
    BroadcastBars(kBarRebuild | kBarStar);
    HandleBarFlags(s, kBarRebuild | kBarStar);
    m->pendMenu = m->pendItem = m->pressMenu = m->pressItem = -1;
    m->hoverMenu = m->hoverItem = -1;
    m->supMenu = m->supItem = -1;

    // Where the node went, and how the paths of the open menus change (the same steps MoveNodeAt takes).
    const std::vector<int>& P = src.path;
    std::vector<int> parent(P.begin(), P.end() - 1);
    int idx = P.back();
    if (!copy) {
        if (D == parent && pos > idx) --pos;
        if (D.size() > parent.size() && std::equal(parent.begin(), parent.end(), D.begin()) && D[parent.size()] > idx) D[parent.size()]--;
    }
    std::vector<int> N = D;
    N.push_back(pos);
    for (auto& w : m->stack) {
        std::vector<int> F = w->dropFolder;
        if (!copy && F.size() >= P.size() && std::equal(P.begin(), P.end(), F.begin())) {  // inside the moved folder
            std::vector<int> nf = N;
            nf.insert(nf.end(), F.begin() + static_cast<std::ptrdiff_t>(P.size()), F.end());
            w->dropFolder = nf;
            continue;
        }
        if (!copy && F.size() > parent.size() && std::equal(parent.begin(), parent.end(), F.begin()) && F[parent.size()] > idx) F[parent.size()]--;
        if (F.size() > D.size() && std::equal(D.begin(), D.end(), F.begin()) && F[D.size()] >= pos) F[D.size()]++;
        w->dropFolder = F;
    }
    RebuildOpenMenus(m, s);
}

static void ActivateEntry(MenuMgr* m, size_t k, int it, bool keyboard = false, int forceMode = 0) {
    MenuWnd* w = m->stack[k].get();
    const MItem& item = (*w->items)[static_cast<size_t>(it)];
    if (!Selectable(item)) return;
    if (item.hasSub) {
        OpenChild(m, k, it, keyboard);  // from the keyboard the first selectable entry is highlighted
        return;
    }
    if (!item.hasAction) return;
    int openMode = 0;  // Ctrl or Shift with the click (or the middle button) opens in a new tab or window
    if (!keyboard && !w->isContext && item.act.kind == ActKind::Navigate) {
        bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0, shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
        openMode = forceMode ? forceMode : ctrl ? 1 : shift ? 2 : 0;
        if (openMode && !TargetIsFolder(item.act.node.target)) openMode = 0;  // only folders open in tabs / windows
        if (openMode == 0 && !ClickGate(item.act.node.target, false)) return;
    }
    Action a = item.act;  // copy first: closing the menus frees the entries
    if (openMode) a.openMode = openMode;
    if (a.kind == ActKind::Delete) {
        if (m->stack[k]->isContext && a.hasNode && m->stack.size() >= 2 && DeleteInPlace(m, a)) return;  // menus stay open
        for (auto& mw : m->stack)  // otherwise (a folder with bookmarks asks first): the menus come back afterwards
            if (mw->hasDrop && !mw->isContext) a.reopen.push_back(mw->dropFolder);
    }
    if ((a.kind == ActKind::Duplicate || (a.kind == ActKind::NewSeparator && a.hasNode)) && m->stack[k]->isContext && a.hasNode && !a.node.path.empty() && m->stack.size() >= 2 && g_store) {
        BarState* bs = IsWindow(m->bar) ? BarOf(m->bar) : nullptr;
        if (bs && bs->fc && bs->hwnd) {  // the menus stay open and show the copy
            MenuCloseAbove(m, m->stack.size() - 2);  // the context menu goes away
            DropDest d;
            d.folder.assign(a.node.path.begin(), a.node.path.end() - 1);
            d.index = a.node.path.back() + 1;
            MoveInPlace(m, bs, a.node, d, true, a.kind == ActKind::NewSeparator);
            return;
        }
    }
    HWND bar = m->bar;
    MenuFinish(m);
    tl_pendingAction = std::move(a);
    tl_hasPending = true;
    PostMessageW(bar, g_msgBar, kBarRunAction, 0);
}

static void MenuTipHide(MenuMgr* m) {
    if (m->tip && m->tipShown) {
        TTTOOLINFOW ti{};
        ti.cbSize = sizeof(ti);
        ti.hwnd = m->stack.empty() ? nullptr : m->stack[0]->hwnd;
        ti.uId = 1;
        SendMessageW(m->tip, TTM_TRACKACTIVATE, FALSE, reinterpret_cast<LPARAM>(&ti));
    }
    m->tipShown = false;
}

static void MenuTipShow(MenuMgr* m, const MItem& mi, POINT cp) {
    HWND owner = m->stack[0]->hwnd;
    if (!m->tip) {
        INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_WIN95_CLASSES};
        InitCommonControlsEx(&icc);
        m->tip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 0, 0, 0, 0, owner,
                                 nullptr, g_hInst, nullptr);
        if (!m->tip) return;
        SendMessageW(m->tip, TTM_SETMAXTIPWIDTH, 0, MPx(m, 420));
        TTTOOLINFOW ti{};
        ti.cbSize = sizeof(ti);
        ti.uFlags = TTF_TRACK;
        ti.hwnd = owner;
        ti.uId = 1;
        ti.lpszText = const_cast<wchar_t*>(L" ");
        SendMessageW(m->tip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
    }
    orgdlg::ThemeWindow(m->tip, m->th.dark ? L"DarkMode_Explorer" : L"Explorer");
    m->tipText = (mi.ref.name.empty() || mi.iconOnly) ? mi.text : mi.ref.name;
    if (!mi.iconOnly && !mi.ref.target.empty() && mi.ref.target != m->tipText) m->tipText += L"\n" + mi.ref.target;
    TTTOOLINFOW ti{};
    ti.cbSize = sizeof(ti);
    ti.hwnd = owner;
    ti.uId = 1;
    ti.lpszText = m->tipText.data();
    SendMessageW(m->tip, TTM_UPDATETIPTEXTW, 0, reinterpret_cast<LPARAM>(&ti));
    SendMessageW(m->tip, TTM_TRACKPOSITION, 0, MAKELPARAM(cp.x + MPx(m, 14), cp.y + MPx(m, 22)));
    SendMessageW(m->tip, TTM_TRACKACTIVATE, TRUE, reinterpret_cast<LPARAM>(&ti));
    m->tipShown = true;
}

// Called by the 60 ms tick: after the pointer rests on a bookmark entry, its name and address appear in a tooltip.
static void MenuTipTick(MenuMgr* m, POINT cp, int hk) {
    int hi = -1;
    const MItem* mi = nullptr;
    if (hk >= 0 && !m->keyMode && !tl_drag.active) {
        const MenuWnd* w = m->stack[static_cast<size_t>(hk)].get();
        hi = ItemAtPoint(w, cp);
        if (hi >= 0) mi = &(*w->items)[static_cast<size_t>(hi)];
        if (mi && m->stack.back()->isContext && !mi->iconOnly) mi = nullptr;  // under a context menu only its icons have tips
    }
    if (!mi || !mi->enabled || (mi->iconOnly ? false : (mi->kind != MItem::Link || !mi->hasRef || mi->ref.target.empty()))) {
        MenuTipHide(m);
        m->tipMenu = m->tipItem = -1;
        return;
    }
    if (hk != m->tipMenu || hi != m->tipItem) {
        MenuTipHide(m);
        m->tipMenu = hk;
        m->tipItem = hi;
        m->tipSince = GetTickCount();
        return;
    }
    if (!m->tipShown && GetTickCount() - m->tipSince >= 450) MenuTipShow(m, *mi, cp);
}

// Hides the entries inside the folded folders of a "Move to" list.
static void ApplyMoveFolding(std::vector<MItem>& items) {
    int cut = -1;
    for (MItem& e : items) {
        if (e.depth < 0) continue;
        if (cut >= 0 && e.depth > cut) {
            e.hidden = true;
            continue;
        }
        cut = -1;
        e.hidden = false;
        if (e.treeKids && e.collapsed) cut = e.depth;
    }
}

// The small +/- box of a folder in the "Move to" tree, in the client coordinates of its menu (y: top of the row).
static RECT MoveToggleRect(const MenuMgr* m, const MItem& it, int y, int hgt) {
    int sz = MPx(m, 9) | 1;
    int cxp = MPx(m, 36) + it.depth * MoveStep(m) - MPx(m, 11), cy = y + hgt / 2;  // just left of the folder icon, with a clear gap
    return RECT{cxp - sz / 2, cy - sz / 2, cxp - sz / 2 + sz, cy - sz / 2 + sz};
}

// Folds or unfolds the sub-folders of a "Move to" entry; the menu is measured again and keeps its place.
static void ToggleMoveTree(MenuMgr* m, size_t k, int pi) {
    MenuWnd* w = m->stack[k].get();
    std::vector<MItem>& items = const_cast<std::vector<MItem>&>(*w->items);
    items[static_cast<size_t>(pi)].collapsed = !items[static_cast<size_t>(pi)].collapsed;
    ApplyMoveFolding(items);
    MeasureMenu(m, w);
    RECT work = WorkAreaAt(POINT{w->screenRc.left, w->screenRc.top});
    w->h = std::max(MPx(m, 8), std::min<int>(w->contentH, static_cast<int>(work.bottom - work.top) - MPx(m, 16)));
    w->scroll = std::max(0, std::min(w->scroll, std::max(0, w->contentH - w->h)));
    if (w->hot >= 0 && !Selectable(items[static_cast<size_t>(w->hot)])) w->hot = -1;
    int y = w->screenRc.top;
    if (y + w->h > work.bottom) y = work.bottom - w->h;
    if (y < work.top) y = work.top;
    w->screenRc = RECT{w->screenRc.left, y, w->screenRc.left + w->w, y + w->h};
    SetWindowPos(w->hwnd, nullptr, w->screenRc.left, y, w->w, w->h, SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(w->hwnd, nullptr, FALSE);
}

// While menus are open they hold the mouse: the highlight of the bar entries is set from here.
static void MenuBarHover(MenuMgr* m, POINT pt, bool outsideMenus) {
    BarState* bs = IsWindow(m->bar) ? BarOf(m->bar) : nullptr;
    if (!bs || !bs->hwnd) return;
    int hi = -1;
    if (outsideMenus) {
        POINT cp = pt;
        ScreenToClient(bs->hwnd, &cp);
        RECT cr{};
        GetClientRect(bs->hwnd, &cr);
        if (PtInRect(&cr, cp)) hi = HitTest(bs, cp.x, cp.y);
    }
    if (hi != bs->hover) {
        bs->hover = hi;
        InvalidateRect(bs->hwnd, nullptr, FALSE);
        UpdateWindow(bs->hwnd);
    }
}

static void MenuMouse(MenuMgr* m, UINT msg, POINT pt) {
    if (m->closing || m->stack.empty()) return;
    size_t last = m->stack.size() - 1;
    int k = MenuAtPoint(m, pt);
    MenuWnd* topw = m->stack[last].get();
    HWND root = m->stack[0]->hwnd;
    if (tl_drag.active) {  // a bookmark is being dragged: moves and the release go to the drop logic
        if (msg == WM_MOUSEMOVE) {
            if (pt.x != m->lastPt.x || pt.y != m->lastPt.y) {
                m->lastPt = pt;
                DragUpdate(pt);  // may replace the menus: nothing of `m` is used afterwards
            }
        } else if (msg == WM_LBUTTONUP) {
            DragUpdate(pt);
            if (tl_drag.active) DragEnd(true);
        }
        return;
    }
    switch (msg) {
        case WM_MOUSEMOVE: {
            if (pt.x == m->lastPt.x && pt.y == m->lastPt.y) return;  // Windows repeats moves when windows change under a still pointer
            m->lastPt = pt;
            m->keyMode = false;
            if (k < 0 && !tl_extActive && m->stack[0]->hasDrop && !m->stack.back()->isContext) {
                // As in Firefox: with a folder menu open, moving over another folder of the bar opens that one instead.
                BarState* bs = IsWindow(m->bar) ? BarOf(m->bar) : nullptr;
                if (bs && bs->hwnd) {
                    POINT cp = pt;
                    ScreenToClient(bs->hwnd, &cp);
                    RECT cr{};
                    GetClientRect(bs->hwnd, &cr);
                    if (PtInRect(&cr, cp)) {
                        int hi = HitTest(bs, cp.x, cp.y);
                        bool folderItem = hi >= 1 && static_cast<size_t>(hi) <= bs->items.size() && bs->items[static_cast<size_t>(hi) - 1].folder;
                        if (hi != bs->menuIdx && (hi == kHitOverflow || folderItem)) {
                            HWND bar = m->bar;
                            MenuFinish(m);  // nothing of `m` is used afterwards
                            PostMessageW(bar, g_msgBar, kBarOpenMenu, static_cast<LPARAM>(hi));
                            return;
                        }
                    }
                }
            }
            if (m->pressMenu >= 0 && m->pressItem >= 0 && static_cast<size_t>(m->pressMenu) < m->stack.size()) {
                int dx = pt.x - m->downPt.x, dy = pt.y - m->downPt.y;
                int thr = std::max(GetSystemMetrics(SM_CXDRAG), MPx(m, 4));
                if ((dx < 0 ? -dx : dx) >= thr || (dy < 0 ? -dy : dy) >= thr) {  // the press turned into a drag
                    MenuWnd* pw = m->stack[static_cast<size_t>(m->pressMenu)].get();
                    const MItem& pe = (*pw->items)[static_cast<size_t>(m->pressItem)];
                    if (!pw->isContext && pe.hasRef) {
                        NodeRef r = pe.ref;
                        BeginDragFromMenu(m, r, pt);
                        DragUpdate(pt);
                        return;
                    }
                }
            }
            MenuBarHover(m, pt, k < 0);  // the bar follows the pointer too while menus are open
            if (k < 0) {
                KillTimer(root, kMenuHoverTimer);
                m->pendMenu = -1;
                return;
            }
            if (topw->isContext && static_cast<size_t>(k) != last) {  // under a context menu the other entries still light up (nothing opens or closes)
                MenuWnd* lw = m->stack[static_cast<size_t>(k)].get();
                int li = ItemAtPoint(lw, pt);
                if (li >= 0 && !Selectable((*lw->items)[static_cast<size_t>(li)])) li = -1;
                if (lw->hot != li) {
                    lw->hot = li;
                    InvalidateRect(lw->hwnd, nullptr, FALSE);
                }
                return;
            }
            MenuWnd* w = m->stack[static_cast<size_t>(k)].get();
            int it = ItemAtPoint(w, pt);
            if (it >= 0 && !Selectable((*w->items)[static_cast<size_t>(it)])) it = -1;
            if (it < 0 && w->openSub >= 0) it = w->openSub;  // crossing padding on the way to the submenu keeps its owner highlighted
            if (w->hot != it) {
                w->hot = it;
                InvalidateRect(w->hwnd, nullptr, FALSE);
            }
            if (static_cast<size_t>(k) < last && it >= 0 && it != w->openSub) {  // moved onto another entry of a lower menu (padding, separators and the outside keep the submenu)
                MenuCloseAbove(m, static_cast<size_t>(k));
                InvalidateRect(w->hwnd, nullptr, FALSE);
            }
            if (m->supMenu != k || m->supItem != it) m->supMenu = m->supItem = -1;
            if (it >= 0 && (*w->items)[static_cast<size_t>(it)].hasSub && w->openSub != it) {
                if (m->pendMenu != k || m->pendItem != it) {
                    m->pendMenu = k;
                    m->pendItem = it;
                    SetTimer(root, kMenuHoverTimer, 220, nullptr);
                }
            } else {
                KillTimer(root, kMenuHoverTimer);
                m->pendMenu = -1;
            }
            return;
        }
        case WM_LBUTTONDOWN:
            if (k < 0) {  // click outside every menu closes them all
                MenuFinish(m);
                return;
            }
            if (topw->isContext && static_cast<size_t>(k) != last) {  // click on a lower menu: only the context menu goes
                MenuCloseTop(m);
                return;
            }
            m->pressMenu = k;
            m->pressItem = ItemAtPoint(m->stack[static_cast<size_t>(k)].get(), pt);
            m->downPt = pt;
            return;
        case WM_LBUTTONUP: {
            int pm = m->pressMenu, pi = m->pressItem;
            m->pressMenu = m->pressItem = -1;
            if (k < 0 || k != pm || pi < 0) return;
            if (ItemAtPoint(m->stack[static_cast<size_t>(k)].get(), pt) != pi) return;
            {
                MenuWnd* pw = m->stack[static_cast<size_t>(k)].get();
                const MItem& pe = (*pw->items)[static_cast<size_t>(pi)];
                if (pe.treeKids && pe.depth >= 1) {  // a click on the +/- box folds or unfolds, it does not move anything
                    RECT bx = MoveToggleRect(m, pe, pw->top[static_cast<size_t>(pi)] - pw->scroll, pw->hgt[static_cast<size_t>(pi)]);
                    InflateRect(&bx, MPx(m, 3), MPx(m, 3));
                    POINT cp{pt.x - pw->screenRc.left, pt.y - pw->screenRc.top};
                    if (PtInRect(&bx, cp)) {
                        ToggleMoveTree(m, static_cast<size_t>(k), pi);
                        return;
                    }
                }
            }
            ActivateEntry(m, static_cast<size_t>(k), pi);
            return;
        }
        case WM_MBUTTONUP: {
            if (k < 0 || topw->isContext) return;
            MenuWnd* w = m->stack[static_cast<size_t>(k)].get();
            int it = ItemAtPoint(w, pt);
            if (it < 0) return;
            const MItem& mi = (*w->items)[static_cast<size_t>(it)];
            if (mi.hasSub && mi.hasRef) {  // a bookmark folder: open everything in it in tabs
                Action a;
                a.kind = ActKind::OpenAll;
                a.openMode = 1;
                a.hasNode = true;
                a.node = mi.ref;
                HWND bar = m->bar;
                MenuFinish(m);
                tl_pendingAction = std::move(a);
                tl_hasPending = true;
                PostMessageW(bar, g_msgBar, kBarRunAction, 0);
                return;
            }
            if (mi.hasSub || !mi.hasAction || mi.act.kind != ActKind::Navigate || !Selectable(mi)) return;
            if (!TargetIsFolder(mi.act.node.target)) return;  // new tabs are for folders only
            ActivateEntry(m, static_cast<size_t>(k), it, false, 1);  // middle click: new tab (closes the menus: `m` is gone)
            return;
        }
        case WM_RBUTTONUP: {
            if (k < 0) {  // outside every menu: they close; on an entry of the bar its own context menu opens right away
                HWND bar = m->bar;
                int hi = -2;  // -2: the click is not on the bar
                BarState* bs = IsWindow(bar) ? BarOf(bar) : nullptr;
                if (bs && bs->hwnd && !tl_drag.active) {
                    POINT cp = pt;
                    ScreenToClient(bs->hwnd, &cp);
                    RECT cr{};
                    GetClientRect(bs->hwnd, &cr);
                    if (PtInRect(&cr, cp)) hi = HitTest(bs, cp.x, cp.y);
                }
                MenuFinish(m);  // nothing of `m` is used afterwards
                if (hi != -2) {
                    tl_ctxPt = pt;
                    PostMessageW(bar, g_msgBar, kBarOpenContext, static_cast<LPARAM>(hi));
                }
                return;
            }
            if (topw->isContext) {
                if (static_cast<size_t>(k) == last) return;  // on the context menu itself
                MenuCloseTop(m);  // right click on a lower menu: its context menu replaces the open one (below)
            }
            MenuWnd* w = m->stack[static_cast<size_t>(k)].get();
            int it = ItemAtPoint(w, pt);
            if (it >= 0 && w->hot != it && Selectable((*w->items)[static_cast<size_t>(it)])) {  // the entry that gets the menu is highlighted
                w->hot = it;
                InvalidateRect(w->hwnd, nullptr, FALSE);
            }
            if (it >= 0 && (*w->items)[static_cast<size_t>(it)].hasRef) {
                NodeRef ref = (*w->items)[static_cast<size_t>(it)].ref;
                KillTimer(root, kMenuHoverTimer);
                m->pendMenu = -1;
                w->ctxItem = it;
                OpenContext(m, pt, ref);
                if (w->hwnd) InvalidateRect(w->hwnd, nullptr, FALSE);  // the entry takes the accent now (the context menu is on the stack)
            }
            return;
        }
        default:
            return;
    }
}

// Ctrl, Shift and Alt must always reach Explorer: while a bookmark is dragged they choose copy / new window / delete.
static bool IsModifierKey(UINT vk) {
    return vk == VK_SHIFT || vk == VK_LSHIFT || vk == VK_RSHIFT || vk == VK_CONTROL || vk == VK_LCONTROL || vk == VK_RCONTROL ||
           vk == VK_MENU || vk == VK_LMENU || vk == VK_RMENU;
}

static bool MenuKey(MenuMgr* m, UINT vk) {
    if (m->stack.empty()) return false;
    if (tl_drag.active) {  // Esc cancels a drag; no other key acts meanwhile (the modifier keys are left alone)
        if (IsModifierKey(vk)) return false;
        if (vk == VK_ESCAPE) DragCancel();
        return true;
    }
    size_t k = m->stack.size() - 1;
    MenuWnd* w = m->stack[k].get();
    int n = static_cast<int>(w->items->size());
    auto move = [&](int dir) {
        int i = w->hot;
        if (i >= 0 && (*w->items)[static_cast<size_t>(i)].iconOnly)  // up / down leave the row of icons
            while (i + dir >= 0 && i + dir < n && (*w->items)[static_cast<size_t>(i + dir)].iconOnly) i += dir;
        for (int c = 0; c < n; ++c) {
            i = (i < 0) ? (dir > 0 ? 0 : n - 1) : (i + dir + n) % n;
            if (Selectable((*w->items)[static_cast<size_t>(i)])) {
                w->hot = i;
                EnsureVisible(w, i);
                InvalidateRect(w->hwnd, nullptr, FALSE);
                return;
            }
        }
    };
    if (vk != VK_ESCAPE) m->keyMode = true;
    if ((vk == VK_LEFT || vk == VK_RIGHT) && w->hot >= 0 && (*w->items)[static_cast<size_t>(w->hot)].iconOnly) {  // along the row of icons
        int dir = vk == VK_LEFT ? -1 : 1;
        for (int j = w->hot + dir; j >= 0 && j < n && (*w->items)[static_cast<size_t>(j)].iconOnly; j += dir)
            if (Selectable((*w->items)[static_cast<size_t>(j)])) {
                w->hot = j;
                InvalidateRect(w->hwnd, nullptr, FALSE);
                break;
            }
        return true;
    }
    switch (vk) {
        case VK_ESCAPE:
            MenuCloseTop(m);
            return true;
        case VK_DOWN:
            move(1);
            return true;
        case VK_UP:
            move(-1);
            return true;
        case VK_HOME:
            w->hot = -1;
            move(1);
            return true;
        case VK_END:
            w->hot = -1;
            move(-1);
            return true;
        case VK_RIGHT:
            if (w->hot >= 0) {
                const MItem& e = (*w->items)[static_cast<size_t>(w->hot)];
                if (e.treeKids && e.depth >= 1) {  // "Move to" tree: unfold the folder, or step into it when it is already open
                    if (e.collapsed) {
                        ToggleMoveTree(m, k, w->hot);
                    } else {
                        for (int j = w->hot + 1; j < n && (*w->items)[static_cast<size_t>(j)].depth > e.depth; ++j) {
                            const MItem& c = (*w->items)[static_cast<size_t>(j)];
                            if (!c.hidden && Selectable(c)) {
                                w->hot = j;
                                EnsureVisible(w, j);
                                InvalidateRect(w->hwnd, nullptr, FALSE);
                                break;
                            }
                        }
                    }
                } else if (e.hasSub) {
                    OpenChild(m, k, w->hot, true);
                }
            }
            return true;
        case VK_LEFT:
            if (w->hot >= 0) {
                const MItem& e = (*w->items)[static_cast<size_t>(w->hot)];
                if (e.treeKids && e.depth >= 1 && !e.collapsed) {  // "Move to" tree: fold an open folder
                    ToggleMoveTree(m, k, w->hot);
                    return true;
                }
                if (e.depth >= 2) {  // ... or go up to the folder that holds this one
                    for (int j = w->hot - 1; j >= 0; --j) {
                        const MItem& pe = (*w->items)[static_cast<size_t>(j)];
                        if (pe.depth >= 0 && pe.depth < e.depth) {
                            if (!pe.hidden && Selectable(pe)) {
                                w->hot = j;
                                EnsureVisible(w, j);
                                InvalidateRect(w->hwnd, nullptr, FALSE);
                                return true;
                            }
                            break;
                        }
                    }
                }
            }
            if (m->stack.size() > 1) MenuCloseTop(m);
            return true;
        case VK_RETURN:
        case VK_SPACE:
            if (w->hot >= 0) ActivateEntry(m, k, w->hot, true);
            return true;
        default:
            return false;
    }
}

// Keyboard hook of the menu's own thread (WH_KEYBOARD, this thread only: it runs inside the thread's message loop and never
// sees the keys typed in other programs). It exists ONLY while one of the mod's menus is open (installed in OpenRootMenu,
// removed in MenuFinish when the menu closes or the mod unloads). It reads the key code of a key-down message and only
// consumes the keys the menu uses (arrows, Home/End, Enter, Space, Esc; while a bookmark is being dragged Esc cancels the drag
// and the other keys except Ctrl / Shift / Alt are ignored). Nothing is stored or sent anywhere. Every other key goes on to Explorer.
static LRESULT CALLBACK MenuKbdHook(int code, WPARAM wp, LPARAM lp) {
    MenuMgr* m = tl_mgr;
    if (code == HC_ACTION && m && !m->closing && !(lp & (static_cast<LPARAM>(1) << 31)))
        if (MenuKey(m, static_cast<UINT>(wp))) return 1;  // handled: Explorer must not see the key
    return CallNextHookEx(nullptr, code, wp, lp);
}

static LRESULT CALLBACK MenuMouseHook(int code, WPARAM wp, LPARAM lp) {  // the wheel goes to the focused window, not to us
    MenuMgr* m = tl_mgr;
    if (code == HC_ACTION && m && !m->closing && wp == WM_MOUSEWHEEL && lp && !m->stack.empty()) {
        auto* ms = reinterpret_cast<MOUSEHOOKSTRUCTEX*>(lp);
        int k = MenuAtPoint(m, ms->pt);
        if (k < 0) k = static_cast<int>(m->stack.size()) - 1;
        short delta = static_cast<short>(HIWORD(ms->mouseData));
        ScrollMenu(m->stack[static_cast<size_t>(k)].get(), -delta * m->rowH * 3 / 120);
        return 1;
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

// Segoe Fluent Icons / Segoe MDL2 Assets glyph of a command entry. The accent colour covers `part` of the glyph (percent of
// the 16 px square: left, top, right, bottom): the arrow, the plus, the lid... the rest keeps the text colour.
// `mode` says which separate parts of the glyph take the accent, among those whose centre lies inside the rectangle:
// 0 any part, 1 parts inside another part (the circle in a gear, the lines in a bin), 2 flat parts (a horizontal line),
// 3 dots (small round parts), 4 every part except the biggest one (the arrow next to a window), 5 flat parts inside another
// part (the lines of a list), 6 the biggest part with everything inside it, 7 the tall thin left-most part (a text cursor) and the parts inside others, 8 the inside
// of the frame of a picture (sun and mountain, even when the mountain touches the frame).
struct GlyphSpec {
    const wchar_t* g = nullptr;
    int l = 0, t = 0, r = 100, b = 100;
    int mode = 0;
};
static GlyphSpec MenuGlyph(const MItem& it) {
    if (it.kind != MItem::Cmd || it.icon || it.checked) return {};
    if (it.hasSub) return it.text == T(L"Move to") ? GlyphSpec{L"\uE8DE", 50, 50, 100, 100} : GlyphSpec{};
    if (!it.hasAction) {  // the greyed Undo / Redo
        const wchar_t* undoP = T(L"Undo bookmark change");
        const wchar_t* redoP = T(L"Redo bookmark change");
        if (it.text.compare(0, wcslen(undoP), undoP) == 0) return {L"\uE7A7", 0, 0, 100, 100};
        if (it.text.compare(0, wcslen(redoP), redoP) == 0) return {L"\uE7A6", 0, 0, 100, 100};
        return {};
    }
    switch (it.act.kind) {
        case ActKind::Navigate:
            return it.act.openMode == 1 ? GlyphSpec{L"\uE8A7", 40, 0, 100, 60, 4}
                   : it.act.openMode == 2 ? GlyphSpec{L"\uE78B", 40, 0, 100, 60, 4}
                                          : GlyphSpec{L"\uE8E5", 0, 0, 100, 100, 6};
        case ActKind::OpenAll: return it.act.openMode == 2 ? GlyphSpec{L"\uE78B", 40, 0, 100, 60, 4} : GlyphSpec{L"\uE8A9", 0, 0, 50, 50};
        case ActKind::Rename: return {L"\uE8AC", 0, 0, 100, 100, 7};
        case ActKind::Delete: return {L"\uE74D", 0, 0, 100, 100, 1};
        case ActKind::Duplicate: return {L"\uE8C8", 30, 30, 100, 100};
        case ActKind::NewFolder: return {L"\uE8F4", 50, 50, 100, 100};
        case ActKind::NewSeparator: return {L"\uE710", 0, 0, 100, 100};
        case ActKind::Import: return {L"\uE896", 0, 0, 100, 100, 2};
        case ActKind::Export: return {L"\uE898", 0, 0, 100, 100, 2};
        case ActKind::Settings: return {L"\uE713", 0, 0, 100, 100, 1};
        case ActKind::Manager: return {L"\uE8F1", 55, 0, 100, 100};
        case ActKind::Undo: return {L"\uE7A7", 0, 0, 100, 100};
        case ActKind::Redo: return {L"\uE7A6", 0, 0, 100, 100};
        case ActKind::SaveTabs: return {L"\uF2CE", 0, 0, 100, 100, 5};
        case ActKind::ChangeIcon: return {L"\uE91B", 0, 0, 100, 100, 8};
        case ActKind::ResetIcon: return {L"\uE72C", 0, 0, 100, 50};
        default: return {};  // "Move to" destinations: the list of folders is already a tree
    }
}

static const GlyphMask* GlyphMaskFor(MenuMgr* m, const GlyphSpec& gs) {
    wchar_t keyBuf[64];
    swprintf(keyBuf, ARRAYSIZE(keyBuf), L"%lc|%d|%d|%d|%d|%d", gs.g[0], gs.l, gs.t, gs.r, gs.b, gs.mode);
    auto found = m->glyphMasks.find(keyBuf);
    if (found != m->glyphMasks.end()) return found->second.cw ? &found->second : nullptr;
    GlyphMask& gm = m->glyphMasks[keyBuf];  // cw stays 0 when anything below fails: the plain glyph is drawn instead
    LOGFONTW lf{};
    if (!m->glyphFont || !GetObjectW(m->glyphFont, sizeof(lf), &lf)) return nullptr;
    lf.lfQuality = ANTIALIASED_QUALITY;  // grey levels, no colour fringes: the coverage is read from the picture
    HFONT font = CreateFontIndirectW(&lf);
    int px = MPx(m, 16), pad = std::max(2, px / 8), cw = px + 2 * pad;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = cw;
    bi.bmiHeader.biHeight = -cw;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC mdc = CreateCompatibleDC(nullptr);
    HBITMAP dib = mdc ? CreateDIBSection(mdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    bool ok = font && mdc && dib && bits;
    if (ok) {
        HGDIOBJ ob = SelectObject(mdc, dib), of = SelectObject(mdc, font);
        memset(bits, 0, static_cast<size_t>(cw) * static_cast<size_t>(cw) * 4);
        SetBkMode(mdc, TRANSPARENT);
        SetTextColor(mdc, RGB(255, 255, 255));
        RECT r{0, 0, cw, cw};
        DrawTextW(mdc, gs.g, 1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        GdiFlush();
        SelectObject(mdc, of);
        SelectObject(mdc, ob);
        size_t total = static_cast<size_t>(cw) * static_cast<size_t>(cw);
        const uint32_t* px32 = static_cast<const uint32_t*>(bits);
        std::vector<uint8_t> cov(total), acc(total, 0);
        for (size_t i = 0; i < total; ++i) cov[i] = static_cast<uint8_t>((px32[i] >> 8) & 0xFF);

        // The separate parts of the glyph (8-connected pixels that are clearly inked).
        constexpr int kInk = 80;
        std::vector<int> lab(total, 0);
        struct Part { long n = 0; double sx = 0, sy = 0; int x0 = 1 << 20, x1 = -1, y0 = 1 << 20, y1 = -1; };
        std::vector<Part> parts(1);
        std::vector<int> stack;
        for (int y0 = 0; y0 < cw; ++y0)
            for (int x0 = 0; x0 < cw; ++x0) {
                size_t i0 = static_cast<size_t>(y0) * static_cast<size_t>(cw) + static_cast<size_t>(x0);
                if (cov[i0] < kInk || lab[i0]) continue;
                int id = static_cast<int>(parts.size());
                parts.emplace_back();
                stack.assign(1, static_cast<int>(i0));
                lab[i0] = id;
                while (!stack.empty()) {
                    int cur = stack.back();
                    stack.pop_back();
                    int cx = cur % cw, cy = cur / cw;
                    parts[static_cast<size_t>(id)].n++;
                    parts[static_cast<size_t>(id)].sx += cx + 0.5;
                    parts[static_cast<size_t>(id)].sy += cy + 0.5;
                    parts[static_cast<size_t>(id)].x0 = std::min(parts[static_cast<size_t>(id)].x0, cx);
                    parts[static_cast<size_t>(id)].x1 = std::max(parts[static_cast<size_t>(id)].x1, cx);
                    parts[static_cast<size_t>(id)].y0 = std::min(parts[static_cast<size_t>(id)].y0, cy);
                    parts[static_cast<size_t>(id)].y1 = std::max(parts[static_cast<size_t>(id)].y1, cy);
                    for (int dy = -1; dy <= 1; ++dy)
                        for (int dx = -1; dx <= 1; ++dx) {
                            int nx = cx + dx, ny = cy + dy;
                            if (nx < 0 || ny < 0 || nx >= cw || ny >= cw) continue;
                            size_t ni = static_cast<size_t>(ny) * static_cast<size_t>(cw) + static_cast<size_t>(nx);
                            if (cov[ni] >= kInk && !lab[ni]) {
                                lab[ni] = id;
                                stack.push_back(static_cast<int>(ni));
                            }
                        }
                }
            }
        double rl = pad + px * gs.l / 100.0, rt = pad + px * gs.t / 100.0, rr = pad + px * gs.r / 100.0, rb = pad + px * gs.b / 100.0;
        int partCount = static_cast<int>(parts.size()) - 1, accParts = 0;
        std::vector<char> isAcc(parts.size(), 0);
        int bigIdx = 1;
        for (int k = 1; k <= partCount; ++k)
            if (parts[static_cast<size_t>(k)].n > parts[static_cast<size_t>(bigIdx)].n) bigIdx = k;
        for (int k = 1; k <= partCount; ++k) {
            double cx = parts[static_cast<size_t>(k)].sx / static_cast<double>(parts[static_cast<size_t>(k)].n);
            double cy = parts[static_cast<size_t>(k)].sy / static_cast<double>(parts[static_cast<size_t>(k)].n);
            const Part& pk = parts[static_cast<size_t>(k)];
            int bw = pk.x1 - pk.x0 + 1, bh = pk.y1 - pk.y0 + 1;
            bool pick = true;
            if (gs.mode == 1 || gs.mode == 5) {  // inside the box of another part (mode 5: and flat, like a line)
                pick = false;
                for (int o = 1; o <= partCount && !pick; ++o) {
                    const Part& po = parts[static_cast<size_t>(o)];
                    int tol = px / 10 + 1;  // a line may stick out of the outline around it by a pixel or two
                    if (o != k && pk.x0 >= po.x0 - tol && pk.x1 <= po.x1 + tol && pk.y0 >= po.y0 - tol && pk.y1 <= po.y1 + tol && po.n > pk.n) pick = true;
                }
                if (gs.mode == 5) pick = pick && 2 * bw >= 3 * bh;
            } else if (gs.mode == 6) {
                const Part& pb = parts[static_cast<size_t>(bigIdx)];
                pick = k == bigIdx || (pk.x0 >= pb.x0 && pk.x1 <= pb.x1 && pk.y0 >= pb.y0 && pk.y1 <= pb.y1);
            } else if (gs.mode == 7) {
                pick = bh >= 2 * bw && bh >= px / 3;
                if (pick)  // several tall parts (the cursor and the curved edge beside it): only the left-most one is the cursor
                    for (int o = 1; o <= partCount; ++o) {
                        const Part& po = parts[static_cast<size_t>(o)];
                        if (o != k && po.n > 0 && (po.y1 - po.y0) >= 2 * (po.x1 - po.x0) && (po.y1 - po.y0) >= px / 3 &&
                            po.sx / static_cast<double>(po.n) < pk.sx / static_cast<double>(pk.n))
                            pick = false;
                    }
                for (int o = 1; o <= partCount && !pick; ++o) {  // the letter inside the box is coloured with the cursor
                    const Part& po = parts[static_cast<size_t>(o)];
                    int tol = px / 10 + 1;
                    if (o != k && pk.x0 >= po.x0 - tol && pk.x1 <= po.x1 + tol && pk.y0 >= po.y0 - tol && pk.y1 <= po.y1 + tol && po.n > pk.n) pick = true;
                }
            } else if (gs.mode == 2) {
                pick = bw >= 2 * bh && bw >= px / 3;
            } else if (gs.mode == 3) {
                pick = bw <= px * 3 / 8 && bh <= px * 3 / 8 && bw <= 2 * bh && bh <= 2 * bw;
            } else if (gs.mode == 4) {
                long big = 0;
                for (int o = 1; o <= partCount; ++o) big = std::max(big, parts[static_cast<size_t>(o)].n);
                pick = pk.n < big;
            }
            isAcc[static_cast<size_t>(k)] = pick && cx >= rl && cx <= rr && cy >= rt && cy <= rb;
            accParts += isAcc[static_cast<size_t>(k)] ? 1 : 0;
        }
        if (gs.mode == 8 && partCount >= 1) {  // picture: everything inside the frame's own stroke, plus separate parts inside it
            const Part& bp = parts[static_cast<size_t>(bigIdx)];
            int ins = px / 20 + 1;
            int rad = px / 4 + 2;  // radius of the frame's rounded corners
            for (int y = 0; y < cw; ++y)
                for (int x = 0; x < cw; ++x) {
                    size_t i = static_cast<size_t>(y) * static_cast<size_t>(cw) + static_cast<size_t>(x);
                    if (!cov[i]) continue;
                    int l = lab[i];
                    for (int dy = -2; dy <= 2 && !l; ++dy)
                        for (int dx = -2; dx <= 2 && !l; ++dx) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && ny >= 0 && nx < cw && ny < cw) l = lab[static_cast<size_t>(ny) * static_cast<size_t>(cw) + static_cast<size_t>(nx)];
                        }
                    if (!l) continue;
                    const Part& pl = parts[static_cast<size_t>(l)];
                    bool in = l == bigIdx ? (x >= bp.x0 + ins && x <= bp.x1 - ins && y >= bp.y0 + ins && y <= bp.y1 - ins - 1)
                                          : (pl.x0 >= bp.x0 && pl.x1 <= bp.x1 && pl.y0 >= bp.y0 && pl.y1 <= bp.y1);
                    bool topC = y < bp.y0 + rad, botC = false;
                    if (in && l == bigIdx && (topC || botC)) {  // the frame's corners are rounded: keep out of the curve
                        double ccx = x + 0.5 < bp.x0 + rad ? bp.x0 + rad : (x + 0.5 > bp.x1 + 1 - rad ? bp.x1 + 1 - rad : -1);
                        if (ccx >= 0) {
                            double ddx = x + 0.5 - ccx, ddy = y + 0.5 - (topC ? bp.y0 + rad : bp.y1 + 1 - rad);
                            in = std::sqrt(ddx * ddx + ddy * ddy) <= rad - ins - 0.5;
                        }
                    }
                    acc[i] = in ? 255 : 0;
                }
        } else if (partCount >= 2 && accParts > 0 && accParts < partCount) {  // whole parts: the faint edge pixels follow their part
            for (int y = 0; y < cw; ++y)
                for (int x = 0; x < cw; ++x) {
                    size_t i = static_cast<size_t>(y) * static_cast<size_t>(cw) + static_cast<size_t>(x);
                    if (!cov[i]) continue;
                    int l = lab[i];
                    for (int dy = -2; dy <= 2 && !l; ++dy)
                        for (int dx = -2; dx <= 2 && !l; ++dx) {
                            int nx = x + dx, ny = y + dy;
                            if (nx >= 0 && ny >= 0 && nx < cw && ny < cw) l = lab[static_cast<size_t>(ny) * static_cast<size_t>(cw) + static_cast<size_t>(nx)];
                        }
                    acc[i] = (l && isAcc[static_cast<size_t>(l)]) ? 255 : 0;
                }
        } else if (partCount >= 2 && accParts == partCount) {
            std::fill(acc.begin(), acc.end(), static_cast<uint8_t>(255));
        } else {  // parts not separable: the accent fades in over an oval around the place, never a hard-edged rectangle
            double ccx = (rl + rr) / 2, ccy = (rt + rb) / 2, ra = std::max(1.0, (rr - rl) / 2), rb2 = std::max(1.0, (rb - rt) / 2);
            for (int y = 0; y < cw; ++y)
                for (int x = 0; x < cw; ++x) {
                    double dx = (x + 0.5 - ccx) / ra, dy = (y + 0.5 - ccy) / rb2, d = std::sqrt(dx * dx + dy * dy);
                    acc[static_cast<size_t>(y) * static_cast<size_t>(cw) + static_cast<size_t>(x)] =
                        static_cast<uint8_t>(255.0 * std::clamp((1.25 - d) / 0.4, 0.0, 1.0));
                }
        }
        gm.cw = cw;
        gm.pad = pad;
        gm.cov = std::move(cov);
        gm.acc = std::move(acc);
    }
    if (dib) DeleteObject(dib);
    if (mdc) DeleteDC(mdc);
    if (font) DeleteObject(font);
    return gm.cw ? &gm : nullptr;
}

// Draws the glyph of a mask at (ox, oy): each pixel in the text colour, or in the accent colour where the mask says so.
static void BlendGlyphMask(HDC dc, const GlyphMask& gm, int ox, int oy, COLORREF text, COLORREF accent) {
    int cw = gm.cw;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = cw;
    bi.bmiHeader.biHeight = -cw;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC tdc = CreateCompatibleDC(dc);
    HBITMAP tb = tdc ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    if (tb && bits) {
        HGDIOBJ old = SelectObject(tdc, tb);
        BitBlt(tdc, 0, 0, cw, cw, dc, ox, oy, SRCCOPY);  // what is behind the glyph
        GdiFlush();
        uint32_t* px = static_cast<uint32_t*>(bits);
        int tr = GetRValue(text), tg = GetGValue(text), tbl = GetBValue(text);
        int ar = GetRValue(accent), ag = GetGValue(accent), ab = GetBValue(accent);
        size_t total = static_cast<size_t>(cw) * static_cast<size_t>(cw);
        for (size_t i = 0; i < total; ++i) {
            int a = gm.cov[i];
            if (!a) continue;
            int w = gm.acc[i];
            int sr = tr + (ar - tr) * w / 255, sg = tg + (ag - tg) * w / 255, sb = tbl + (ab - tbl) * w / 255;
            uint32_t d = px[i];
            int dr = (d >> 16) & 0xFF, dg = (d >> 8) & 0xFF, db = d & 0xFF;
            dr += (sr - dr) * a / 255;
            dg += (sg - dg) * a / 255;
            db += (sb - db) * a / 255;
            px[i] = (static_cast<uint32_t>(dr) << 16) | (static_cast<uint32_t>(dg) << 8) | static_cast<uint32_t>(db);
        }
        BitBlt(dc, ox, oy, cw, cw, tdc, 0, 0, SRCCOPY);
        SelectObject(tdc, old);
    }
    if (tb) DeleteObject(tb);
    if (tdc) DeleteDC(tdc);
}

static void PaintMenu(MenuMgr* m, MenuWnd* w, HDC hdc, const RECT& cr) {
    int W = cr.right, H = cr.bottom;
    HDC dc = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, W, H);
    if (!dc || !bmp) {
        if (bmp) DeleteObject(bmp);
        if (dc) DeleteDC(dc);
        return;
    }
    const MenuTheme& th = m->th;
    HGDIOBJ oldBmp = SelectObject(dc, bmp);
    FillRectColor(dc, cr, th.bg);
    int bw = std::max(1, MPx(m, 1));
    if (!m->dwmBorder) {
        FillRectColor(dc, RECT{0, 0, W, bw}, th.border);
        FillRectColor(dc, RECT{0, H - bw, W, H}, th.border);
        FillRectColor(dc, RECT{0, 0, bw, H}, th.border);
        FillRectColor(dc, RECT{W - bw, 0, W, H}, th.border);
    }
    SetBkMode(dc, TRANSPARENT);
    HGDIOBJ oldFont = m->font ? SelectObject(dc, m->font) : nullptr;
    int iconSz = MPx(m, 16);
    for (size_t i = 0; i < w->items->size(); ++i) {
        const MItem& it = (*w->items)[i];
        int y = w->top[i] - w->scroll, hgt = w->hgt[i];
        if (it.hidden || y + hgt < 0 || y > H) continue;
        if (it.kind == MItem::Sep) {
            FillRectColor(dc, RECT{MPx(m, 4), y + hgt / 2, W - MPx(m, 4), y + hgt / 2 + bw}, Blend(th.bg, th.text, 30));
            continue;
        }
        RECT row{MPx(m, 4), y + MPx(m, 1), W - MPx(m, 4), y + hgt - MPx(m, 1)};  // a small gap between the pills
        if (it.iconOnly && i < w->left.size()) row = RECT{w->left[i] + MPx(m, 2), y + MPx(m, 1), w->left[i] + w->wid[i] - MPx(m, 2), y + hgt - MPx(m, 1)};
        bool hot = (static_cast<int>(i) == w->hot && it.enabled) || static_cast<int>(i) == w->openSub;
        bool ctxOwner = static_cast<int>(i) == w->ctxItem && m->stack.size() >= 2 && m->stack.back()->isContext &&
                        m->stack[m->stack.size() - 2].get() == w;  // its context menu is open
        bool atHere = it.checked && it.depth >= 0;  // "Move to": the folder where the bookmark is now, highlighted like an entry
        COLORREF accentFill = BlendF(th.bg, th.accent, th.dark ? 0.30 : 0.22);
        if (ctxOwner || atHere) DrawRoundedBg(dc, row, accentFill, MPx(m, 4));
        else if (hot) DrawRoundedBg(dc, row, th.hover, MPx(m, 4));
        COLORREF text = (atHere || it.enabled) ? th.text : th.gray;
        COLORREF accent = it.enabled ? th.accent : th.gray;
        if (it.icon) {
            DrawIconEx(dc, MPx(m, 12), y + (hgt - iconSz) / 2, it.icon, iconSz, iconSz, 0, nullptr, DI_NORMAL);
        } else if (it.checked && it.depth < 0) {
            RECT cb{MPx(m, 10), y, MPx(m, 32), y + hgt};
            HGDIOBJ prev = m->iconFont ? SelectObject(dc, m->iconFont) : nullptr;
            SetTextColor(dc, text);
            DrawTextW(dc, m->iconFont ? L"" : L"✓", 1, &cb, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            if (prev) SelectObject(dc, prev);
        } else if (GlyphSpec gs = m->glyphFont ? MenuGlyph(it) : GlyphSpec{}; gs.g) {
            RECT gr{MPx(m, 10), y, MPx(m, 30), y + hgt};
            if (it.iconOnly) gr = RECT{row.left, y, row.right, y + hgt};  // centred in its cell
            HGDIOBJ prev = SelectObject(dc, m->glyphFont);
            SetTextColor(dc, text);
            if (accent != text) {  // the parts of the glyph that take the accent colour are drawn pixel by pixel
                if (const GlyphMask* gm = GlyphMaskFor(m, gs)) {
                    int ox = (gr.left + gr.right) / 2 - gm->cw / 2, oy = (gr.top + gr.bottom) / 2 - gm->cw / 2;
                    BlendGlyphMask(dc, *gm, ox, oy, text, accent);
                    SelectObject(dc, prev);
                    goto glyphDone;
                }
            }
            DrawTextW(dc, gs.g, 1, &gr, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            SelectObject(dc, prev);
        }
        glyphDone:
        if (it.iconOnly) continue;  // icon buttons have no text
        int x = MPx(m, 36);
        if (it.depth >= 0) {  // "Move to": the folders as a tree, like the bookmark manager
            int step = MoveStep(m), lw = std::max(1, MPx(m, 1));
            COLORREF lc = Blend(th.bg, th.text, 50);
            RECT bx{};
            bool chev = it.treeKids && it.depth >= 1;
            if (chev) bx = MoveToggleRect(m, it, y, hgt);
            auto lineX = [&](int level) { return x + level * step + iconSz / 2; };
            auto vline = [&](int lx, int y0, int y1) {  // dotted, like the branches of the tree of the bookmark manager
                for (int yy = y0; yy < y1; yy += 2 * lw) FillRectColor(dc, RECT{lx, yy, lx + lw, std::min(yy + lw, y1)}, lc);
            };
            auto hline = [&](int x0, int x1, int ly) {
                for (int xx = x0; xx < x1; xx += 2 * lw) FillRectColor(dc, RECT{xx, ly, std::min(xx + lw, x1), ly + lw}, lc);
            };
            for (int lv = 1; lv < it.depth; ++lv)  // ancestors that continue below this row
                if (lv - 1 < static_cast<int>(it.cont.size()) && it.cont[static_cast<size_t>(lv - 1)])
                    vline(lineX(lv - 1), y, y + hgt);
            if (it.depth >= 1) {
                bool lastSib = it.depth - 1 < static_cast<int>(it.cont.size()) ? !it.cont[static_cast<size_t>(it.depth - 1)] : true;
                int lx = lineX(it.depth - 1), my = y + hgt / 2;
                int vEnd = lastSib ? my + lw : y + hgt;
                if (chev) {  // the branch stops short of the chevron, which keeps its own space
                    int gap = MPx(m, 2);
                    vline(lx, y, std::min<int>(vEnd, bx.top - gap));
                    if (vEnd > bx.bottom + gap) vline(lx, bx.bottom + gap, vEnd);
                    hline(bx.right + gap, x + it.depth * step - MPx(m, 2), my);
                } else {
                    vline(lx, y, vEnd);
                    hline(lx, x + it.depth * step - MPx(m, 2), my);
                }
            }
            if (chev) {  // a chevron before the folder icon, in the text colour like the tree of the manager
                HGDIOBJ prev = m->iconFont ? SelectObject(dc, m->iconFont) : nullptr;
                SetTextColor(dc, text);
                DrawTextW(dc, m->iconFont ? (it.collapsed ? L"\uE76C" : L"\uE70D") : (it.collapsed ? L"›" : L"v"), 1, &bx,
                          DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
                if (prev) SelectObject(dc, prev);
            }
            if (HICON fi = SharedFolderIcon())
                DrawIconEx(dc, x + it.depth * step, y + (hgt - iconSz) / 2, fi, iconSz, iconSz, 0, nullptr, DI_NORMAL);
            x += it.depth * step + iconSz + MPx(m, 6);
        }
        RECT tr{x, y, W - MPx(m, 30), y + hgt};
        SetTextColor(dc, text);
        DrawTextW(dc, it.text.c_str(), static_cast<int>(it.text.size()), &tr,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
        if (it.hasSub) {
            RECT ar{W - MPx(m, 30), y, W - MPx(m, 8), y + hgt};
            HGDIOBJ prev = m->iconFont ? SelectObject(dc, m->iconFont) : nullptr;
            SetTextColor(dc, text);
            DrawTextW(dc, m->iconFont ? L"" : L"›", 1, &ar, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            if (prev) SelectObject(dc, prev);
        }
    }
    if (oldFont) SelectObject(dc, oldFont);
    if (tl_drop.valid && tl_drop.vis != DropDest::None && !tl_drop.onBar && tl_drop.menu == w)
        DrawDropMark(dc, tl_drop, th.accent, std::max(2, MPx(m, 2)), MPx(m, 4));
    BitBlt(hdc, 0, 0, W, H, dc, 0, 0, SRCCOPY);
    SelectObject(dc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(dc);
}

static LRESULT CALLBACK MenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
        return DefWindowProcW(hwnd, msg, wParam, lParam);  // the default handling must still see WM_NCCREATE
    }
    try {
        switch (msg) {
            case WM_SETCURSOR:
                if (tl_drag.active) {
                    SetCursor(LoadCursorW(nullptr, (tl_drop.valid || tl_drag.openTab || tl_drag.copyOut) ? IDC_ARROW : IDC_NO));
                    return TRUE;
                }
                break;
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
            case WM_ERASEBKGND:
                return 1;
            case WM_PRINTCLIENT: {  // AnimateWindow (the fade-in) asks the window to draw itself into a bitmap
                auto* w = reinterpret_cast<MenuWnd*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
                RECT cr{};
                GetClientRect(hwnd, &cr);
                if (w && tl_mgr && wParam && cr.right > 0 && cr.bottom > 0) PaintMenu(tl_mgr, w, reinterpret_cast<HDC>(wParam), cr);
                return 0;
            }
            case WM_PAINT: {
                PAINTSTRUCT ps;
                HDC hdc = BeginPaint(hwnd, &ps);
                auto* w = reinterpret_cast<MenuWnd*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
                RECT cr{};
                GetClientRect(hwnd, &cr);
                if (w && tl_mgr && hdc && cr.right > 0 && cr.bottom > 0) PaintMenu(tl_mgr, w, hdc, cr);
                EndPaint(hwnd, &ps);
                return 0;
            }
            case WM_MOUSEMOVE:
            case WM_LBUTTONDOWN:
            case WM_LBUTTONUP:
            case WM_RBUTTONDOWN:
            case WM_RBUTTONUP:
            case WM_MBUTTONDOWN:
            case WM_MBUTTONUP:
                if (tl_mgr) {
                    DWORD p = GetMessagePos();
                    MenuMouse(tl_mgr, msg, POINT{GET_X_LPARAM(static_cast<LPARAM>(p)), GET_Y_LPARAM(static_cast<LPARAM>(p))});
                }
                return 0;
            case WM_CAPTURECHANGED:  // another window took the mouse: do not leave menus floating around
                if (tl_mgr && !tl_mgr->switching && !tl_mgr->closing) MenuCloseAll();
                return 0;
            case WM_TIMER:
                if (tl_mgr && !tl_mgr->closing && !tl_mgr->stack.empty()) {
                    MenuMgr* m = tl_mgr;
                    if (wParam == kMenuHoverTimer) {
                        KillTimer(m->stack[0]->hwnd, kMenuHoverTimer);
                        int pmn = m->pendMenu, pit = m->pendItem;
                        m->pendMenu = -1;
                        if (pmn >= 0 && static_cast<size_t>(pmn) < m->stack.size() && !m->stack.back()->isContext &&
                            m->stack[static_cast<size_t>(pmn)]->hot == pit && pit >= 0 && !(pmn == m->supMenu && pit == m->supItem) && !m->keyMode)
                            OpenChild(m, static_cast<size_t>(pmn), pit, false);
                    } else if (wParam == kMenuFocusTimer) {
                        // Every 60 ms: (1) close everything when Explorer lost focus (checked every 4th tick),
                        // (2) open a submenu after the pointer rested on it, even if no mouse message told us.
                        static thread_local int tick = 0;
                        if ((++tick & 3) == 0) {
                            HWND fg = GetForegroundWindow();
                            bool ours = fg && (fg == m->frame || GetAncestor(fg, GA_ROOT) == m->frame);
                            if (!tl_extActive && (!ours || IsIconic(m->frame) || !IsWindowVisible(m->frame))) {
                                MenuFinish(m);
                                return 0;
                            }
                        }
                        if (tl_drag.active) {
                            DragTick();
                            return 0;
                        }
                        if (tl_extActive) return 0;
                        POINT cp{};
                        GetCursorPos(&cp);
                        int hk = MenuAtPoint(m, cp);
                        MenuTipTick(m, cp, hk);
                        int hi = -1, rawHi = -1;
                        if (hk >= 0 && !m->keyMode && !(m->stack.back()->isContext && static_cast<size_t>(hk) != m->stack.size() - 1)) {
                            MenuWnd* hw = m->stack[static_cast<size_t>(hk)].get();
                            hi = rawHi = ItemAtPoint(hw, cp);
                            if (hi >= 0 && !(Selectable((*hw->items)[static_cast<size_t>(hi)]) &&
                                             (*hw->items)[static_cast<size_t>(hi)].hasSub && hw->openSub != hi))
                                hi = -1;
                        }
                        if (m->supMenu >= 0 && (hk != m->supMenu || rawHi != m->supItem)) m->supMenu = m->supItem = -1;
                        if (hi >= 0 && hk == m->supMenu && hi == m->supItem) hi = -1;  // closed on purpose
                        if (hi < 0) {
                            m->hoverMenu = m->hoverItem = -1;
                        } else if (m->hoverMenu != hk || m->hoverItem != hi) {
                            m->hoverMenu = hk;
                            m->hoverItem = hi;
                            m->hoverSince = GetTickCount();
                        } else if (GetTickCount() - m->hoverSince >= 200) {
                            m->hoverMenu = m->hoverItem = -1;
                            m->pendMenu = -1;
                            MenuWnd* hw = m->stack[static_cast<size_t>(hk)].get();
                            hw->hot = hi;
                            OpenChild(m, static_cast<size_t>(hk), hi, false);
                        }
                    }
                }
                return 0;
        }
    } catch (const std::exception& e) {
        ReportFailure(L"MenuWndProc", e.what(), msg);
        MenuCloseAll();
    } catch (...) {
        ReportFailure(L"MenuWndProc", "unknown exception", msg);
        MenuCloseAll();
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

enum class MenuPlace { Below, BelowRightAligned, AtPoint };

static bool OpenRootMenu(BarState* s, std::shared_ptr<MenuModel> model, MenuPlace place, POINT pt, bool isContext) {
    if (!s->fc || !s->hwnd) return false;
    tl_step = "open: close old";
    MenuCloseAll();
    tl_step = "open: manager";
    auto* m = new MenuMgr();
    tl_mgr = m;
    struct Unwind {  // an exception while the menu is half built must not leave a menu manager behind
        MenuMgr* m;
        bool done = false;
        ~Unwind() {
            if (!done && tl_mgr == m) MenuFinish(m);
        }
    } unwind{m};
    m->bar = s->hwnd;
    m->frame = s->fc->frame;
    m->dpi = s->dpi;
    bool dark = s->dark;
    COLORREF bg = s->pal.bg;  // the same background as the bar (plain light or dark)
    COLORREF ink = dark ? RGB(255, 255, 255) : RGB(0, 0, 0);
    m->th.dark = dark;
    m->th.bg = bg;
    m->th.text = s->pal.text;
    m->th.gray = Blend(bg, s->pal.text, 45);
    m->th.hover = Blend(bg, ink, dark ? 10 : 6);
    m->th.border = Blend(bg, ink, dark ? 22 : 15);
    m->th.accent = s->pal.accent;

    NONCLIENTMETRICSW ncm{};
    ncm.cbSize = sizeof(ncm);
    if (SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0, static_cast<UINT>(m->dpi))) {
        wcsncpy(ncm.lfMenuFont.lfFaceName, setdlg::DialogFace(), LF_FACESIZE - 1);  // Segoe UI Variable Text when installed, like the Windows 11 menus
        ncm.lfMenuFont.lfFaceName[LF_FACESIZE - 1] = 0;
        m->font = CreateFontIndirectW(&ncm.lfMenuFont);
    }
    int textH = MPx(m, 16);
    if (HDC dc = GetDC(nullptr)) {
        if (m->font) {
            HGDIOBJ old = SelectObject(dc, m->font);
            TEXTMETRICW tm{};
            if (GetTextMetricsW(dc, &tm)) textH = tm.tmHeight;
            SelectObject(dc, old);
        }
        PCWSTR face = nullptr;
        if (FontExists(dc, L"Segoe Fluent Icons")) face = L"Segoe Fluent Icons";
        else if (FontExists(dc, L"Segoe MDL2 Assets")) face = L"Segoe MDL2 Assets";
        if (face)
            m->iconFont = CreateFontW(-MPx(m, 12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                      OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                                      DEFAULT_PITCH | FF_DONTCARE, face);
        if (face)
            m->glyphFont = CreateFontW(-MPx(m, 16), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                       CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
        ReleaseDC(nullptr, dc);
    }
    m->rowH = std::max(MPx(m, 30), textH + MPx(m, 14));  // taller rows, like the Windows 11 flyouts

    auto w = std::make_unique<MenuWnd>();
    w->model = std::move(model);
    w->items = &w->model->items;
    w->isContext = isContext;
    w->hasDrop = w->model->hasDrop;
    w->dropFolder = w->model->dropFolder;
    tl_step = "open: measure";
    MeasureMenu(m, w.get());
    tl_step = "open: place";
    int x = 0, y = 0;
    if (place == MenuPlace::AtPoint) {
        PlaceAtPoint(m, w.get(), pt, x, y);
    } else {  // under the bar: never flipped above it, long menus scroll instead
        RECT work = WorkAreaAt(pt);
        w->h = std::min<int>(w->contentH, static_cast<int>(work.bottom - work.top) - MPx(m, 16));
        x = (place == MenuPlace::BelowRightAligned) ? pt.x - w->w : pt.x;
        y = pt.y;
        if (x + w->w > work.right) x = work.right - w->w;
        if (x < work.left) x = work.left;
        if (y + w->h > work.bottom) w->h = std::max<int>(MPx(m, 80), static_cast<int>(work.bottom) - y - MPx(m, 8));
        if (y < work.top) y = work.top;
    }
    tl_step = "open: window";
    if (!CreateMenuWindow(m, std::move(w), x, y)) {
        MenuFinish(m);
        return false;
    }
    tl_step = "open: hooks";
    GetCursorPos(&m->lastPt);
    DWORD tid = GetCurrentThreadId();
    if (!tl_extActive) {  // while something is dragged in, Esc belongs to the drag, not to the menu
        m->kbd = SetWindowsHookExW(WH_KEYBOARD, MenuKbdHook, g_hInst, tid);
    }
    m->mouse = SetWindowsHookExW(WH_MOUSE, MenuMouseHook, g_hInst, tid);
    SetTimer(m->stack[0]->hwnd, kMenuFocusTimer, 60, nullptr);
    if (GetSettings().diagnostics) Wh_Log(L"Menu opened (context=%d, keyboard hook=%d, mouse hook=%d)", isContext ? 1 : 0, m->kbd ? 1 : 0, m->mouse ? 1 : 0);
    unwind.done = true;
    return true;
}

// ---- Opening menus from the bar ----

static bool ItemMatchesTree(const BarState* s, const std::vector<core::Bookmark>& tree, size_t i) {
    if (i >= tree.size() || i >= s->items.size()) return false;
    const core::Bookmark& b = tree[i];
    return b.isFolder == s->items[i].folder && (b.name.empty() ? b.target : b.name) == s->items[i].name;
}

// Bar and saved list disagree (another Explorer window saved a change): redraw from the saved list instead.
static void ResyncItems(BarState* s) {
    RebuildItems(s);
    LayoutItems(s);
    UpdateStarBookmarked(s);
    if (s->hwnd) InvalidateRect(s->hwnd, nullptr, FALSE);
}

static POINT BarScreenPoint(const BarState* s, int clientX) {
    RECT cr{};
    GetClientRect(s->hwnd, &cr);
    POINT pt{clientX, cr.bottom};
    ClientToScreen(s->hwnd, &pt);
    return pt;
}

static void ShowFolderMenu(BarState* s, size_t i) {
    if (!g_store) return;
    g_store->RefreshIfChanged();
    std::vector<core::Bookmark> tree = g_store->Snapshot();
    if (!ItemMatchesTree(s, tree, i) || !tree[i].isFolder) {
        ResyncItems(s);
        return;
    }
    auto model = std::make_shared<MenuModel>();
    model->tree = tree;
    std::vector<int> path{static_cast<int>(i)};
    model->hasDrop = true;
    model->dropFolder = path;
    if (tree[i].children.empty()) {
        MItem e;
        e.text = T(L"(Empty)");
        e.enabled = false;
        model->items.push_back(std::move(e));
    } else {
        BuildBookmarkItems(*model, model->items, tree[i].children, path, 0);
    }
    s->menuIdx = static_cast<int>(i) + 1;
    InvalidateRect(s->hwnd, nullptr, FALSE);
    if (!OpenRootMenu(s, model, MenuPlace::Below, BarScreenPoint(s, s->items[i].rc.left), false)) {
        s->menuIdx = -1;
        InvalidateRect(s->hwnd, nullptr, FALSE);
    }
}

static void ShowOverflowMenu(BarState* s) {
    if (!g_store || s->overflowFrom < 0) return;
    g_store->RefreshIfChanged();
    std::vector<core::Bookmark> tree = g_store->Snapshot();
    auto model = std::make_shared<MenuModel>();
    model->tree = tree;
    std::vector<int> path;
    BuildBookmarkItems(*model, model->items, tree, path, static_cast<size_t>(s->overflowFrom));
    model->hasDrop = true;
    if (model->items.empty()) return;
    s->menuIdx = kHitOverflow;
    InvalidateRect(s->hwnd, nullptr, FALSE);
    if (!OpenRootMenu(s, model, MenuPlace::BelowRightAligned, BarScreenPoint(s, s->overflowRc.right), false)) {
        s->menuIdx = -1;
        InvalidateRect(s->hwnd, nullptr, FALSE);
    }
}

// Right click on the bar: idx is the hit test result (-1 for an empty part of the bar).
static void ShowBarContext(BarState* s, int idx, POINT screenPt) {
    if (!g_store) return;
    tl_step = "ctx: refresh";
    g_store->RefreshIfChanged();
    tl_step = "ctx: snapshot";
    std::vector<core::Bookmark> tree = g_store->Snapshot();
    tl_step = "ctx: match";
    NodeRef ref;
    bool haveRef = false;
    if (idx >= 1 && idx != kHitOverflow && idx != kHitGear) {
        size_t i = static_cast<size_t>(idx) - 1;
        if (!ItemMatchesTree(s, tree, i)) {
            ResyncItems(s);
            return;
        }
        ref = MakeRef(tree[i], std::vector<int>{static_cast<int>(i)});
        haveRef = true;
    }
    s->menuIdx = idx;
    InvalidateRect(s->hwnd, nullptr, FALSE);
    tl_step = "ctx: build model";
    std::shared_ptr<MenuModel> model = BuildContextModel(haveRef ? &ref : nullptr);
    tl_step = "ctx: open";
    if (!OpenRootMenu(s, std::move(model), MenuPlace::AtPoint, screenPt, true)) {
        s->menuIdx = -1;
        InvalidateRect(s->hwnd, nullptr, FALSE);
    }
}

static void ReopenMenus(BarState* s, const std::vector<std::vector<int>>& chain) {
    if (chain.empty()) return;
    const std::vector<int>& root = chain[0];
    if (root.size() == 1) ShowFolderMenu(s, static_cast<size_t>(root[0]));
    else if (root.empty()) ShowOverflowMenu(s);
    else return;
    for (size_t c = 1; c < chain.size() && tl_mgr; ++c) {
        MenuWnd* top = tl_mgr->stack.back().get();
        int found = -1;
        for (size_t i = 0; i < top->items->size(); ++i) {
            const MItem& e = (*top->items)[i];
            if (e.hasRef && e.hasSub && e.ref.path == chain[c]) {
                found = static_cast<int>(i);
                break;
            }
        }
        if (found < 0) break;  // that folder is gone or empty now
        OpenChild(tl_mgr, tl_mgr->stack.size() - 1, found, false);
    }
}

// ---- Drag and drop: where would it land, indicator, internal drags ----

static BarState* BarOf(HWND h) { return h ? reinterpret_cast<BarState*>(GetWindowLongPtrW(h, GWLP_USERDATA)) : nullptr; }

static int MenuIndexOf(const MenuMgr* m, const void* w) {
    for (size_t k = 0; k < m->stack.size(); ++k)
        if (m->stack[k].get() == w) return static_cast<int>(k);
    return -1;
}

static DropDest BarDropAt(const BarState* s, POINT cp) {
    DropDest d;
    d.onBar = true;
    if (PtInRect(&s->starRc, cp) || PtInRect(&s->gearRc, cp)) return d;
    int top = s->starRc.top, bottom = s->starRc.bottom;
    int lw = std::max(2, Px(s, 2));
    auto line = [&](int x) {
        d.vis = DropDest::Line;
        d.rc = RECT{x - lw / 2, top, x - lw / 2 + lw, bottom};
    };
    if (s->overflowRc.right > s->overflowRc.left && PtInRect(&s->overflowRc, cp)) {  // the "»" button: add at the end
        d.valid = true;
        d.index = -1;
        d.vis = DropDest::Box;
        d.rc = s->overflowRc;
        d.itemIdx = -2;  // marker: the overflow button
        d.opensOnRest = true;
        return d;
    }
    int lastRight = s->itemsX0 - Px(s, 1);
    for (size_t i = 0; i < s->items.size(); ++i) {
        const RECT& r = s->items[i].rc;
        if (r.right <= r.left) continue;
        if (cp.x < r.left) {  // in the gap before this item
            d.valid = true;
            d.index = static_cast<int>(i);
            d.itemIdx = static_cast<int>(i);
            d.part = 0;
            line(r.left - Px(s, 1));
            return d;
        }
        if (cp.x < r.right) {
            int f = (cp.x - r.left) * 100 / std::max<int>(1, static_cast<int>(r.right - r.left));
            int part = s->items[i].folder ? (f < 25 ? 0 : (f > 75 ? 2 : 1)) : (f < 50 ? 0 : 2);
            d.valid = true;
            d.itemIdx = static_cast<int>(i);
            d.part = part;
            if (part == 1) {
                d.folder = {static_cast<int>(i)};
                d.index = -1;
                d.vis = DropDest::Box;
                d.rc = r;
                d.opensOnRest = true;
            } else {
                d.index = static_cast<int>(i) + (part == 2 ? 1 : 0);
                line(part == 2 ? r.right + Px(s, 1) : r.left - Px(s, 1));
            }
            return d;
        }
        lastRight = r.right + Px(s, 1);
    }
    d.valid = true;  // after the last visible item
    d.index = -1;
    line(lastRight);
    return d;
}

static DropDest MenuDropAt(const MenuMgr* m, size_t k, POINT pt) {
    DropDest d;
    d.onBar = false;
    const MenuWnd* w = m->stack[k].get();
    d.menu = w;
    if (w->isContext) return d;
    int th = std::max(2, MPx(m, 2));
    int it = ItemAtPoint(w, pt);
    if (it < 0 || !(*w->items)[static_cast<size_t>(it)].hasRef) {  // padding / non-bookmark entry: append to this folder
        if (!w->hasDrop) return d;
        d.valid = true;
        d.folder = w->dropFolder;
        d.index = -1;
        d.vis = DropDest::Line;
        int bottom = w->top.empty() ? MPx(m, 4) : w->top.back() + w->hgt.back() - w->scroll;
        d.rc = RECT{MPx(m, 8), bottom - th / 2, w->w - MPx(m, 8), bottom - th / 2 + th};
        return d;
    }
    const MItem& e = (*w->items)[static_cast<size_t>(it)];
    int y = w->top[static_cast<size_t>(it)] - w->scroll, hgt = w->hgt[static_cast<size_t>(it)];
    RECT row{MPx(m, 4), y, w->w - MPx(m, 4), y + hgt};
    int f = (pt.y - w->screenRc.top + w->scroll - w->top[static_cast<size_t>(it)]) * 100 / std::max(1, hgt);
    int part = e.ref.folder ? (f < 25 ? 0 : (f > 75 ? 2 : 1)) : (f < 50 ? 0 : 2);
    d.valid = true;
    d.itemIdx = it;
    d.part = part;
    if (part == 1) {
        d.folder = e.ref.path;
        d.index = -1;
        d.vis = DropDest::Box;
        d.rc = row;
        d.opensOnRest = e.hasSub;
    } else {
        d.folder.assign(e.ref.path.begin(), e.ref.path.end() - 1);
        d.index = e.ref.path.back() + (part == 2 ? 1 : 0);
        d.vis = DropDest::Line;
        int ly = (part == 0) ? row.top : row.bottom;
        d.rc = RECT{row.left + MPx(m, 4), ly - th / 2, row.right - MPx(m, 4), ly - th / 2 + th};
    }
    return d;
}

static bool SameDrop(const DropDest& a, const DropDest& b) {
    return a.valid == b.valid && a.vis == b.vis && a.onBar == b.onBar && a.itemIdx == b.itemIdx && a.part == b.part &&
           a.menu == b.menu && a.index == b.index && a.folder == b.folder && a.rc.left == b.rc.left && a.rc.top == b.rc.top &&
           a.rc.right == b.rc.right && a.rc.bottom == b.rc.bottom;
}

static void SetDropVis(const DropDest& d, HWND bar) {
    if (SameDrop(tl_drop, d)) return;  // nothing changed: do not repaint (avoids flicker on every timer tick)
    tl_drop = d;
    if (bar && IsWindow(bar)) InvalidateRect(bar, nullptr, FALSE);
    if (tl_mgr)
        for (auto& w : tl_mgr->stack)
            if (w->hwnd) InvalidateRect(w->hwnd, nullptr, FALSE);
}

// Resting on a folder for a while opens its menu, so the drop can go inside it.
struct RestState {
    bool active = false, fired = false;
    bool onBar = true;
    const void* menu = nullptr;
    int item = -1;
    DWORD since = 0;
};
static thread_local RestState tl_rest;

static void DragRestCheck(BarState* s, const DropDest& d) {
    if (!d.valid || d.vis != DropDest::Box || !d.opensOnRest) {
        tl_rest.active = false;
        return;
    }
    if (!tl_rest.active || tl_rest.onBar != d.onBar || tl_rest.menu != d.menu || tl_rest.item != d.itemIdx) {
        tl_rest.active = true;
        tl_rest.fired = false;
        tl_rest.onBar = d.onBar;
        tl_rest.menu = d.menu;
        tl_rest.item = d.itemIdx;
        tl_rest.since = GetTickCount();
        return;
    }
    if (tl_rest.fired || GetTickCount() - tl_rest.since < kRestOpenMs) return;
    tl_rest.fired = true;
    if (d.onBar) {
        if (s && d.itemIdx == -2) ShowOverflowMenu(s);
        else if (s && d.itemIdx >= 0) ShowFolderMenu(s, static_cast<size_t>(d.itemIdx));
    } else if (tl_mgr) {
        int k = MenuIndexOf(tl_mgr, d.menu);
        if (k >= 0) OpenChild(tl_mgr, static_cast<size_t>(k), d.itemIdx, false);
    }
}

// ---- Drag preview: a translucent label (icon + name) next to the pointer, like the shell's own drag image ----

static void PaintGhost(HWND ghost, const std::wstring& text, HICON icon, bool deleting, const Palette& pal, bool dark, int dpi, int* outW, int* outH,
                       int style = 0, HICON bigIcon = nullptr, const std::wstring& action = std::wstring(),
                       const std::wstring& glyph = std::wstring()) {
    auto S = [&](int v) { return MulDiv(v, dpi, 96); };
    HDC sdc = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(sdc);
    HFONT font = CreateFontW(-S(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    HGDIOBJ of = SelectObject(dc, font);
    RECT tr{0, 0, S(220), 0};
    DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &tr, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
    int isz = GetSystemMetrics(SM_CXSMICON);
    int pad = S(8), gap = S(6);
    int w = pad + isz + gap + (tr.right - tr.left) + pad;
    int h = std::max(isz, static_cast<int>(tr.bottom - tr.top)) + S(10);
    // Windows style: a large icon, its name under it, and (when there is something to say) a strip with what dropping does.
    int bigSz = S(48), nameH = 0, actH = 0, stripH = 0, contentW = 0;
    HFONT boldFont = nullptr, glyphFont = nullptr;
    RECT ntr{}, atr{};
    int glyphW = 0, glyphGap = S(6);
    if (style == 1) {
        boldFont = CreateFontW(-S(12), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                               CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        ntr = RECT{0, 0, S(170), 0};
        DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &ntr, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
        nameH = ntr.bottom - ntr.top;
        contentW = std::max(bigSz, static_cast<int>(ntr.right - ntr.left));
        if (!action.empty()) {
            HGDIOBJ prev = SelectObject(dc, boldFont);
            atr = RECT{0, 0, S(260), 0};
            DrawTextW(dc, action.c_str(), static_cast<int>(action.size()), &atr, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
            SelectObject(dc, prev);
            if (!glyph.empty() && (FontExists(dc, L"Segoe Fluent Icons") || FontExists(dc, L"Segoe MDL2 Assets"))) {
                PCWSTR face = FontExists(dc, L"Segoe Fluent Icons") ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";
                glyphFont = CreateFontW(-S(14), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
                HGDIOBJ gprev = SelectObject(dc, glyphFont);
                RECT gtr{0, 0, S(40), 0};
                DrawTextW(dc, glyph.c_str(), static_cast<int>(glyph.size()), &gtr, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
                SelectObject(dc, gprev);
                glyphW = gtr.right - gtr.left;
                actH = std::max(actH, static_cast<int>(gtr.bottom - gtr.top));
            }
            actH = std::max(actH, static_cast<int>(atr.bottom - atr.top));
            stripH = actH + S(12);
            contentW = std::max(contentW, static_cast<int>(atr.right - atr.left) + (glyphW ? glyphW + glyphGap : 0));
        }
        pad = S(10);
        w = contentW + 2 * pad;
        h = pad + bigSz + S(4) + nameH + pad + stripH;
    }
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib && bits) {
        HGDIOBJ ob = SelectObject(dc, dib);
        COLORREF bg = deleting ? (dark ? RGB(120, 36, 36) : RGB(255, 214, 214)) : pal.bg;
        HBRUSH br = CreateSolidBrush(bg);
        RECT all{0, 0, w, h};
        FillRect(dc, &all, br);
        DeleteObject(br);
        HBRUSH fr = CreateSolidBrush(deleting ? RGB(220, 60, 60) : pal.accent);
        FrameRect(dc, &all, fr);
        DeleteObject(fr);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, pal.text);
        if (style == 1) {
            HICON pic = bigIcon ? bigIcon : icon;  // without a large one, the small icon is scaled up
            if (pic) DrawIconEx(dc, (w - bigSz) / 2, pad, pic, bigSz, bigSz, 0, nullptr, DI_NORMAL);
            RECT nr{pad, pad + bigSz + S(4), w - pad, pad + bigSz + S(4) + nameH};
            DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &nr, DT_SINGLELINE | DT_CENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
            if (stripH > 0) {
                RECT sr{1, h - stripH, w - 1, h - 1};
                COLORREF sc = deleting ? (dark ? RGB(150, 40, 40) : RGB(244, 170, 170)) : Blend(pal.bg, pal.accent, dark ? 45 : 35);
                HBRUSH sb = CreateSolidBrush(sc);
                FillRect(dc, &sr, sb);
                DeleteObject(sb);
                HGDIOBJ prev = SelectObject(dc, boldFont);
                if (glyphFont && glyphW > 0) {  // the glyph of the action, then its words, centred together
                    int total = glyphW + glyphGap + static_cast<int>(atr.right - atr.left);
                    int x0 = std::max(static_cast<int>(sr.left) + S(4), (w - total) / 2);
                    RECT gr{x0, sr.top, x0 + glyphW, sr.bottom};
                    SelectObject(dc, glyphFont);
                    DrawTextW(dc, glyph.c_str(), static_cast<int>(glyph.size()), &gr, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
                    SelectObject(dc, boldFont);
                    RECT ar{x0 + glyphW + glyphGap, sr.top, sr.right - S(4), sr.bottom};
                    DrawTextW(dc, action.c_str(), static_cast<int>(action.size()), &ar, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_NOPREFIX | DT_END_ELLIPSIS);
                } else {
                    DrawTextW(dc, action.c_str(), static_cast<int>(action.size()), &sr, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
                }
                SelectObject(dc, prev);
            }
        } else {
            if (icon) DrawIconEx(dc, pad, (h - isz) / 2, icon, isz, isz, 0, nullptr, DI_NORMAL);
            RECT r{pad + isz + gap, 0, w - pad, h};
            DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
        }
        GdiFlush();
        auto* px = static_cast<uint32_t*>(bits);
        for (int i = 0; i < w * h; ++i) px[i] |= 0xFF000000u;
        POINT zero{0, 0}, pos{0, 0};
        SIZE sz{w, h};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 215, 0};
        RECT wr{};
        GetWindowRect(ghost, &wr);
        pos = POINT{wr.left, wr.top};
        UpdateLayeredWindow(ghost, sdc, &pos, &sz, dc, &zero, 0, &bf, ULW_ALPHA);
        SelectObject(dc, ob);
    }
    SelectObject(dc, of);
    DeleteObject(font);
    if (boldFont) DeleteObject(boldFont);
    if (glyphFont) DeleteObject(glyphFont);
    if (dib) DeleteObject(dib);
    DeleteDC(dc);
    ReleaseDC(nullptr, sdc);
    *outW = w;
    *outH = h;
}

static void DestroyGhost() {
    if (tl_drag.ghost) DestroyWindow(tl_drag.ghost);
    tl_drag.ghost = nullptr;
    if (tl_drag.iconSmall) DestroyIcon(tl_drag.iconSmall);
    if (tl_drag.iconBig) DestroyIcon(tl_drag.iconBig);
    tl_drag.iconSmall = tl_drag.iconBig = nullptr;
}

// A large icon (the 256 px one, drawn smaller: sharp at any scale) for a bookmark that points to a file or folder of this
// computer. Null for everything else (web links, folders of the bar, devices that are away, network drives): the preview
// then scales the small icon, so starting a drag never waits for a slow place.
// IID_IImageList is not in the libraries this mod links, so the GUID is spelled out here.
static const GUID kIidImageList = {0x46EB5926, 0x582E, 0x4017, {0x9F, 0xDF, 0xE8, 0x99, 0x8D, 0xAA, 0x09, 0x50}};
static HICON LargeBookmarkIcon(const core::Bookmark& b) {
    if (b.isFolder || IsSeparator(b)) return nullptr;
    core::LinkSyntax syn = core::ClassifyLink(b.target);
    if (syn.kind == core::LinkKind::Url || syn.kind == core::LinkKind::Invalid || syn.kind == core::LinkKind::UncPath) return nullptr;
    std::wstring text;
    if (!ResolveLocalText(syn, text)) return nullptr;
    if (text.size() >= 3 && core::IsAsciiAlpha(text[0]) && text[1] == L':') {
        UINT dt = GetDriveTypeW(text.substr(0, 3).c_str());
        if (dt != DRIVE_FIXED && dt != DRIVE_REMOVABLE && dt != DRIVE_CDROM && dt != DRIVE_RAMDISK) return nullptr;
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    HICON out = nullptr;
    if (SUCCEEDED(SHParseDisplayName(text.c_str(), nullptr, &pidl, 0, nullptr)) && pidl) {
        SHFILEINFOW fi{};
        if (SHGetFileInfoW(reinterpret_cast<PCWSTR>(pidl), 0, &fi, sizeof(fi), SHGFI_PIDL | SHGFI_SYSICONINDEX)) {
            IImageList* il = nullptr;
            if (SUCCEEDED(SHGetImageList(SHIL_JUMBO, kIidImageList, reinterpret_cast<void**>(&il))) && il) {
                il->GetIcon(fi.iIcon, ILD_TRANSPARENT, &out);
                il->Release();
            }
        }
        CoTaskMemFree(pidl);
    }
    return out;
}

static void MoveGhost(POINT pt) {
    if (!tl_drag.ghost) return;
    SetWindowPos(tl_drag.ghost, HWND_TOPMOST, pt.x + 14, pt.y + 14, tl_drag.gw, tl_drag.gh, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

static void CreateGhost(BarState* s, const NodeRef& src, POINT pt) {
    if (!g_ghostClassRegistered) return;
    HWND g = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT, kGhostClass, L"",
                             WS_POPUP, pt.x, pt.y, 10, 10, nullptr, nullptr, g_hInst, nullptr);
    if (!g) return;
    int style = GetSettings().dragStyle;
    std::vector<core::Bookmark> snap = g_store ? g_store->Snapshot() : std::vector<core::Bookmark>{};
    core::Bookmark* n = FindExpected(snap, src);
    tl_drag.style = style;
    tl_drag.iconSmall = n ? LoadBookmarkIcon(*n) : nullptr;
    tl_drag.iconBig = (n && style == 1) ? LargeBookmarkIcon(*n) : nullptr;
    tl_drag.name = ClampName(src.name);
    tl_drag.ghost = g;
    int w = 0, h = 0;
    PaintGhost(g, tl_drag.name, tl_drag.iconSmall, false, s->pal, s->dark, s->dpi, &w, &h, style, tl_drag.iconBig, tl_drag.action, tl_drag.glyph);
    tl_drag.gw = w;
    tl_drag.gh = h;
    SetWindowPos(g, HWND_TOPMOST, pt.x + 14, pt.y + 14, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    // A layered window shows nothing until its picture is set once it is visible and in place.
    PaintGhost(g, tl_drag.name, tl_drag.iconSmall, false, s->pal, s->dark, s->dpi, &w, &h, style, tl_drag.iconBig, tl_drag.action, tl_drag.glyph);
}

// Repaints the preview (its text or look changed); its size follows the text.
static void RepaintGhost(BarState* s) {
    if (!tl_drag.ghost) return;
    int w = 0, h = 0;
    PaintGhost(tl_drag.ghost, tl_drag.name, tl_drag.iconSmall, tl_drag.deleting, s->pal, s->dark, s->dpi, &w, &h, tl_drag.style, tl_drag.iconBig,
               tl_drag.action, tl_drag.glyph);
    tl_drag.gw = w;
    tl_drag.gh = h;
}

static HWND MgrGhostCreate(const std::wstring& text, HICON icon, bool dark, POINT pt, int* w, int* h) {
    *w = *h = 0;
    if (!g_ghostClassRegistered) return nullptr;
    HWND g = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT, kGhostClass, L"",
                             WS_POPUP, pt.x, pt.y, 10, 10, nullptr, nullptr, g_hInst, nullptr);
    if (!g) return nullptr;
    Palette pal = PaletteFromBackground(dark ? RGB(32, 32, 32) : RGB(255, 255, 255));
    std::wstring t = ClampName(text);
    int dpi = static_cast<int>(GetDpiForWindow(g));
    PaintGhost(g, t, icon, false, pal, dark, dpi, w, h);
    SetWindowPos(g, HWND_TOPMOST, pt.x + 14, pt.y + 14, *w, *h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    PaintGhost(g, t, icon, false, pal, dark, dpi, w, h);  // a layered window needs its picture set once it is visible
    return g;
}

static void MgrGhostMove(HWND g, POINT pt, int w, int h) {
    if (g) SetWindowPos(g, HWND_TOPMOST, pt.x + 14, pt.y + 14, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

// What dropping the dragged entry here would do, in words (the Windows-style preview shows it). Empty = nothing worth saying.
static std::wstring DragActionText(BarState* s, const DropDest& d, POINT pt, bool ctrlK, std::wstring& glyph) {
    (void)s;
    wchar_t buf[400];
    glyph.clear();
    if (tl_drag.deleting) {
        glyph = L"\uE74D";
        return T(L"Delete");
    }
    if (tl_drag.openTab) {
        glyph = tl_drag.openMode == 2 ? L"\uE78B" : L"\uE8A7";  // the glyphs of the same entries in the context menu
        return T(tl_drag.openMode == 2 ? L"Open in new window" : L"Open in new tab");
    }
    if (tl_drag.copyOut) {
        DWORD now = GetTickCount();
        if (tl_drag.outTick == 0 || now - tl_drag.outTick >= 250) {  // asking the shell is not free: a few times a second is enough
            tl_drag.outTick = now ? now : 1;
            std::wstring path;
            tl_drag.outName.clear();
            if (ResolveDropFolder(pt, path)) {
                PCWSTR leaf = PathFindFileNameW(path.c_str());
                tl_drag.outName = ClampName((leaf && *leaf) ? std::wstring(leaf) : path);
            }
        }
        if (tl_drag.outName.empty()) return std::wstring();
        glyph = L"\uE8C8";
        swprintf(buf, ARRAYSIZE(buf), T(L"Copy to %s"), tl_drag.outName.c_str());
        return buf;
    }
    tl_drag.outTick = 0;
    if (!d.valid || tl_drag.outside) return std::wstring();
    if (!tl_drag.destKnown || tl_drag.destFolder != d.folder) {
        std::wstring name;
        if (d.folder.empty()) {
            name = T(L"Bookmarks bar");
        } else if (g_store) {
            std::vector<core::Bookmark> snap = g_store->Snapshot();
            if (core::Bookmark* f = NodeAt(snap, d.folder)) name = ClampName(f->name);
        }
        tl_drag.destFolder = d.folder;
        tl_drag.destName = name;
        tl_drag.destKnown = true;
    }
    if (tl_drag.destName.empty()) return std::wstring();
    glyph = ctrlK ? L"\uE8C8" : L"\uE8DE";
    swprintf(buf, ARRAYSIZE(buf), ctrlK ? T(L"Copy to %s") : T(L"Move to %s"), tl_drag.destName.c_str());
    return buf;
}

// A bookmark that is dragged inside the bar or its menus.
static void DragUpdate(POINT pt) {
    if (!tl_drag.active) return;
    BarState* s = IsWindow(tl_drag.bar) ? BarOf(tl_drag.bar) : nullptr;
    if (!s || !s->fc || !s->hwnd) {
        DragCancel();
        return;
    }
    DropDest d;
    bool found = false;
    if (tl_mgr) {
        int k = MenuAtPoint(tl_mgr, pt);
        if (k >= 0) {
            d = MenuDropAt(tl_mgr, static_cast<size_t>(k), pt);
            found = true;
        }
    }
    bool inBar = false;
    if (!found) {
        POINT cp = pt;
        ScreenToClient(s->hwnd, &cp);
        RECT cr{};
        GetClientRect(s->hwnd, &cr);
        if (PtInRect(&cr, cp)) {
            d = BarDropAt(s, cp);
            inBar = true;
        }
    }
    tl_drag.outside = !found && !inBar;
    tl_drag.openTab = false;
    tl_drag.copyOut = false;
    bool altK = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
    bool ctrlK = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0, shiftK = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    int mode = GetSettings().dragOutDelete;
    // Alt + dropping outside deletes (when the setting covers this kind of entry). Without Alt, the pointer decides:
    // over the tab strip or the toolbar: new tab(s); over a folder view of Explorer: copy the bookmark there.
    bool wantDelete = tl_drag.outside && altK && (mode & (tl_drag.src.folder ? 2 : 1)) != 0;
    if (tl_drag.outside && !wantDelete) {
        if (!tl_drag.src.folder && tl_drag.srcFolder < 0) tl_drag.srcFolder = TargetIsFolder(tl_drag.src.target) ? 1 : 0;
        bool canOpen = tl_drag.src.folder || tl_drag.srcFolder == 1;
        RECT tabs{}, fr{}, br{};
        bool haveTabs = TabStripRect(s->fc->frame, tabs);
        bool inFrame = GetWindowRect(s->fc->frame, &fr) && PtInRect(&fr, pt);
        bool overTabs = haveTabs && PtInRect(&tabs, pt);
        bool overToolbar = inFrame && haveTabs && !overTabs && GetWindowRect(s->hwnd, &br) && pt.y >= tabs.bottom && pt.y < br.top;
        if (canOpen) {
            if (overTabs || overToolbar) {  // Shift on the tab strip or the toolbar: a new window instead of a new tab
                tl_drag.openTab = true;
                tl_drag.openMode = shiftK ? 2 : 1;
            } else if (!inFrame && ctrlK) {
                tl_drag.openTab = true;
                tl_drag.openMode = 1;
            } else if (!inFrame && shiftK) {  // Shift outside the window: new window
                tl_drag.openTab = true;
                tl_drag.openMode = 2;
            }
        }
        if (!tl_drag.openTab && DefViewAt(pt)) tl_drag.copyOut = true;
    }
    tl_drag.deleting = wantDelete;
    if (d.valid) {
        bool copy = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        const NodeRef& src = tl_drag.src;
        std::vector<int> parent(src.path.begin(), src.path.end() - 1);
        int idx = src.path.back();
        bool illegal = src.folder && IsPrefixPath(src.path, d.folder);  // a folder never goes into itself
        if (!copy && d.folder == parent && (d.index == idx || d.index == idx + 1)) illegal = true;  // same place
        if (illegal) d = DropDest{};
    }
    if (tl_drag.style == 1) {  // Windows style: say what dropping here would do
        std::wstring glyph;
        std::wstring action = DragActionText(s, d, pt, ctrlK, glyph);
        if (action != tl_drag.action || glyph != tl_drag.glyph || wantDelete != tl_drag.deletingShown) {
            tl_drag.action = std::move(action);
            tl_drag.glyph = std::move(glyph);
            tl_drag.deletingShown = wantDelete;
            RepaintGhost(s);
        }
    } else if (wantDelete != tl_drag.deletingShown) {  // compact: only the red look of the deletion zone
        tl_drag.deletingShown = wantDelete;
        RepaintGhost(s);
    }
    MoveGhost(pt);
    SetDropVis(d, s->hwnd);
    DragRestCheck(s, d);
}

static void ClearDragVisuals() {
    tl_drop = DropDest{};
    tl_rest.active = false;
}

static void DragCancel() {
    if (!tl_drag.active) return;
    HWND bar = tl_drag.bar;
    DestroyGhost();
    tl_drag = DragState{};
    ClearDragVisuals();
    if (IsWindow(bar)) {
        KillTimer(bar, kDragTimerId);
        InvalidateRect(bar, nullptr, FALSE);
        if (!tl_mgr && GetCapture() == bar) ReleaseCapture();
    }
    if (tl_mgr) {
        tl_mgr->pressMenu = tl_mgr->pressItem = -1;
        for (auto& w : tl_mgr->stack)
            if (w->hwnd) InvalidateRect(w->hwnd, nullptr, FALSE);
    }
}

static void DragEnd(bool commit) {
    if (!tl_drag.active) return;
    NodeRef src = tl_drag.src;
    HWND bar = tl_drag.bar;
    DropDest d = tl_drop;
    bool copy = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    bool del = tl_drag.deleting;
    bool openTab = tl_drag.openTab;
    bool copyOut = tl_drag.copyOut;
    int dragOpenMode = tl_drag.openMode;
    POINT endPt{};
    GetCursorPos(&endPt);
    DestroyGhost();
    tl_drag = DragState{};
    ClearDragVisuals();
    BarState* s = IsWindow(bar) ? BarOf(bar) : nullptr;
    if (s) {
        KillTimer(bar, kDragTimerId);
        InvalidateRect(bar, nullptr, FALSE);
        if (GetCapture() == bar) ReleaseCapture();
    }
    MenuMgr* openMenus = tl_mgr;
    bool keepMenus = commit && d.valid && !openTab && !del && !copyOut && openMenus && !openMenus->stack.empty() && s && s->fc && g_store;
    if (tl_mgr && !keepMenus) MenuCloseAll();  // after a drop every menu goes away (the caller must not touch the manager again)
    if (keepMenus) {  // a bookmark moved between folders of the open menus: they stay open
        MoveInPlace(openMenus, s, src, d, copy);
        return;
    }
    if (commit && openTab && s && s->fc) {  // over the tab strip, or Ctrl held outside the window: open in a new tab
        Action a;
        a.kind = src.folder ? ActKind::OpenAll : ActKind::Navigate;  // a bookmark folder opens all its bookmarks
        a.openMode = dragOpenMode;
        a.hasNode = true;
        a.node = src;
        ExecuteAction(s, a);
        return;
    }
    if (commit && copyOut && s && s->fc && g_store) {  // over a folder of Explorer: copy the bookmark there
        StartCopyOut(s, src, endPt);
        return;
    }
    if (commit && del && s && s->fc && g_store) {  // dropped outside the bar: delete it (folders with bookmarks ask first)
        Action a;
        a.kind = ActKind::Delete;
        a.hasNode = true;
        a.node = src;
        ExecuteAction(s, a);
        return;
    }
    if (!commit || !d.valid || !s || !s->fc || !g_store) return;
    bool ok = g_store->Mutate(
        [&](std::vector<core::Bookmark>& t) { return MoveNodeAt(t, src, d.folder, d.index, copy); });
    if (!ok) {
        Wh_Log(L"The drag was not saved (the list changed elsewhere, or it is full)");
        MessageBeep(MB_ICONHAND);
    }
    BroadcastBars(kBarRebuild | kBarStar);
}

static void DragTick() {
    if (!tl_drag.active) return;
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        DragCancel();
        return;
    }
    POINT pt{};
    GetCursorPos(&pt);
    DragUpdate(pt);
}

static bool BeginDragFromBar(BarState* s, int idx) {
    if (!g_store || !s->fc || idx < 1 || static_cast<size_t>(idx) > s->items.size()) return false;
    std::vector<core::Bookmark> tree = g_store->Snapshot();
    size_t i = static_cast<size_t>(idx) - 1;
    if (!ItemMatchesTree(s, tree, i)) {
        ResyncItems(s);
        return false;
    }
    tl_drag = DragState{};
    tl_drag.active = true;
    tl_drag.src = MakeRef(tree[i], std::vector<int>{static_cast<int>(i)});
    tl_drag.bar = s->hwnd;
    s->pressed = -1;
    s->hover = -1;
    POINT cur{};
    GetCursorPos(&cur);
    CreateGhost(s, tl_drag.src, cur);
    SetTimer(s->hwnd, kDragTimerId, 60, nullptr);
    InvalidateRect(s->hwnd, nullptr, FALSE);
    return true;
}

static void BeginDragFromMenu(MenuMgr* m, const NodeRef& src, POINT) {
    tl_drag = DragState{};
    tl_drag.active = true;
    tl_drag.src = src;
    tl_drag.bar = m->bar;
    if (BarState* bs = IsWindow(m->bar) ? BarOf(m->bar) : nullptr) {
        POINT cur{};
        GetCursorPos(&cur);
        CreateGhost(bs, src, cur);
    }
    m->pressMenu = m->pressItem = -1;
    m->pendMenu = -1;
    for (auto& w : m->stack) {
        w->hot = -1;
        if (w->hwnd) InvalidateRect(w->hwnd, nullptr, FALSE);
    }
    if (!m->stack.empty() && m->stack[0]->hwnd) KillTimer(m->stack[0]->hwnd, kMenuHoverTimer);
}

// ---- Things dragged in from other windows (OLE) ----

static FORMATETC DropFmt(CLIPFORMAT cf) {
    FORMATETC f{};
    f.cfFormat = cf;
    f.dwAspect = DVASPECT_CONTENT;
    f.lindex = -1;
    f.tymed = TYMED_HGLOBAL;
    return f;
}

static std::wstring DropNameFromPath(const std::wstring& path, bool folder) {
    std::wstring n = path;
    while (n.size() > 3 && (n.back() == L'\\' || n.back() == L'/')) n.pop_back();
    size_t sl = n.find_last_of(L"\\/");
    std::wstring base = (sl == std::wstring::npos) ? n : n.substr(sl + 1);
    if (!folder) {
        size_t dot = base.find_last_of(L'.');
        if (dot != std::wstring::npos && dot > 0) base.resize(dot);
    }
    return base.empty() ? path : base;
}

static std::wstring HostFromUrl(const std::wstring& url) {
    size_t p = url.find(L"://");
    std::wstring h = (p == std::wstring::npos) ? url : url.substr(p + 3);
    size_t e = h.find_first_of(L"/:?#");
    if (e != std::wstring::npos) h.resize(e);
    if (h.rfind(L"www.", 0) == 0) h.erase(0, 4);
    return h.empty() ? url : h;
}

static bool GetDropText(IDataObject* d, CLIPFORMAT cf, std::wstring& out) {
    FORMATETC f = DropFmt(cf);
    STGMEDIUM sm{};
    if (FAILED(d->GetData(&f, &sm))) return false;
    bool ok = false;
    if (sm.tymed == TYMED_HGLOBAL && sm.hGlobal) {
        SIZE_T bytes = GlobalSize(sm.hGlobal);
        const wchar_t* p = static_cast<const wchar_t*>(GlobalLock(sm.hGlobal));
        if (p && bytes >= sizeof(wchar_t)) {
            size_t maxChars = std::min<size_t>(bytes / sizeof(wchar_t), 8192);
            size_t n = 0;
            while (n < maxChars && p[n]) ++n;
            out.assign(p, n);
            ok = true;
        }
        if (p) GlobalUnlock(sm.hGlobal);
    }
    ReleaseStgMedium(&sm);
    return ok;
}

static CLIPFORMAT CfShellIdList() {
    static CLIPFORMAT cf = static_cast<CLIPFORMAT>(RegisterClipboardFormatW(L"Shell IDList Array"));
    return cf;
}
static CLIPFORMAT CfUrlW() {
    static CLIPFORMAT cf = static_cast<CLIPFORMAT>(RegisterClipboardFormatW(L"UniformResourceLocatorW"));
    return cf;
}
static CLIPFORMAT CfFileGroupW() {
    static CLIPFORMAT cf = static_cast<CLIPFORMAT>(RegisterClipboardFormatW(L"FileGroupDescriptorW"));
    return cf;
}

// Cheap check used while the pointer moves: does the drag carry something that can become a bookmark?
// Lists what a drag offers, so an unsupported source (the Start menu, say) can be understood from the log.
static void LogDropFormats(IDataObject* d, PCWSTR why) {
    IEnumFORMATETC* en = nullptr;
    if (FAILED(d->EnumFormatEtc(DATADIR_GET, &en)) || !en) {
        Wh_Log(L"Drag %ls: the source offers no list of formats", why);
        return;
    }
    std::wstring all;
    FORMATETC f{};
    ULONG got = 0;
    int n = 0;
    while (n < 40 && en->Next(1, &f, &got) == S_OK && got == 1) {
        wchar_t nm[128] = L"";
        if (f.cfFormat < 0xC000 || !GetClipboardFormatNameW(f.cfFormat, nm, ARRAYSIZE(nm))) swprintf(nm, ARRAYSIZE(nm), L"#%u", static_cast<unsigned>(f.cfFormat));
        all += nm;
        all += L" ";
        ++n;
    }
    en->Release();
    Wh_Log(L"Drag %ls; formats offered: %ls", why, all.c_str());
}

static bool HasDropData(IDataObject* d) {
    FORMATETC f = DropFmt(CfShellIdList());
    if (d->QueryGetData(&f) == S_OK) return true;
    f = DropFmt(CF_HDROP);
    if (d->QueryGetData(&f) == S_OK) return true;
    f = DropFmt(CfUrlW());
    if (d->QueryGetData(&f) == S_OK) return true;
    f = DropFmt(CF_UNICODETEXT);
    if (d->QueryGetData(&f) == S_OK) {
        std::wstring t;
        if (GetDropText(d, CF_UNICODETEXT, t)) {
            core::LinkKind k = core::ClassifyLink(t).kind;
            return k == core::LinkKind::Url || (k == core::LinkKind::ShellParsingName && (t.starts_with(L"shell:") || t.starts_with(L"::")));
        }
    }
    return false;
}

static void ExtractFromIdList(IDataObject* d, std::vector<DropItem>& out) {
    FORMATETC f = DropFmt(CfShellIdList());
    STGMEDIUM sm{};
    if (FAILED(d->GetData(&f, &sm))) return;
    if (sm.tymed == TYMED_HGLOBAL && sm.hGlobal) {
        SIZE_T total = GlobalSize(sm.hGlobal);
        const BYTE* base = static_cast<const BYTE*>(GlobalLock(sm.hGlobal));
        if (base && total >= sizeof(UINT) * 2) {
            const CIDA* cida = reinterpret_cast<const CIDA*>(base);
            UINT cnt = std::min<UINT>(cida->cidl, static_cast<UINT>(kMaxDropItems));
            if (sizeof(UINT) * (static_cast<SIZE_T>(cnt) + 2) <= total && cida->aoffset[0] < total) {
                PCIDLIST_ABSOLUTE parent = reinterpret_cast<PCIDLIST_ABSOLUTE>(base + cida->aoffset[0]);
                for (UINT i = 0; i < cnt; ++i) {
                    if (cida->aoffset[i + 1] >= total) break;
                    PCUIDLIST_RELATIVE child = reinterpret_cast<PCUIDLIST_RELATIVE>(base + cida->aoffset[i + 1]);
                    PIDLIST_ABSOLUTE full = ILCombine(parent, child);
                    if (!full) continue;
                    IShellItem* psi = nullptr;
                    if (SUCCEEDED(SHCreateItemFromIDList(full, IID_IShellItem, reinterpret_cast<void**>(&psi))) && psi) {
                        DropItem di;
                        SFGAOF attrs = 0;
                        psi->GetAttributes(SFGAO_FOLDER, &attrs);
                        bool folder = (attrs & SFGAO_FOLDER) != 0;
                        PWSTR s = nullptr;
                        bool fs = false;
                        if (SUCCEEDED(psi->GetDisplayName(SIGDN_FILESYSPATH, &s)) && s) {
                            di.target = s;
                            fs = true;
                            CoTaskMemFree(s);
                        } else if (SUCCEEDED(psi->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &s)) && s) {
                            di.target = s;
                            CoTaskMemFree(s);
                            // Apps from the Start menu come as a bare app id ("Vendor.App_xyz!App") or a known-folder path
                            // ("{GUID}\\App\\App.exe"): both are names inside the shell's Applications folder.
                            bool absolute = di.target.starts_with(L"shell:") || di.target.starts_with(L"::") || di.target.starts_with(L"\\\\") ||
                                            (di.target.size() >= 3 && core::IsAsciiAlpha(di.target[0]) && di.target[1] == L':');
                            if (!absolute && !di.target.empty()) di.target = L"shell:AppsFolder\\" + di.target;
                        }
                        s = nullptr;
                        if (fs) {
                            di.name = DropNameFromPath(di.target, folder);
                        } else if (SUCCEEDED(psi->GetDisplayName(SIGDN_NORMALDISPLAY, &s)) && s) {
                            di.name = s;
                            CoTaskMemFree(s);
                        }
                        if (!di.target.empty()) out.push_back(std::move(di));
                        psi->Release();
                    }
                    CoTaskMemFree(full);  // ILFree is the same call
                }
            }
        }
        if (base) GlobalUnlock(sm.hGlobal);
    }
    ReleaseStgMedium(&sm);
}

static void ExtractFromHDrop(IDataObject* d, std::vector<DropItem>& out) {
    FORMATETC f = DropFmt(CF_HDROP);
    STGMEDIUM sm{};
    if (FAILED(d->GetData(&f, &sm))) return;
    if (sm.tymed == TYMED_HGLOBAL && sm.hGlobal) {
        HDROP h = static_cast<HDROP>(sm.hGlobal);
        UINT n = DragQueryFileW(h, 0xFFFFFFFF, nullptr, 0);
        n = std::min<UINT>(n, static_cast<UINT>(kMaxDropItems));
        for (UINT i = 0; i < n; ++i) {
            wchar_t path[MAX_PATH * 2];
            UINT len = DragQueryFileW(h, i, path, ARRAYSIZE(path));
            if (len == 0 || len >= ARRAYSIZE(path)) continue;
            DWORD a = GetFileAttributesW(path);
            DropItem di;
            di.target = path;
            di.name = DropNameFromPath(di.target, a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY));
            out.push_back(std::move(di));
        }
    }
    ReleaseStgMedium(&sm);
}

static void ExtractFromUrls(IDataObject* d, std::vector<DropItem>& out) {
    std::wstring text;
    bool fromUrlFormat = GetDropText(d, CfUrlW(), text);
    if (!fromUrlFormat) GetDropText(d, CF_UNICODETEXT, text);
    if (text.empty()) return;
    std::wstring title;  // browsers describe the dragged link as "Page title.url"
    {
        FORMATETC f = DropFmt(CfFileGroupW());
        STGMEDIUM sm{};
        if (SUCCEEDED(d->GetData(&f, &sm))) {
            if (sm.tymed == TYMED_HGLOBAL && sm.hGlobal && GlobalSize(sm.hGlobal) >= sizeof(FILEGROUPDESCRIPTORW)) {
                const auto* g = static_cast<const FILEGROUPDESCRIPTORW*>(GlobalLock(sm.hGlobal));
                if (g && g->cItems >= 1 && GlobalSize(sm.hGlobal) >= sizeof(UINT) + sizeof(FILEDESCRIPTORW)) {
                    wchar_t nm[MAX_PATH];
                    wcsncpy(nm, g->fgd[0].cFileName, MAX_PATH - 1);
                    nm[MAX_PATH - 1] = 0;
                    title = nm;
                    size_t dot = title.find_last_of(L'.');
                    if (dot != std::wstring::npos && _wcsicmp(title.c_str() + dot, L".url") == 0) title.resize(dot);
                }
                if (g) GlobalUnlock(sm.hGlobal);
            }
            ReleaseStgMedium(&sm);
        }
    }
    size_t pos = 0;
    while (pos < text.size() && out.size() < kMaxDropItems) {
        size_t e = text.find_first_of(L"\r\n", pos);
        std::wstring line = text.substr(pos, e == std::wstring::npos ? std::wstring::npos : e - pos);
        pos = (e == std::wstring::npos) ? text.size() : e + 1;
        core::LinkKind lk = core::ClassifyLink(line).kind;
        if (lk != core::LinkKind::Url && !(lk == core::LinkKind::ShellParsingName && (line.starts_with(L"shell:") || line.starts_with(L"::")))) continue;
        DropItem di;
        di.target = line;
        di.name = (!title.empty() && out.empty() && fromUrlFormat) ? title : (lk == core::LinkKind::Url ? HostFromUrl(line) : line);
        out.push_back(std::move(di));
    }
}

static void ExtractDropItems(IDataObject* d, std::vector<DropItem>& out) {
    ExtractFromIdList(d, out);
    if (out.empty()) ExtractFromHDrop(d, out);
    if (out.empty()) ExtractFromUrls(d, out);
}

struct BookmarkDropTarget final : IDropTarget {
    HWND hwnd;
    bool isBar;
    LONG refs = 1;
    bool accept = false;
    IDropTargetHelper* helper = nullptr;  // draws the dragged image over our windows, like any other drop target
    BookmarkDropTarget(HWND h, bool bar) : hwnd(h), isBar(bar) {
        if (FAILED(CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER, IID_IDropTargetHelper,
                                    reinterpret_cast<void**>(&helper))))
            helper = nullptr;
    }
    ~BookmarkDropTarget() {
        if (helper) helper->Release();
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDropTarget)) {
            *ppv = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return static_cast<ULONG>(InterlockedIncrement(&refs)); }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG r = InterlockedDecrement(&refs);
        if (r == 0) delete this;
        return static_cast<ULONG>(r);
    }

    DWORD allowed = DROPEFFECT_LINK | DROPEFFECT_COPY;
    // The source says what it allows; never ask for a move (it would make the source delete the original).
    DWORD PickEffect() const { return (allowed & DROPEFFECT_LINK) ? DROPEFFECT_LINK : ((allowed & DROPEFFECT_COPY) ? DROPEFFECT_COPY : DROPEFFECT_NONE); }

    BarState* Owner() const {
        if (isBar) return BarOf(hwnd);
        return (tl_mgr && IsWindow(tl_mgr->bar)) ? BarOf(tl_mgr->bar) : nullptr;
    }
    DropDest Locate(POINTL pt) const {
        POINT sp{pt.x, pt.y};
        if (isBar) {
            BarState* s = BarOf(hwnd);
            if (!s || !s->fc) return DropDest{};
            POINT cp = sp;
            ScreenToClient(hwnd, &cp);
            return BarDropAt(s, cp);
        }
        if (!tl_mgr) return DropDest{};
        for (size_t k = 0; k < tl_mgr->stack.size(); ++k)
            if (tl_mgr->stack[k]->hwnd == hwnd) return MenuDropAt(tl_mgr, k, sp);
        return DropDest{};
    }
    void Update(POINTL pt, DWORD* effect) {
        DropDest d = accept ? Locate(pt) : DropDest{};
        tl_extActive = true;
        tl_extTick = GetTickCount();
        BarState* owner = Owner();
        SetDropVis(d, owner ? owner->hwnd : nullptr);
        DragRestCheck(owner, d);
        if (effect) *effect = d.valid ? PickEffect() : DROPEFFECT_NONE;
    }

    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data, DWORD, POINTL pt, DWORD* effect) override {
        try {
            if (effect) allowed = *effect;
            accept = data && HasDropData(data);
            if (!accept && data && GetSettings().diagnostics) LogDropFormats(data, L"refused");
            if (isBar) SetTimer(hwnd, kExtTimerId, 200, nullptr);
            Update(pt, effect);
            if (helper && data) {
                POINT hp{pt.x, pt.y};
                helper->DragEnter(hwnd, data, &hp, effect ? *effect : DROPEFFECT_NONE);
            }
        } catch (...) {
            if (effect) *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD, POINTL pt, DWORD* effect) override {
        try {
            if (effect) allowed = *effect;
            Update(pt, effect);
            if (helper) {
                POINT hp{pt.x, pt.y};
                helper->DragOver(&hp, effect ? *effect : DROPEFFECT_NONE);
            }
        } catch (...) {
            if (effect) *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragLeave() override {
        try {
            if (helper) helper->DragLeave();
            tl_extTick = GetTickCount();  // the bar's timer cleans up when no window of ours is entered again
            BarState* owner = Owner();
            SetDropVis(DropDest{}, owner ? owner->hwnd : nullptr);
        } catch (...) {
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data, DWORD keys, POINTL pt, DWORD* effect) override {
        if (effect) allowed = *effect;
        if (effect) *effect = DROPEFFECT_NONE;
        try {
            if (helper && data) {
                POINT hp{pt.x, pt.y};
                DWORD he = DROPEFFECT_LINK;
                helper->Drop(data, &hp, he);
            }
            DropDest d = accept ? Locate(pt) : DropDest{};
            BarState* s = Owner();
            tl_extActive = false;
            ClearDragVisuals();
            if (s && s->hwnd) {
                KillTimer(s->hwnd, kExtTimerId);
                InvalidateRect(s->hwnd, nullptr, FALSE);
            }
            if (!data || !d.valid || !s || !s->hwnd) {
                if (tl_mgr && s && s->hwnd) PostMessageW(s->hwnd, g_msgBar, kBarCloseMenus, 0);
                return S_OK;
            }
            PendingDrop pd;
            pd.importTree = (keys & MK_SHIFT) != 0;
            ExtractDropItems(data, pd.items);
            pd.folder = d.folder;
            pd.index = d.index;
            if (pd.items.empty()) {
                if (GetSettings().diagnostics) LogDropFormats(data, L"nothing usable");
                PostMessageW(s->hwnd, g_msgBar, kBarCloseMenus, 0);
                return S_OK;
            }
            tl_pendingDrop = std::move(pd);
            tl_hasPendingDrop = true;
            PostMessageW(s->hwnd, g_msgBar, kBarRunDrop, 0);  // runs after OLE is done (it may show a confirmation)
            if (effect) *effect = PickEffect();
        } catch (...) {
        }
        return S_OK;
    }
};

static void DrawDropMark(HDC dc, const DropDest& d, COLORREF col, int thick, int radius) {
    if (d.vis == DropDest::Line) {
        FillRectColor(dc, d.rc, col);
    } else if (d.vis == DropDest::Box) {
        HPEN pen = CreatePen(PS_SOLID, thick, col);
        HGDIOBJ op = SelectObject(dc, pen);
        HGDIOBJ ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
        RoundRect(dc, d.rc.left + thick / 2, d.rc.top + thick / 2, d.rc.right - thick / 2, d.rc.bottom - thick / 2,
                  radius * 2, radius * 2);
        SelectObject(dc, ob);
        SelectObject(dc, op);
        DeleteObject(pen);
    }
}

static void RegisterDropWindow(HWND h, bool isBar) {
    auto* t = new BookmarkDropTarget(h, isBar);
    HRESULT hr = RegisterDragDrop(h, t);
    if (FAILED(hr) && GetSettings().diagnostics) Wh_Log(L"RegisterDragDrop failed (0x%08lX): dropping is unavailable here", static_cast<unsigned long>(hr));
    t->Release();  // OLE keeps its own reference while registered
}

static void RevokeDropWindow(HWND h) {
    if (h) RevokeDragDrop(h);
}

// Asks before adding many items at once. 0 = cancel, 1 = add, 2 = add and raise the limit, 3 = add and stop asking.
static int AskAddMany(HWND owner, int count, int limit) {
    wchar_t head[200], c1[160], c2[200], c3[200];
    swprintf(head, ARRAYSIZE(head), T(L"Add %d items to the bookmarks bar?"), count);
    swprintf(c1, ARRAYSIZE(c1), T(L"Add %d bookmarks"), count);
    swprintf(c2, ARRAYSIZE(c2), T(L"Add them and raise the limit to %d\nDrops of up to %d items will not ask again."), count + 1, count);
    swprintf(c3, ARRAYSIZE(c3), T(L"Add them and stop asking\nNo confirmation for any number of items (you can turn it on again in the mod's settings)."));
    using PfnTaskDialog = HRESULT(WINAPI*)(const TASKDIALOGCONFIG*, int*, int*, BOOL*);
    HMODULE cc = GetModuleHandleW(L"comctl32.dll");
    auto fn = cc ? reinterpret_cast<PfnTaskDialog>(GetProcAddress(cc, "TaskDialogIndirect")) : nullptr;
    if (fn) {
        TASKDIALOG_BUTTON btns[3] = {{101, c1}, {102, c2}, {103, c3}};
        wchar_t content[240];
        swprintf(content, ARRAYSIZE(content), T(L"The confirmation appears when %d items or more are dropped at once."), limit);
        TASKDIALOGCONFIG cfg{};
        cfg.cbSize = sizeof(cfg);
        cfg.hwndParent = owner;
        cfg.dwFlags = TDF_USE_COMMAND_LINKS | TDF_ALLOW_DIALOG_CANCELLATION;
        cfg.dwCommonButtons = TDCBF_CANCEL_BUTTON;
        cfg.pszWindowTitle = T(L"Bookmarks bar");
        cfg.pszMainIcon = TD_INFORMATION_ICON;
        cfg.pszMainInstruction = head;
        cfg.pszContent = content;
        cfg.cButtons = ARRAYSIZE(btns);
        cfg.pButtons = btns;
        cfg.nDefaultButton = 101;
        int pressed = 0;
        ModalScope scope;
        if (SUCCEEDED(fn(&cfg, &pressed, nullptr, nullptr))) return pressed == 101 ? 1 : pressed == 102 ? 2 : pressed == 103 ? 3 : 0;
    }
    return ModalMsgBox(owner, head, T(L"Bookmarks bar"), MB_YESNO | MB_ICONQUESTION) == IDYES ? 1 : 0;
}

// ===== Bookmarks and Explorer folders: copying out (drop on a folder view) and importing a folder (Shift + drop) =====

static HWND DefViewAt(POINT pt) {  // the ghost image sits 14 px away from the pointer, so it never answers here
    HWND w = WindowFromPoint(pt);
    for (int i = 0; w && i < 10; ++i, w = GetParent(w))
        if (IsWindowClass(w, L"SHELLDLL_DefView")) return w;
    return nullptr;
}

// The file system folder a drop at `pt` would land in: the folder under the pointer when it is a real folder, otherwise
// the folder the window shows (the desktop included). False for places that are not file system folders.
static bool ResolveDropFolder(POINT pt, std::wstring& path) {
    HWND dv = DefViewAt(pt);
    if (!dv) return false;
    ComPtr<IFolderView> fv;
    ComPtr<IShellWindows> sw;
    if (SUCCEEDED(CoCreateInstance(kClsidShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&sw)))) {
        long count = 0;
        sw->get_Count(&count);
        for (long i = 0; i < count && i < 500 && !fv; i++) {
            VARIANT index;
            VariantInit(&index);
            index.vt = VT_I4;
            index.lVal = i;
            ComPtr<IDispatch> disp;
            if (FAILED(sw->Item(index, &disp)) || !disp) continue;
            ComPtr<IServiceProvider> sp;
            if (FAILED(disp->QueryInterface(IID_PPV_ARGS(&sp)))) continue;
            ComPtr<IShellBrowser> sb;
            if (FAILED(sp->QueryService(kSidTopLevelBrowser, IID_PPV_ARGS(&sb)))) continue;
            ComPtr<IShellView> view;
            if (FAILED(sb->QueryActiveShellView(&view)) || !view) continue;
            HWND vw = nullptr;
            if (FAILED(view->GetWindow(&vw)) || vw != dv) continue;
            view->QueryInterface(IID_PPV_ARGS(&fv));
        }
    }
    if (!fv) {  // the desktop is not in the list of Explorer windows
        HWND root = GetAncestor(dv, GA_ROOT);
        wchar_t buf[MAX_PATH];
        if ((IsWindowClass(root, L"Progman") || IsWindowClass(root, L"WorkerW")) && SHGetSpecialFolderPathW(nullptr, buf, CSIDL_DESKTOPDIRECTORY, FALSE)) {
            path = buf;
            return true;
        }
        return false;
    }
    std::wstring result;
    HWND lv = FindWindowExW(dv, nullptr, L"SysListView32", nullptr);
    DWORD lvPid = 0;
    if (lv) GetWindowThreadProcessId(lv, &lvPid);
    // LVM_HITTEST carries a pointer to a struct of this process: it only means something to a list view of this process
    if (lv && lvPid == GetCurrentProcessId()) {  // a real folder under the pointer receives the copy
        LVHITTESTINFO hi{};
        hi.pt = pt;
        ScreenToClient(lv, &hi.pt);
        DWORD_PTR r = static_cast<DWORD_PTR>(-1);
        if (SendMessageTimeoutW(lv, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hi), SMTO_ABORTIFHUNG, 300, &r) && static_cast<int>(r) >= 0 &&
            (hi.flags & LVHT_ONITEM)) {
            PITEMID_CHILD child = nullptr;
            ComPtr<IShellFolder> sf;
            if (SUCCEEDED(fv->Item(static_cast<int>(r), &child)) && child && SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(&sf)))) {
                SFGAOF at = SFGAO_FOLDER | SFGAO_FILESYSTEM | SFGAO_STREAM;
                PCUITEMID_CHILD c = child;
                if (SUCCEEDED(sf->GetAttributesOf(1, &c, &at)) && (at & SFGAO_FOLDER) && (at & SFGAO_FILESYSTEM) && !(at & SFGAO_STREAM)) {
                    STRRET sr{};
                    wchar_t buf[MAX_PATH * 2];
                    if (SUCCEEDED(sf->GetDisplayNameOf(child, SHGDN_FORPARSING, &sr)) && SUCCEEDED(StrRetToBufW(&sr, child, buf, ARRAYSIZE(buf))))
                        result = buf;
                }
            }
            if (child) CoTaskMemFree(child);
        }
    }
    if (result.empty()) {  // otherwise the folder the window shows
        ComPtr<IPersistFolder2> pf;
        PIDLIST_ABSOLUTE cur = nullptr;
        if (SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(&pf))) && SUCCEEDED(pf->GetCurFolder(&cur)) && cur) {
            PWSTR p = nullptr;
            if (SUCCEEDED(SHGetNameFromIDList(cur, SIGDN_FILESYSPATH, &p)) && p) result = p;
            CoTaskMemFree(p);
            CoTaskMemFree(cur);
        }
    }
    if (result.empty()) return false;
    path = result;
    return true;
}

#ifndef FOFX_ADDUNDORECORD
#define FOFX_ADDUNDORECORD 0x20000000
#endif

// ---- Writing bookmarks as files (a bookmark folder becomes a folder; links become .url / .lnk files) ----

static std::wstring SafeFileName(std::wstring n, size_t room) {
    for (wchar_t& c : n)
        if (c < 32 || wcschr(L"<>:\"/\\|?*", c)) c = L'_';
    size_t b = 0;
    while (b < n.size() && n[b] == L' ') ++b;
    n.erase(0, b);
    while (!n.empty() && (n.back() == L' ' || n.back() == L'.')) n.pop_back();
    if (n.empty()) n = L"Bookmark";
    std::wstring stem = n.substr(0, n.find(L'.'));
    while (!stem.empty() && stem.back() == L' ') stem.pop_back();
    bool reserved = false;
    for (const wchar_t* r : {L"CON", L"PRN", L"AUX", L"NUL"})
        if (_wcsicmp(stem.c_str(), r) == 0) reserved = true;
    if (stem.size() == 4 && (_wcsnicmp(stem.c_str(), L"COM", 3) == 0 || _wcsnicmp(stem.c_str(), L"LPT", 3) == 0) && stem[3] >= L'1' && stem[3] <= L'9') reserved = true;
    if (reserved) n.insert(0, 1, L'_');
    if (n.size() > room) {
        n.resize(room);
        if (!n.empty() && n.back() >= 0xD800 && n.back() <= 0xDBFF) n.pop_back();
        while (!n.empty() && (n.back() == L' ' || n.back() == L'.')) n.pop_back();
        if (n.empty()) n = L"_";
    }
    return n;
}

// dir\name(ext) that does not exist yet and fits in MAX_PATH; false when even a short name would not fit.
static bool UniquePath(const std::wstring& dir, const std::wstring& name, const std::wstring& ext, std::wstring& out) {
    size_t fixed = dir.size() + 1 + ext.size();
    if (fixed + 12 >= MAX_PATH) return false;
    size_t room = MAX_PATH - 1 - fixed - 5;  // 5: " (99)"
    std::wstring base = SafeFileName(name, room);
    for (int i = 1; i <= 99; ++i) {
        std::wstring cand = dir + L"\\" + base;
        if (i > 1) cand += L" (" + std::to_wstring(i) + L")";
        cand += ext;
        if (GetFileAttributesW(cand.c_str()) == INVALID_FILE_ATTRIBUTES) {
            out = cand;
            return true;
        }
    }
    return false;
}

static bool WriteUrlFile(const std::wstring& path, const std::wstring& url) {
    return WritePrivateProfileStringW(L"InternetShortcut", L"URL", url.c_str(), path.c_str()) != FALSE;
}

static bool WriteLinkFile(const std::wstring& path, const std::wstring& target) {
    core::LinkSyntax syn = core::ClassifyLink(target);
    std::wstring text;
    if (!ResolveLocalText(syn, text)) return false;
    ComPtr<IShellLinkW> link;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&link)))) return false;
    if (GetFileAttributesW(text.c_str()) != INVALID_FILE_ATTRIBUTES) {
        if (FAILED(link->SetPath(text.c_str()))) return false;
    } else {
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (FAILED(SHParseDisplayName(text.c_str(), nullptr, &pidl, 0, nullptr)) || !pidl) return false;
        HRESULT hr = link->SetIDList(pidl);
        CoTaskMemFree(pidl);
        if (FAILED(hr)) return false;
    }
    ComPtr<IPersistFile> pf;
    if (FAILED(link->QueryInterface(IID_PPV_ARGS(&pf)))) return false;
    return SUCCEEDED(pf->Save(path.c_str(), TRUE));
}

struct MatCtx {
    int made = 0, skipped = 0;
    DWORD start = 0;
};

static void MaterializeNode(const std::wstring& dir, const core::Bookmark& b, MatCtx& cx, int depth) {
    if (IsSeparator(b)) return;
    if (depth > 20 || cx.made + cx.skipped > 5000 || GetTickCount() - cx.start > 120000) {
        ++cx.skipped;
        return;
    }
    std::wstring p;
    if (b.isFolder) {
        if (!UniquePath(dir, b.name.empty() ? std::wstring(T(L"Folder")) : b.name, L"", p) || !CreateDirectoryW(p.c_str(), nullptr)) {
            ++cx.skipped;
            return;
        }
        ++cx.made;
        for (const core::Bookmark& c : b.children) MaterializeNode(p, c, cx, depth + 1);
        return;
    }
    core::LinkSyntax syn = core::ClassifyLink(b.target);
    bool web = syn.kind == core::LinkKind::Url;
    std::wstring base = b.name.empty() ? (web ? HostFromUrl(b.target) : DropNameFromPath(b.target, false)) : b.name;
    if (!UniquePath(dir, base, web ? L".url" : L".lnk", p)) {
        ++cx.skipped;
        return;
    }
    bool ok = web ? WriteUrlFile(p, b.target) : WriteLinkFile(p, b.target);
    if (ok) ++cx.made;
    else ++cx.skipped;
}

// Lets the unload stop a long copy: the shell asks before each item and as the work advances, and E_ABORT ends it.
class AbortSink final : public IFileOperationProgressSink {
    LONG m_ref = 1;
    static HRESULT Check() { return g_shuttingDown.load() ? E_ABORT : S_OK; }

public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == __uuidof(IFileOperationProgressSink)) {
            *ppv = static_cast<IFileOperationProgressSink*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return static_cast<ULONG>(InterlockedIncrement(&m_ref)); }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = static_cast<ULONG>(InterlockedDecrement(&m_ref));
        if (r == 0) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE StartOperations() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE FinishOperations(HRESULT) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PreRenameItem(DWORD, IShellItem*, LPCWSTR) override { return Check(); }
    HRESULT STDMETHODCALLTYPE PostRenameItem(DWORD, IShellItem*, LPCWSTR, HRESULT, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PreMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) override { return Check(); }
    HRESULT STDMETHODCALLTYPE PostMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PreCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) override { return Check(); }
    HRESULT STDMETHODCALLTYPE PostCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PreDeleteItem(DWORD, IShellItem*) override { return Check(); }
    HRESULT STDMETHODCALLTYPE PostDeleteItem(DWORD, IShellItem*, HRESULT, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PreNewItem(DWORD, IShellItem*, LPCWSTR) override { return Check(); }
    HRESULT STDMETHODCALLTYPE PostNewItem(DWORD, IShellItem*, LPCWSTR, LPCWSTR, DWORD, HRESULT, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE UpdateProgress(UINT, UINT) override { return Check(); }
    HRESULT STDMETHODCALLTYPE ResetTimer() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PauseTimer() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE ResumeTimer() override { return S_OK; }
};

// The real file or folder is copied with the shell's own copy (progress, conflicts and undo included).
static bool CopyRealItem(HWND owner, const std::wstring& srcPath, const std::wstring& destDir) {
    ComPtr<IFileOperation> fo;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&fo)))) return false;
    ComPtr<IShellItem> si, di;
    if (FAILED(SHCreateItemFromParsingName(srcPath.c_str(), nullptr, IID_PPV_ARGS(&si)))) return false;
    if (FAILED(SHCreateItemFromParsingName(destDir.c_str(), nullptr, IID_PPV_ARGS(&di)))) return false;
    DWORD flags = FOF_NOCONFIRMMKDIR | FOFX_ADDUNDORECORD;
    size_t sl = srcPath.find_last_of(L"\\/");
    if (sl != std::wstring::npos && _wcsicmp(srcPath.substr(0, sl).c_str(), destDir.c_str()) == 0) flags |= FOF_RENAMEONCOLLISION;  // copying next to itself
    fo->SetOperationFlags(flags);
    if (owner && IsWindow(owner)) fo->SetOwnerWindow(owner);
    DWORD cookie = 0;
    AbortSink* sink = new AbortSink();
    bool advised = SUCCEEDED(fo->Advise(sink, &cookie));
    sink->Release();
    if (FAILED(fo->CopyItem(si.Get(), di.Get(), nullptr, nullptr))) {
        if (advised) fo->Unadvise(cookie);
        return false;
    }
    bool ok = !g_shuttingDown && SUCCEEDED(fo->PerformOperations());
    if (advised) fo->Unadvise(cookie);
    return ok;
}

struct CopyOutJob {
    HWND frame;
    std::wstring destDir;
    core::Bookmark node;
};
static std::atomic<int> g_copyJobs{0};

static DWORD WINAPI CopyOutThread(LPVOID param) {
    std::unique_ptr<CopyOutJob> job(static_cast<CopyOutJob*>(param));
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    HWND frame = job->frame;
    const core::Bookmark& n = job->node;
    int skipped = 0;
    bool failed = false;
    MatCtx cx;
    cx.start = GetTickCount();
    std::wstring text;
    core::LinkSyntax syn = core::ClassifyLink(n.target);
    if (!n.isFolder && syn.kind != core::LinkKind::Url && ResolveLocalText(syn, text) && GetFileAttributesW(text.c_str()) != INVALID_FILE_ATTRIBUTES) {
        failed = !CopyRealItem(frame, text, job->destDir);
    } else {
        MaterializeNode(job->destDir, n, cx, 0);
        skipped = cx.skipped;
        failed = cx.made == 0;
    }
    if (failed) {
        ModalMsgBox(frame, T(L"The bookmark could not be copied here."), T(L"Copy bookmarks"), MB_OK | MB_ICONINFORMATION);
    } else if (skipped > 0) {
        wchar_t msg[400];
        swprintf(msg, ARRAYSIZE(msg), T(L"%d item(s) could not be created: the path would be longer than Windows allows, or the bookmark cannot be saved as a file."), skipped);
        ModalMsgBox(frame, msg, T(L"Copy bookmarks"), MB_OK | MB_ICONINFORMATION);
    }
    if (SUCCEEDED(co)) CoUninitialize();
    job.reset();
    --g_copyJobs;
    return 0;
}

static void StartCopyOut(BarState* s, const NodeRef& src, POINT pt) {
    if (!s || !s->fc || !g_store) return;
    std::wstring dest;
    if (!ResolveDropFolder(pt, dest) || g_copyJobs.load() >= 3) {
        MessageBeep(MB_ICONEXCLAMATION);
        return;
    }
    std::vector<core::Bookmark> snap = g_store->Snapshot();
    core::Bookmark* n = FindExpected(snap, src);
    if (!n || IsSeparator(*n)) {
        MessageBeep(MB_ICONEXCLAMATION);
        return;
    }
    if (GetSettings().diagnostics) Wh_Log(L"Copy out: \"%s\" to %s", n->name.c_str(), dest.c_str());
    auto* job = new CopyOutJob{s->fc->frame, dest, *n};
    ++g_copyJobs;
    if (!StartWorker(CopyOutThread, job)) {
        --g_copyJobs;
        delete job;
        MessageBeep(MB_ICONEXCLAMATION);
    }
}

// ---- Shift + dropping a folder: its subfolders, .url and .lnk files become bookmark folders and bookmarks ----

struct ImpCtx {
    int nodes = 0, skipped = 0;
    DWORD start = 0;
};

static bool ReadLinkFileTarget(const std::wstring& lnk, std::wstring& target) {
    ComPtr<IShellLinkW> l;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&l)))) return false;
    ComPtr<IPersistFile> pf;
    if (FAILED(l->QueryInterface(IID_PPV_ARGS(&pf))) || FAILED(pf->Load(lnk.c_str(), STGM_READ))) return false;
    wchar_t buf[2 * MAX_PATH];
    if (SUCCEEDED(l->GetPath(buf, ARRAYSIZE(buf), nullptr, SLGP_RAWPATH)) && buf[0]) {
        target = buf;
        return true;
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    bool ok = false;
    if (SUCCEEDED(l->GetIDList(&pidl)) && pidl) {
        PWSTR p = nullptr;
        if (SUCCEEDED(SHGetNameFromIDList(pidl, SIGDN_DESKTOPABSOLUTEPARSING, &p)) && p) {
            target = p;
            ok = true;
        }
        CoTaskMemFree(p);
        CoTaskMemFree(pidl);
    }
    return ok;
}

static void ImportFolderTree(const std::wstring& dir, const std::wstring& name, core::Bookmark& out, ImpCtx& cx, int depth) {
    out.isFolder = true;
    out.name = ClampName(name.empty() ? std::wstring(T(L"Folder")) : name);
    if (depth > 12) return;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileExW((dir + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        if (cx.nodes >= static_cast<int>(kMaxDropItems) || GetTickCount() - cx.start > 4000) {
            ++cx.skipped;
            break;
        }
        std::wstring full = dir + L"\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) continue;  // junctions and links could loop
            core::Bookmark sub;
            ++cx.nodes;
            ImportFolderTree(full, fd.cFileName, sub, cx, depth + 1);
            out.children.push_back(std::move(sub));
            continue;
        }
        const wchar_t* ext = wcsrchr(fd.cFileName, L'.');
        if (!ext) continue;
        bool isUrl = _wcsicmp(ext, L".url") == 0, isLnk = _wcsicmp(ext, L".lnk") == 0;
        if (!isUrl && !isLnk) continue;  // other files are not bookmarks
        std::wstring target;
        if (isUrl) {
            wchar_t buf[2048];
            GetPrivateProfileStringW(L"InternetShortcut", L"URL", L"", buf, ARRAYSIZE(buf), full.c_str());
            target = buf;
        } else if (!ReadLinkFileTarget(full, target)) {
            ++cx.skipped;
            continue;
        }
        LinkCheck lc = ValidateLink(target);
        if (!lc.ok) {
            ++cx.skipped;
            continue;
        }
        core::Bookmark b;
        b.name = ClampName(std::wstring(fd.cFileName, ext - fd.cFileName));
        b.target = StoredForm(lc.normalized);
        ++cx.nodes;
        out.children.push_back(std::move(b));
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

static void ExecuteDrop(BarState* s) {
    if (!tl_hasPendingDrop) return;
    PendingDrop pd = std::move(tl_pendingDrop);
    tl_hasPendingDrop = false;
    MenuCloseAll();
    if (!s->fc || !s->hwnd || !g_store || pd.items.empty()) return;
    HWND frame = s->fc->frame;
    HWND self = s->hwnd;
    Settings st = GetSettings();
    bool ask = st.confirmDrop;
    int limit = st.confirmDropLimit;
    int n = static_cast<int>(pd.items.size());
    std::vector<core::Bookmark> nodes;
    std::vector<char> handled(pd.items.size(), 0);
    ImpCtx icx;
    icx.start = GetTickCount();
    if (pd.importTree) {  // Shift: a dropped folder becomes a folder of bookmarks, with its shortcuts and subfolders
        int dirs = 0;
        for (size_t i = 0; i < pd.items.size(); ++i) {
            DWORD at = GetFileAttributesW(pd.items[i].target.c_str());
            if (at == INVALID_FILE_ATTRIBUTES || !(at & FILE_ATTRIBUTE_DIRECTORY) || (at & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
            core::Bookmark f;
            ++icx.nodes;
            ImportFolderTree(pd.items[i].target, pd.items[i].name, f, icx, 0);
            nodes.push_back(std::move(f));
            handled[i] = 1;
            ++dirs;
        }
        if (dirs > 0) n = n - dirs + icx.nodes;
    }
    if (ask && n >= limit) {
        int choice = AskAddMany(frame, n, limit);
        if (choice == 0) return;
        if (choice == 2) {  // raise the limit (it counts "this many or more")
            Settings upd = GetSettings();
            upd.confirmDropLimit = std::min(n + 1, 500);
            SaveSettings(upd);
            LoadSettings();
        }
        if (choice == 3) {  // stop asking
            Settings upd = GetSettings();
            upd.confirmDrop = false;
            SaveSettings(upd);
            LoadSettings();
        }
        if (!IsWindow(self) || !s->hwnd || !s->fc) return;
    }
    int rejected = 0;
    for (size_t di_i = 0; di_i < pd.items.size(); ++di_i) {
        if (handled[di_i]) continue;
        const DropItem& di = pd.items[di_i];
        LinkCheck lc = ValidateLink(di.target);
        if (!lc.ok) {
            ++rejected;
            if (st.diagnostics) Wh_Log(L"Dropped item skipped (%s): %s", lc.reason, di.target.c_str());
            continue;
        }
        core::Bookmark b;
        b.name = ClampName(di.name.empty() ? lc.normalized : di.name);
        for (wchar_t& c : b.name)
            if (c < 32) c = L' ';
        b.target = StoredForm(lc.normalized);
        nodes.push_back(std::move(b));
    }
    if (nodes.empty()) {
        MessageBeep(MB_ICONEXCLAMATION);
        return;
    }
    size_t added = 0;
    bool saved = g_store->Mutate([&](std::vector<core::Bookmark>& t) {
        return InsertNodesAt(t, pd.folder, pd.index, std::move(nodes), &added);
    });
    if (st.diagnostics) Wh_Log(L"Drop: %d item(s) offered, %u added, %d not openable", n, static_cast<unsigned>(added), rejected);
    if (saved) BroadcastBars(kBarRebuild | kBarStar);
    if (!saved) {
        MessageBeep(MB_ICONASTERISK);
    } else if (icx.skipped > 0 && IsWindow(self)) {
        wchar_t msg[300];
        swprintf(msg, ARRAYSIZE(msg), T(L"%d shortcut(s) were not added: their address cannot be used, or the limit of items was reached."), icx.skipped);
        ModalMsgBox(frame, msg, T(L"Bookmarks bar"), MB_OK | MB_ICONINFORMATION);
    }
}

static void FinishNewTab(BarState* s) {
    if (s->hwnd) KillTimer(s->hwnd, kNewTabTimerId);
    if (s->tabPidl) CoTaskMemFree(s->tabPidl);
    s->tabPidl = nullptr;
    s->tabPhase = 0;
    if (s->tabQueued) {  // "open all": the next bookmark can start
        s->tabQueued = false;
        s->queueBusy = false;
        PumpOpenQueue(s);
    }
}

// Asks Explorer for a new tab; once it is the active one, the location is browsed in it. Takes ownership of `pidl`.
static void BeginNewTab(BarState* s, PIDLIST_ABSOLUTE pidl, SFGAOF attrs, const std::wstring& target, bool queued = false) {
    if (s->tabPidl) FinishNewTab(s);
    s->tabQueued = queued;
    s->tabPidl = pidl;
    s->tabAttrs = attrs;
    s->tabTarget = target;
    s->tabPhase = 2;
    s->tabTries = 0;
    s->tabOld = FindActiveTab(s->fc->frame);
    PostMessageW(s->fc->frame, WM_COMMAND, kCmdNewTab, 0);
    SetTimer(s->hwnd, kNewTabTimerId, 60, nullptr);
}

static void NewTabTick(BarState* s) {
    if (!s->fc || s->tabPhase == 0) {
        FinishNewTab(s);
        return;
    }
    HWND frame = s->fc->frame;
    bool diag = GetSettings().diagnostics;
    HWND now = FindActiveTab(frame);
    if (now && now != s->tabOld && BrowseInActiveTab(frame, s->tabPidl)) {
        if (diag) Wh_Log(L"New tab: %s opened", s->tabTarget.c_str());
        FinishNewTab(s);
        PostMessageW(s->hwnd, g_msgBar, kBarStar, 0);
        return;
    }
    if (++s->tabTries >= 40) {  // about 2.4 s: the new tab never showed up, so use a new window instead
        bool ok = OpenInNewWindow(frame, s->tabPidl);
        if (diag) Wh_Log(L"New tab: no new tab appeared after the command 0x%X; %s in a new window: %s", static_cast<unsigned>(kCmdNewTab), s->tabTarget.c_str(), ok ? L"opened" : L"failed");
        if (!ok) MessageBeep(MB_ICONEXCLAMATION);
        FinishNewTab(s);
    }
}

// "Open all in new windows": the first folder goes to a new window; the rest follow as tabs of that window, handed to
// the bar that window gets (same process only: the list is passed as a pointer).
static BOOL CALLBACK CollectFramesProc(HWND h, LPARAM lp) {
    if (IsWindowClass(h, L"CabinetWClass") && IsWindowVisible(h)) reinterpret_cast<std::vector<HWND>*>(lp)->push_back(h);
    return TRUE;
}

static std::vector<HWND> ExplorerFrames() {
    std::vector<HWND> v;
    EnumWindows(CollectFramesProc, reinterpret_cast<LPARAM>(&v));
    return v;
}

static bool OpenFirstInNewWindow(BarState* s, PIDLIST_ABSOLUTE pidl) {
    s->winBefore = ExplorerFrames();
    bool ok = OpenInNewWindow(s->fc->frame, pidl);
    if (ok && !s->openQueue.empty()) {
        s->handoff = std::move(s->openQueue);
        s->openQueue.clear();
        s->handoffTries = 0;
        SetTimer(s->hwnd, kHandoffTimerId, 150, nullptr);
    }
    return ok;
}

static void HandoffTick(BarState* s) {
    bool diag = GetSettings().diagnostics;
    if (s->handoff.empty() || !s->fc) {
        KillTimer(s->hwnd, kHandoffTimerId);
        return;
    }
    for (HWND f : ExplorerFrames()) {
        if (f == s->fc->frame || std::find(s->winBefore.begin(), s->winBefore.end(), f) != s->winBefore.end()) continue;
        DWORD pid = 0;
        GetWindowThreadProcessId(f, &pid);
        if (pid != GetCurrentProcessId()) {  // another Explorer process: its bar cannot be reached from here
            if (diag) Wh_Log(L"Open all in a new window: the new window belongs to another process, the other bookmarks were not opened");
            s->handoff.clear();
            KillTimer(s->hwnd, kHandoffTimerId);
            return;
        }
        HWND bar = FindWindowExW(f, nullptr, kBarClass, nullptr);
        if (!bar) break;  // the window has no bar yet
        auto* list = new std::vector<std::wstring>(std::move(s->handoff));
        s->handoff.clear();
        KillTimer(s->hwnd, kHandoffTimerId);
        if (!PostMessageW(bar, g_msgBar, kBarOpenList, reinterpret_cast<LPARAM>(list))) delete list;
        else if (diag) Wh_Log(L"Open all in a new window: the other bookmarks go to the new window as tabs");
        return;
    }
    if (++s->handoffTries >= 40) {
        if (diag) Wh_Log(L"Open all in a new window: the new window's bar did not show up, the other bookmarks were not opened");
        s->handoff.clear();
        KillTimer(s->hwnd, kHandoffTimerId);
    }
}

// ---- Keyboard shortcuts ----
// A keyboard hook on the Explorer window's UI thread sees the keys before Explorer's own accelerators do. It only
// recognises the combinations below and posts them to the bar; everything else goes on untouched.

enum ShortcutCmd : int { kScStar = 1, kScToggleBar = 2, kScManager = 3, kScUndo = 4, kScRedo = 5, kScSettings = 6, kScOpenNth = 10 /* + 1..9 */ };

static thread_local HHOOK tl_shortHook = nullptr;
static thread_local int tl_shortRefs = 0;

static LRESULT CALLBACK ShortcutKbdHook(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && !(lp & 0x80000000) && g_msgBar && GetSettings().shortcuts && !tl_mgr && !tl_drag.active) {
        bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0, shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        bool alt = (GetKeyState(VK_MENU) & 0x8000) != 0;
        int cmd = 0;
        if (ctrl && shift && !alt) {
            if (wp == 'D') cmd = kScStar;
            else if (wp == 'B') cmd = kScToggleBar;
            else if (wp == 'O') cmd = kScManager;
            else if (wp == 'Z') cmd = kScUndo;  // Ctrl+Z / Ctrl+Y stay with Explorer (undo of file operations)
            else if (wp == 'Y') cmd = kScRedo;
            else if (wp == VK_OEM_COMMA) cmd = kScSettings;
        } else if (alt && !ctrl && !shift && wp >= '1' && wp <= '9') {
            cmd = kScOpenNth + static_cast<int>(wp - '0');
        }
        if (cmd) {
            HWND focus = GetFocus();
            HWND root = focus ? GetAncestor(focus, GA_ROOT) : nullptr;
            HWND bar = nullptr;
            if (root) {
                std::lock_guard<std::mutex> lock(g_regMutex);
                auto it = g_frameCtx.find(root);
                if (it != g_frameCtx.end()) bar = it->second->bar;
            }
            if (bar && IsWindow(bar)) {
                if (!(lp & 0x40000000)) PostMessageW(bar, g_msgBar, kBarShortcut, cmd);  // not on auto-repeat
                return 1;  // swallowed: Explorer never sees it
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

static void InstallShortcutHook() {
    if (tl_shortRefs++ == 0) tl_shortHook = SetWindowsHookExW(WH_KEYBOARD, ShortcutKbdHook, g_hInst, GetCurrentThreadId());
}

static void RemoveShortcutHook() {
    if (tl_shortRefs > 0 && --tl_shortRefs == 0 && tl_shortHook) {
        UnhookWindowsHookEx(tl_shortHook);
        tl_shortHook = nullptr;
    }
}

static void ActivateItem(BarState* s, int idx, int mode = 0) {
    if (!s->fc) return;
    if (idx == 0) {
        ToggleCurrentFolder(s);
        return;
    }
    if (idx == kHitOverflow) {
        ShowOverflowMenu(s);
        return;
    }
    if (idx == kHitGear) {
        ShowSettingsDialog(s->fc->frame);
        return;
    }
    if (idx < 1 || static_cast<size_t>(idx) > s->items.size()) return;
    const BarItem& it = s->items[static_cast<size_t>(idx) - 1];
    if (it.sep) return;
    if (it.folder) {
        ShowFolderMenu(s, static_cast<size_t>(idx) - 1);
        return;
    }
    if (!it.folderLink) mode = 0;  // new tab / window only for folders; anything else just opens
    if (mode == 0 && !ClickGate(it.target, true)) return;
    Action a;
    a.kind = ActKind::Navigate;
    a.openMode = mode;
    a.hasNode = true;
    a.node.folder = false;
    a.node.target = it.target;  // copy: the item list can be rebuilt while the shell works
    ExecuteAction(s, a);
}

// ---- Drawing (double buffered GDI) ----

static void FillRectColor(HDC dc, const RECT& rc, COLORREF c) {
    HBRUSH b = CreateSolidBrush(c);
    FillRect(dc, &rc, b);
    DeleteObject(b);
}

static void DrawRoundedBg(HDC dc, const RECT& rc, COLORREF c, int radius) {
    HBRUSH b = CreateSolidBrush(c);
    HGDIOBJ oldBrush = SelectObject(dc, b);
    HGDIOBJ oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
    RoundRect(dc, rc.left, rc.top, rc.right + 1, rc.bottom + 1, radius * 2, radius * 2);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(b);
}

// A label a little heavier than the regular weight (GDI has nothing between Regular and Semibold in this font): a second,
// lighter strike one pixel to the right widens the strokes by about half a pixel. Not at low DPI, where a pixel is too much.
static void DrawBarLabel(const BarState* s, HDC dc, const std::wstring& t, RECT tr, UINT flags, COLORREF col) {
    int n = static_cast<int>(t.size());
    if (s->dpi >= 120) {
        RECT r2 = tr;
        OffsetRect(&r2, 1, 0);
        SetTextColor(dc, Blend(s->pal.bg, col, 45));
        DrawTextW(dc, t.c_str(), n, &r2, flags);
    }
    SetTextColor(dc, col);
    DrawTextW(dc, t.c_str(), n, &tr, flags);
}

static void PaintBar(BarState* s, HDC hdc, const RECT& cr) {
    int W = cr.right, H = cr.bottom;
    HDC dc = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, W, H);
    if (!dc || !bmp) {
        if (bmp) DeleteObject(bmp);
        if (dc) DeleteDC(dc);
        return;
    }
    HGDIOBJ oldBmp = SelectObject(dc, bmp);
    FillRectColor(dc, cr, s->pal.bg);
    FillRectColor(dc, RECT{0, H - BorderPx(s), W, H}, s->pal.border);
    if (int tl = TopLinePx(s->dpi)) {
        int y0 = OverlapPx(s->dpi) - NativeLinePx(s->dpi);
        FillRectColor(dc, RECT{0, y0, W, y0 + tl}, s->pal.border);
    }
    SetBkMode(dc, TRANSPARENT);
    int radius = Px(s, 4);
    int top = s->starRc.top, bottom = s->starRc.bottom;

    if (s->btnMoving) {  // the place the dragged button would go to
        BtnDrop bd = BtnDropAt(s, BtnIdOfHit(s->pressed), s->btnPt.x);
        if (bd.line) FillRectColor(dc, bd.mark, s->pal.accent);
        else DrawRoundedBg(dc, bd.mark, Blend(s->pal.bg, s->pal.accent, 45), radius);
    }

    // The button whose context menu is open takes the accent, like a bookmark.
    auto ctxFill = [&](int id, COLORREF other) {
        bool owner = s->menuIdx == id && tl_mgr && !tl_mgr->stack.empty() && tl_mgr->stack[0]->isContext;
        return owner ? BlendF(s->pal.bg, s->pal.accent, s->dark ? 0.30 : 0.22) : other;
    };
    auto ctxOpen = [&](int id) { return s->menuIdx == id && tl_mgr && !tl_mgr->stack.empty() && tl_mgr->stack[0]->isContext; };
    // Star button (Segoe Fluent Icons: E734 outline, E735 filled; falls back to plain text stars)
    if (s->starRc.right > s->starRc.left && (s->hover == 0 || s->pressed == 0 || ctxOpen(0)))
        DrawRoundedBg(dc, HoverRect(s, s->starRc), ctxFill(0, s->pressed == 0 ? s->pal.pressed : s->pal.hover), radius);
    if (s->starRc.right > s->starRc.left) {
        bool filled = s->curBookmarked;
        COLORREF col = (!s->curBookmarkable || (s->btnMoving && s->pressed == 0)) ? s->pal.textDim : (filled ? s->pal.accent : s->pal.text);
        const wchar_t* glyph = filled ? L"" : L"";
        HFONT font = s->iconFont;
        if (!font) {
            glyph = filled ? L"★" : L"☆";
            font = s->textFont;
        }
        HGDIOBJ oldFont = font ? SelectObject(dc, font) : nullptr;
        SetTextColor(dc, col);
        RECT r = s->starRc;
        DrawTextW(dc, glyph, 1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        if (oldFont) SelectObject(dc, oldFont);
    }
    if (s->gearRc.right > s->gearRc.left) {  // settings button (Segoe Fluent Icons E713; a text fallback without it)
        if (s->hover == kHitGear || s->pressed == kHitGear || ctxOpen(kHitGear))
            DrawRoundedBg(dc, HoverRect(s, s->gearRc), ctxFill(kHitGear, s->pressed == kHitGear ? s->pal.pressed : s->pal.hover), radius);
        const wchar_t* glyph = L"\uE713";
        HFONT font = s->iconFont;
        if (!font) {
            glyph = L"\u2699";
            font = s->textFont;
        }
        HGDIOBJ oldF = font ? SelectObject(dc, font) : nullptr;
        SetTextColor(dc, (s->btnMoving && s->pressed == kHitGear) ? s->pal.textDim : s->pal.text);
        RECT r = s->gearRc;
        DrawTextW(dc, glyph, 1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        if (oldF) SelectObject(dc, oldF);
    }

    HGDIOBJ oldFont = s->textFont ? SelectObject(dc, s->textFont) : nullptr;
    int padX = Px(s, 8), iconSz = Px(s, 16), gap = Px(s, 6);
    for (size_t i = 0; i < s->items.size(); i++) {
        const BarItem& it = s->items[i];
        if (it.rc.right <= it.rc.left) continue;
        int idx = static_cast<int>(i) + 1;
        if (it.sep) {
            int cx = (it.rc.left + it.rc.right) / 2;
            FillRectColor(dc, RECT{cx, it.rc.top + Px(s, 4), cx + std::max(1, Px(s, 1)), it.rc.bottom - Px(s, 4)}, Blend(s->pal.bg, s->pal.text, 40));
            continue;
        }
        if (s->hover == idx || s->pressed == idx || s->menuIdx == idx) {
            bool ctxOwner = s->menuIdx == idx && tl_mgr && !tl_mgr->stack.empty() && tl_mgr->stack[0]->isContext;  // its context menu is open
            COLORREF fill = ctxOwner ? BlendF(s->pal.bg, s->pal.accent, s->dark ? 0.30 : 0.22)
                                     : (s->pressed == idx || s->menuIdx == idx) ? s->pal.pressed : s->pal.hover;
            DrawRoundedBg(dc, HoverRect(s, it.rc), fill, radius);
        }
        if (it.icon) {
            int iy = it.rc.top + ((it.rc.bottom - it.rc.top) - iconSz) / 2;
            DrawIconEx(dc, it.rc.left + padX, iy, it.icon, iconSz, iconSz, 0, nullptr, DI_NORMAL);
        }
        if (!it.noLabel) {
            RECT tr{it.rc.left + padX + iconSz + gap, it.rc.top, it.rc.right - padX, it.rc.bottom};
            DrawBarLabel(s, dc, it.name, tr, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_END_ELLIPSIS | DT_NOPREFIX, s->pal.text);
        }
    }
    if (s->overflowRc.right > s->overflowRc.left) {  // the "»" button
        bool on = s->menuIdx == kHitOverflow || s->pressed == kHitOverflow;
        if (on || s->hover == kHitOverflow) DrawRoundedBg(dc, HoverRect(s, s->overflowRc), ctxFill(kHitOverflow, on ? s->pal.pressed : s->pal.hover), radius);
        RECT r = s->overflowRc;
        SetTextColor(dc, (s->btnMoving && s->pressed == kHitOverflow) ? s->pal.textDim : s->pal.text);
        HGDIOBJ oldBig = SelectObject(dc, s->bigFont ? s->bigFont : s->textFont);
        r.top -= Px(s, 2);  // the glyph sits low in its line box
        DrawTextW(dc, L"\u00bb", 1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(dc, oldBig);
    }
    if (s->items.empty()) {
        RECT tr{s->itemsX0 + Px(s, 4), top, std::max(s->itemsX0 + Px(s, 4), s->itemsX1 - Px(s, 4)), bottom};
        SetTextColor(dc, s->pal.textDim);
        const wchar_t* kHint = T(L"Bookmarks appear here. Click the star to add the current folder.");
        const wchar_t* kHintNoStar = T(L"Bookmarks appear here. Drag a folder or a file onto the bar to add it.");
        DrawTextW(dc, GetSettings().showStar ? kHint : kHintNoStar, -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_END_ELLIPSIS | DT_NOPREFIX);
    }
    if (oldFont) SelectObject(dc, oldFont);
    if (s->btnMoving && BtnIdOfHit(s->pressed) >= 0) {  // the button follows the pointer
        int side = s->slotRc[0].right - s->slotRc[0].left;
        int cx = std::clamp(static_cast<int>(s->btnPt.x), side / 2, std::max(side / 2, W - side / 2));
        RECT gh{cx - side / 2, top, cx - side / 2 + side, bottom};
        DrawRoundedBg(dc, gh, s->pal.pressed, radius);
        const wchar_t* glyph = s->pressed == 0 ? (s->curBookmarked ? L"\uE735" : L"\uE734") : L"\uE713";
        HFONT gf = s->iconFont;
        if (!gf) {
            glyph = s->pressed == 0 ? L"\u2605" : L"\u2699";
            gf = s->textFont;
        }
        if (s->pressed == kHitOverflow) {
            glyph = L"\u00bb";
            gf = s->bigFont ? s->bigFont : s->textFont;
            gh.top -= Px(s, 2);
        }
        HGDIOBJ oldG = gf ? SelectObject(dc, gf) : nullptr;
        SetTextColor(dc, (s->pressed == 0 && s->curBookmarked) ? s->pal.accent : s->pal.text);
        DrawTextW(dc, glyph, 1, &gh, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        if (oldG) SelectObject(dc, oldG);
    }
    if (tl_drop.valid && tl_drop.vis != DropDest::None && tl_drop.onBar && (tl_drag.bar == s->hwnd || tl_extActive))
        DrawDropMark(dc, tl_drop, s->pal.accent, std::max(2, Px(s, 2)), radius);

    BitBlt(hdc, 0, 0, W, H, dc, 0, 0, SRCCOPY);
    SelectObject(dc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(dc);
}

// ---- Colour: plain light or dark, following the Windows app theme (or the Theme setting) ----

static void ApplyPalette(BarState* s) {
    s->dark = ResolveDarkTheme(GetSettings().theme);
    s->pal = MakePalette(s->dark);
    g_modFolderColor = s->pal.accent;
}

// ---- Window procedure ----

static void InitBar(BarState* s) {
    s->dpi = static_cast<int>(GetDpiForWindow(s->fc->frame));
    if (s->dpi <= 0) s->dpi = 96;
    ApplyPalette(s);
    RebuildFonts(s);
    RebuildItems(s);
    LayoutItems(s);
    SetTimer(s->hwnd, kStarTimerId, 400, nullptr);
    RegisterDropWindow(s->hwnd, true);
}

static void HandleBarFlags(BarState* s, WPARAM flags) {
    COLORREF glyphBefore = g_modFolderColor;
    if (flags & kBarTheme) ApplyPalette(s);
    if (g_modFolderColor != glyphBefore && !(flags & kBarRebuild)) {  // the folder glyph follows the accent colour
        RebuildItems(s);
        LayoutItems(s);
    }
    if (flags & kBarTheme) InvalidateRect(s->hwnd, nullptr, FALSE);
    if (flags & kBarRebuild) {
        RebuildFonts(s);
        RebuildItems(s);
        LayoutItems(s);
        UpdateStarBookmarked(s);
    } else if (flags & kBarSync) {
        DWORD now = GetTickCount();
        if (now - s->lastSync >= 1000) {
            s->lastSync = now;
            if (g_store && g_store->RefreshIfChanged()) {
                RebuildItems(s);
                LayoutItems(s);
                UpdateStarBookmarked(s);
            }
        }
    }
    if (flags & kBarStar) SetTimer(s->hwnd, kStarTimerId, 250, nullptr);  // debounced
    InvalidateRect(s->hwnd, nullptr, FALSE);
}

// Icon-only entries have no visible name: a tooltip shows it (and the address) when the pointer rests on one.
// The tooltip of an icon-only entry (name, and the address below it) is shown by hand after a short delay: this does
// not depend on the tooltip control seeing every mouse message.
static void HideBarTip(BarState* s) {
    if (!s || !s->hwnd) return;
    KillTimer(s->hwnd, kTipTimerId);
    if (s->tip) {
        TTTOOLINFOW ti{};
        ti.cbSize = sizeof(ti);
        ti.hwnd = s->hwnd;
        ti.uId = 1;
        SendMessageW(s->tip, TTM_TRACKACTIVATE, FALSE, reinterpret_cast<LPARAM>(&ti));
    }
    s->tipIdx = -1;
}

static bool TipWanted(const BarState* s, int idx) {
    if (idx < 1 || static_cast<size_t>(idx) > s->items.size() || tl_drag.active || tl_mgr) return false;
    const BarItem& it = s->items[static_cast<size_t>(idx) - 1];
    if (it.sep) return false;
    // names that are shown add nothing, except for the address of a link and a name that was shortened
    return it.noLabel || !it.folder || it.textWidth > Px(s, 180);
}

static void UpdateBarTip(BarState* s) {
    if (!s || !s->hwnd) return;
    HideBarTip(s);
    if (!TipWanted(s, s->hover)) return;
    s->tipIdx = s->hover;
    UINT delay = 400;
    if (s->tip) {
        LRESULT d = SendMessageW(s->tip, TTM_GETDELAYTIME, TTDT_INITIAL, 0);
        if (d > 0 && d < 3000) delay = static_cast<UINT>(d);
    }
    SetTimer(s->hwnd, kTipTimerId, delay, nullptr);
}

static void ShowBarTip(BarState* s) {
    if (!s || !s->hwnd) return;
    KillTimer(s->hwnd, kTipTimerId);
    int idx = s->tipIdx;
    if (idx != s->hover || !TipWanted(s, idx) || !IsWindowVisible(s->hwnd)) return;
    const BarItem& it = s->items[static_cast<size_t>(idx) - 1];
    if (!s->tip) {
        INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_WIN95_CLASSES};
        InitCommonControlsEx(&icc);
        s->tip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 0, 0, 0, 0,
                                 s->hwnd, nullptr, g_hInst, nullptr);
        if (!s->tip) {
            if (GetSettings().diagnostics) Wh_Log(L"Tooltip: the tooltip window could not be created (error %lu)", GetLastError());
            return;
        }
        SendMessageW(s->tip, TTM_SETMAXTIPWIDTH, 0, Px(s, 420));
        TTTOOLINFOW ti{};
        ti.cbSize = sizeof(ti);
        ti.uFlags = TTF_TRACK;
        ti.hwnd = s->hwnd;
        ti.uId = 1;
        ti.lpszText = const_cast<wchar_t*>(L" ");
        SendMessageW(s->tip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
    }
    // the system look of tooltips, light or dark like the bar (what Explorer itself uses)
    orgdlg::ThemeWindow(s->tip, s->dark ? L"DarkMode_Explorer" : L"Explorer");
    s->tipText = it.name;
    if (!it.folder && !it.target.empty() && it.target != it.name) s->tipText += L"\n" + it.target;
    TTTOOLINFOW ti{};
    ti.cbSize = sizeof(ti);
    ti.hwnd = s->hwnd;
    ti.uId = 1;
    ti.lpszText = s->tipText.data();
    SendMessageW(s->tip, TTM_UPDATETIPTEXTW, 0, reinterpret_cast<LPARAM>(&ti));
    POINT pt{it.rc.left, it.rc.bottom + Px(s, 2)};
    ClientToScreen(s->hwnd, &pt);
    SendMessageW(s->tip, TTM_TRACKPOSITION, 0, MAKELPARAM(pt.x, pt.y));
    SendMessageW(s->tip, TTM_TRACKACTIVATE, TRUE, reinterpret_cast<LPARAM>(&ti));
}

static LRESULT BarHandleMessage(HWND hwnd, BarState* s, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_msgBar && msg == g_msgBar) {
        if (wParam & kBarOpenMenu) {
            int hi = static_cast<int>(lParam);
            if (s && s->fc && s->hwnd && !tl_mgr) {
                if (hi == kHitOverflow) ShowOverflowMenu(s);
                else if (hi >= 1 && static_cast<size_t>(hi) <= s->items.size() && s->items[static_cast<size_t>(hi) - 1].folder)
                    ShowFolderMenu(s, static_cast<size_t>(hi) - 1);
            }
            return 0;
        }
        if (wParam & kBarOpenContext) {
            if (s && s->fc && s->hwnd && !tl_mgr) ShowBarContext(s, static_cast<int>(lParam), tl_ctxPt);
            return 0;
        }
        if (wParam & kBarNavDone) {
            std::unique_ptr<NavDone> nd(reinterpret_cast<NavDone*>(lParam));
            if (nd) {
                bool done = false, kept = false;
                if (s && s->fc && s->hwnd) {
                    bool folder = nd->pidl && (nd->attrs & SFGAO_FOLDER);
                    if (folder && nd->mode == 1) {
                        BeginNewTab(s, nd->pidl, nd->attrs, nd->target, nd->queued);  // takes the item list
                        kept = true;
                        done = true;
                    } else if (folder && nd->mode == 2) {
                        if (nd->queued) done = OpenFirstInNewWindow(s, nd->pidl);  // first folder: new window, the rest become its tabs
                        else done = OpenInNewWindow(s->fc->frame, nd->pidl);
                    } else {
                        done = CompleteNavigation(s->fc->frame, nd->pidl, nd->attrs);
                    }
                }
                if (GetSettings().diagnostics) Wh_Log(L"Navigate to %s: %s", nd->target.c_str(), done ? L"ok" : L"failed");
                if (nd->pidl && !kept) CoTaskMemFree(nd->pidl);
                if (nd->queued && s && !kept) {  // "open all": on to the next one
                    s->queueBusy = false;
                    PumpOpenQueue(s);
                }
                if (!done) MessageBeep(MB_ICONEXCLAMATION);
                else if (s && s->hwnd) PostMessageW(s->hwnd, g_msgBar, kBarStar, 0);
            }
            return 0;
        }
        if (wParam & kBarOpenList) {
            std::unique_ptr<std::vector<std::wstring>> list(reinterpret_cast<std::vector<std::wstring>*>(lParam));
            if (list && s && s->fc && s->hwnd) {
                s->openQueue = std::move(*list);
                s->queueMode = 1;
                PumpOpenQueue(s);
            }
            return 0;
        }
        if (wParam & kBarShortcut) {
            int cmd = static_cast<int>(lParam);
            if (!s || !s->fc || !s->hwnd) return 0;
            if (cmd == kScStar) {
                ToggleCurrentFolder(s);
            } else if (cmd == kScToggleBar) {
                Settings upd = GetSettings();
                upd.showBar = !upd.showBar;
                SaveSettings(upd);
                LoadSettings();
                ApplySettingsChange();
            } else if (cmd == kScManager) {
                ShowManagerDialog(s->fc->frame);
            } else if (cmd == kScSettings) {
                ShowSettingsDialog(s->fc->frame);
            } else if (cmd == kScUndo || cmd == kScRedo) {
                Action a;
                a.kind = cmd == kScUndo ? ActKind::Undo : ActKind::Redo;
                ExecuteAction(s, a);
            } else if (cmd > kScOpenNth && cmd <= kScOpenNth + 9 && GetSettings().showBar && IsWindowVisible(hwnd)) {
                int n = cmd - kScOpenNth;
                std::vector<int> real;  // separators do not count
                for (size_t k = 0; k < s->items.size(); ++k)
                    if (!s->items[k].sep) real.push_back(static_cast<int>(k) + 1);
                int idx = 0;
                if (!real.empty()) idx = n == 9 ? real.back() : (static_cast<size_t>(n) <= real.size() ? real[static_cast<size_t>(n) - 1] : 0);  // Alt+9 is the last bookmark, as in browsers
                if (idx >= 1 && static_cast<size_t>(idx) <= s->items.size()) {
                    const BarItem& it = s->items[static_cast<size_t>(idx) - 1];
                    if (!it.folder || it.rc.right > it.rc.left) ActivateItem(s, idx, 0);  // a folder that is in the » menu has no place to open from
                }
            }
            return 0;
        }
        if (wParam & kBarOpenSettings) {
            if (s && s->fc && s->hwnd) ShowSettingsDialog(s->fc->frame);
            return 0;
        }
        if (wParam & kBarRunDrop) {
            if (s && s->fc && s->hwnd) ExecuteDrop(s);
            return 0;
        }
        if (wParam & kBarCloseMenus) {
            MenuCloseAll();
            return 0;
        }
        if (wParam & kBarRunAction) {
            if (s && s->fc && s->hwnd && tl_hasPending) {
                Action a = std::move(tl_pendingAction);
                tl_hasPending = false;
                ExecuteAction(s, a);
            }
            return 0;
        }
        if (s && s->fc && s->hwnd) HandleBarFlags(s, wParam);
        return 0;
    }
    switch (msg) {
        case WM_CREATE:
            if (s && s->fc) {
                InitBar(s);
                InstallShortcutHook();
            }
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT cr{};
            GetClientRect(hwnd, &cr);
            if (s && hdc && cr.right > 0 && cr.bottom > 0) PaintBar(s, hdc, cr);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_SIZE:
            if (s) {
                LayoutItems(s);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_DPICHANGED_AFTERPARENT:
            if (s) {
                s->dpi = static_cast<int>(GetDpiForWindow(hwnd));
                if (s->dpi <= 0) s->dpi = 96;
                RebuildFonts(s);
                RebuildItems(s);
                LayoutItems(s);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_TIMER:
            if (wParam == kHandoffTimerId) {
                if (s) HandoffTick(s);
                else KillTimer(hwnd, kHandoffTimerId);
                return 0;
            }
            if (wParam == kNewTabTimerId) {
                if (s) NewTabTick(s);
                else KillTimer(hwnd, kNewTabTimerId);
                return 0;
            }
            if (wParam == kTipTimerId) {
                ShowBarTip(s);
                return 0;
            }
            if (wParam == kStarTimerId) {
                KillTimer(hwnd, kStarTimerId);
                if (s && s->fc && IsWindowVisible(hwnd)) RefreshStar(s, true);
                return 0;
            }
            if (wParam == kDragTimerId) {
                if (tl_drag.active && tl_drag.bar == hwnd) DragTick();
                else KillTimer(hwnd, kDragTimerId);
                return 0;
            }
            if (wParam == kExtTimerId) {  // something dragged in from outside left all of our windows
                if (!tl_extActive) {
                    KillTimer(hwnd, kExtTimerId);
                } else if (GetTickCount() - tl_extTick > 400) {
                    tl_extActive = false;
                    ClearDragVisuals();
                    KillTimer(hwnd, kExtTimerId);
                    MenuCloseAll();
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                return 0;
            }
            break;
        case WM_MOUSEMOVE: {
            if (!s) break;
            if (s->fc && tl_drag.active && tl_drag.bar == hwnd) {  // dragging a bookmark: the drop logic takes over
                POINT sp{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hwnd, &sp);
                DragUpdate(sp);
                return 0;
            }
            if (!tl_drag.active && BtnIdOfHit(s->pressed) >= 0 && (wParam & MK_LBUTTON)) {  // star / settings / "»" button
                int dx = GET_X_LPARAM(lParam) - s->downPt.x;
                if (s->btnMoving || (dx < 0 ? -dx : dx) >= std::max(GetSystemMetrics(SM_CXDRAG), Px(s, 4))) {
                    s->btnMoving = true;
                    s->btnPt = POINT{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                    HideBarTip(s);
                    InvalidateRect(hwnd, nullptr, FALSE);
                    return 0;
                }
            }
            if (s->fc && !tl_drag.active && s->pressed >= 1 && BtnIdOfHit(s->pressed) < 0 && (wParam & MK_LBUTTON)) {
                int dx = GET_X_LPARAM(lParam) - s->downPt.x, dy = GET_Y_LPARAM(lParam) - s->downPt.y;
                int thr = std::max(GetSystemMetrics(SM_CXDRAG), Px(s, 4));
                if (((dx < 0 ? -dx : dx) >= thr || (dy < 0 ? -dy : dy) >= thr) && BeginDragFromBar(s, s->pressed)) {
                    POINT sp{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                    ClientToScreen(hwnd, &sp);
                    DragUpdate(sp);
                    return 0;
                }
            }
            int idx = HitTest(s, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (idx != s->hover) {
                s->hover = idx;
                InvalidateRect(hwnd, nullptr, FALSE);
                UpdateWindow(hwnd);  // the highlight appears now, not after the work below
                UpdateBarTip(s);
            }
            if (!s->tracking) {
                TRACKMOUSEEVENT tme{};
                tme.cbSize = sizeof(tme);
                tme.dwFlags = TME_LEAVE;
                tme.hwndTrack = hwnd;
                if (TrackMouseEvent(&tme)) s->tracking = true;
                if (s->fc) {  // entering the bar: pick up other processes' saves and the current folder
                    HandleBarFlags(s, kBarSync);
                    RefreshStar(s, false);
                }
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (s) {
                HideBarTip(s);
                s->tracking = false;
                s->hover = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONDOWN:
            HideBarTip(s);
            if (s) {
                int idx = HitTest(s, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
                if (idx >= 0) {
                    s->pressed = idx;
                    s->downPt = POINT{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                    SetCapture(hwnd);
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
            }
            return 0;
        case WM_LBUTTONUP:
            if (s && tl_drag.active && tl_drag.bar == hwnd) {  // end of a bookmark drag
                POINT sp{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hwnd, &sp);
                DragUpdate(sp);
                if (tl_drag.active) DragEnd(true);
                return 0;
            }
            if (s && s->btnMoving) {  // end of a drag of a bar button: it goes to the area / place under the pointer
                int id = BtnIdOfHit(s->pressed);
                int px = GET_X_LPARAM(lParam);
                s->btnMoving = false;
                if (GetCapture() == hwnd) ReleaseCapture();
                s->pressed = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
                if (s->fc && id >= 0) BtnApplyDrop(s, id, px);
                return 0;
            }
            if (s) {
                int down = s->pressed;  // read before ReleaseCapture, which resets it via WM_CAPTURECHANGED
                int idx = HitTest(s, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
                if (GetCapture() == hwnd) ReleaseCapture();
                s->pressed = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
                if (down >= 0 && down == idx) {
                    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0, shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                    int mode = ctrl ? 1 : shift ? 2 : 0;  // new tab / new window
                    ActivateItem(s, idx, mode);
                }
            }
            return 0;
        case WM_MBUTTONDOWN:
            HideBarTip(s);
            if (s) s->midPressed = HitTest(s, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;
        case WM_MBUTTONUP:
            if (s && !tl_drag.active) {
                int down = s->midPressed;
                s->midPressed = -1;
                int idx = HitTest(s, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
                if (down >= 1 && down == idx && static_cast<size_t>(idx) <= s->items.size()) {
                    const BarItem& bi = s->items[static_cast<size_t>(idx) - 1];
                    if (bi.folder) {  // middle click on a bookmark folder: open everything in it in tabs
                        if (g_store) {
                            std::vector<core::Bookmark> tree = g_store->Snapshot();
                            size_t i = static_cast<size_t>(idx) - 1;
                            if (ItemMatchesTree(s, tree, i)) {
                                Action a;
                                a.kind = ActKind::OpenAll;
                                a.openMode = 1;
                                a.hasNode = true;
                                a.node = MakeRef(tree[i], std::vector<int>{static_cast<int>(i)});
                                ExecuteAction(s, a);
                            }
                        }
                    } else if (bi.folderLink) {
                        ActivateItem(s, idx, 1);  // middle click: new tab
                    }
                }
            }
            return 0;
        case WM_CAPTURECHANGED:
            if (tl_drag.active && tl_drag.bar == hwnd && !tl_mgr) DragCancel();  // menus opened by the drag take the capture on purpose
            if (s) {
                s->pressed = -1;
                s->btnMoving = false;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_SETCURSOR:
            if (tl_drag.active && tl_drag.bar == hwnd) {
                SetCursor(LoadCursorW(nullptr, (tl_drop.valid || tl_drag.openTab || tl_drag.copyOut) ? IDC_ARROW : IDC_NO));
                return TRUE;
            }
            break;
        case WM_DESTROY:
            if (s && s->fc) RemoveShortcutHook();
            RevokeDropWindow(hwnd);
            if (tl_drag.active && tl_drag.bar == hwnd) DragCancel();
            break;
        case WM_CONTEXTMENU:  // never let it bubble up to Explorer's frame
            HideBarTip(s);
            if (s && s->fc && s->hwnd && !tl_mgr) {
                POINT pt{};
                GetCursorPos(&pt);
                POINT cp = pt;
                ScreenToClient(hwnd, &cp);
                ShowBarContext(s, HitTest(s, cp.x, cp.y), pt);  // star, settings and "»" give the menu of the empty part
            }
            return 0;
        case WM_NCDESTROY:
            if (tl_mgr && tl_mgr->bar == hwnd) MenuCloseAll();
            if (s) {
                s->hwnd = nullptr;
                s->fc = nullptr;
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
                s->deleteLater = true;  // freed by the BusyGuard of the outermost call
            }
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static LRESULT CALLBACK BarWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        auto* st = new BarState();
        st->fc = static_cast<FrameCtx*>(cs->lpCreateParams);
        st->hwnd = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
        return DefWindowProcW(hwnd, msg, wParam, lParam);  // the default handling must still see WM_NCCREATE
    }
    BarState* s = reinterpret_cast<BarState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    BusyGuard guard(s);
    tl_step = "";
    try {
        return BarHandleMessage(hwnd, s, msg, wParam, lParam);
    } catch (const std::exception& e) {
        ReportFailure(L"BarWndProc", e.what(), msg);
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    } catch (...) {
        ReportFailure(L"BarWndProc", "unknown exception", msg);
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

// ===== Layout: carve the bar's space out of the tab area and keep the bar over it =====
//
// Explorer sizes each ShellTabWindowClass window to fill the area under its XAML header. We intercept
// WM_WINDOWPOSCHANGING on those windows and move their top edge down by the bar's height; the bar then
// occupies exactly the strip that was freed, so nothing overlaps. "orig" always holds the rectangle
// Explorer asked for, so the shift can be removed again (bar hidden, mod unloaded, circuit breaker).

static bool GetBarGeometry(HWND frame, RECT& out) {
    int overlap = OverlapPx(static_cast<int>(GetDpiForWindow(frame)));
    std::lock_guard<std::mutex> lock(g_regMutex);
    for (auto& e : g_tabCtx) {
        const TabCtx* t = e.second;
        if (!t->fc || t->fc->frame != frame || !IsTabVisible(e.first)) continue;
        if (t->applied <= 0 || !t->haveOrig) continue;
        out = RECT{t->orig.left, std::max<LONG>(0, t->orig.top - overlap), t->orig.right, t->orig.top + t->applied};
        return true;
    }
    return false;
}

static void UpdateBar(FrameCtx* fc) {
    HWND bar = fc->bar;
    if (!bar || !IsWindow(bar)) return;
    RECT r{};
    bool show = !g_shuttingDown && GetBarGeometry(fc->frame, r);
    UINT flags = SWP_NOACTIVATE;
    if (GetWindowThreadProcessId(bar, nullptr) != GetCurrentThreadId()) flags |= SWP_ASYNCWINDOWPOS;
    // The bar overlaps the header's transparent strip, so it must sit above the header's window.
    UINT zflag = (GetTopWindow(fc->frame) == bar) ? SWP_NOZORDER : 0;
    if (show)
        SetWindowPos(bar, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top,
                     flags | zflag | SWP_SHOWWINDOW);
    else
        SetWindowPos(bar, nullptr, 0, 0, 0, 0, flags | SWP_NOZORDER | SWP_HIDEWINDOW | SWP_NOMOVE | SWP_NOSIZE);
}

static void ApplyTabShift(TabCtx* t, WINDOWPOS* pos) {
    if (!t->fc) return;
    HWND frame = t->fc->frame;
    RECT cur{};
    if (!GetTabRectInFrame(t, cur)) return;

    int applied;
    {
        std::lock_guard<std::mutex> lock(g_regMutex);
        applied = t->applied;
    }
    // Reconstruct the rectangle Explorer wants (unshifted), whichever parts of it this call carries.
    int oL = (pos->flags & SWP_NOMOVE) ? cur.left : pos->x;
    int oT = (pos->flags & SWP_NOMOVE) ? cur.top - applied : pos->y;
    int oW = (pos->flags & SWP_NOSIZE) ? cur.right - cur.left : pos->cx;
    int oH = (pos->flags & SWP_NOSIZE) ? cur.bottom - cur.top + applied : pos->cy;
    if (oW <= 0 || oH <= 0) return;  // minimized or not laid out yet: leave it alone

    if (!t->selfApply && t->requestsLogged < 6 && GetSettings().diagnostics) {
        ++t->requestsLogged;
        Wh_Log(L"Tab %p: Explorer asked for flags=0x%X pos=(%d,%d) size=%dx%d (current top %ld, shift %d)",
               static_cast<void*>(t->tab), pos->flags, pos->x, pos->y, pos->cx, pos->cy, cur.top, applied);
    }

    int h = DesiredBarHeightPx(frame);
    if (h > 0 && oH < h + MulDiv(160, static_cast<int>(GetDpiForWindow(frame)), 96)) h = 0;  // implausibly small

    {
        std::lock_guard<std::mutex> lock(g_regMutex);
        t->orig = RECT{oL, oT, oL + oW, oT + oH};
        t->haveOrig = true;
        t->applied = h;
    }
    bool needs = (h != applied) || !(pos->flags & SWP_NOMOVE) || !(pos->flags & SWP_NOSIZE);
    if (needs) {
        pos->flags &= ~static_cast<UINT>(SWP_NOMOVE | SWP_NOSIZE);
        pos->x = oL;
        pos->y = oT + h;
        pos->cx = oW;
        pos->cy = oH - h;
        if (!t->layoutLogged && h > 0 && GetSettings().diagnostics) {
            t->layoutLogged = true;
            Wh_Log(L"Tab %p: bar strip %d px at (%d,%d) width %d; tab now starts at y=%d (dpi %u)",
                   static_cast<void*>(t->tab), h, oL, oT, oW, oT + h, GetDpiForWindow(frame));
        }
    }
}

// Re-applies the layout from the rectangle Explorer last asked for (settings change, unload, circuit breaker).
static void RelayoutTab(TabCtx* t) {
    if (!t->fc) return;
    RECT cur{};
    if (!GetTabRectInFrame(t, cur)) return;
    int applied;
    {
        std::lock_guard<std::mutex> lock(g_regMutex);
        applied = t->applied;
    }
    int w = cur.right - cur.left, h = cur.bottom - cur.top + applied;
    if (w <= 0 || h <= 0) return;
    t->selfApply = true;
    SetWindowPos(t->tab, nullptr, cur.left, cur.top - applied, w, h,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    t->selfApply = false;
}

static LRESULT CALLBACK TabSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR ref) {
    TabCtx* t = reinterpret_cast<TabCtx*>(ref);
    if (g_msgRelayout && msg == g_msgRelayout) {
        try {
            RelayoutTab(t);
        } catch (...) {
            ReportFailure(L"RelayoutTab");
        }
        return 0;
    }
    switch (msg) {
        case WM_WINDOWPOSCHANGING:
            // Always runs, even when the bar is off or the breaker tripped: with a desired height of 0 it
            // is what removes the shift again.
            if (lParam) {
                try {
                    ApplyTabShift(t, reinterpret_cast<WINDOWPOS*>(lParam));
                } catch (...) {
                    ReportFailure(L"ApplyTabShift");
                }
            }
            break;
        case WM_WINDOWPOSCHANGED: {
            LRESULT r = DefSubclassProc(hWnd, msg, wParam, lParam);
            const WINDOWPOS* pos = reinterpret_cast<const WINDOWPOS*>(lParam);
            FrameCtx* fc = t->fc;
            if (fc) {
                try {
                    if (pos && (pos->flags & (SWP_SHOWWINDOW | SWP_HIDEWINDOW)) && GetSettings().diagnostics) {
                        static std::atomic<int> visLogs{0};
                        if (visLogs++ < 40)
                            Wh_Log(L"Tab %p %s (flags=0x%X, top child of frame: %s)", static_cast<void*>(hWnd),
                                   (pos->flags & SWP_SHOWWINDOW) ? L"shown" : L"hidden", pos->flags,
                                   GetTopWindow(fc->frame) == hWnd ? L"this tab" : L"another window");
                    }
                    UpdateBar(fc);
                    if (pos && (pos->flags & (SWP_SHOWWINDOW | SWP_HIDEWINDOW)) && fc->bar && IsWindow(fc->bar))
                        PostMessageW(fc->bar, g_msgBar, kBarStar, 0);  // another tab became current
                } catch (...) {
                    ReportFailure(L"UpdateBar");
                }
            }
            return r;
        }
        case WM_NCDESTROY: {
            FrameCtx* fc = t->fc;
            {
                std::lock_guard<std::mutex> lock(g_regMutex);
                g_tabCtx.erase(hWnd);
            }
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, TabSubclassProc);
            delete t;
            LRESULT r = DefSubclassProc(hWnd, msg, wParam, lParam);
            if (fc) UpdateBar(fc);
            return r;
        }
    }
    return DefSubclassProc(hWnd, msg, wParam, lParam);
}

// ===== Frames and tabs: registration, attach, unload =====

static void RegisterTab(HWND tab, FrameCtx* fc) {
    if (g_shuttingDown || g_disabled || !g_msgRelayout) return;
    auto* t = new TabCtx();
    t->tab = tab;
    t->fc = fc;
    {
        std::lock_guard<std::mutex> lock(g_regMutex);
        if (g_tabCtx.count(tab)) {
            delete t;
            return;
        }
        g_tabCtx[tab] = t;
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(tab, TabSubclassProc, reinterpret_cast<DWORD_PTR>(t))) {
        {
            std::lock_guard<std::mutex> lock(g_regMutex);
            g_tabCtx.erase(tab);
        }
        delete t;
        ReportFailure(L"SetWindowSubclass(tab)");
        return;
    }
    PostMessageW(tab, g_msgRelayout, 0, 0);
}

// Runs on the frame's UI thread (posted by RegisterFrame): creates the bar and adopts the existing tabs.
static void AttachFrame(FrameCtx* fc) {
    if (g_shuttingDown || g_disabled) return;
    if (!fc->bar) {
        fc->bar = CreateWindowExW(0, kBarClass, L"", WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 0, 0, fc->frame, nullptr,
                                  g_hInst, fc);
        if (!fc->bar) {
            ReportFailure(L"CreateWindow(bar)");
            return;
        }
    }
    for (HWND c = GetWindow(fc->frame, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT))
        if (IsWindowClass(c, kTabClass)) RegisterTab(c, fc);
    if (GetSettings().diagnostics) {
        Wh_Log(L"Attached to frame %p", static_cast<void*>(fc->frame));
        SetTimer(fc->frame, kProbeTimerId, 1500, nullptr);  // dump the layout once it has settled
    }
}

static void RegisterFrame(HWND frame) {
    if (g_shuttingDown || g_disabled || !g_msgAttach) return;
    auto* fc = new FrameCtx();
    fc->frame = frame;
    {
        std::lock_guard<std::mutex> lock(g_regMutex);
        if (g_installedFrames.count(frame)) {
            delete fc;
            return;
        }
        g_installedFrames.insert(frame);
        g_frameCtx[frame] = fc;
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(frame, FrameSubclassProc, reinterpret_cast<DWORD_PTR>(fc))) {
        {
            std::lock_guard<std::mutex> lock(g_regMutex);
            g_installedFrames.erase(frame);
            g_frameCtx.erase(frame);
        }
        delete fc;
        ReportFailure(L"SetWindowSubclass(frame)");
        return;
    }
    PostMessageW(frame, g_msgAttach, 0, 0);
}

// Runs on the frame's UI thread (sent by Wh_ModBeforeUninit): puts every tab back and removes everything.
static void UnloadFrame(FrameCtx* fc) {
    std::vector<TabCtx*> tabs;
    {
        std::lock_guard<std::mutex> lock(g_regMutex);
        for (auto it = g_tabCtx.begin(); it != g_tabCtx.end();) {
            if (it->second->fc == fc) {
                tabs.push_back(it->second);
                it = g_tabCtx.erase(it);
            } else {
                ++it;
            }
        }
    }
    for (TabCtx* t : tabs) RelayoutTab(t);  // g_shuttingDown makes the desired bar height 0
    for (TabCtx* t : tabs) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(t->tab, TabSubclassProc);
        delete t;
    }
    if (tl_drag.active) DragCancel();
    if (fc->bar) {
        DestroyWindow(fc->bar);
        fc->bar = nullptr;
    }
    // This runs on the frame's own thread: free the heap data kept in its thread_local variables, which would otherwise
    // live (and be destroyed with code that is gone) until the thread ends.
    tl_drag = DragState{};
    tl_drop = DropDest{};
    tl_pendingDrop = PendingDrop{};
    tl_hasPendingDrop = false;
    tl_pendingAction = Action{};
    tl_hasPending = false;
    tl_lastTarget = std::wstring();
    HWND frame = fc->frame;
    {
        std::lock_guard<std::mutex> lock(g_regMutex);
        g_frameCtx.erase(frame);
        g_installedFrames.erase(frame);
    }
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(frame, FrameSubclassProc);
    delete fc;
}

static void PostToBar(FrameCtx* fc, WPARAM flags) {
    if (fc->bar && IsWindow(fc->bar)) PostMessageW(fc->bar, g_msgBar, flags, 0);
}

static LRESULT CALLBACK FrameSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR ref) {
    FrameCtx* fc = reinterpret_cast<FrameCtx*>(ref);
    if (g_msgAttach && msg == g_msgAttach) {
        try {
            AttachFrame(fc);
        } catch (...) {
            ReportFailure(L"AttachFrame");
        }
        return 0;
    }
    if (g_msgUnload && msg == g_msgUnload) {
        UnloadFrame(fc);  // deletes fc and removes this subclass: nothing may touch them afterwards
        return 0;
    }
    switch (msg) {
        case WM_TIMER:
            if (wParam == kProbeTimerId) {
                KillTimer(hWnd, kProbeTimerId);
                if (!g_shuttingDown && !g_disabled && GetSettings().diagnostics) {
                    try {
                        ProbeFrame(hWnd, true);
                    } catch (...) {
                        ReportFailure(L"ProbeFrame");
                    }
                }
                return 0;
            }
            break;
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
            PostToBar(fc, kBarTheme);
            break;
        case WM_ACTIVATE: {
            if (LOWORD(wParam) != WA_INACTIVE) PostToBar(fc, kBarSync | kBarStar);
            break;
        }
        case WM_SETTEXT: {  // the window title changes when the folder changes
            LRESULT r = DefSubclassProc(hWnd, msg, wParam, lParam);
            PostToBar(fc, kBarStar);
            return r;
        }
        case WM_DPICHANGED: {
            LRESULT r = DefSubclassProc(hWnd, msg, wParam, lParam);
            {
                std::lock_guard<std::mutex> lock(g_regMutex);
                for (auto& e : g_tabCtx)
                    if (e.second->fc == fc) PostMessageW(e.first, g_msgRelayout, 0, 0);
            }
            return r;
        }
        case WM_NCDESTROY: {
            {
                std::lock_guard<std::mutex> lock(g_regMutex);
                g_frameCtx.erase(hWnd);
                g_installedFrames.erase(hWnd);
                for (auto& e : g_tabCtx)
                    if (e.second->fc == fc) e.second->fc = nullptr;  // tabs must never touch a freed frame context
            }
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, FrameSubclassProc);
            delete fc;
            return DefSubclassProc(hWnd, msg, wParam, lParam);
        }
    }
    return DefSubclassProc(hWnd, msg, wParam, lParam);
}

// ===== Window creation hook: new frames and new tabs =====

using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original;

static HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle,
                                        int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
                                        HINSTANCE hInstance, LPVOID lpParam) {
    HWND hwnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (hwnd && lpClassName && !IS_INTRESOURCE(lpClassName) && g_supported && !g_shuttingDown && !g_disabled) {
        try {
            if (!hWndParent) {
                if (wcscmp(lpClassName, kFrameClass) == 0) RegisterFrame(hwnd);
            } else if (wcscmp(lpClassName, kTabClass) == 0) {
                FrameCtx* fc = nullptr;
                {
                    std::lock_guard<std::mutex> lock(g_regMutex);
                    auto it = g_frameCtx.find(hWndParent);
                    if (it != g_frameCtx.end()) fc = it->second;
                }
                // If the frame is not registered yet, AttachFrame adopts this tab when it runs.
                if (fc) RegisterTab(hwnd, fc);
            }
        } catch (...) {
            ReportFailure(L"CreateWindowExW hook");
        }
    }
    return hwnd;
}

static BOOL CALLBACK EnumExistingFramesProc(HWND hwnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() && IsWindowClass(hwnd, kFrameClass)) {
        try {
            RegisterFrame(hwnd);
        } catch (...) {
            ReportFailure(L"RegisterFrame(existing)");
        }
    }
    return TRUE;
}

// ===== Self-tests (only when Diagnostics is on) =====

struct Tally {
    int pass = 0, fail = 0;
    void Check(bool ok, PCWSTR what) {
        (ok ? pass : fail)++;
        Wh_Log(L"[%s] %s", ok ? L"PASS" : L"FAIL", what);
    }
};

static std::vector<core::Bookmark> MakeSampleTree() {
    std::vector<core::Bookmark> t;
    core::Bookmark dl;
    dl.name = L"Downloads";
    dl.target = L"shell:Downloads";
    t.push_back(dl);
    core::Bookmark folder;
    folder.isFolder = true;
    folder.name = L"Dev \U0001F4C1";  // non-BMP character: exercises surrogate pairs
    core::Bookmark site;
    site.name = L"Example";
    site.target = L"https://example.com";
    folder.children.push_back(site);
    core::Bookmark sub;
    sub.isFolder = true;
    sub.name = L"Empty subfolder";
    folder.children.push_back(sub);
    t.push_back(folder);
    return t;
}

static void RunLinkTests(Tally& t) {
    struct Case {
        PCWSTR input;
        bool expectOk;
    };
    static const Case cases[] = {
        {L"%windir%\\System32", true},
        {L"shell:Downloads", true},
        {L"::{20D04FE0-3AEA-1069-A2D8-08002B30309D}", true},
        {L"https://example.com", true},
        {L"ftp://ftp.example.com", true},
        {L"ms-settings:display", true},
        {L"mailto:test@example.com", true},
        {L"ms-appx:///Assets/logo.png", false},
        {L"ms-appdata:///local/data.json", false},
        {L"ms-resource:AppName", false},
        {L"ms-resources:AppName", false},
        {L"javascript:alert(1)", false},
        {L"relative\\folder", false},
        {L"nosuchscheme-xyz:foo", false},
        {L"C:\\this\\folder\\does\\not\\exist", false},
    };
    for (const Case& c : cases) {
        LinkCheck r = ValidateLink(c.input);
        bool pass = (r.ok == c.expectOk);
        (pass ? t.pass : t.fail)++;
        Wh_Log(L"[%s] link %s => %s%s", pass ? L"PASS" : L"FAIL", c.input, r.ok ? L"accepted" : L"rejected: ",
               r.ok ? L"" : r.reason);
    }
}

static void RunSelfTests() {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    Tally t;

    // 1. Data format
    std::vector<core::Bookmark> tree = MakeSampleTree();
    std::vector<uint8_t> blob;
    std::vector<core::Bookmark> back;
    uint32_t seq = 0;
    t.Check(core::Serialize(tree, 7, blob), L"serialize sample tree");
    t.Check(core::Deserialize(blob.data(), blob.size(), back, seq) && seq == 7 && core::TreesEqual(tree, back),
            L"round trip keeps the tree identical");
    if (!blob.empty()) {
        std::vector<uint8_t> bad = blob;
        bad.back() ^= 0xFF;
        t.Check(!core::Deserialize(bad.data(), bad.size(), back, seq), L"corrupted data is rejected");
        t.Check(!core::Deserialize(blob.data(), blob.size() - 1, back, seq), L"truncated data is rejected");
    }

    // 2. Windhawk storage (separate test keys; cleaned up at the end)
    DeleteSlots(kSelfTestKeys);
    t.Check(!LoadBestSlot(kSelfTestKeys).found, L"empty storage reports no data");
    uint32_t s1 = 0, s2 = 0;
    t.Check(SaveToSlots(kSelfTestKeys, tree, &s1) && s1 == 1, L"first save uses sequence 1");
    std::vector<core::Bookmark> second = tree;
    core::Bookmark extra;
    extra.name = L"Extra";
    extra.target = L"https://example.org";
    second.push_back(extra);
    t.Check(SaveToSlots(kSelfTestKeys, second, &s2) && s2 == 2, L"second save uses sequence 2");
    LoadResult latest = LoadBestSlot(kSelfTestKeys);
    t.Check(latest.found && latest.seq == 2 && core::TreesEqual(latest.data, second), L"newest slot wins");
    if (latest.found) {
        // Simulate a half-written newest slot: same length, garbage content.
        std::vector<uint8_t> stored;
        ReadBlob(kSelfTestKeys.blob[latest.slot], core::kMaxBlobBytes, stored);
        std::vector<uint8_t> garbage(stored.empty() ? 64 : stored.size(), 0xAB);
        WriteBlob(kSelfTestKeys.blob[latest.slot], garbage.data(), garbage.size());
        LoadResult fallback = LoadBestSlot(kSelfTestKeys);
        t.Check(fallback.found && fallback.seq == 1 && core::TreesEqual(fallback.data, tree),
                L"corrupt newest slot falls back to the previous one");
    }
    DeleteSlots(kSelfTestKeys);

    // 3. Link validation (anything unexpected here is useful information about this Windows build)
    RunLinkTests(t);

    // 3b. Editing the tree by path
    {
        std::vector<core::Bookmark> tr = MakeSampleTree();  // [0] link, [1] folder { link, empty folder }
        NodeRef dl = MakeRef(tr[0], std::vector<int>{0});
        t.Check(MoveNode(tr, dl, std::vector<int>{1, 1}) && tr.size() == 1 && tr[0].children[1].children.size() == 1 &&
                    tr[0].children[1].children[0].name == L"Downloads",
                L"move a bookmark into a nested folder");
        NodeRef folder = MakeRef(tr[0], std::vector<int>{0});
        t.Check(!MoveNode(tr, folder, std::vector<int>{0, 1}), L"a folder cannot move into itself");
        NodeRef stale = MakeRef(tr[0].children[0], std::vector<int>{0, 0});
        stale.name = L"changed elsewhere";
        t.Check(!DeleteNode(tr, stale) && tr[0].children.size() == 2, L"an edit of a changed node is refused");
        NodeRef ex = MakeRef(tr[0].children[0], std::vector<int>{0, 0});
        t.Check(RenameNode(tr, ex, L"Renamed") && tr[0].children[0].name == L"Renamed", L"rename a bookmark");
        NodeRef ex2 = MakeRef(tr[0].children[0], std::vector<int>{0, 0});
        t.Check(DeleteNode(tr, ex2) && tr[0].children.size() == 1, L"delete a bookmark");
        t.Check(AddFolder(tr, nullptr, L"Top") && tr.size() == 2 && tr[1].isFolder, L"create a folder at the top level");
        NodeRef f0 = MakeRef(tr[0], std::vector<int>{0});
        t.Check(MoveNode(tr, f0, std::vector<int>{1}) && tr.size() == 1 && tr[0].name == L"Top" &&
                    tr[0].children.size() == 1,
                L"move a folder; the destination path shifts after the removal");
    }

    // 4. Environment
    Settings s = GetSettings();
    Wh_Log(L"Environment: build=%lu supported=%d darkTheme=%d showBar=%d barHeight=%d", GetOsBuildNumber(),
           g_supported.load() ? 1 : 0, ResolveDarkTheme(s.theme) ? 1 : 0, s.showBar ? 1 : 0, s.barHeight);
    Wh_Log(L"Self-test finished: %d passed, %d failed", t.pass, t.fail);

    if (SUCCEEDED(hrCo)) CoUninitialize();
}

// ===== Windhawk entry points =====

static bool g_classRegistered = false;

BOOL Wh_ModInit() {
    try {
        Wh_Log(L"Init (1.0.0)");
        LoadSettings();
        DWORD build = GetOsBuildNumber();
        g_supported = build >= kMinSupportedBuild;
        Wh_Log(L"Windows build %lu: %s", build,
               g_supported ? L"supported" : L"NOT supported (needs 22621 or newer); the mod stays inactive");

        g_store = std::make_unique<BookmarkStore>(kBookmarkKeys);
        g_store->Load();
        if (!g_supported) return TRUE;

        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&Wh_ModInit), &g_hInst);
        if (!g_hInst) {
            Wh_Log(L"Could not resolve the module handle");
            return FALSE;
        }
        g_msgRelayout = RegisterWindowMessageW(L"WHBM_Relayout");
        g_msgUnload = RegisterWindowMessageW(L"WHBM_Unload");
        g_msgForceClose = RegisterWindowMessageW(L"WHBM_ForceClose");
        g_msgBar = RegisterWindowMessageW(L"WHBM_Bar");
        g_msgAttach = RegisterWindowMessageW(L"WHBM_Attach");
        if (!g_msgRelayout || !g_msgUnload || !g_msgForceClose || !g_msgBar || !g_msgAttach) {
            Wh_Log(L"RegisterWindowMessage failed");
            return FALSE;
        }

        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = BarWndProc;
        wc.hInstance = g_hInst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kBarClass;
        if (RegisterClassExW(&wc)) {
            g_classRegistered = true;
        } else {  // also when the class still exists: it would belong to an old image that is still in memory
            Wh_Log(L"RegisterClassEx failed (%lu)", GetLastError());
            return FALSE;
        }

        {
            WNDCLASSEXW mc{};
            mc.cbSize = sizeof(mc);
            mc.style = CS_DROPSHADOW;
            mc.lpfnWndProc = MenuWndProc;
            mc.hInstance = g_hInst;
            mc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
            mc.lpszClassName = kMenuClass;
            if (RegisterClassExW(&mc)) {
                g_menuClassRegistered = true;
            } else {
                Wh_Log(L"RegisterClassEx (menu) failed (%lu)", GetLastError());
                if (g_classRegistered) UnregisterClassW(kBarClass, g_hInst);
                if (g_ghostClassRegistered) UnregisterClassW(kGhostClass, g_hInst);
                return FALSE;
            }
        }

        {
            WNDCLASSEXW gc{};
            gc.cbSize = sizeof(gc);
            gc.lpfnWndProc = DefWindowProcW;
            gc.hInstance = g_hInst;
            gc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
            gc.lpszClassName = kGhostClass;
            if (RegisterClassExW(&gc)) g_ghostClassRegistered = true;  // optional: without it the drag just has no preview
        }

        if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original)) {
            Wh_Log(L"Failed to hook CreateWindowExW");
            if (g_classRegistered) UnregisterClassW(kBarClass, g_hInst);
            if (g_menuClassRegistered) UnregisterClassW(kMenuClass, g_hInst);
            if (g_ghostClassRegistered) UnregisterClassW(kGhostClass, g_hInst);
            return FALSE;
        }
        return TRUE;
    } catch (...) {
        Wh_Log(L"Exception during init; the mod will not load");
        return FALSE;
    }
}

void Wh_ModAfterInit() {
    if (GetSettings().diagnostics) {
        try {
            RunSelfTests();
        } catch (...) {
            Wh_Log(L"Self-test threw an exception");
        }
    }
    if (g_supported) EnumWindows(EnumExistingFramesProc, 0);
}

// Closes every modal window the mod has open (settings, manager, prompts, message boxes, file and icon pickers), on the
// thread that owns it, and waits until their loops have ended. Called before the frames are unloaded: see ModalScope.
struct ModalScan {
    std::vector<HWND> found;
};

static BOOL CALLBACK ModalEnumProc(HWND w, LPARAM lp) {
    if (!IsWindowVisible(w) || !IsWindowEnabled(w)) return TRUE;  // a disabled window is the owner of a modal one that is above it
    wchar_t cls[32] = {};
    if (!GetClassNameW(w, cls, ARRAYSIZE(cls))) return TRUE;
    if (wcscmp(cls, L"#32770") == 0) reinterpret_cast<ModalScan*>(lp)->found.push_back(w);
    return TRUE;
}

// Keeps asking until no modal dialog of the mod is left (they all end when asked: each kind of window the mod opens is closed
// by one of the requests below). Returning earlier would let a modal loop return into unloaded code.
static void CloseOpenModals() {
    for (int round = 0;; ++round) {
        std::vector<DWORD> tids;
        {
            std::lock_guard<std::mutex> lock(g_modalMutex);
            for (auto& e : g_modalDepth)
                if (e.second > 0) tids.push_back(e.first);
        }
        if (tids.empty()) return;
        for (DWORD tid : tids) {
            ModalScan scan;
            EnumThreadWindows(tid, ModalEnumProc, reinterpret_cast<LPARAM>(&scan));
            for (HWND w : scan.found) {
                DWORD_PTR r = 0;
                SendMessageTimeoutW(w, WM_CANCELMODE, 0, 0, SMTO_ABORTIFHUNG, 300, &r);  // an open drop-down menu of the dialog
                if (reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(w, GWLP_HINSTANCE)) == g_hInst) {
                    PostMessageW(w, g_msgForceClose, 0, 0);  // the mod's own dialogs
                } else {  // message box, task dialog, file or icon picker: answer with a button that refuses (each round tries another)
                    // Only answers that refuse: never IDOK / IDYES, which could accept (save, export, delete...) what is asked
                    static const WPARAM ids[] = {IDCANCEL, IDNO};
                    PostMessageW(w, WM_COMMAND, ids[round % 2], 0);
                    PostMessageW(w, 0x0466 /* TDM_CLICK_BUTTON */, IDCANCEL, 0);
                    if (round >= 3) PostMessageW(w, WM_CLOSE, 0, 0);
                }
            }
        }
        if (round == 100) Wh_Log(L"Still waiting for a dialog of the mod to close");
        Sleep(50);
    }
}

void Wh_ModBeforeUninit() {
    g_shuttingDown = true;
    CloseOpenModals();
    std::vector<HWND> frames;
    {
        std::lock_guard<std::mutex> lock(g_regMutex);
        for (auto& e : g_frameCtx) frames.push_back(e.first);
    }
    // Each frame undoes its own changes on its own UI thread (never while holding our lock). The wait has no time limit on
    // purpose: the frame's subclasses, windows and hooks point into this image, so unloading before it answered would crash it.
    for (HWND f : frames)
        if (IsWindow(f)) SendMessageW(f, g_msgUnload, 0, 0);
}

void Wh_ModUninit() {
    WaitForWorkers();
    if (g_ghostClassRegistered) UnregisterClassW(kGhostClass, g_hInst);
    if (g_menuClassRegistered) UnregisterClassW(kMenuClass, g_hInst);
    if (g_classRegistered) UnregisterClassW(kBarClass, g_hInst);
    FreeSharedIcons();
    g_store.reset();
    CloseSaveMutex();
}
