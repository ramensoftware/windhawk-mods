// ==WindhawkMod==
// @id              search-web-redirect
// @name            Search Web Redirect
// @description     Opens web searches, typed links and search results from Windows Search in your default browser with your default search engine instead of Bing in Edge.
// @version         1.0.0
// @author          achyroxenos
// @github          https://github.com/achyroxenos
// @license         MIT
// @include         SearchHost.exe
// @include         ShellHost.exe
// @include         BingWebSearch.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lshlwapi
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# Search Web Redirect

Windows Search sends web results, web searches and typed links to Microsoft
Edge with Bing, even when another browser is your default.

This mod opens those links in your default browser instead. Web searches use
the search engine of that browser when the mod can read it. If you type a link
in the Search box, the link opens directly instead of being searched for.

## What gets redirected

When Windows Search starts Microsoft Edge, the mod opens the same link in your
default browser instead:

- **Web searches:** the text goes to the search engine of your default
  browser, not to Bing.
- **Typed links:** if you type a link such as `example.com`, `wikipedia.org`
  or `https://example.com` in the Search box, the link opens directly.
- **Other Edge links:** links that Search opens in Edge, such as web
  suggestion rows, rich answer cards and the "Open in browser" button, open
  in your default browser too.

Words and phrases that are not links still search the web as usual.

## Supported browsers

The mod reads the default browser from your PC. It also reads the search
engine from the settings of the default browser:

- Chromium-based browsers: Chrome, Helium, Edge, Brave, Vivaldi, Opera and
  similar browsers. Web searches use the browser's own default search engine.
- Firefox: the mod reads the search engine from your default Firefox profile
  (`search.json.mozlz4`). Web searches use the browser's own default search
  engine.

For other browsers, or when the search engine cannot be read, the fallback
search engine from the settings is used. If Microsoft Edge is your default
browser, web searches stay in Edge with its search engine (usually Bing), and
typed links open in Edge.

## Settings

- **Fallback search engine:** the engine used when the search engine of the
  default browser cannot be read.
- **Custom search URL:** a URL template for the Custom fallback engine. Put
  `{q}` where the text to search goes.

## Limitations

- The results, rich cards and previews shown inside the Search window still
  come from Bing. The mod changes where links open, not what Search shows.
- The mod loads into `SearchHost.exe`, `ShellHost.exe` and `BingWebSearch.exe`,
  the processes that run Windows Search. It only catches links that these
  processes start Microsoft Edge with. A link that Windows opens in your
  default browser directly is not changed.
- Tested on Windows 11 26H2 only.

## Similar mods

The [Start Search Bing Redirector](https://windhawk.net/mods/start-search-bing-redirector)
mod handles the older `microsoft-edge:` link hand-off and does not catch the
direct Edge start of Windows 11 26H2. This mod also handles that direct Edge
start, uses the search engine of the default browser, opens all Edge links
and opens typed links directly. It is based on "Start Search Bing Redirector"
by takattowo (MIT).

The mod reads the default browser and the search engine from the settings on
your PC. It does not send data anywhere.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- fallback:
    - engine: google
      $name: Fallback search engine
      $description: Used when the search engine of the default browser cannot be read.
      $options:
        - google: Google
        - duckduckgo: DuckDuckGo
        - kagi: Kagi
        - brave: Brave Search
        - ecosia: Ecosia
        - yahoo: Yahoo
        - startpage: Startpage
        - custom: Custom (use the custom search URL below)
    - customTemplate: "https://www.google.com/search?q={q}"
      $name: Custom search URL
      $description: "Used only when the fallback search engine is Custom. Put {q} where the text to search goes."
*/
// ==/WindhawkModSettings==
// clang-format on

#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <shellapi.h>
#include <shlwapi.h>
#include <windows.h>
#include <winstring.h>

#include <mutex>
#include <string>
#include <string_view>
#include <vector>

enum class Engine {
    Google,
    DuckDuckGo,
    Kagi,
    Brave,
    Ecosia,
    Yahoo,
    Startpage,
    Custom,
};

struct Settings {
    Engine engine = Engine::Google;
    std::wstring customTemplate = L"https://www.google.com/search?q={q}";
};

static Settings g_settings;
static std::mutex g_settingsMutex;
static thread_local bool g_inHook = false;

static std::wstring BaseName(const std::wstring& p) {
    size_t pos = p.find_last_of(L"\\/");
    return pos == std::wstring::npos ? p : p.substr(pos + 1);
}

static std::wstring DirName(const std::wstring& p) {
    size_t pos = p.find_last_of(L"\\/");
    return pos == std::wstring::npos ? std::wstring() : p.substr(0, pos);
}

static std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty())
        return {};
    int n =
        MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    if (n <= 0)
        return {};
    std::wstring out(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), out.data(), n);
    return out;
}

static std::string ReadTextFile(const std::wstring& path, size_t maxBytes) {
    HANDLE h =
        CreateFileW(path.c_str(), GENERIC_READ,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return {};
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(h, &size) || size.QuadPart <= 0) {
        CloseHandle(h);
        return {};
    }
    size_t toRead = (size_t)size.QuadPart;
    if (toRead > maxBytes)
        toRead = maxBytes;
    std::string out(toRead, '\0');
    size_t total = 0;
    while (total < toRead) {
        DWORD got = 0;
        if (!ReadFile(h, out.data() + total, (DWORD)(toRead - total), &got,
                      nullptr) ||
            got == 0) {
            break;
        }
        total += got;
    }
    out.resize(total);
    CloseHandle(h);
    return out;
}

static std::wstring RegGetStringValue(HKEY root,
                                      LPCWSTR subKey,
                                      LPCWSTR valueName) {
    DWORD type = 0, size = 0;
    if (RegGetValueW(root, subKey, valueName, RRF_RT_REG_SZ, &type, nullptr,
                     &size) != ERROR_SUCCESS ||
        size == 0) {
        return {};
    }
    std::wstring out(size / sizeof(wchar_t), L'\0');
    if (RegGetValueW(root, subKey, valueName, RRF_RT_REG_SZ, &type, out.data(),
                     &size) != ERROR_SUCCESS) {
        return {};
    }
    while (!out.empty() && out.back() == L'\0')
        out.pop_back();
    return out;
}

static std::wstring ExtractExePath(const std::wstring& command) {
    size_t i = 0;
    while (i < command.size() && command[i] == L' ')
        ++i;
    if (i >= command.size())
        return {};
    if (command[i] == L'"') {
        size_t end = command.find(L'"', i + 1);
        if (end == std::wstring::npos)
            end = command.size();
        return command.substr(i + 1, end - i - 1);
    }
    size_t end = command.find(L' ', i);
    if (end == std::wstring::npos)
        end = command.size();
    return command.substr(i, end - i);
}

static std::string JsonExtractString(const std::string& s, size_t quotePos) {
    std::string out;
    size_t i = quotePos + 1;
    while (i < s.size()) {
        char c = s[i++];
        if (c == '"')
            break;
        if (c == '\\' && i < s.size()) {
            char e = s[i++];
            switch (e) {
                case '"':
                    out.push_back('"');
                    break;
                case '\\':
                    out.push_back('\\');
                    break;
                case '/':
                    out.push_back('/');
                    break;
                case 'b':
                    out.push_back('\b');
                    break;
                case 'f':
                    out.push_back('\f');
                    break;
                case 'n':
                    out.push_back('\n');
                    break;
                case 'r':
                    out.push_back('\r');
                    break;
                case 't':
                    out.push_back('\t');
                    break;
                case 'u': {
                    if (i + 4 <= s.size()) {
                        unsigned int cp = 0;
                        for (int k = 0; k < 4; ++k) {
                            char h = s[i + k];
                            cp <<= 4;
                            if (h >= '0' && h <= '9') {
                                cp |= (unsigned)(h - '0');
                            } else if (h >= 'a' && h <= 'f') {
                                cp |= (unsigned)(h - 'a' + 10);
                            } else if (h >= 'A' && h <= 'F') {
                                cp |= (unsigned)(h - 'A' + 10);
                            }
                        }
                        i += 4;
                        if (cp < 0x80) {
                            out.push_back((char)cp);
                        } else if (cp < 0x800) {
                            out.push_back((char)(0xC0 | (cp >> 6)));
                            out.push_back((char)(0x80 | (cp & 0x3F)));
                        } else {
                            out.push_back((char)(0xE0 | (cp >> 12)));
                            out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
                            out.push_back((char)(0x80 | (cp & 0x3F)));
                        }
                    }
                    break;
                }
                default:
                    out.push_back(e);
                    break;
            }
        } else {
            out.push_back(c);
        }
    }
    return out;
}

static bool JsonFindStringValue(const std::string& json,
                                const char* key,
                                size_t from,
                                size_t limit,
                                std::string& out) {
    if (from >= json.size())
        return false;
    std::string pat = std::string("\"") + key + "\"";
    size_t pos = json.find(pat, from);
    if (pos == std::string::npos || (limit && pos > limit))
        return false;
    pos = json.find(':', pos + pat.size());
    if (pos == std::string::npos || (limit && pos > limit))
        return false;
    pos++;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' ||
                                 json[pos] == '\r' || json[pos] == '\n')) {
        ++pos;
    }
    if (pos >= json.size() || json[pos] != '"')
        return false;
    out = JsonExtractString(json, pos);
    return true;
}

static size_t SkipJsonWs(const std::string& s, size_t i) {
    while (i < s.size() &&
           (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')) {
        ++i;
    }
    return i;
}

// Returns the position just after the JSON object or array that starts at
// openPos.
static size_t JsonContainerEnd(const std::string& s, size_t openPos) {
    char open = s[openPos];
    char close = open == '{' ? '}' : ']';
    int depth = 0;
    bool inString = false;
    for (size_t i = openPos; i < s.size(); ++i) {
        char c = s[i];
        if (inString) {
            if (c == '\\')
                ++i;
            else if (c == '"')
                inString = false;
            continue;
        }
        if (c == '"') {
            inString = true;
        } else if (c == open) {
            ++depth;
        } else if (c == close) {
            if (--depth == 0)
                return i + 1;
        }
    }
    return s.size();
}

// Finds "key": { ... } or "key": [ ... ] in json between from and limit.
static bool JsonFindContainer(const std::string& json,
                              const char* key,
                              char open,
                              size_t from,
                              size_t limit,
                              size_t* startOut,
                              size_t* endOut) {
    if (from >= json.size())
        return false;
    std::string pat = std::string("\"") + key + "\"";
    size_t pos = json.find(pat, from);
    if (pos == std::string::npos || (limit && pos > limit))
        return false;
    pos = json.find(':', pos + pat.size());
    if (pos == std::string::npos || (limit && pos > limit))
        return false;
    pos = SkipJsonWs(json, pos + 1);
    if (pos >= json.size() || json[pos] != open)
        return false;
    if (startOut)
        *startOut = pos;
    if (endOut)
        *endOut = JsonContainerEnd(json, pos);
    return true;
}

static bool StartsWithI(std::wstring_view s, std::wstring_view prefix) {
    if (s.size() < prefix.size())
        return false;
    return _wcsnicmp(s.data(), prefix.data(), prefix.size()) == 0;
}

static bool EqualsI(std::wstring_view a, std::wstring_view b) {
    return a.size() == b.size() && _wcsnicmp(a.data(), b.data(), a.size()) == 0;
}

static size_t FindI(std::wstring_view hay,
                    std::wstring_view needle,
                    size_t from = 0) {
    if (needle.empty() || from > hay.size())
        return std::wstring::npos;
    for (size_t i = from; i + needle.size() <= hay.size(); ++i) {
        if (_wcsnicmp(hay.data() + i, needle.data(), needle.size()) == 0)
            return i;
    }
    return std::wstring::npos;
}

static bool ContainsI(std::wstring_view hay, std::wstring_view needle) {
    return FindI(hay, needle) != std::wstring::npos;
}

static bool ContainsIA(const wchar_t* s, const wchar_t* needle) {
    if (!s || !needle)
        return false;
    return ContainsI(std::wstring_view(s), std::wstring_view(needle));
}

static std::string GetChromiumProfileName(const std::wstring& userData) {
    std::string localState =
        ReadTextFile(userData + L"\\Local State", 8 * 1024 * 1024);
    if (!localState.empty()) {
        size_t profileStart = 0, profileEnd = 0;
        if (JsonFindContainer(localState, "profile", '{', 0, localState.size(),
                              &profileStart, &profileEnd)) {
            std::string lastUsed;
            if (JsonFindStringValue(localState, "last_used", profileStart,
                                    profileEnd, lastUsed) &&
                !lastUsed.empty()) {
                return lastUsed;
            }
        }
    }
    return "Default";
}

// Chromium stores built-in engines with its own placeholders, for example
// "{google:baseURL}search?q={searchTerms}&{google:RLZ}". Expand the known
// ones and drop the rest so the template is a usable URL.
static std::wstring ResolveChromiumTemplate(std::wstring t) {
    auto replaceAll = [&](std::wstring_view from, std::wstring_view to) {
        for (size_t p; (p = t.find(from)) != std::wstring::npos;)
            t.replace(p, from.size(), to);
    };
    replaceAll(L"{google:baseURL}", L"https://www.google.com/");
    replaceAll(L"{inputEncoding}", L"UTF-8");
    for (size_t p = 0; (p = t.find(L'{', p)) != std::wstring::npos;) {
        size_t e = t.find(L'}', p);
        if (e == std::wstring::npos)
            break;
        if (t.compare(p, e - p + 1, L"{searchTerms}") == 0) {
            p = e + 1;
            continue;
        }
        t.erase(p, e - p + 1);
    }
    return StartsWithI(t, L"https://") || StartsWithI(t, L"http://")
               ? t
               : std::wstring();
}

static std::wstring ParseChromiumPrefs(const std::string& prefs) {
    if (prefs.empty())
        return {};

    size_t dspd = prefs.find("\"default_search_provider_data\"");
    if (dspd == std::string::npos)
        return {};
    size_t windowEnd = dspd + 12000;
    if (windowEnd > prefs.size())
        windowEnd = prefs.size();

    size_t searchFrom = dspd;
    size_t mt = prefs.find("\"mirrored_template_url_data\"", dspd);
    if (mt != std::string::npos && mt < windowEnd) {
        searchFrom = mt;
    } else {
        size_t tt = prefs.find("\"template_url_data\"", dspd);
        if (tt != std::string::npos && tt < windowEnd)
            searchFrom = tt;
    }

    std::string url;
    if (!JsonFindStringValue(prefs, "url", searchFrom, windowEnd, url)) {
        if (!JsonFindStringValue(prefs, "url", dspd, windowEnd, url))
            return {};
    }
    std::wstring wurl = ResolveChromiumTemplate(Utf8ToWide(url));
    if (wurl.empty() || wurl.find(L"{searchTerms}") == std::wstring::npos)
        return {};
    return wurl;
}

static std::vector<std::wstring> ChromiumPrefCandidates(
    const std::wstring& exePath) {
    std::vector<std::wstring> files;
    std::wstring exeDir = DirName(exePath);
    std::vector<std::wstring> userDataDirs;
    auto addDir = [&](const std::wstring& d) {
        if (d.empty())
            return;
        for (const auto& e : userDataDirs) {
            if (_wcsicmp(e.c_str(), d.c_str()) == 0)
                return;
        }
        userDataDirs.push_back(d);
    };

    if (!exeDir.empty()) {
        wchar_t buf[MAX_PATH];
        std::wstring dirName = BaseName(exeDir);
        if (_wcsicmp(dirName.c_str(), L"Application") == 0) {
            // Typical Chromium layout: <Vendor>\<Product>\Application.
            std::wstring productDir = DirName(exeDir);
            if (!productDir.empty()) {
                addDir(productDir + L"\\User Data");
                // System-wide installs keep user data in %LOCALAPPDATA%.
                std::wstring product = BaseName(productDir);
                std::wstring vendor = BaseName(DirName(productDir));
                if (GetEnvironmentVariableW(L"LOCALAPPDATA", buf, MAX_PATH)) {
                    std::wstring base = buf;
                    if (!vendor.empty()) {
                        addDir(base + L"\\" + vendor + L"\\" + product +
                               L"\\User Data");
                    }
                    addDir(base + L"\\" + product + L"\\User Data");
                }
            }
        } else {
            addDir(exeDir + L"\\User Data");
            if (GetEnvironmentVariableW(L"LOCALAPPDATA", buf, MAX_PATH)) {
                addDir(std::wstring(buf) + L"\\" + dirName + L"\\User Data");
            }
            if (GetEnvironmentVariableW(L"APPDATA", buf, MAX_PATH)) {
                addDir(std::wstring(buf) + L"\\" + dirName + L"\\User Data");
            }
        }
    }

    for (const auto& ud : userDataDirs) {
        if (GetFileAttributesW(ud.c_str()) == INVALID_FILE_ATTRIBUTES)
            continue;
        std::wstring profile = Utf8ToWide(GetChromiumProfileName(ud));
        if (profile.empty())
            profile = L"Default";
        files.push_back(ud + L"\\" + profile + L"\\Preferences");
        if (_wcsicmp(profile.c_str(), L"Default") != 0)
            files.push_back(ud + L"\\Default\\Preferences");
    }

    // Opera keeps its settings in a different folder.
    if (ContainsI(std::wstring_view(exePath), L"opera")) {
        wchar_t buf[MAX_PATH];
        if (GetEnvironmentVariableW(L"APPDATA", buf, MAX_PATH)) {
            files.push_back(std::wstring(buf) +
                            L"\\Opera Software\\Opera Stable\\Preferences");
            files.push_back(std::wstring(buf) +
                            L"\\Opera Software\\Opera GX Stable\\Preferences");
        }
    }
    return files;
}

static std::wstring GetChromiumSearchTemplate(const std::wstring& exePath) {
    for (const auto& f : ChromiumPrefCandidates(exePath)) {
        if (GetFileAttributesW(f.c_str()) == INVALID_FILE_ATTRIBUTES)
            continue;
        std::string prefs = ReadTextFile(f, 64 * 1024 * 1024);
        std::wstring tmpl = ParseChromiumPrefs(prefs);
        if (!tmpl.empty())
            return tmpl;
    }
    return {};
}

struct BrowserLaunchInfo {
    std::wstring exePath;
    std::wstring searchTemplate;
};

// Firefox stores the search settings in search.json.mozlz4 in the profile
// folder. The file has an 8-byte magic, a 4-byte little-endian size and one
// LZ4 block of JSON.
static bool Lz4BlockDecompress(const std::string& in,
                               std::string& out,
                               size_t expectedSize) {
    out.clear();
    out.reserve(expectedSize);
    size_t i = 0;
    while (i < in.size()) {
        unsigned int token = (unsigned char)in[i++];
        size_t litLen = token >> 4;
        if (litLen == 15) {
            unsigned char b;
            do {
                if (i >= in.size())
                    return false;
                b = (unsigned char)in[i++];
                litLen += b;
            } while (b == 255);
        }
        if (litLen > expectedSize - out.size() || i + litLen > in.size())
            return false;
        out.append(in, i, litLen);
        i += litLen;
        if (i >= in.size())
            break;
        if (i + 2 > in.size())
            return false;
        size_t offset =
            (unsigned char)in[i] | ((size_t)(unsigned char)in[i + 1] << 8);
        i += 2;
        if (offset == 0 || offset > out.size())
            return false;
        size_t matchLen = token & 0x0F;
        if (matchLen == 15) {
            unsigned char b;
            do {
                if (i >= in.size())
                    return false;
                b = (unsigned char)in[i++];
                matchLen += b;
            } while (b == 255);
        }
        matchLen += 4;
        if (matchLen > expectedSize - out.size())
            return false;
        size_t copyPos = out.size() - offset;
        for (size_t k = 0; k < matchLen; ++k)
            out.push_back(out[copyPos + k]);
    }
    return out.size() == expectedSize;
}

static bool ReadMozLz4File(const std::wstring& path,
                           std::string& out,
                           size_t maxBytes) {
    std::string raw = ReadTextFile(path, maxBytes + 12);
    if (raw.size() <= 12 || raw.compare(0, 8, "mozLz40\0", 8) != 0)
        return false;
    size_t size = (unsigned char)raw[8] | ((size_t)(unsigned char)raw[9] << 8) |
                  ((size_t)(unsigned char)raw[10] << 16) |
                  ((size_t)(unsigned char)raw[11] << 24);
    if (size == 0 || size > maxBytes)
        return false;
    std::string json;
    if (!Lz4BlockDecompress(raw.substr(12), json, size))
        return false;
    out = std::move(json);
    return true;
}

static std::wstring FirefoxBuiltinTemplate(std::string idOrName) {
    for (char& c : idOrName) {
        if (c >= 'A' && c <= 'Z')
            c = (char)(c - 'A' + 'a');
    }
    if (idOrName.find("google") != std::string::npos)
        return L"https://www.google.com/search?q={searchTerms}";
    if (idOrName == "ddg" || idOrName.find("duckduckgo") != std::string::npos)
        return L"https://duckduckgo.com/?q={searchTerms}";
    if (idOrName.find("bing") != std::string::npos)
        return L"https://www.bing.com/search?q={searchTerms}";
    if (idOrName.find("brave") != std::string::npos)
        return L"https://search.brave.com/search?q={searchTerms}";
    if (idOrName.find("ecosia") != std::string::npos)
        return L"https://www.ecosia.org/search?q={searchTerms}";
    if (idOrName.find("startpage") != std::string::npos)
        return L"https://www.startpage.com/do/search?query={searchTerms}";
    if (idOrName.find("yahoo") != std::string::npos)
        return L"https://search.yahoo.com/search?p={searchTerms}";
    if (idOrName.find("yandex") != std::string::npos)
        return L"https://yandex.com/search/?text={searchTerms}";
    if (idOrName.find("qwant") != std::string::npos)
        return L"https://www.qwant.com/?q={searchTerms}";
    if (idOrName.find("wikipedia") != std::string::npos)
        return L"https://en.wikipedia.org/w/index.php?search={searchTerms}";
    if (idOrName.find("amazon") != std::string::npos)
        return L"https://www.amazon.com/s?k={searchTerms}";
    if (idOrName.find("ebay") != std::string::npos)
        return L"https://www.ebay.com/sch/i.html?_nkw={searchTerms}";
    return {};
}

// Builds the query string from the params array of a Firefox URL object.
// Newer Firefox versions keep the query in params and leave the template
// without a {searchTerms} placeholder. Returns an empty string when no param
// has the placeholder.
static std::string FirefoxParamsQuery(const std::string& json,
                                      size_t urlStart,
                                      size_t urlEnd) {
    size_t paramsStart = 0, paramsEnd = 0;
    if (!JsonFindContainer(json, "params", '[', urlStart, urlEnd, &paramsStart,
                           &paramsEnd)) {
        return {};
    }
    std::string query;
    size_t i = paramsStart + 1;
    while (i < paramsEnd) {
        i = SkipJsonWs(json, i);
        if (i >= paramsEnd)
            break;
        if (json[i] != '{') {
            ++i;
            continue;
        }
        size_t objEnd = JsonContainerEnd(json, i);
        std::string name, value;
        if (JsonFindStringValue(json, "name", i, objEnd, name) &&
            JsonFindStringValue(json, "value", i, objEnd, value) &&
            !name.empty()) {
            if (!query.empty())
                query += '&';
            query += name + "=" + value;
        }
        i = objEnd;
    }
    if (query.find("{searchTerms}") == std::string::npos)
        return {};
    return query;
}

static std::wstring FirefoxTemplateFromEngine(const std::string& json,
                                              size_t engineStart,
                                              size_t engineEnd) {
    size_t urlsStart = 0, urlsEnd = 0;
    if (!JsonFindContainer(json, "_urls", '[', engineStart, engineEnd,
                           &urlsStart, &urlsEnd)) {
        return {};
    }
    size_t i = urlsStart + 1;
    while (i < urlsEnd) {
        i = SkipJsonWs(json, i);
        if (i >= urlsEnd)
            break;
        if (json[i] != '{') {
            ++i;
            continue;
        }
        size_t objEnd = JsonContainerEnd(json, i);
        std::string type;
        bool hasType = JsonFindStringValue(json, "type", i, objEnd, type);
        // Use only the text/html search URL.
        if (!hasType || type == "text/html") {
            std::string tmpl;
            if (JsonFindStringValue(json, "template", i, objEnd, tmpl)) {
                std::wstring w = Utf8ToWide(tmpl);
                if (w.find(L"{searchTerms}") != std::wstring::npos)
                    return w;
                std::string query = FirefoxParamsQuery(json, i, objEnd);
                if (!query.empty() && !w.empty()) {
                    if (w.find(L'?') == std::wstring::npos)
                        w += L'?';
                    else if (w.back() != L'?' && w.back() != L'&')
                        w += L'&';
                    return w + Utf8ToWide(query);
                }
            }
        }
        i = objEnd;
    }
    return {};
}

static std::wstring ParseFirefoxSearchJson(const std::string& json) {
    if (json.empty())
        return {};

    std::string defaultKey;
    size_t metaStart = 0, metaEnd = 0;
    if (JsonFindContainer(json, "metaData", '{', 0, json.size(), &metaStart,
                          &metaEnd)) {
        static const char* const kDefaultKeys[] = {
            "defaultEngineId", "appDefaultEngineId", "current",
            "appDefaultEngine"};
        for (const char* key : kDefaultKeys) {
            if (JsonFindStringValue(json, key, metaStart, metaEnd,
                                    defaultKey) &&
                !defaultKey.empty()) {
                break;
            }
        }
    }
    if (defaultKey.empty())
        return {};

    size_t enginesStart = 0, enginesEnd = 0;
    if (!JsonFindContainer(json, "engines", '[', 0, json.size(), &enginesStart,
                           &enginesEnd)) {
        return {};
    }

    size_t i = enginesStart + 1;
    while (i < enginesEnd) {
        i = SkipJsonWs(json, i);
        if (i >= enginesEnd)
            break;
        if (json[i] != '{') {
            ++i;
            continue;
        }
        size_t objEnd = JsonContainerEnd(json, i);
        std::string id, name;
        JsonFindStringValue(json, "id", i, objEnd, id);
        JsonFindStringValue(json, "_name", i, objEnd, name);
        if (name.empty())
            JsonFindStringValue(json, "name", i, objEnd, name);
        if (id == defaultKey || name == defaultKey) {
            std::wstring tmpl = FirefoxTemplateFromEngine(json, i, objEnd);
            if (!tmpl.empty())
                return tmpl;
            tmpl = FirefoxBuiltinTemplate(!id.empty() ? id : name);
            if (tmpl.empty() && !name.empty())
                tmpl = FirefoxBuiltinTemplate(name);
            if (!tmpl.empty())
                return tmpl;
            return FirefoxBuiltinTemplate(defaultKey);
        }
        i = objEnd;
    }

    // The default engine may be stored by name while the engines list uses
    // ids. Try the known built-in engines for the stored value itself.
    return FirefoxBuiltinTemplate(defaultKey);
}

static bool DirExists(const std::wstring& path) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES &&
           (attrs & FILE_ATTRIBUTE_DIRECTORY);
}

static std::wstring ResolveFirefoxProfileDir(const std::wstring& firefoxDir) {
    std::string iniBytes =
        ReadTextFile(firefoxDir + L"\\profiles.ini", 1024 * 1024);
    if (iniBytes.empty())
        return {};
    std::wstring ini = Utf8ToWide(iniBytes);

    auto isAbsolutePath = [](const std::wstring& p) {
        return (p.size() >= 2 && p[1] == L':') ||
               (!p.empty() && (p[0] == L'\\' || p[0] == L'/'));
    };
    auto joinProfileDir = [&](const std::wstring& p, bool relative) {
        std::wstring q = p;
        for (wchar_t& c : q) {
            if (c == L'/')
                c = L'\\';
        }
        if (!relative || isAbsolutePath(q))
            return q;
        return firefoxDir + L"\\" + q;
    };

    std::wstring installDefault;
    std::wstring profileDefault;
    std::wstring firstProfile;

    enum class Section { None, Install, Profile };
    Section section = Section::None;
    std::wstring profilePath;
    bool profileRelative = true;
    bool profileIsDefault = false;

    auto finalizeProfile = [&]() {
        if (section == Section::Profile && !profilePath.empty()) {
            std::wstring dir = joinProfileDir(profilePath, profileRelative);
            if (firstProfile.empty())
                firstProfile = dir;
            if (profileIsDefault)
                profileDefault = dir;
        }
        profilePath.clear();
        profileRelative = true;
        profileIsDefault = false;
    };

    size_t pos = 0;
    while (pos < ini.size()) {
        size_t nl = ini.find(L'\n', pos);
        std::wstring line = ini.substr(
            pos, nl == std::wstring::npos ? std::wstring::npos : nl - pos);
        pos = nl == std::wstring::npos ? ini.size() : nl + 1;
        size_t a = 0, b = line.size();
        while (a < b && (line[a] == L' ' || line[a] == L'\t'))
            ++a;
        while (b > a && (line[b - 1] == L' ' || line[b - 1] == L'\t' ||
                         line[b - 1] == L'\r')) {
            --b;
        }
        line = line.substr(a, b - a);
        if (line.empty() || line[0] == L';' || line[0] == L'#')
            continue;
        if (line.front() == L'[' && line.back() == L']') {
            finalizeProfile();
            std::wstring name = line.substr(1, line.size() - 2);
            if (_wcsnicmp(name.c_str(), L"Install", 7) == 0)
                section = Section::Install;
            else if (_wcsnicmp(name.c_str(), L"Profile", 7) == 0)
                section = Section::Profile;
            else
                section = Section::None;
            continue;
        }
        size_t eq = line.find(L'=');
        if (eq == std::wstring::npos)
            continue;
        std::wstring key = line.substr(0, eq);
        std::wstring val = line.substr(eq + 1);
        if (section == Section::Install) {
            if (_wcsicmp(key.c_str(), L"Default") == 0 &&
                installDefault.empty()) {
                installDefault = val;
            }
        } else if (section == Section::Profile) {
            if (_wcsicmp(key.c_str(), L"Path") == 0) {
                profilePath = val;
            } else if (_wcsicmp(key.c_str(), L"IsRelative") == 0) {
                profileRelative = val != L"0";
            } else if (_wcsicmp(key.c_str(), L"Default") == 0) {
                profileIsDefault = val == L"1";
            }
        }
    }
    finalizeProfile();

    if (!installDefault.empty()) {
        std::wstring dir = joinProfileDir(installDefault, true);
        if (DirExists(dir))
            return dir;
    }
    if (!profileDefault.empty())
        return profileDefault;
    return firstProfile;
}

static std::wstring GetFirefoxSearchTemplate() {
    wchar_t buf[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", buf, MAX_PATH))
        return {};
    std::wstring firefoxDir = std::wstring(buf) + L"\\Mozilla\\Firefox";
    std::wstring profileDir = ResolveFirefoxProfileDir(firefoxDir);
    if (profileDir.empty())
        return {};
    std::string json;
    if (!ReadMozLz4File(profileDir + L"\\search.json.mozlz4", json,
                        64 * 1024 * 1024)) {
        return {};
    }
    return ParseFirefoxSearchJson(json);
}

static std::wstring ExeFromProgId(const std::wstring& progId) {
    if (progId.empty())
        return {};
    std::wstring command = RegGetStringValue(
        HKEY_CLASSES_ROOT, (progId + L"\\shell\\open\\command").c_str(),
        nullptr);
    return ExtractExePath(command);
}

// Finds the executable of the default browser for https links. It asks the
// Windows association API first, then reads the registry keys that Windows
// uses for the default browser.
static std::wstring GetDefaultBrowserExe() {
    DWORD size = 0;
    AssocQueryStringW(ASSOCF_IS_PROTOCOL, ASSOCSTR_EXECUTABLE, L"https",
                      L"open", nullptr, &size);
    if (size > 0) {
        std::wstring out(size, L'\0');
        if (SUCCEEDED(AssocQueryStringW(ASSOCF_IS_PROTOCOL, ASSOCSTR_EXECUTABLE,
                                        L"https", L"open", out.data(),
                                        &size))) {
            while (!out.empty() && out.back() == L'\0')
                out.pop_back();
            if (!out.empty())
                return out;
        }
    }

    const std::wstring base =
        L"Software\\Microsoft\\Windows\\Shell\\Associations\\UrlAssociations\\"
        L"https";
    std::wstring progId = RegGetStringValue(
        HKEY_CURRENT_USER, (base + L"\\UserChoiceLatest").c_str(), L"ProgId");
    if (progId.empty()) {
        progId = RegGetStringValue(
            HKEY_CURRENT_USER, (base + L"\\UserChoiceLatest\\ProgId").c_str(),
            nullptr);
    }
    if (progId.empty()) {
        progId = RegGetStringValue(HKEY_CURRENT_USER,
                                   (base + L"\\UserChoice").c_str(), L"ProgId");
    }
    std::wstring exe = ExeFromProgId(progId);
    if (!exe.empty())
        return exe;

    std::wstring command = RegGetStringValue(
        HKEY_CLASSES_ROOT, L"https\\shell\\open\\command", nullptr);
    return ExtractExePath(command);
}

static BrowserLaunchInfo GetDefaultBrowserInfo() {
    BrowserLaunchInfo info;
    info.exePath = GetDefaultBrowserExe();
    if (info.exePath.empty())
        return info;

    std::wstring exeName = BaseName(info.exePath);
    if (_wcsicmp(exeName.c_str(), L"firefox.exe") == 0)
        info.searchTemplate = GetFirefoxSearchTemplate();
    else
        info.searchTemplate = GetChromiumSearchTemplate(info.exePath);
    return info;
}

static Engine ParseEngine(PCWSTR s) {
    if (!s)
        return Engine::Google;
    if (_wcsicmp(s, L"duckduckgo") == 0)
        return Engine::DuckDuckGo;
    if (_wcsicmp(s, L"kagi") == 0)
        return Engine::Kagi;
    if (_wcsicmp(s, L"brave") == 0)
        return Engine::Brave;
    if (_wcsicmp(s, L"ecosia") == 0)
        return Engine::Ecosia;
    if (_wcsicmp(s, L"yahoo") == 0)
        return Engine::Yahoo;
    if (_wcsicmp(s, L"startpage") == 0)
        return Engine::Startpage;
    if (_wcsicmp(s, L"custom") == 0)
        return Engine::Custom;
    return Engine::Google;
}

static const wchar_t* EngineBaseUrl(Engine e) {
    switch (e) {
        case Engine::Google:
            return L"https://www.google.com/search?q=";
        case Engine::DuckDuckGo:
            return L"https://duckduckgo.com/?q=";
        case Engine::Kagi:
            return L"https://kagi.com/search?q=";
        case Engine::Brave:
            return L"https://search.brave.com/search?q=";
        case Engine::Ecosia:
            return L"https://www.ecosia.org/search?q=";
        case Engine::Yahoo:
            return L"https://search.yahoo.com/search?p=";
        case Engine::Startpage:
            return L"https://www.startpage.com/do/search?query=";
        case Engine::Custom:
            return nullptr;
    }
    return nullptr;
}

static void LoadSettings() {
    auto engineSetting = WindhawkUtils::StringSetting::make(L"fallback.engine");
    auto templateSetting =
        WindhawkUtils::StringSetting::make(L"fallback.customTemplate");

    Settings next;
    next.engine = ParseEngine(engineSetting.get());
    PCWSTR tmpl = templateSetting.get();
    next.customTemplate =
        (tmpl && *tmpl) ? std::wstring(tmpl)
                        : std::wstring(L"https://www.google.com/search?q={q}");

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(next);
}

static std::wstring SettingsEngineTemplate() {
    Engine engine;
    std::wstring customTemplate;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        engine = g_settings.engine;
        customTemplate = g_settings.customTemplate;
    }
    if (engine == Engine::Custom) {
        size_t pos = customTemplate.find(L"{q}");
        if (pos != std::wstring::npos)
            customTemplate.replace(pos, 3, L"{searchTerms}");
        return customTemplate;
    }
    return std::wstring(EngineBaseUrl(engine)) + L"{searchTerms}";
}

// Engine template for the default browser. If its own engine is unknown, use
// Bing for Edge, else the fallback engine from the mod settings.
static std::wstring BrowserSearchTemplate(const BrowserLaunchInfo& bi) {
    if (!bi.searchTemplate.empty())
        return bi.searchTemplate;
    std::wstring exeName = BaseName(bi.exePath);
    if (_wcsicmp(exeName.c_str(), L"msedge.exe") == 0)
        return L"https://www.bing.com/search?q={searchTerms}";
    return SettingsEngineTemplate();
}

static std::wstring UrlEncode(std::wstring_view in) {
    int n = WideCharToMultiByte(CP_UTF8, 0, in.data(), (int)in.size(), nullptr,
                                0, nullptr, nullptr);
    if (n <= 0)
        return std::wstring(in);
    std::string utf8(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, in.data(), (int)in.size(), utf8.data(), n,
                        nullptr, nullptr);
    std::wstring out;
    out.reserve(in.size());
    char buf[8];
    for (unsigned char b : utf8) {
        if ((b >= 'A' && b <= 'Z') || (b >= 'a' && b <= 'z') ||
            (b >= '0' && b <= '9') || b == '-' || b == '_' || b == '.' ||
            b == '~') {
            out.push_back((wchar_t)b);
        } else {
            wsprintfA(buf, "%%%02X", b);
            for (int i = 0; buf[i]; ++i)
                out.push_back((wchar_t)buf[i]);
        }
    }
    return out;
}

static std::wstring UrlDecode(std::wstring_view in) {
    std::string utf8;
    utf8.reserve(in.size());
    for (size_t i = 0; i < in.size(); ++i) {
        wchar_t c = in[i];
        if (c == L'+') {
            utf8.push_back(' ');
        } else if (c == L'%' && i + 2 < in.size() && iswxdigit(in[i + 1]) &&
                   iswxdigit(in[i + 2])) {
            auto hex = [](wchar_t h) -> int {
                if (h >= L'0' && h <= L'9')
                    return h - L'0';
                if (h >= L'a' && h <= L'f')
                    return 10 + (h - L'a');
                if (h >= L'A' && h <= L'F')
                    return 10 + (h - L'A');
                return 0;
            };
            utf8.push_back((char)((hex(in[i + 1]) << 4) | hex(in[i + 2])));
            i += 2;
        } else if (c < 128) {
            utf8.push_back((char)c);
        } else {
            char buf[8];
            int n = WideCharToMultiByte(CP_UTF8, 0, &c, 1, buf, sizeof(buf),
                                        nullptr, nullptr);
            if (n > 0)
                utf8.append(buf, n);
        }
    }
    return Utf8ToWide(utf8);
}

static std::wstring ApplyTemplate(const std::wstring& tmpl,
                                  const std::wstring& encodedQuery) {
    if (tmpl.empty())
        return {};
    const std::wstring placeholder = L"{searchTerms}";
    size_t pos = tmpl.find(placeholder);
    // A custom template with no placeholder gets the query at the end.
    if (pos == std::wstring::npos)
        return tmpl + encodedQuery;
    std::wstring out = tmpl;
    out.replace(pos, placeholder.size(), encodedQuery);
    return out;
}

// Boundary-aware query parameter lookup.
static std::pair<size_t, size_t> FindQueryParam(std::wstring_view s,
                                                std::wstring_view key) {
    size_t from = 0;
    while (from < s.size()) {
        size_t pos = FindI(s, key, from);
        if (pos == std::wstring::npos)
            break;
        if ((pos == 0 || s[pos - 1] == L'?' || s[pos - 1] == L'&') &&
            pos + key.size() < s.size() && s[pos + key.size()] == L'=') {
            size_t valStart = pos + key.size() + 1;
            size_t valEnd = s.find_first_of(L"&#", valStart);
            if (valEnd == std::wstring::npos)
                valEnd = s.size();
            return {valStart, valEnd};
        }
        from = pos + key.size();
    }
    return {std::wstring::npos, std::wstring::npos};
}

static std::wstring TrimWs(std::wstring_view s) {
    size_t a = 0, b = s.size();
    while (a < b &&
           (s[a] == L' ' || s[a] == L'\t' || s[a] == L'\r' || s[a] == L'\n')) {
        ++a;
    }
    while (b > a && (s[b - 1] == L' ' || s[b - 1] == L'\t' ||
                     s[b - 1] == L'\r' || s[b - 1] == L'\n')) {
        --b;
    }
    return std::wstring(s.substr(a, b - a));
}

static bool IsKnownTld(std::wstring_view tld) {
    static const wchar_t* const kCommonTlds[] = {
        L"com",        L"org",     L"net",       L"edu",       L"gov",
        L"mil",        L"int",     L"info",      L"biz",       L"name",
        L"pro",        L"io",      L"ai",        L"co",        L"dev",
        L"app",        L"xyz",     L"online",    L"site",      L"tech",
        L"store",      L"shop",    L"blog",      L"cloud",     L"me",
        L"tv",         L"cc",      L"gg",        L"ly",        L"to",
        L"page",       L"link",    L"live",      L"news",      L"wiki",
        L"design",     L"studio",  L"agency",    L"space",     L"website",
        L"host",       L"press",   L"art",       L"fun",       L"games",
        L"group",      L"network", L"email",     L"digital",   L"media",
        L"world",      L"today",   L"life",      L"top",       L"club",
        L"work",       L"zone",    L"solutions", L"services",  L"software",
        L"systems",    L"tools",   L"chat",      L"social",    L"community",
        L"foundation", L"center",  L"academy",   L"school",    L"university",
        L"institute",  L"company", L"business",  L"marketing", L"finance",
        L"health",     L"care",    L"clinic",    L"travel",    L"hotel",
        L"restaurant", L"cafe",    L"bar",       L"food",      L"fashion",
        L"style",      L"beauty",
    };
    static const wchar_t* const kCcTlds[] = {
        L"uk", L"de", L"fr", L"eg", L"sa", L"ae", L"ca", L"au", L"in",
        L"us", L"ru", L"cn", L"jp", L"kr", L"br", L"nl", L"it", L"es",
        L"se", L"no", L"dk", L"fi", L"pl", L"ch", L"at", L"be", L"cz",
        L"gr", L"tr", L"il", L"ir", L"pk", L"ng", L"za", L"mx", L"ar",
        L"nz", L"sg", L"hk", L"tw", L"id", L"my", L"th", L"vn", L"ph",
        L"ie", L"pt", L"ro", L"hu", L"ua", L"by", L"kz", L"eu",
    };
    if (tld.empty())
        return false;
    if (tld.size() == 2) {
        for (auto* t : kCcTlds) {
            if (EqualsI(tld, t))
                return true;
        }
        return false;
    }
    for (auto* t : kCommonTlds) {
        if (EqualsI(tld, t))
            return true;
    }
    return false;
}

// If text looks like a web link (for example "example.com" or
// "https://example.com/page"), return the URL to open. Else return empty.
static std::wstring LinkFromText(std::wstring_view text) {
    std::wstring t = TrimWs(text);
    if (t.size() < 4 || t.size() > 2048)
        return {};
    for (wchar_t c : t) {
        if (c <= L' ' || c == L'"' || c == L'<' || c == L'>' || c == L'\\')
            return {};
    }

    // Explicit http(s) URL.
    if (StartsWithI(t, L"https://") || StartsWithI(t, L"http://")) {
        size_t scheme = t.find(L"://") + 3;
        if (scheme < t.size() && t[scheme] != L'/' && t[scheme] != L'?')
            return t;
        return {};
    }

    // Other schemes (mailto:, ftp:, file:, microsoft-edge: ...) are not web
    // links.
    size_t colon = t.find(L':');
    size_t stop = t.find_first_of(L"/?#");
    if (colon != std::wstring::npos &&
        (stop == std::wstring::npos || colon < stop)) {
        // Allow host:port (for example localhost:3000).
        bool portLike = colon + 1 < t.size() && t[colon + 1] >= L'0' &&
                        t[colon + 1] <= L'9';
        if (!portLike)
            return {};
    }

    size_t hostEnd = t.find_first_of(L"/?#");
    std::wstring_view host(t.data(),
                           hostEnd == std::wstring::npos ? t.size() : hostEnd);
    if (host.empty() || host.size() > 253)
        return {};

    // Strip an optional port.
    size_t portPos = host.rfind(L':');
    if (portPos != std::wstring_view::npos) {
        std::wstring_view port = host.substr(portPos + 1);
        if (port.empty())
            return {};
        for (wchar_t c : port) {
            if (c < L'0' || c > L'9')
                return {};
        }
        host = host.substr(0, portPos);
    }
    if (host.empty())
        return {};

    if (EqualsI(host, L"localhost"))
        return L"http://" + t;

    // IPv4 address.
    {
        bool ip = true;
        int dots = 0;
        for (wchar_t c : host) {
            if (c == L'.') {
                ++dots;
            } else if (c < L'0' || c > L'9') {
                ip = false;
                break;
            }
        }
        if (ip && dots == 3)
            return L"http://" + t;
    }

    // Host must have at least one dot and only normal host characters.
    bool hasDot = false;
    for (wchar_t c : host) {
        if (c == L'.') {
            hasDot = true;
            continue;
        }
        if (c == L'-' || (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
            (c >= L'0' && c <= L'9') || c >= 0x80) {
            continue;
        }
        return {};
    }
    if (!hasDot)
        return {};
    if (host.front() == L'.' || host.back() == L'.' || ContainsI(host, L"..")) {
        return {};
    }

    size_t lastDot = host.rfind(L'.');
    std::wstring_view tld = host.substr(lastDot + 1);
    if (tld.size() < 2 || tld.size() > 24)
        return {};
    for (wchar_t c : tld) {
        if (!((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
              c >= 0x80)) {
            return {};
        }
    }
    bool www = StartsWithI(host, L"www.");
    if (!www && !IsKnownTld(tld))
        return {};
    return L"https://" + t;
}

// Maps an Edge URL to the URL to open in the default browser.
// Bing searches become the default engine search, or the typed link.
// Other URLs stay as they are.
static std::wstring RewriteBingWithTemplate(std::wstring_view url,
                                            const std::wstring& tmpl) {
    if (FindI(url, L"bing.com/search?") == std::wstring::npos)
        return {};
    auto [qStart, qEnd] = FindQueryParam(url, L"q");
    if (qStart == std::wstring::npos)
        return {};
    std::wstring decoded = UrlDecode(url.substr(qStart, qEnd - qStart));

    std::wstring link = LinkFromText(decoded);
    if (!link.empty())
        return link;
    if (tmpl.empty())
        return {};
    return ApplyTemplate(tmpl, UrlEncode(decoded));
}

static std::wstring RewriteBingHttpUrl(std::wstring_view url) {
    BrowserLaunchInfo bi = GetDefaultBrowserInfo();
    std::wstring tmpl = BrowserSearchTemplate(bi);
    return RewriteBingWithTemplate(url, tmpl);
}

// Extracts the target URL from a microsoft-edge: activation URI:
//   microsoft-edge:?url=<encoded URL>&...
//   microsoft-edge:?launchContext1=...&url=<encoded URL>
//   microsoft-edge://?url=...
static std::wstring TargetFromEdgeActivation(std::wstring_view inUrl) {
    constexpr std::wstring_view edgePrefix = L"microsoft-edge:";
    if (!StartsWithI(inUrl, edgePrefix))
        return {};

    std::wstring_view rest = inUrl;
    rest.remove_prefix(edgePrefix.size());
    while (!rest.empty() && rest[0] == L'/')
        rest.remove_prefix(1);
    // microsoft-edge:https://example.com/page opens the URL directly.
    if (StartsWithI(rest, L"http://") || StartsWithI(rest, L"https://"))
        return std::wstring(rest);
    if (rest.empty() || rest[0] != L'?')
        return {};

    auto [valStart, valEnd] = FindQueryParam(rest, L"url");
    if (valStart == std::wstring::npos)
        return {};

    std::wstring decInner = UrlDecode(rest.substr(valStart, valEnd - valStart));
    if (!StartsWithI(decInner, L"http://") &&
        !StartsWithI(decInner, L"https://")) {
        return {};
    }
    return decInner;
}

// Rewrites a microsoft-edge: activation URI to the URL to open in the default
// browser (typed link, default engine search, or the same link).
static std::wstring TryRewriteActivationUrl(std::wstring_view inUrl) {
    std::wstring inner = TargetFromEdgeActivation(inUrl);
    if (inner.empty())
        return {};
    std::wstring mapped = RewriteBingHttpUrl(inner);
    return mapped.empty() ? inner : mapped;
}

// Finds the URL that an Edge command line opens. Also decodes
// microsoft-edge: activation URIs found in the command line.
static bool FindUrlInCmdLine(LPCWSTR cmdLine, std::wstring& urlOut) {
    if (!cmdLine)
        return false;
    std::wstring cmd(cmdLine);
    size_t edgePos = FindI(cmd, L"microsoft-edge:");
    if (edgePos != std::wstring::npos) {
        size_t end = edgePos;
        while (end < cmd.size() && cmd[end] != L' ' && cmd[end] != L'"' &&
               cmd[end] != L'\t' && cmd[end] != L'\r' && cmd[end] != L'\n') {
            ++end;
        }
        std::wstring target = TargetFromEdgeActivation(
            std::wstring_view(cmd).substr(edgePos, end - edgePos));
        if (!target.empty()) {
            urlOut = target;
            return true;
        }
    }
    size_t pos = FindI(cmd, L"https://");
    size_t pos2 = FindI(cmd, L"http://");
    if (pos == std::wstring::npos ||
        (pos2 != std::wstring::npos && pos2 < pos)) {
        pos = pos2;
    }
    if (pos == std::wstring::npos)
        return false;
    size_t end = pos;
    while (end < cmd.size() && cmd[end] != L' ' && cmd[end] != L'"' &&
           cmd[end] != L'\t' && cmd[end] != L'\r' && cmd[end] != L'\n') {
        ++end;
    }
    urlOut = cmd.substr(pos, end - pos);
    return !urlOut.empty();
}

// Returns the https URL to open in the default browser when a shell call would
// start Edge (or open a Bing search link), else empty.
static std::wstring ShellTargetForEdge(const wchar_t* file,
                                       const wchar_t* params) {
    if (file && StartsWithI(std::wstring_view(file), L"microsoft-edge:")) {
        return TryRewriteActivationUrl(std::wstring_view(file));
    }
    if (file && _wcsicmp(BaseName(file).c_str(), L"msedge.exe") == 0 &&
        !ContainsIA(params, L"--app-id=")) {
        std::wstring url;
        if (!FindUrlInCmdLine(params, url))
            return {};
        std::wstring mapped = RewriteBingHttpUrl(url);
        return mapped.empty() ? url : mapped;
    }
    if (file &&
        (StartsWithI(std::wstring_view(file), L"http://") ||
         StartsWithI(std::wstring_view(file), L"https://")) &&
        ContainsIA(file, L"bing.com/search?")) {
        return RewriteBingHttpUrl(std::wstring_view(file));
    }
    return {};
}

using WindowsCreateString_t = HRESULT(WINAPI*)(PCNZWCH, UINT32, HSTRING*);
WindowsCreateString_t WindowsCreateString_Original;

HRESULT WINAPI WindowsCreateString_Hook(PCNZWCH sourceString,
                                        UINT32 length,
                                        HSTRING* string) {
    if (!sourceString || length < 15 || g_inHook) {
        return WindowsCreateString_Original(sourceString, length, string);
    }
    std::wstring_view sv(sourceString, length);
    if (_wcsnicmp(sourceString, L"microsoft-edge:", 15) != 0) {
        return WindowsCreateString_Original(sourceString, length, string);
    }

    g_inHook = true;
    std::wstring in(sv);
    std::wstring rewritten = TryRewriteActivationUrl(in);
    g_inHook = false;

    if (!rewritten.empty()) {
        Wh_Log(L"Redirected Edge activation link to %s", rewritten.c_str());
        return WindowsCreateString_Original(rewritten.c_str(),
                                            (UINT32)rewritten.size(), string);
    }
    return WindowsCreateString_Original(sourceString, length, string);
}

using ShellExecuteExW_t = BOOL(WINAPI*)(SHELLEXECUTEINFOW*);
ShellExecuteExW_t ShellExecuteExW_Original;

BOOL WINAPI ShellExecuteExW_Hook(SHELLEXECUTEINFOW* info) {
    if (!info || g_inHook)
        return ShellExecuteExW_Original(info);

    std::wstring target = ShellTargetForEdge(info->lpFile, info->lpParameters);
    if (target.empty())
        return ShellExecuteExW_Original(info);

    Wh_Log(L"Opening in default browser: %s", target.c_str());
    SHELLEXECUTEINFOW copy = *info;
    copy.lpFile = target.c_str();
    copy.lpParameters = nullptr;
    copy.fMask &=
        ~(SEE_MASK_CLASSNAME | SEE_MASK_CLASSKEY | SEE_MASK_INVOKEIDLIST);
    copy.lpIDList = nullptr;
    g_inHook = true;
    BOOL ok = ShellExecuteExW_Original(&copy);
    g_inHook = false;
    info->hInstApp = copy.hInstApp;
    if (info->fMask & SEE_MASK_NOCLOSEPROCESS)
        info->hProcess = copy.hProcess;
    return ok;
}

using ShellExecuteW_t =
    HINSTANCE(WINAPI*)(HWND, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, INT);
ShellExecuteW_t ShellExecuteW_Original;

HINSTANCE WINAPI ShellExecuteW_Hook(HWND hwnd,
                                    LPCWSTR lpOperation,
                                    LPCWSTR lpFile,
                                    LPCWSTR lpParameters,
                                    LPCWSTR lpDirectory,
                                    INT nShowCmd) {
    if (g_inHook) {
        return ShellExecuteW_Original(hwnd, lpOperation, lpFile, lpParameters,
                                      lpDirectory, nShowCmd);
    }

    std::wstring target = ShellTargetForEdge(lpFile, lpParameters);
    if (target.empty()) {
        return ShellExecuteW_Original(hwnd, lpOperation, lpFile, lpParameters,
                                      lpDirectory, nShowCmd);
    }

    Wh_Log(L"Opening in default browser: %s", target.c_str());
    g_inHook = true;
    HINSTANCE r = ShellExecuteW_Original(hwnd, lpOperation, target.c_str(),
                                         nullptr, lpDirectory, nShowCmd);
    g_inHook = false;
    return r;
}

// Opens a URL with the system shell. Used when the default browser
// executable cannot be found. On success, the process handle goes to the
// caller through pi, like CreateProcessW does.
static bool OpenUrlWithShell(const std::wstring& url,
                             LPPROCESS_INFORMATION pi) {
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_FLAG_NO_UI;
    sei.lpVerb = L"open";
    sei.lpFile = url.c_str();
    sei.nShow = SW_SHOWNORMAL;
    BOOL ok = ShellExecuteExW_Original ? ShellExecuteExW_Original(&sei)
                                       : ShellExecuteExW(&sei);
    if (pi)
        *pi = {};
    if (ok && sei.hProcess && pi) {
        pi->hProcess = sei.hProcess;  // The caller closes it.
        pi->dwProcessId = GetProcessId(sei.hProcess);
    } else if (sei.hProcess) {
        CloseHandle(sei.hProcess);
    }
    return ok != FALSE;
}

using CreateProcessW_t = BOOL(WINAPI*)(LPCWSTR,
                                       LPWSTR,
                                       LPSECURITY_ATTRIBUTES,
                                       LPSECURITY_ATTRIBUTES,
                                       BOOL,
                                       DWORD,
                                       LPVOID,
                                       LPCWSTR,
                                       LPSTARTUPINFOW,
                                       LPPROCESS_INFORMATION);
CreateProcessW_t CreateProcessW_Original;

static BOOL LaunchInBrowser(const BrowserLaunchInfo& bi,
                            const std::wstring& url,
                            LPSECURITY_ATTRIBUTES lpProcessAttributes,
                            LPSECURITY_ATTRIBUTES lpThreadAttributes,
                            BOOL bInheritHandles,
                            DWORD dwCreationFlags,
                            LPVOID lpEnvironment,
                            LPCWSTR lpCurrentDirectory,
                            LPSTARTUPINFOW lpStartupInfo,
                            LPPROCESS_INFORMATION lpProcessInformation) {
    std::wstring app = bi.exePath;
    std::wstring cmd = L"\"" + bi.exePath + L"\" \"" + url + L"\"";
    return CreateProcessW_Original(
        app.c_str(), cmd.data(), lpProcessAttributes, lpThreadAttributes,
        bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory,
        lpStartupInfo, lpProcessInformation);
}

static std::wstring ReplaceInString(const std::wstring& s,
                                    const std::wstring& from,
                                    const std::wstring& to) {
    size_t pos = FindI(s, from);
    if (pos == std::wstring::npos)
        return {};
    std::wstring out = s;
    out.replace(pos, from.size(), to);
    return out;
}

// Matches only real Edge browser launches, not WebView2 or Edge web app
// launchers (msedge_proxy.exe).
static bool IsEdgeLaunch(LPCWSTR app, LPCWSTR cmdLine) {
    std::wstring exe = (app && *app) ? std::wstring(app)
                                     : ExtractExePath(cmdLine ? cmdLine : L"");
    return _wcsicmp(BaseName(exe).c_str(), L"msedge.exe") == 0 &&
           !ContainsIA(cmdLine, L"--app-id=");
}

BOOL WINAPI CreateProcessW_Hook(LPCWSTR lpApplicationName,
                                LPWSTR lpCommandLine,
                                LPSECURITY_ATTRIBUTES lpProcessAttributes,
                                LPSECURITY_ATTRIBUTES lpThreadAttributes,
                                BOOL bInheritHandles,
                                DWORD dwCreationFlags,
                                LPVOID lpEnvironment,
                                LPCWSTR lpCurrentDirectory,
                                LPSTARTUPINFOW lpStartupInfo,
                                LPPROCESS_INFORMATION lpProcessInformation) {
    if (!g_inHook && IsEdgeLaunch(lpApplicationName, lpCommandLine)) {
        std::wstring url;
        if (FindUrlInCmdLine(lpCommandLine, url)) {
            g_inHook = true;
            BrowserLaunchInfo bi = GetDefaultBrowserInfo();
            std::wstring tmpl = BrowserSearchTemplate(bi);
            std::wstring newUrl = RewriteBingWithTemplate(url, tmpl);
            // Any other Edge link: open the same link.
            if (newUrl.empty())
                newUrl = url;
            bool browserIsEdge =
                _wcsicmp(BaseName(bi.exePath).c_str(), L"msedge.exe") == 0;
            BOOL ok = FALSE;
            if (bi.exePath.empty()) {
                Wh_Log(L"Opening in default browser: %s", newUrl.c_str());
                ok = OpenUrlWithShell(newUrl, lpProcessInformation) ? TRUE
                                                                    : FALSE;
            } else if (browserIsEdge) {
                Wh_Log(L"Redirecting Edge link to %s: %s", bi.exePath.c_str(),
                       newUrl.c_str());
                if (_wcsicmp(newUrl.c_str(), url.c_str()) != 0) {
                    std::wstring newCmd = ReplaceInString(
                        lpCommandLine ? lpCommandLine : L"", url, newUrl);
                    if (!newCmd.empty()) {
                        ok = CreateProcessW_Original(
                            lpApplicationName, newCmd.data(),
                            lpProcessAttributes, lpThreadAttributes,
                            bInheritHandles, dwCreationFlags, lpEnvironment,
                            lpCurrentDirectory, lpStartupInfo,
                            lpProcessInformation);
                    }
                } else {
                    ok = CreateProcessW_Original(
                        lpApplicationName, lpCommandLine, lpProcessAttributes,
                        lpThreadAttributes, bInheritHandles, dwCreationFlags,
                        lpEnvironment, lpCurrentDirectory, lpStartupInfo,
                        lpProcessInformation);
                }
            } else {
                Wh_Log(L"Redirecting Edge link to %s: %s", bi.exePath.c_str(),
                       newUrl.c_str());
                ok = LaunchInBrowser(
                    bi, newUrl, lpProcessAttributes, lpThreadAttributes,
                    bInheritHandles, dwCreationFlags, lpEnvironment,
                    lpCurrentDirectory, lpStartupInfo, lpProcessInformation);
            }
            if (ok) {
                g_inHook = false;
                return TRUE;
            }
            if (!bi.exePath.empty()) {
                Wh_Log(L"Failed to start the default browser, error %lu",
                       GetLastError());
            }
            g_inHook = false;
        }
    }

    return CreateProcessW_Original(
        lpApplicationName, lpCommandLine, lpProcessAttributes,
        lpThreadAttributes, bInheritHandles, dwCreationFlags, lpEnvironment,
        lpCurrentDirectory, lpStartupInfo, lpProcessInformation);
}

BOOL Wh_ModInit() {
    LoadSettings();

    HMODULE hCombase = GetModuleHandleW(L"combase.dll");
    if (!hCombase)
        hCombase = LoadLibraryW(L"combase.dll");
    if (hCombase) {
        auto pCreate = (WindowsCreateString_t)GetProcAddress(
            hCombase, "WindowsCreateString");
        if (pCreate) {
            if (!WindhawkUtils::SetFunctionHook(
                    pCreate, WindowsCreateString_Hook,
                    &WindowsCreateString_Original)) {
                Wh_Log(L"Failed to hook WindowsCreateString");
            }
        }
    }

    HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
    if (!hShell32)
        hShell32 = LoadLibraryW(L"shell32.dll");
    if (hShell32) {
        auto pEx =
            (ShellExecuteExW_t)GetProcAddress(hShell32, "ShellExecuteExW");
        if (pEx) {
            if (!WindhawkUtils::SetFunctionHook(pEx, ShellExecuteExW_Hook,
                                                &ShellExecuteExW_Original)) {
                Wh_Log(L"Failed to hook ShellExecuteExW");
            }
        }
        auto pSE = (ShellExecuteW_t)GetProcAddress(hShell32, "ShellExecuteW");
        if (pSE) {
            if (!WindhawkUtils::SetFunctionHook(pSE, ShellExecuteW_Hook,
                                                &ShellExecuteW_Original)) {
                Wh_Log(L"Failed to hook ShellExecuteW");
            }
        }
    }

    // kernel32!CreateProcessW is a thin wrapper. System DLLs call
    // kernelbase!CreateProcessW directly, so hook that copy.
    HMODULE hKernelBase = GetModuleHandleW(L"kernelbase.dll");
    if (hKernelBase) {
        auto pCP =
            (CreateProcessW_t)GetProcAddress(hKernelBase, "CreateProcessW");
        if (pCP) {
            if (!WindhawkUtils::SetFunctionHook(pCP, CreateProcessW_Hook,
                                                &CreateProcessW_Original)) {
                Wh_Log(L"Failed to hook CreateProcessW");
            }
        }
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

/*
MIT License

Copyright (c) 2026 takattowo (Start Search Bing Redirector)
Copyright (c) 2026 achyroxenos (Search Web Redirect)

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
