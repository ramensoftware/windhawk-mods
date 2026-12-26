// ==WindhawkMod==
// @id              explorer-item-pins
// @name            Explorer Item Pins
// @description     Pin files and folders in File Explorer and dialog boxes
// @description:ru-RU Закрепляет файлы и папки в Проводнике и диалоговых окнах
// @description:es-ES Ancla archivos y carpetas en el Explorador de archivos y en los cuadros de diálogo
// @description:de-DE Heftet Dateien und Ordner im Datei-Explorer und in Dialogfeldern an
// @description:pt-BR Fixa arquivos e pastas no Explorador de Arquivos e nas caixas de diálogo
// @description:zh-CN 在文件资源管理器和对话框中固定文件和文件夹
// @version         1.3.35
// @author          CTravkin
// @github          https://github.com/CTravkin
// @homepage        https://ctravkin.ru
// @donateUrl       https://hipolink.net/ctravkin
// @license         MIT
// @include         *
// @exclude         windhawk.exe
// @exclude         windhawk-ui.exe
// @exclude         *\UI\VSCodium.exe
// @architecture    x86-64
// @compilerOptions -lruntimeobject -lole32 -loleaut32 -lshell32 -lshlwapi -luuid -lgdi32 -lcomctl32 -ladvapi32 -ld2d1
// ==/WindhawkMod==
// Build: 75

// ==WindhawkModReadme==
/*
# Explorer Item Pins

**English** · [Русский](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/main/Explorer_Item_Pins/README.ru.md)

Explorer Item Pins keeps selected files and folders at the top of their parent folder in Windows File Explorer and dialog boxes. Each folder has its own pins.

## Features

![Explorer Item Pins in File Explorer and file dialogs in dark and light themes](https://raw.githubusercontent.com/CTravkin/DSN_Windhawk_Mods/a4b7884a9c9e0be1694adcc9f3e7d2ec18b2d564/Explorer_Item_Pins/Assets/Screenshots/Overview.png)

- **Pin and unpin.** Commands are available in the modern and classic context menus and on the File Explorer command bar.
- **File dialogs.** File Explorer pins also appear by default in standard Open and Save dialogs and in the modern folder picker.
- **Sort and group.** Pins stay at the top in either sort direction. With grouping on, they appear in the first group, **Pinned**. Explorer's sorting still applies within the group.
- **Pin indicator.** A pushpin appears at the upper-right corner of the file or folder icon. It follows the icon size and works with thumbnails, lists, details, tiles and content view.
- **Interface languages.** English, Russian, Spanish, German, Brazilian Portuguese, and Simplified Chinese.

## Platforms

Requires Windows 11 x64 or ARM64 with the tabbed File Explorer.

## Data exchange

Pins are stored separately for each Windows account. Uninstalling the mod removes its pins. Replacing a file under the same name keeps its pin. A rename within the same folder can keep the pin when the mod can identify the original file. Copying or moving an item to another folder does not carry its pin with it.

## Usage

1. Select a file or folder and choose **Pin to top** in its context menu, or click the pin on the command bar.
2. To remove the pin, select the item and choose **Unpin from top** or click the crossed-out pin on the command bar. The item returns to its usual position in the folder.

In the mod's Windhawk settings, use **Show elements** to control the commands and pin indicator, and **Dialog boxes** to choose which dialogs show pins. All options are enabled by default.

Dialog support covers standard Windows file dialogs with a Shell folder view in x64 and ARM64 apps.

When any file dialog type is enabled, Windhawk also loads the mod into other eligible apps. Disable all three options under **Dialog boxes** to keep the mod active only in File Explorer.

If the pin commands are missing from a File Explorer window that was already open when the mod was enabled or updated, reopen that window.

## Links

- [Explorer Item Pins on GitHub](https://github.com/CTravkin/DSN_Windhawk_Mods/tree/main/Explorer_Item_Pins)
- [DSN Windhawk Mods](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/main/README.md)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- display:
    - contextMenu: true
      $name: Modern context menu commands
      $name:ru-RU: Команды в современном контекстном меню
      $name:es-ES: Comandos del menú contextual moderno
      $name:de-DE: Befehle im modernen Kontextmenü
      $name:pt-BR: Comandos do menu de contexto moderno
      $name:zh-CN: 现代上下文菜单命令
    - classicContextMenu: true
      $name: Classic context menu commands
      $name:ru-RU: Команды в классическом контекстном меню
      $name:es-ES: Comandos del menú contextual clásico
      $name:de-DE: Befehle im klassischen Kontextmenü
      $name:pt-BR: Comandos do menu de contexto clássico
      $name:zh-CN: 经典上下文菜单命令
    - commandBar: true
      $name: Command bar button
      $name:ru-RU: Кнопка на панели команд
      $name:es-ES: Botón de la barra de comandos
      $name:de-DE: Schaltfläche in der Befehlsleiste
      $name:pt-BR: Botão na barra de comandos
      $name:zh-CN: 命令栏按钮
    - pinIndicator: true
      $name: Pinned item indicator
      $name:ru-RU: Индикатор закрепленного объекта
      $name:es-ES: Indicador de elemento anclado
      $name:de-DE: Symbol für angeheftete Elemente
      $name:pt-BR: Indicador de item fixado
      $name:zh-CN: 固定项标记
  $name: Show elements
  $name:ru-RU: Отображение элементов
  $name:es-ES: Mostrar elementos
  $name:de-DE: Elemente anzeigen
  $name:pt-BR: Exibir elementos
  $name:zh-CN: 显示元素
  $description: Choose the controls and indicators for pinned items
  $description:ru-RU: Выбор элементов для управления закреплением и индикации закрепленных объектов
  $description:es-ES: Selección de controles e indicadores de elementos anclados
  $description:de-DE: Auswahl der Bedienelemente und Anzeigen für angeheftete Elemente
  $description:pt-BR: Escolha dos controles e indicadores para itens fixados
  $description:zh-CN: 选择固定项目的操作控件和指示标记
- dialogs:
    - open: true
      $name: Open files
      $name:ru-RU: Открытие файлов
      $name:es-ES: Abrir archivos
      $name:de-DE: Dateien öffnen
      $name:pt-BR: Abrir arquivos
      $name:zh-CN: 打开文件
    - save: true
      $name: Save files
      $name:ru-RU: Сохранение файлов
      $name:es-ES: Guardar archivos
      $name:de-DE: Dateien speichern
      $name:pt-BR: Salvar arquivos
      $name:zh-CN: 保存文件
    - folder: true
      $name: Select folder
      $name:ru-RU: Выбор папки
      $name:es-ES: Seleccionar carpeta
      $name:de-DE: Ordner auswählen
      $name:pt-BR: Selecionar pasta
      $name:zh-CN: 选择文件夹
  $name: Dialog boxes
  $name:ru-RU: Диалоговые окна
  $name:es-ES: Cuadros de diálogo
  $name:de-DE: Dialogfelder
  $name:pt-BR: Caixas de diálogo
  $name:zh-CN: 对话框
  $description: Pinned items appear at the top in the selected standard file dialogs and can be pinned or unpinned from their context menu
  $description:ru-RU: В выбранных стандартных файловых диалогах закрепленные объекты отображаются сверху, а в контекстном меню доступно управление закреплением
  $description:es-ES: En los cuadros de diálogo de archivos estándar seleccionados, los elementos anclados aparecen arriba y se pueden anclar o desanclar desde su menú contextual
  $description:de-DE: In den ausgewählten Standard-Dateidialogen erscheinen angeheftete Elemente oben und lassen sich über ihr Kontextmenü anheften oder lösen
  $description:pt-BR: Nas caixas de diálogo de arquivo padrão selecionadas, os itens fixados aparecem no topo e podem ser fixados ou desafixados pelo menu de contexto
  $description:zh-CN: 在所选的标准文件对话框中，固定项目显示在顶部，可通过其右键菜单固定或取消固定
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <commoncontrols.h>
#include <d2d1_3.h>
#include <roapi.h>
#include <sddl.h>
#include <shlguid.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <propkey.h>
#include <wincodec.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Data.Json.h>
#include <wrl/client.h>

#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <initializer_list>
#include <iterator>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#ifndef EXPLORER_ITEM_PINS_TEST
#include <inspectable.h>
#include <ocidl.h>
#include <shldisp.h>
#include <shdispid.h>
#undef GetCurrentTime
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Data.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Media.Imaging.h>
#endif

namespace explorer_item_pins {

namespace fs = std::filesystem;
using winrt::Windows::Data::Json::IJsonValue;
using winrt::Windows::Data::Json::IJsonObjectStatics;
using winrt::Windows::Data::Json::IJsonValueStatics;
using winrt::Windows::Data::Json::JsonArray;
using winrt::Windows::Data::Json::JsonObject;
using winrt::Windows::Data::Json::JsonValue;

struct Item {
    std::wstring name;
    std::wstring identity;
    bool operator==(const Item&) const = default;
};

namespace {

constexpr unsigned formatVersion = 1;
constexpr size_t maxStoreBytes = 16 * 1024 * 1024;

int CompareNames(std::wstring_view left, std::wstring_view right) {
    return CompareStringOrdinal(left.data(), static_cast<int>(left.size()),
                                right.data(), static_cast<int>(right.size()), TRUE);
}

struct FolderLess {
    bool operator()(const std::wstring& left, const std::wstring& right) const {
        return CompareNames(left, right) == CSTR_LESS_THAN;
    }
};

using Folders = std::map<std::wstring, std::vector<Item>, FolderLess>;
using FileHandle = std::unique_ptr<void, decltype(&CloseHandle)>;

class JsonApartment {
public:
    JsonApartment() : result_(RoInitialize(RO_INIT_MULTITHREADED)) {
        if (result_ != RPC_E_CHANGED_MODE) winrt::check_hresult(result_);
    }
    ~JsonApartment() {
        if (SUCCEEDED(result_)) RoUninitialize();
    }
    JsonApartment(const JsonApartment&) = delete;
    JsonApartment& operator=(const JsonApartment&) = delete;

private:
    HRESULT result_;
};

template <typename Class, typename Interface = winrt::Windows::Foundation::IActivationFactory>
auto JsonFactory() {
    // Keep activation factories within the lifetime of the calling apartment.
    auto factory = winrt::try_get_activation_factory<Class, Interface>();
    if (!factory) throw std::runtime_error("Cannot activate Windows JSON");
    return factory;
}

[[noreturn]] void FileError(DWORD code, const char* operation) {
    throw std::system_error(static_cast<int>(code), std::system_category(), operation);
}

std::wstring FolderKey(fs::path path) {
    if (!path.is_absolute() || path.native().find(L'\0') != std::wstring::npos) {
        throw std::invalid_argument("An absolute Windows folder path is required");
    }
    path = path.lexically_normal().make_preferred();
    if (path.has_relative_path() && !path.has_filename()) path = path.parent_path();
    return path.native();
}

void CheckItem(const Item& item) {
    if (item.name.empty() || item.name == L"." || item.name == L".." ||
        item.name.find_first_of(L"\\/:*?\"<>|") != std::wstring::npos ||
        item.name.find(L'\0') != std::wstring::npos ||
        item.identity.find(L'\0') != std::wstring::npos) {
        throw std::invalid_argument("A pin must have a valid relative item name");
    }
}

FileHandle OpenPinFile(const fs::path& path) {
    const HANDLE raw = CreateFileW(path.c_str(), GENERIC_READ,
                                   FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                   nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (raw == INVALID_HANDLE_VALUE) {
        const DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) return FileHandle(nullptr, CloseHandle);
        FileError(error, "Open pin store");
    }
    return FileHandle(raw, CloseHandle);
}

std::string ReadFileBytes(HANDLE file) {
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size)) FileError(GetLastError(), "Size pin store");
    if (size.QuadPart <= 0 || size.QuadPart > static_cast<LONGLONG>(maxStoreBytes)) {
        throw std::runtime_error("Invalid pin store size");
    }
    std::string bytes(static_cast<size_t>(size.QuadPart), '\0');
    DWORD count = 0;
    if (!ReadFile(file, bytes.data(), static_cast<DWORD>(bytes.size()), &count, nullptr)) {
        FileError(GetLastError(), "Read pin store");
    }
    if (count != bytes.size()) throw std::runtime_error("Incomplete pin store read");
    return bytes;
}

Folders ParseFolders(HANDLE file) {
    const auto bytes = ReadFileBytes(file);
    try {
        const JsonApartment apartment;
        const auto root = JsonFactory<JsonObject, IJsonObjectStatics>().Parse(winrt::to_hstring(bytes));
        if (root.GetNamedNumber(L"version") != formatVersion) {
            throw std::runtime_error("Unsupported pin store version");
        }
        Folders folders;
        for (const auto& value : root.GetNamedArray(L"folders")) {
            const auto folder = value.GetObject();
            const auto key = FolderKey(std::wstring(folder.GetNamedString(L"path")));
            const auto [position, inserted] = folders.try_emplace(key);
            if (!inserted) throw std::runtime_error("Duplicate folder in pin store");
            auto& pins = position->second;
            for (const auto& pinValue : folder.GetNamedArray(L"pins")) {
                const auto pin = pinValue.GetObject();
                Item item{std::wstring(pin.GetNamedString(L"name")),
                          std::wstring(pin.GetNamedString(L"identity"))};
                CheckItem(item);
                if (std::ranges::find(pins, item.name, &Item::name) != pins.end()) {
                    throw std::runtime_error("Duplicate item name in pin store");
                }
                pins.push_back(std::move(item));
            }
        }
        return folders;
    } catch (const winrt::hresult_error&) {
        throw std::runtime_error("Cannot parse pin store JSON");
    }
}

Folders ReadFolders(const fs::path& path) {
    const auto file = OpenPinFile(path);
    return file ? ParseFolders(file.get()) : Folders{};
}

std::string WriteJson(const Folders& folders) {
    try {
        const JsonApartment apartment;
        const auto objectFactory = JsonFactory<JsonObject>();
        const auto arrayFactory = JsonFactory<JsonArray>();
        const auto valueFactory = JsonFactory<JsonValue, IJsonValueStatics>();
        auto folderArray = arrayFactory.ActivateInstance<JsonArray>();
        for (const auto& [path, items] : folders) {
            auto pins = arrayFactory.ActivateInstance<JsonArray>();
            for (const auto& item : items) {
                auto pin = objectFactory.ActivateInstance<JsonObject>();
                pin.SetNamedValue(L"name", valueFactory.CreateStringValue(item.name));
                pin.SetNamedValue(L"identity", valueFactory.CreateStringValue(item.identity));
                pins.Append(pin.as<IJsonValue>());
            }
            auto folder = objectFactory.ActivateInstance<JsonObject>();
            folder.SetNamedValue(L"path", valueFactory.CreateStringValue(path));
            folder.SetNamedValue(L"pins", pins.as<IJsonValue>());
            folderArray.Append(folder.as<IJsonValue>());
        }
        auto root = objectFactory.ActivateInstance<JsonObject>();
        root.SetNamedValue(L"version", valueFactory.CreateNumberValue(formatVersion));
        root.SetNamedValue(L"folders", folderArray.as<IJsonValue>());
        return winrt::to_string(root.Stringify());
    } catch (const winrt::hresult_error&) {
        throw std::runtime_error("Cannot serialize pin store JSON");
    }
}

FileHandle LockForWriting(const fs::path& path) {
    fs::path lockPath = path;
    lockPath += L".lock";
    const auto deadline = GetTickCount64() + 5000;
    for (;;) {
        const HANDLE raw = CreateFileW(lockPath.c_str(), GENERIC_READ | GENERIC_WRITE | DELETE, 0,
                                       nullptr, OPEN_ALWAYS,
                                       FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr);
        if (raw != INVALID_HANDLE_VALUE) return FileHandle(raw, CloseHandle);

        // A delete-on-close lock may be reported as access denied until its owner exits.
        const DWORD error = GetLastError();
        if ((error != ERROR_SHARING_VIOLATION && error != ERROR_ACCESS_DENIED &&
             error != ERROR_DELETE_PENDING) || GetTickCount64() >= deadline) {
            FileError(error, "Lock pin store");
        }
        Sleep(15);
    }
}

void ReplacePinFile(const fs::path& path, std::string_view bytes) {
    if (bytes.size() > maxStoreBytes) throw std::runtime_error("Pin store size limit exceeded");
    GUID token{};
    wchar_t suffix[39]{};
    if (FAILED(CoCreateGuid(&token)) || !StringFromGUID2(token, suffix, ARRAYSIZE(suffix))) {
        throw std::runtime_error("Cannot allocate a temporary pin store name");
    }
    fs::path temporary = path;
    temporary += std::wstring(suffix) + L".tmp";
    const HANDLE raw = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                                   FILE_ATTRIBUTE_NORMAL, nullptr);
    if (raw == INVALID_HANDLE_VALUE) FileError(GetLastError(), "Create temporary pin store");
    FileHandle file(raw, CloseHandle);
    try {
        DWORD written = 0;
        if (!WriteFile(file.get(), bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr)) {
            FileError(GetLastError(), "Write temporary pin store");
        }
        if (written != bytes.size()) throw std::runtime_error("Incomplete pin store write");
        if (!FlushFileBuffers(file.get())) FileError(GetLastError(), "Flush temporary pin store");
        file.reset();
        for (DWORD delay = 5;; delay *= 2) {
            if (MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) break;
            const auto error = GetLastError();
            if (delay > 80 || (error != ERROR_ACCESS_DENIED && error != ERROR_SHARING_VIOLATION &&
                              error != ERROR_LOCK_VIOLATION)) FileError(error, "Replace pin store");
            // Another process may still hold a read handle to the old snapshot.
            Sleep(delay);
        }
    } catch (...) {
        file.reset();
        DeleteFileW(temporary.c_str());
        throw;
    }
}

}  // namespace

constexpr size_t fileIdentityLength = 49;

void FormatFileIdentity(ULONGLONG volume, const FILE_ID_128& id,
                        std::array<wchar_t, fileIdentityLength>& identity) {
    constexpr wchar_t digits[] = L"0123456789abcdef";
    auto out = identity.begin();
    const auto appendByte = [&](BYTE byte) {
        *out++ = digits[byte >> 4];
        *out++ = digits[byte & 0xf];
    };
    for (int shift = 56; shift >= 0; shift -= 8) {
        appendByte(static_cast<BYTE>(volume >> shift));
    }
    *out++ = L':';
    for (const auto byte : id.Identifier) appendByte(byte);
}

Item ReadItem(const fs::path& path) {
    Item item{path.filename().native(), {}};
    const HANDLE raw = CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES,
                                   FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                   nullptr, OPEN_EXISTING,
                                   FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (raw == INVALID_HANDLE_VALUE) return item;
    const FileHandle file(raw, CloseHandle);
    FILE_ID_INFO info{};
    if (GetFileInformationByHandleEx(file.get(), FileIdInfo, &info, sizeof(info)) &&
        std::ranges::any_of(info.FileId.Identifier, [](BYTE byte) { return byte != 0; })) {
        std::array<wchar_t, fileIdentityLength> identity;
        FormatFileIdentity(info.VolumeSerialNumber, info.FileId, identity);
        item.identity.assign(identity.begin(), identity.end());
    }
    return item;
}

class PinStore {
public:
    explicit PinStore(fs::path path) : path_(std::move(path)) {}

    static fs::path DefaultPath() {
        std::wstring path(32768, L'\0');
        const auto length = Wh_GetModStoragePath(path.data(), path.size());
        if (length == 0 || length >= path.size()) {
            throw std::runtime_error("Cannot locate Windhawk mod storage");
        }
        path.resize(length);
        // Include room for the SID and the atomic replacement's temporary suffix on long paths.
        if (!path.starts_with(LR"(\\?\)") && !path.starts_with(LR"(\\.\)")) {
            const auto folder = fs::path(path).lexically_normal().make_preferred();
            if (!folder.is_absolute()) throw std::runtime_error("Windhawk mod storage path is relative");
            path = folder.native();
            path = path.starts_with(LR"(\\)") ? LR"(\\?\UNC\)" + path.substr(2) : LR"(\\?\)" + path;
        }

        SE_TOKEN_USER user{};
        DWORD size = 0;
        if (!GetTokenInformation(GetCurrentProcessToken(), TokenUser, &user, sizeof(user), &size)) {
            FileError(GetLastError(), "Read Explorer account SID");
        }
        PWSTR sidString = nullptr;
        if (!ConvertSidToStringSidW(user.TokenUser.User.Sid, &sidString)) {
            FileError(GetLastError(), "Format Explorer account SID");
        }
        const std::unique_ptr<wchar_t, decltype(&LocalFree)> sid(sidString, LocalFree);
        return fs::path(path) / (L"pins-" + std::wstring(sid.get()) + L".json");
    }

    std::vector<Item> ReadFolder(const fs::path& folder) const {
        const auto records = FindFolder(LoadSnapshot(), FolderKey(folder));
        return records ? *records : std::vector<Item>{};
    }

    void PrimeCache() const { LoadSnapshot(); }

    std::shared_ptr<const std::vector<Item>> CachedFolder(const std::wstring& key) const {
        std::shared_ptr<const Folders> folders;
        {
            const std::scoped_lock lock(cache_->mutex);
            folders = cache_->folders;
        }
        return FindFolder(std::move(folders), key);
    }

    bool SetPinned(const fs::path& folder, const Item& item, bool pinned) const {
        const auto key = FolderKey(folder);
        CheckItem(item);
        fs::create_directories(path_.parent_path());
        const auto lock = LockForWriting(path_);
        auto data = ReadFolders(path_);
        auto& entries = data[key];
        const auto match = std::ranges::find(entries, item.name, &Item::name);
        // The selection was resolved before acquiring the interprocess lock.
        // A newer pin can now own the same name, including after a rename.
        if (pinned) {
            if (match != entries.end()) return false;
            entries.push_back(item);
        } else {
            if (match == entries.end() || *match != item) return false;
            entries.erase(match);
            if (entries.empty()) data.erase(key);
        }
        ReplacePinFile(path_, WriteJson(data));
        return true;
    }

private:
    struct FileVersion {
        DWORD volume, indexHigh, indexLow, writeHigh, writeLow, sizeHigh, sizeLow;
        bool operator==(const FileVersion&) const = default;
    };

    struct ReadCache {
        std::mutex readMutex;
        std::mutex mutex;
        std::optional<FileVersion> version;
        std::shared_ptr<const Folders> folders;
    };

    static std::shared_ptr<const std::vector<Item>> FindFolder(std::shared_ptr<const Folders> folders,
                                                               const std::wstring& key) {
        if (!folders) return {};
        const auto found = folders->find(key);
        if (found == folders->end()) return {};
        return {std::move(folders), &found->second};
    }

    std::shared_ptr<const Folders> LoadSnapshot() const {
        const std::scoped_lock readLock(cache_->readMutex);
        const auto file = OpenPinFile(path_);
        std::optional<FileVersion> version;
        BY_HANDLE_FILE_INFORMATION info{};
        if (file && GetFileInformationByHandle(file.get(), &info)) {
            version = FileVersion{info.dwVolumeSerialNumber, info.nFileIndexHigh, info.nFileIndexLow,
                                  info.ftLastWriteTime.dwHighDateTime, info.ftLastWriteTime.dwLowDateTime,
                                  info.nFileSizeHigh, info.nFileSizeLow};
        }
        if (version && cache_->version == version) {
            const std::scoped_lock lock(cache_->mutex);
            return cache_->folders;
        }
        auto folders = std::make_shared<const Folders>(file ? ParseFolders(file.get()) : Folders{});
        const std::scoped_lock lock(cache_->mutex);
        cache_->version = version;
        return cache_->folders = std::move(folders);
    }

    fs::path path_;
    std::shared_ptr<ReadCache> cache_ = std::make_shared<ReadCache>();
};

// Resolves one visible item per stored pin. Reserve names for all pins before
// following identities so a replacement at an existing name keeps its pin.
std::vector<std::optional<size_t>> ResolvePins(std::span<const Item> pins, std::span<const Item> items) {
    std::vector<std::optional<size_t>> resolved(pins.size());
    std::vector<bool> used(items.size());
    const auto resolveUnique = [&](auto matches) {
        for (size_t pin = 0; pin < pins.size(); ++pin) {
            if (resolved[pin]) continue;
            std::optional<size_t> match;
            for (size_t item = 0; item < items.size(); ++item) {
                if (!matches(pins[pin], items[item])) continue;
                if (match) {
                    match.reset();
                    break;
                }
                match = item;
            }
            if (match && !used[*match]) {
                used[*match] = true;
                resolved[pin] = match;
            }
        }
    };
    resolveUnique([](const Item& pin, const Item& item) { return pin.name == item.name; });
    resolveUnique([](const Item& pin, const Item& item) {
        return CompareNames(pin.name, item.name) == CSTR_EQUAL;
    });
    resolveUnique([](const Item& pin, const Item& item) {
        return !pin.identity.empty() && pin.identity == item.identity;
    });
    return resolved;
}

struct ExplorerSelection {
    fs::path folder;
    fs::path item;
};

enum class PinAction { Pin, Unpin };

namespace {

std::optional<fs::path> FileSystemPath(PCIDLIST_ABSOLUTE id) {
    if (!id) return std::nullopt;
    PWSTR rawName = nullptr;
    const HRESULT nameResult = SHGetNameFromIDList(id, SIGDN_FILESYSPATH, &rawName);
    const std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> name(rawName, CoTaskMemFree);
    if (FAILED(nameResult) || !name) return std::nullopt;

    fs::path path(name.get());
    if (!path.is_absolute()) return std::nullopt;
    return path;
}

std::optional<fs::path> FileSystemFolderPath(IPersistFolder2& folder) {
    PIDLIST_ABSOLUTE rawFolder = nullptr;
    const HRESULT result = folder.GetCurFolder(&rawFolder);
    const std::unique_ptr<std::remove_pointer_t<PIDLIST_ABSOLUTE>, decltype(&CoTaskMemFree)>
        folderId(rawFolder, CoTaskMemFree);
    return SUCCEEDED(result) ? FileSystemPath(folderId.get()) : std::nullopt;
}

}  // namespace

std::optional<fs::path> SingleFileSystemItem(IShellItemArray* selected) {
    using Microsoft::WRL::ComPtr;
    DWORD count = 0;
    if (!selected || FAILED(selected->GetCount(&count)) || count != 1) return std::nullopt;
    ComPtr<IShellItem> item;
    if (FAILED(selected->GetItemAt(0, &item)) || !item) return std::nullopt;
    PWSTR rawItem = nullptr;
    const HRESULT itemResult = item->GetDisplayName(SIGDN_FILESYSPATH, &rawItem);
    const std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> itemName(rawItem, CoTaskMemFree);
    if (FAILED(itemResult) || !itemName) return std::nullopt;
    fs::path itemPath(itemName.get());
    if (!itemPath.is_absolute() || !itemPath.has_filename()) return std::nullopt;
    return itemPath;
}

std::optional<ExplorerSelection> CaptureSingleSelection(IFolderView2& view) {
    using Microsoft::WRL::ComPtr;
    ComPtr<IShellItemArray> selected;
    if (view.GetSelection(FALSE, &selected) != S_OK) return std::nullopt;
    auto item = SingleFileSystemItem(selected.Get());
    if (!item) return std::nullopt;
    ComPtr<IPersistFolder2> folder;
    if (FAILED(view.GetFolder(IID_PPV_ARGS(&folder))) || !folder) return std::nullopt;
    auto folderPath = FileSystemFolderPath(*folder.Get());
    if (!folderPath || CompareNames(FolderKey(item->parent_path()), FolderKey(*folderPath)) != CSTR_EQUAL) {
        return std::nullopt;
    }
    return ExplorerSelection{std::move(*folderPath), std::move(*item)};
}

using PinNames = std::set<std::wstring, std::less<>>;

namespace {

struct SelectionPin {
    Item item;
    std::optional<Item> stored;
    std::shared_ptr<PinNames> resolved{};
};

// Cancel speculative lookups between filesystem calls. Never use a partial
// scan to decide a pin write, or interrupt a command already accepted by the UI.
std::atomic_bool stopping{};
struct ScanCancelled {};

void CheckScan() {
    if (stopping.load(std::memory_order_relaxed)) throw ScanCancelled{};
}

// Call off the Explorer UI thread. This reads the store and may scan the folder.
SelectionPin InspectSelection(const PinStore& store, const ExplorerSelection& selection,
                              std::optional<PinAction> write = std::nullopt) {
    if (!write) CheckScan();
    const auto pins = store.ReadFolder(selection.folder);
    const auto name = selection.item.filename().native();
    const auto exact = std::ranges::find(pins, name, &Item::name);
    if (exact != pins.end()) return {{name, {}}, *exact};

    const bool hasIdentityPin = std::ranges::any_of(pins, [](const Item& pin) { return !pin.identity.empty(); });
    if (!write) CheckScan();
    auto item = write == PinAction::Pin || hasIdentityPin ? ReadItem(selection.item) : Item{name, {}};
    const bool possibleRename = !item.identity.empty() &&
        std::ranges::find(pins, item.identity, &Item::identity) != pins.end();
    const bool possibleCaseMatch = std::ranges::any_of(pins, [&](const Item& pin) {
        return CompareNames(pin.name, item.name) == CSTR_EQUAL;
    });
    if (!possibleRename && !possibleCaseMatch) return {std::move(item), std::nullopt};

    // Only an alias candidate needs a directory scan. A surviving old name
    // or an ambiguous file identity must not bind the old record to this item.
    std::vector<Item> entries;
    std::optional<size_t> selectedIndex;
    for (const auto& entry : fs::directory_iterator(selection.folder)) {
        if (!write) CheckScan();
        const auto entryName = entry.path().filename().native();
        if (entryName == item.name) {
            selectedIndex = entries.size();
            entries.push_back(item);
        } else if (possibleRename) {
            entries.push_back(ReadItem(entry.path()));
        } else {
            entries.push_back({entryName, {}});
        }
    }
    if (selectedIndex) {
        const auto matches = ResolvePins(pins, entries);
        const auto match = std::ranges::find(matches, selectedIndex);
        SelectionPin result{std::move(item), std::nullopt};
        if (match != matches.end()) result.stored = pins[static_cast<size_t>(match - matches.begin())];
        if (possibleRename) {
            // We already scanned the folder. Keep all resolved names so that
            // A -> B -> C cannot leave the intermediate B in the menu cache.
            result.resolved = std::make_shared<PinNames>();
            for (const auto& index : matches) {
                if (index) result.resolved->insert(std::move(entries[*index].name));
            }
        }
        return result;
    }
    return {std::move(item), std::nullopt};
}

}  // namespace

using PinNamesSnapshot = std::shared_ptr<const PinNames>;
using FindFolderPins = PinNamesSnapshot (*)(const fs::path&);
using IsPinFolder = bool (*)(IUnknown&);

bool ReadDirectoryIdentities(const fs::path& folder, std::span<const Item> pins, std::vector<Item>& entries) {
    CheckScan();
    const auto raw = CreateFileW(folder.c_str(), FILE_LIST_DIRECTORY | FILE_READ_ATTRIBUTES,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                 OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (raw == INVALID_HANDLE_VALUE) return false;
    const FileHandle directory(raw, CloseHandle);
    FILE_ID_INFO identity{};
    if (!GetFileInformationByHandleEx(directory.get(), FileIdInfo, &identity, sizeof(identity))) return false;

    std::set<std::wstring_view> pinnedIds;
    for (const auto& pin : pins) {
        if (!pin.identity.empty()) pinnedIds.insert(pin.identity);
    }

    alignas(FILE_ID_EXTD_DIR_INFO) std::array<std::byte, 64 * 1024> buffer;
    auto query = FileIdExtdDirectoryRestartInfo;
    while (GetFileInformationByHandleEx(directory.get(), query, buffer.data(), buffer.size())) {
        query = FileIdExtdDirectoryInfo;
        size_t offset = 0;
        while (true) {
            CheckScan();
            constexpr size_t headerSize = offsetof(FILE_ID_EXTD_DIR_INFO, FileName);
            const size_t remaining = buffer.size() - offset;
            if (remaining < headerSize) return false;
            const auto entry = reinterpret_cast<const FILE_ID_EXTD_DIR_INFO*>(buffer.data() + offset);
            const size_t entrySize = entry->NextEntryOffset ? entry->NextEntryOffset : remaining;
            if (entrySize < headerSize || entrySize > remaining ||
                entrySize % alignof(FILE_ID_EXTD_DIR_INFO) ||
                entry->FileNameLength % sizeof(wchar_t) || entry->FileNameLength > entrySize - headerSize) {
                return false;
            }
            const std::wstring_view name(entry->FileName, entry->FileNameLength / sizeof(wchar_t));
            if (name != L"." && name != L"..") {
                std::array<wchar_t, fileIdentityLength> id;
                FormatFileIdentity(identity.VolumeSerialNumber, entry->FileId, id);
                // Verify possible aliases through the same handle-based lookup
                // used for a selected item. Some providers omit directory IDs.
                if (pinnedIds.contains(std::wstring_view(id.data(), id.size())) ||
                    std::ranges::all_of(entry->FileId.Identifier, [](BYTE byte) { return byte == 0; })) {
                    entries.push_back(ReadItem(folder / name));
                } else {
                    entries.push_back({std::wstring(name), {}});
                }
            }
            if (!entry->NextEntryOffset) break;
            offset += entrySize;
        }
    }
    return GetLastError() == ERROR_NO_MORE_FILES;
}

enum class NameLookup { Exact, Missing, Different, Unavailable };

NameLookup CheckExactName(const fs::path& folder, const std::wstring& name) {
    CheckScan();
    WIN32_FIND_DATAW found{};
    HANDLE search = FindFirstFileW((folder / name).c_str(), &found);
    if (search == INVALID_HANDLE_VALUE) {
        return GetLastError() == ERROR_FILE_NOT_FOUND ? NameLookup::Missing : NameLookup::Unavailable;
    }
    FindClose(search);
    return name == found.cFileName ? NameLookup::Exact : NameLookup::Different;
}

PinNames ReadExactPinNames(std::span<const Item> pins, const fs::path& folder) {
    PinNames names;
    for (const auto& pin : pins) {
        if (CheckExactName(folder, pin.name) == NameLookup::Exact) names.insert(pin.name);
    }
    return names;
}

PinNames ResolvePinAliases(std::span<const Item> pins, const fs::path& folder, const PinNames& exactNames) {
    // Only a missing exact name needs enumeration and possible identity lookup.
    const bool lookUpIdentities = std::ranges::any_of(pins, [&](const Item& pin) {
        return !pin.identity.empty() && !exactNames.contains(pin.name);
    });
    std::vector<Item> entries;
    if (!lookUpIdentities || !ReadDirectoryIdentities(folder, pins, entries)) {
        CheckScan();
        entries.clear();
        std::error_code error;
        for (fs::directory_iterator entry(folder, error), end; !error && entry != end; entry.increment(error)) {
            CheckScan();
            if (lookUpIdentities) {
                entries.push_back(ReadItem(entry->path()));
            } else {
                entries.push_back({entry->path().filename().native(), {}});
            }
        }
        if (error) return exactNames;
    }
    PinNames names;
    for (const auto& index : ResolvePins(pins, entries)) {
        if (index) names.insert(std::move(entries[*index].name));
    }
    return names;
}

namespace {

using CompareViewItems = int (*)(const void*, const void*, void*);
using GetComparedItem = HRESULT (*)(IUnknown*, const void*, IShellFolder*, void*, REFIID, void**);
using RunViewSort = BOOL (*)(void*);

std::wstring_view LeafName(std::wstring_view path) {
    const auto separator = path.find_last_of(L"\\/");
    return separator == std::wstring_view::npos ? path : path.substr(separator + 1);
}

// Keep the folder snapshot for one synchronous sort. The request stays opaque.
class SortPins {
public:
    SortPins(FindFolderPins findPins, IsPinFolder allowed)
        : findPins_(findPins), allowed_(allowed), previous_(std::exchange(current, this)) {}
    ~SortPins() { current = previous_; }
    SortPins(const SortPins&) = delete;
    SortPins& operator=(const SortPins&) = delete;

    bool Needed() const { return !storeDenied_ && (!folder_ || (names_ && !names_->empty())); }

    bool AllowStore(IUnknown* store, IShellFolder* folder, bool (*allowed)(IUnknown*, IShellFolder*)) {
        if (!storeDenied_ && store != store_) {
            store_ = store;
            storeDenied_ = !allowed(store, folder);
        }
        return !storeDenied_;
    }

    const PinNames* ForFolder(IShellFolder& folder) {
        if (storeDenied_) return nullptr;
        if (folder_.Get() != &folder) {
            folder_ = &folder;
            names_.reset();
            pinnedItems_.clear();
            try {
                if (allowed_ && !allowed_(folder)) return nullptr;
                Microsoft::WRL::ComPtr<IPersistFolder2> parent;
                if (SUCCEEDED(folder_.As(&parent))) {
                    if (const auto path = FileSystemFolderPath(*parent.Get())) names_ = findPins_(*path);
                }
            } catch (...) {
                // Keep the stock order if the folder snapshot is unavailable.
            }
        }
        return names_.get();
    }

    bool IsPinned(PCUITEMID_CHILD id) {
        if (!id) return false;
        // The sort can move keys between slots. Cache by the child PIDL's
        // bytes, whose identity remains stable when the keys move.
        const std::string_view key(reinterpret_cast<const char*>(id), ILGetSize(id));
        if (const auto found = pinnedItems_.find(key); found != pinnedItems_.end()) return found->second;
        STRRET display{};
        if (FAILED(folder_->GetDisplayNameOf(id, SHGDN_INFOLDER | SHGDN_FORPARSING, &display))) return false;
        PWSTR raw = nullptr;
        const auto status = StrRetToStrW(&display, id, &raw);
        const std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> name(raw, CoTaskMemFree);
        if (FAILED(status) || !name) return false;
        const bool pinned = names_->contains(LeafName(name.get()));
        if (pinnedItems_.size() < 4096) pinnedItems_.emplace(std::string(key), pinned);
        return pinned;
    }

    inline static thread_local SortPins* current = nullptr;

private:
    struct PidlHash {
        using is_transparent = void;
        size_t operator()(std::string_view key) const { return std::hash<std::string_view>{}(key); }
    };

    FindFolderPins findPins_;
    IsPinFolder allowed_;
    SortPins* previous_;
    IUnknown* store_{};
    bool storeDenied_{};
    Microsoft::WRL::ComPtr<IShellFolder> folder_;
    PinNamesSnapshot names_;
    std::unordered_map<std::string, bool, PidlHash, std::equal_to<>> pinnedItems_;
};

[[maybe_unused]] BOOL RunSortWithPins(FindFolderPins findPins, RunViewSort original, void* request,
                                      IsPinFolder allowed = nullptr) {
    const SortPins scope(findPins, allowed);
    return original(request);
}

struct ChildId : IUnknown {
    virtual PCUITEMID_CHILD STDMETHODCALLTYPE GetPtr() = 0;
};

struct ViewComparison {
    const void* left;
    const void* right;
    Microsoft::WRL::ComPtr<IShellFolder> folder;
    Microsoft::WRL::ComPtr<ChildId> leftId;
    Microsoft::WRL::ComPtr<ChildId> rightId;
    inline static thread_local ViewComparison* current = nullptr;
};

[[maybe_unused]] HRESULT GetComparedItemWithPins(GetComparedItem original, IUnknown* store, const void* key,
                                                 IShellFolder* folder, void* viewState, REFIID iid, void** output) {
    const auto result = original(store, key, folder, viewState, iid, output);
    constexpr GUID childIdInterface{0xc412bf5b, 0x91ea, 0x4904, {0xb3, 0x4a, 0x85, 0x55, 0x04, 0xfb, 0xbf, 0x0b}};
    const auto comparison = ViewComparison::current;
    if (comparison && iid == childIdInterface && SUCCEEDED(result) && output && *output && folder &&
        (key == comparison->left || key == comparison->right)) {
        if (!comparison->folder) comparison->folder = folder;
        if (comparison->folder.Get() == folder) {
            auto& child = key == comparison->left ? comparison->leftId : comparison->rightId;
            child = static_cast<ChildId*>(*output);
        }
    }
    return result;
}

[[maybe_unused]] int CompareWithPins(CompareViewItems original, const void* left, const void* right, void* context) {
    const auto pins = SortPins::current;
    if (!pins || !pins->Needed()) return original(left, right, context);
    ViewComparison comparison{left, right, {}, {}, {}};
    int stock;
    {
        struct RestoreComparison {
            ViewComparison* previous;
            ~RestoreComparison() { ViewComparison::current = previous; }
        } restore{std::exchange(ViewComparison::current, &comparison)};
        stock = original(left, right, context);
    }
    if (!comparison.folder || !comparison.leftId || !comparison.rightId) return stock;
    try {
        const auto* names = pins->ForFolder(*comparison.folder.Get());
        if (!names || names->empty()) return stock;
        const bool pinnedLeft = pins->IsPinned(comparison.leftId->GetPtr());
        const bool pinnedRight = pins->IsPinned(comparison.rightId->GetPtr());
        if (pinnedLeft != pinnedRight) return pinnedLeft ? -1 : 1;
    } catch (...) {
        // A pin lookup failure leaves the native comparison result intact.
    }
    return stock;
}

constexpr DWORD pinnedGroupId = 0x56494e50;

struct GroupList : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAt(UINT index, IUnknown** group) = 0;
};

using GroupBatch = HRESULT (*)(const unsigned char*, void*);
using AssignGroup = HRESULT (*)(IUnknown*, IUnknown*, REFPROPERTYKEY, IShellFolder2*, DWORD);
using GroupInfo = HRESULT (*)(IUnknown*, DWORD, IUnknown**);
using ApplyGroups = HRESULT (*)(const unsigned char*, GroupList*, UINT*);
using SetGrouping = HRESULT (*)(IFolderView2*, REFPROPERTYKEY, BOOL);
using RegisterGroup = HRESULT (*)(IUnknown*, DWORD);
using MakeGroup = HRESULT (*)(DWORD, UINT64, const PROPERTYKEY*, DWORD, IUnknown*, PCWSTR, IUnknown**);
using ReadGroupValue = HRESULT (*)(IUnknown*, REFPROPERTYKEY, PROPVARIANT*);
using WriteGroupValue = HRESULT (*)(IUnknown*, REFPROPERTYKEY, const PROPVARIANT&, DWORD);
using GetGroupAt = HRESULT (*)(GroupList*, UINT, IUnknown**);
using GetGroupId = HRESULT (*)(IUnknown*, DWORD*);

struct NativeGrouping {
    GroupBatch batch;
    AssignGroup assign;
    GroupInfo rangeInfo;
    GroupInfo textInfo;
    ApplyGroups apply;
    SetGrouping setGrouping;
    RegisterGroup remember;
    MakeGroup make;
    void* rangeCategory;
    void* textCategory;
    ReadGroupValue readValue;
    WriteGroupValue writeValue;
    GetGroupAt getGroupAt;
};

struct PinText {
    PCWSTR pin;
    PCWSTR unpin;
    PCWSTR group;
};

PinText LocalizedPinText(LANGID language) {
    switch (PRIMARYLANGID(language)) {
        case LANG_RUSSIAN:
            return {L"Закрепить объект сверху", L"Открепить из верхней области", L"Закрепленные"};
        case LANG_SPANISH:
            return {L"Anclar arriba", L"Desanclar de la parte superior", L"Anclados"};
        case LANG_GERMAN:
            return {L"Oben anheften", L"Anheftung oben lösen", L"Angeheftet"};
        case LANG_PORTUGUESE:
            if (SUBLANGID(language) == SUBLANG_PORTUGUESE_BRAZILIAN) {
                return {L"Fixar no topo", L"Desafixar do topo", L"Fixados"};
            }
            break;
        case LANG_CHINESE:
            if (SUBLANGID(language) == SUBLANG_CHINESE_SIMPLIFIED) {
                return {L"置顶", L"取消置顶", L"已固定"};
            }
            break;
    }
    return {L"Pin to top", L"Unpin from top", L"Pinned"};
}

// A grouping worker runs synchronously inside its batch. Each view gets its
// own snapshot, including when Explorer groups the same folder in two tabs.
class GroupingPins {
public:
    GroupingPins(FindFolderPins findPins, IsPinFolder allowed)
        : findPins_(findPins), allowed_(allowed), previous_(std::exchange(current_, this)) {}
    ~GroupingPins() { current_ = previous_; }
    GroupingPins(const GroupingPins&) = delete;
    GroupingPins& operator=(const GroupingPins&) = delete;

    static const PinNames* ForFolder(IShellFolder2* folder) {
        if (!current_ || !folder) return nullptr;
        if (current_->folder_.Get() != folder) current_->ReadFolder(folder);
        return current_->names_.get();
    }

private:
    void ReadFolder(IShellFolder2* folder) {
        folder_ = folder;
        names_.reset();
        try {
            if (allowed_ && !allowed_(*folder)) return;
            Microsoft::WRL::ComPtr<IPersistFolder2> source;
            if (SUCCEEDED(folder->QueryInterface(IID_PPV_ARGS(&source))) && source) {
                if (const auto path = FileSystemFolderPath(*source.Get())) names_ = findPins_(*path);
            }
        } catch (...) {
            // Keep the shell's groups if the folder or store cannot be read.
        }
    }

    inline static thread_local GroupingPins* current_ = nullptr;
    FindFolderPins findPins_;
    IsPinFolder allowed_;
    GroupingPins* previous_;
    Microsoft::WRL::ComPtr<IShellFolder2> folder_;
    PinNamesSnapshot names_;
};

[[maybe_unused]] HRESULT GroupWithPins(FindFolderPins findPins, GroupBatch original,
                                        const unsigned char* batch, void* result, IsPinFolder allowed = nullptr) {
    const GroupingPins scope(findPins, allowed);
    return original(batch, result);
}

bool IsPinnedGroupItem(ReadGroupValue read, IUnknown* row, const PinNames& names) {
    PROPVARIANT path{};
    const HRESULT result = read(row, PKEY_ParsingPath, &path);
    const bool pinned = SUCCEEDED(result) && path.vt == VT_LPWSTR && path.pwszVal &&
                        names.contains(LeafName(path.pwszVal));
    PropVariantClear(&path);
    return pinned;
}

[[maybe_unused]] HRESULT AssignWithPins(const NativeGrouping& api, IUnknown* category, IUnknown* row,
                                        REFPROPERTYKEY property, IShellFolder2* context, DWORD flags) {
    const auto* names = GroupingPins::ForFolder(context);
    if (!names || names->empty() || !row || !category) return api.assign(category, row, property, context, flags);
    const auto categoryMethod = (*reinterpret_cast<void***>(category))[6];
    const auto rowMethods = *reinterpret_cast<void***>(row);
    const auto read = reinterpret_cast<ReadGroupValue>(rowMethods[3]);
    const auto set = reinterpret_cast<WriteGroupValue>(rowMethods[5]);
    if ((categoryMethod != api.rangeCategory && categoryMethod != api.textCategory) ||
        (api.readValue && read != api.readValue) || (api.writeValue && set != api.writeValue) ||
        !IsPinnedGroupItem(read, row, *names)) return api.assign(category, row, property, context, flags);
    PROPVARIANT group{};
    group.vt = VT_UI4;
    group.ulVal = pinnedGroupId;
    const auto result = set(row, property, group, flags);
    return SUCCEEDED(result) ? api.remember(category, pinnedGroupId) : result;
}

std::atomic<GetGroupId const*> pinnedGroupMethods{};

[[maybe_unused]] HRESULT GroupInfoWithPins(MakeGroup make, GroupInfo original, IUnknown* category,
                                           DWORD group, IUnknown** output) {
    if (group != pinnedGroupId) return original(category, group, output);
    Microsoft::WRL::ComPtr<IObjectWithPropertyKey> source;
    PROPERTYKEY property{};
    if (FAILED(category->QueryInterface(IID_PPV_ARGS(&source))) || !source || FAILED(source->GetPropertyKey(&property))) {
        return original(category, group, output);
    }
    const auto result = make(group, 0, &property, 0, nullptr, LocalizedPinText(GetUserDefaultUILanguage()).group, output);
    if (SUCCEEDED(result) && *output) {
        // The shell factory supplies a native ICategoryDescription. Only use
        // GetId on descriptions with the same interface implementation.
        pinnedGroupMethods.store(*reinterpret_cast<GetGroupId const* const*>(*output), std::memory_order_release);
    }
    return result;
}

bool IsPinnedGroup(IUnknown& group) {
    const auto methods = pinnedGroupMethods.load(std::memory_order_acquire);
    if (!methods || *reinterpret_cast<GetGroupId const* const*>(&group) != methods) return false;
    DWORD id = 0;
    return SUCCEEDED(methods[3](&group, &id)) && id == pinnedGroupId;
}

class GroupOrder {
public:
    explicit GroupOrder(GroupList* groups) : groups_(groups), previous_(std::exchange(current_, this)) {}
    ~GroupOrder() { current_ = previous_; }
    GroupOrder(const GroupOrder&) = delete;
    GroupOrder& operator=(const GroupOrder&) = delete;

    void PinFirst(UINT pinned, UINT count) {
        pinned_ = pinned;
        count_ = count;
    }

    static UINT Index(GroupList* groups, UINT index) {
        if (!current_ || current_->groups_ != groups || index >= current_->count_) return index;
        return current_->Remap(index);
    }

private:
    UINT Remap(UINT index) {
        // Explorer starts at either end of the array, depending on its group order.
        if (!first_) first_ = index;
        const UINT target = *first_;
        if (target != 0 && target != count_ - 1) return index;
        if (index == target) return pinned_;
        const UINT withoutPinned = index - (index > target ? 1 : 0);
        return withoutPinned + (withoutPinned >= pinned_ ? 1 : 0);
    }

    inline static thread_local GroupOrder* current_ = nullptr;
    GroupList* groups_;
    GroupOrder* previous_;
    UINT pinned_ = 0;
    UINT count_ = 0;
    std::optional<UINT> first_;
};

[[maybe_unused]] HRESULT ApplyWithPins(const NativeGrouping& api, const unsigned char* view, GroupList* groups,
                                       UINT* added) {
    const bool hasPinnedDescription = pinnedGroupMethods.load(std::memory_order_acquire) != nullptr;
    GroupOrder order(groups);
    UINT count = 0;
    if (hasPinnedDescription && groups && (*reinterpret_cast<GetGroupAt* const*>(groups))[4] == api.getGroupAt &&
        SUCCEEDED(groups->GetCount(&count)) && count > 1) {
        for (UINT i = 0; i < count; ++i) {
            Microsoft::WRL::ComPtr<IUnknown> group;
            if (FAILED(groups->GetAt(i, group.GetAddressOf())) || !group || !IsPinnedGroup(*group.Get())) continue;
            order.PinFirst(i, count);
            break;
        }
    }
    return api.apply(view, groups, added);
}

[[maybe_unused]] HRESULT SetGroupingWithPins(FindFolderPins findPins, SetGrouping target, SetGrouping original, IFolderView2* view,
                                             REFPROPERTYKEY key, BOOL ascending) {
    // CDefView can have multiple interface pointers. Check the public IFolderView2
    // slot before using other methods through the pointer from the native hook.
    constexpr size_t setGroupBySlot = 17;
    if (!view || (*reinterpret_cast<SetGrouping* const*>(view))[setGroupBySlot] != target) {
        return original(view, key, ascending);
    }
    PROPERTYKEY previous{};
    BOOL previousAscending = FALSE;
    const bool flips = view->GetGroupBy(&previous, &previousAscending) == S_OK &&
                       IsEqualPropertyKey(key, previous) && (ascending != FALSE) != (previousAscending != FALSE);
    Microsoft::WRL::ComPtr<IShellView> refresh;
    if (flips) {
        try {
            Microsoft::WRL::ComPtr<IPersistFolder2> folder;
            if (SUCCEEDED(view->GetFolder(IID_PPV_ARGS(&folder))) && folder) {
                if (const auto path = FileSystemFolderPath(*folder.Get())) {
                    if (const auto names = findPins(*path); names && !names->empty()) {
                        view->QueryInterface(IID_PPV_ARGS(&refresh));
                    }
                }
            }
        } catch (...) {
            // The direction change remains available if the store is unreadable.
        }
    }
    const auto result = original(view, key, ascending);
    // A direction-only change normally reverses cached groups. Rebuild the
    // pinned folder's presentation with the same grouping key and new order.
    if (SUCCEEDED(result) && refresh) refresh->Refresh();
    return result;
}

using DrawItemImage = HRESULT (*)(const unsigned char*, HDC, const RECT*);
using PaintFolderImage = void (*)(void*, HDC, const RECT*, const RECT*, RECT*, RECT*);
using ConstructImageRenderer = void* (*)(void*, IUnknown*, IUnknown*);
using DestroyImageRenderer = void (*)(void*);
using ReadImageValue = HRESULT (*)(IUnknown*, int, REFPROPERTYKEY, PROPVARIANT*, int*);
using DrawCachedIcon = HRESULT (*)(IUnknown*, IMAGELISTDRAWPARAMS*);
using FillCachedOverlay = HRESULT (*)(IUnknown*, IUnknown*, HRESULT, DWORD, const IMAGELISTDRAWPARAMS*, DWORD*);

struct ImageSource {
    IUnknown* services;
    IUnknown* item;
};

class ImageSources {
public:
    void Set(const void* renderer, ImageSource source) {
        const std::scoped_lock lock(mutex_);
        sources_.insert_or_assign(renderer, source);
    }

    bool Erase(const void* renderer) {
        const std::scoped_lock lock(mutex_);
        return sources_.erase(renderer) != 0;
    }

    std::optional<ImageSource> Find(const void* renderer) {
        const std::scoped_lock lock(mutex_);
        const auto found = sources_.find(renderer);
        return found == sources_.end() ? std::nullopt : std::optional(found->second);
    }

private:
    std::mutex mutex_;
    std::unordered_map<const void*, ImageSource> sources_;
};

struct ImageMethods {
    ReadImageValue readItem;
    ReadImageValue readFolderItem;
    DrawCachedIcon draw;
    FillCachedOverlay fill;
};

[[maybe_unused]] std::optional<fs::path> ItemImagePath(const ImageMethods& methods, const ImageSource& source) {
    if (!source.item) return std::nullopt;
    const auto read = reinterpret_cast<ReadImageValue>((*reinterpret_cast<void***>(source.item))[3]);
    if (!read || (read != methods.readItem && read != methods.readFolderItem)) return std::nullopt;
    PROPVARIANT path{};
    const std::unique_ptr<PROPVARIANT, decltype(&PropVariantClear)> cleanup(&path, PropVariantClear);
    int state = 0;
    if (FAILED(read(source.item, 0, PKEY_ParsingPath, &path, &state)) ||
        state != 1 || path.vt != VT_LPWSTR || !path.pwszVal) return std::nullopt;
    return fs::path(path.pwszVal);
}

class FolderImagePaintScope {
public:
    FolderImagePaintScope() : previous_(std::exchange(active_, true)) {}
    ~FolderImagePaintScope() { active_ = previous_; }
    FolderImagePaintScope(const FolderImagePaintScope&) = delete;
    FolderImagePaintScope& operator=(const FolderImagePaintScope&) = delete;

    static bool Active() { return active_; }

private:
    inline static thread_local bool active_ = false;
    bool previous_;
};

class ModuleWorkQueue {
public:
    bool Start() {
        const std::scoped_lock lock(mutex_);
        if (group_) return true;
        group_ = CreateThreadpoolCleanupGroup();
        if (!group_) return false;
        InitializeThreadpoolEnvironment(&environment_);
        SetThreadpoolCallbackCleanupGroup(&environment_, group_, nullptr);
        return true;
    }

    template <typename Job>
    bool Submit(Job job) {
        const std::scoped_lock lock(mutex_);
        if (!group_) return false;
        auto* context = new Job(std::move(job));
        if (TrySubmitThreadpoolCallback([](PTP_CALLBACK_INSTANCE, void* raw) noexcept {
                std::unique_ptr<Job> work(static_cast<Job*>(raw));
                const auto apartment = RoInitialize(RO_INIT_MULTITHREADED);
                try { (*work)(); } catch (...) {}
                work.reset();
                if (SUCCEEDED(apartment)) RoUninitialize();
            }, context, &environment_)) return true;
        delete context;
        return false;
    }

    void Stop() {
        PTP_CLEANUP_GROUP group;
        {
            const std::scoped_lock lock(mutex_);
            group = std::exchange(group_, nullptr);
        }
        if (!group) return;
        // Keep the DLL and storage alive until even a blocked I/O call has
        // returned. Pending writes must run to completion.
        const auto start = GetTickCount64();
        Wh_Log(L"Draining background pin operations");
        CloseThreadpoolCleanupGroupMembers(group, FALSE, nullptr);
        Wh_Log(L"Background pin operations finished in %llu ms", GetTickCount64() - start);
        CloseThreadpoolCleanupGroup(group);
        DestroyThreadpoolEnvironment(&environment_);
    }

private:
    std::mutex mutex_;
    PTP_CLEANUP_GROUP group_ = nullptr;
    TP_CALLBACK_ENVIRON environment_{};
};

ModuleWorkQueue moduleWork;

template <typename Job>
bool QueueModuleWork(Job job) {
    return moduleWork.Submit(std::move(job));
}

bool WindowHasClass(HWND window, PCWSTR expected) {
    wchar_t name[32]{};
    return GetClassNameW(window, name, ARRAYSIZE(name)) && std::wstring_view(name) == expected;
}

bool IsExplorerFolderWindow(HWND window) {
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    return process == GetCurrentProcessId() && IsWindowVisible(window) && WindowHasClass(window, L"CabinetWClass");
}

void RedrawExplorerItemIcons() {
    EnumWindows([](HWND window, LPARAM) -> BOOL {
        if (!IsExplorerFolderWindow(window)) return TRUE;
        EnumChildWindows(window, [](HWND child, LPARAM) -> BOOL {
            if (IsWindowVisible(child) && WindowHasClass(child, L"SHELLDLL_DefView")) {
                RedrawWindow(child, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
            }
            return TRUE;
        }, 0);
        return TRUE;
    }, 0);
}

class IndicatorPins {
public:
    std::optional<bool> Cached(const fs::path& item, bool allowPublished = false) {
        const auto folder = FolderKey(item.parent_path());
        const std::scoped_lock lock(mutex_);
        const auto found = folders_.find(folder);
        if (found == folders_.end()) return std::nullopt;
        auto& entry = found->second;
        const auto name = item.filename();
        // A write can rebuild this list from on-disk names before other
        // renamed pins are resolved. Only its own result is authoritative.
        const bool published = allowPublished &&
            std::ranges::find(entry.pendingNames, name.native()) != entry.pendingNames.end();
        if (!published && (!entry.ready || entry.expires <= GetTickCount64())) return std::nullopt;
        entry.lastUsed = ++sequence_;
        return entry.names->contains(name.native());
    }

    PinNamesSnapshot Snapshot(const PinStore& store, const fs::path& parent) {
        if (stopping || !parent.is_absolute()) return {};
        const auto folder = FolderKey(parent);
        const auto now = GetTickCount64();
        uint64_t request = 0;
        PinNamesSnapshot names;
        std::shared_ptr<const Resolution> previous;
        {
            const std::scoped_lock lock(mutex_);
            const auto entry = FindEntry(folder);
            if (!entry) return {};
            entry->lastUsed = ++sequence_;
            if (!entry->names) entry->names = StoredNames(store, folder);
            names = entry->names;
            if (!entry->request && entry->expires <= now) {
                if (pending_ < 4) {
                    request = entry->request = ++sequence_;
                    previous = entry->resolved;
                    ++pending_;
                } else {
                    waitingForCapacity_ = true;
                }
            }
        }
        if (request) {
            bool submitted = false;
            try {
                submitted = QueueModuleWork([this, store, parent, folder, request, names, previous = std::move(previous)] {
                    std::shared_ptr<const Resolution> resolved;
                    try { resolved = ResolveFolder(store, parent, previous); } catch (...) {}
                    bool onlyMissingNamesRemoved = false;
                    try {
                        onlyMissingNamesRemoved = resolved && !previous && names &&
                            IsMissingNamesOnly(parent, *names, *resolved->names);
                    } catch (...) {}
                    const auto completion = Complete(folder, request, std::move(resolved), onlyMissingNamesRemoved);
                    if (stopping) return;
                    if (completion.changed) {
                        SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, parent.c_str(), nullptr);
                    }
                    if (completion.changed || completion.retryWaiting) RedrawExplorerItemIcons();
                });
            } catch (...) {}
            if (!submitted && Complete(folder, request, {}).retryWaiting) RedrawExplorerItemIcons();
        }
        return names;
    }

    bool Contains(const PinStore& store, const fs::path& item) {
        if (!item.has_filename()) return false;
        const auto names = Snapshot(store, item.parent_path());
        return names && names->contains(item.filename().native());
    }

    PinAction Lookup(const PinStore& store, const ExplorerSelection& selection) {
        const auto revision = revision_.load();
        auto current = InspectSelection(store, selection);
        const auto name = selection.item.filename().native();
        const auto folder = FolderKey(selection.folder);
        // A selection lookup can identify a renamed pin before the next folder
        // scan. Share that answer with the classic menu, unless a write won.
        const bool pinned = current.stored.has_value();
        const auto action = pinned ? PinAction::Unpin : PinAction::Pin;
        const std::scoped_lock lock(mutex_);
        const auto found = folders_.find(folder);
        if (found != folders_.end() && found->second.revision > revision) return action;
        const auto names = found != folders_.end() ? found->second.names : nullptr;
        const bool renamed = pinned && current.stored->name != name && (!names || names->contains(current.stored->name));
        if (renamed || (names && names->contains(name) != pinned) ||
            (current.resolved && (!names || *names != *current.resolved))) {
            Publish(store, folder, name, current, pinned);
        }
        return action;
    }

    bool Apply(const PinStore& store, const ExplorerSelection& selection, PinAction action) {
        const bool pin = action == PinAction::Pin;
        const auto revision = revision_.load();
        auto current = InspectSelection(store, selection, action);
        if (current.stored.has_value() == pin) return false;
        const auto& record = pin ? current.item : *current.stored;
        const auto folder = FolderKey(selection.folder);
        const auto name = selection.item.filename().native();

        // Keep local commits and their publication in order. Never hold the
        // snapshot lock during file I/O or the interprocess lock wait.
        const std::scoped_lock writer(writeMutex_);
        if (!store.SetPinned(selection.folder, record, pin)) return false;
        const std::scoped_lock lock(mutex_);
        const auto found = folders_.find(folder);
        if (found != folders_.end() && found->second.revision > revision) current.resolved.reset();
        Publish(store, folder, name, current, pin);
        return true;
    }

    void Invalidate(const fs::path& parent) {
        const std::scoped_lock lock(mutex_);
        const auto found = folders_.find(FolderKey(parent));
        if (found != folders_.end()) {
            found->second.expires = 0;
            found->second.request = 0;
            found->second.pendingNames.clear();
        }
    }

private:
    // Called with mutex_ held. Keep existing snapshots immutable and reject
    // any background folder read started before the selected item was resolved.
    void Publish(const PinStore& store, const std::wstring& folder, const std::wstring& name,
                 SelectionPin& current, bool pinned) {
        auto* entry = FindEntry(folder);
        if (!entry) return;
        auto names = std::move(current.resolved);
        if (!names) names = entry->names ? std::make_shared<PinNames>(*entry->names) : StoredNames(store, folder);
        if (!names) names = std::make_shared<PinNames>();
        if (current.stored) names->erase(current.stored->name);
        if (pinned) names->insert(name);
        else names->erase(name);
        entry->names = std::move(names);
        entry->revision = ++revision_;
        entry->lastUsed = ++sequence_;
        entry->resolved.reset();
        // Several changes can arrive before a window handles its first refresh.
        // Bound this list even when no view requests a full folder snapshot.
        auto& pending = entry->pendingNames;
        std::erase(pending, name);
        if (pending.size() >= 64) pending.erase(pending.begin());
        pending.push_back(name);
        entry->expires = 0;
        entry->request = 0;
    }

    static std::shared_ptr<PinNames> StoredNames(const PinStore& store, const std::wstring& folder) {
        const auto records = store.CachedFolder(folder);
        if (!records) return {};
        auto names = std::make_shared<PinNames>();
        for (const auto& record : *records) names->insert(record.name);
        return names;
    }

    // A provisional name can also disappear because another process unpinned
    // an existing file, or because a name lookup failed. Refresh in both cases.
    static bool IsMissingNamesOnly(const fs::path& parent, const PinNames& before, const PinNames& after) {
        if (after.size() >= before.size() || !std::ranges::includes(before, after)) return false;
        return std::ranges::all_of(before, [&](const auto& name) {
            if (after.contains(name)) return true;
            return CheckExactName(parent, name) == NameLookup::Missing;
        });
    }

    using DirectoryVersion = std::array<DWORD, 4>;

    struct Resolution {
        std::vector<Item> records;
        PinNames exactNames;
        std::optional<DirectoryVersion> scannedVersion;
        ULONGLONG scannedAt;
        unsigned scansWithoutProgress;
        PinNamesSnapshot names;
    };

    static std::optional<DirectoryVersion> ReadDirectoryVersion(const fs::path& parent) {
        WIN32_FILE_ATTRIBUTE_DATA attributes{};
        if (!GetFileAttributesExW(parent.c_str(), GetFileExInfoStandard, &attributes) ||
            !(attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) return std::nullopt;
        return DirectoryVersion{attributes.ftCreationTime.dwHighDateTime, attributes.ftCreationTime.dwLowDateTime,
                                attributes.ftLastWriteTime.dwHighDateTime, attributes.ftLastWriteTime.dwLowDateTime};
    }

    static std::shared_ptr<const Resolution> ResolveFolder(const PinStore& store, const fs::path& parent,
                                                            const std::shared_ptr<const Resolution>& previous) {
        CheckScan();
        auto records = store.ReadFolder(parent);
        auto exactNames = ReadExactPinNames(records, parent);
        const bool sameInputs = previous && previous->records == records && previous->exactNames == exactNames;
        if (exactNames.size() == records.size()) {
            if (sameInputs) return previous;
            auto names = std::make_shared<const PinNames>(exactNames);
            return std::make_shared<const Resolution>(Resolution{std::move(records), std::move(exactNames),
                                                                 std::nullopt, 0, 0, std::move(names)});
        }

        // Allow a prompt scan after the first miss. Repeated misses back off
        // even in busy folders, while exact names are still checked each time.
        constexpr ULONGLONG retryMs[] = {5000, 5000, 10000, 20000, 40000, 60000};
        const unsigned misses = sameInputs ? previous->scansWithoutProgress : 0;
        CheckScan();
        const auto version = ReadDirectoryVersion(parent);
        const bool scanDue = !sameInputs || (misses < 2 && version != previous->scannedVersion) ||
            GetTickCount64() - previous->scannedAt >= retryMs[misses];
        if (!scanDue) {
            // A previously resolved alias that disappears needs a new identity lookup now.
            auto names = exactNames;
            bool lostAlias = false;
            for (const auto& name : *previous->names) {
                if (exactNames.contains(name)) continue;
                const auto lookup = CheckExactName(parent, name);
                if (lookup == NameLookup::Missing || lookup == NameLookup::Different) {
                    lostAlias = true;
                    break;
                }
                if (lookup == NameLookup::Exact) names.insert(name);
            }
            if (!lostAlias) {
                if (*previous->names == names) return previous;
                return std::make_shared<const Resolution>(Resolution{std::move(records), std::move(exactNames),
                    previous->scannedVersion, previous->scannedAt, previous->scansWithoutProgress,
                    std::make_shared<const PinNames>(std::move(names))});
            }
        }

        auto names = ResolvePinAliases(records, parent, exactNames);
        const auto& priorNames = sameInputs ? *previous->names : exactNames;
        const bool noProgress = names.size() < records.size() && names == priorNames;
        const unsigned nextMisses = noProgress ? std::min(misses + 1, static_cast<unsigned>(std::size(retryMs) - 1)) : 0;
        auto snapshot = previous && *previous->names == names ? previous->names
            : std::make_shared<const PinNames>(std::move(names));
        return std::make_shared<const Resolution>(Resolution{std::move(records), std::move(exactNames),
                                                             version, GetTickCount64(), nextMisses, std::move(snapshot)});
    }

    struct Entry {
        PinNamesSnapshot names;
        std::shared_ptr<const Resolution> resolved;
        ULONGLONG expires = 0;
        uint64_t request = 0;
        uint64_t lastUsed = 0;
        uint64_t revision = 0;
        bool ready = false;
        std::vector<std::wstring> pendingNames;
    };

    Entry* FindEntry(const std::wstring& folder) {
        if (const auto found = folders_.find(folder); found != folders_.end()) return &found->second;
        if (folders_.size() >= 64) {
            auto evict = folders_.end();
            for (auto entry = folders_.begin(); entry != folders_.end(); ++entry) {
                if (!entry->second.request &&
                    (evict == folders_.end() || entry->second.lastUsed < evict->second.lastUsed)) evict = entry;
            }
            if (evict == folders_.end()) return nullptr;
            folders_.erase(evict);
        }
        return &folders_.try_emplace(folder).first->second;
    }

    bool SetNames(Entry& entry, PinNamesSnapshot names) {
        const bool changed = entry.names ? entry.names != names && *entry.names != *names : !names->empty();
        entry.names = std::move(names);
        entry.expires = GetTickCount64() + 1000;
        entry.request = 0;
        entry.ready = true;
        return changed;
    }

    struct Completion {
        bool changed = false;
        bool retryWaiting = false;
    };

    Completion Complete(const std::wstring& folder, uint64_t request, std::shared_ptr<const Resolution> resolved,
                        bool onlyMissingNamesRemoved = false) {
        const std::scoped_lock lock(mutex_);
        --pending_;
        const bool retryWaiting = std::exchange(waitingForCapacity_, false);
        const auto found = folders_.find(folder);
        if (found == folders_.end() || found->second.request != request) return {false, retryWaiting};
        auto& entry = found->second;
        if (resolved) {
            const bool changed = SetNames(entry, resolved->names);
            entry.resolved = std::move(resolved);
            // An early menu snapshot may already match the final result, but
            // views drawn before it was published still need the refresh.
            const bool published = !entry.pendingNames.empty();
            entry.pendingNames.clear();
            return {published || (changed && !onlyMissingNamesRemoved), retryWaiting};
        }
        entry.request = 0;
        entry.expires = GetTickCount64() + 1000;
        entry.ready = false;
        return {false, retryWaiting};
    }

    std::mutex writeMutex_;
    std::atomic<uint64_t> revision_{};
    std::mutex mutex_;
    std::map<std::wstring, Entry, FolderLess> folders_;
    uint64_t sequence_ = 0;
    size_t pending_ = 0;
    bool waitingForCapacity_ = false;
};

HWND ExplorerFrameForPaint(HDC dc) {
    auto frame = GetAncestor(WindowFromDC(dc), GA_ROOT);
    if (!WindowHasClass(frame, L"CabinetWClass")) frame = GetActiveWindow();
    if (!WindowHasClass(frame, L"CabinetWClass")) {
        frame = nullptr;
        EnumThreadWindows(GetCurrentThreadId(), [](HWND candidate, LPARAM output) -> BOOL {
            if (!IsWindowVisible(candidate) || !WindowHasClass(candidate, L"CabinetWClass")) return TRUE;
            *reinterpret_cast<HWND*>(output) = candidate;
            return FALSE;
        }, reinterpret_cast<LPARAM>(&frame));
    }
    return frame && GetWindowThreadProcessId(frame, nullptr) == GetCurrentThreadId() ? frame : nullptr;
}

#ifndef EXPLORER_ITEM_PINS_TEST
HWND DialogViewForPaint(HDC dc);
#endif

struct IndicatorRetry {
    ULONGLONG time = 0;
    unsigned redraws = 0;

    void AfterFailure(HDC dc, ULONGLONG now) {
        constexpr DWORD delay = 60;
        const bool requestRedraw = redraws < 2;
        time = now + (requestRedraw ? delay : 1000);
        if (!requestRedraw) return;
        ++redraws;
        auto frame = ExplorerFrameForPaint(dc);
#ifndef EXPLORER_ITEM_PINS_TEST
        if (!frame) frame = DialogViewForPaint(dc);
#endif
        if (frame) {
            const auto thread = GetCurrentThreadId();
            QueueModuleWork([frame, thread] {
                Sleep(delay);
                if (GetWindowThreadProcessId(frame, nullptr) == thread) {
                    RedrawWindow(frame, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_INTERNALPAINT);
                }
            });
        }
    }
};

RECT VisibleBounds(int width, int height, auto visible) {
    RECT bounds{width, height, 0, 0};
    for (LONG y = 0; y < height; ++y) {
        for (LONG x = 0; x < width; ++x) {
            if (!visible(static_cast<size_t>(y) * width + x)) continue;
            bounds.left = std::min(bounds.left, x);
            bounds.top = std::min(bounds.top, y);
            bounds.right = std::max(bounds.right, x + 1);
            bounds.bottom = std::max(bounds.bottom, y + 1);
        }
    }
    return IsRectEmpty(&bounds) ? RECT{} : bounds;
}

using IconHandle = std::unique_ptr<std::remove_pointer_t<HICON>, decltype(&DestroyIcon)>;

struct NavigationPin {
    std::vector<DWORD> pixels;
    int width = 0;
    int height = 0;
};

NavigationPin LoadNavigationPin(HDC dc) {
    // The shell loads this icon group for pinned navigation items.
    constexpr int navigationPinResource = 5100;
    constexpr int originalSize = 256;
    constexpr DWORD resourceFlags = LOAD_LIBRARY_SEARCH_SYSTEM32 | LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE;
    const std::unique_ptr<std::remove_pointer_t<HMODULE>, decltype(&FreeLibrary)> module(
        LoadLibraryExW(L"imageres.dll", nullptr, resourceFlags), FreeLibrary);
    if (!module) return {};
    const IconHandle icon(static_cast<HICON>(LoadImageW(module.get(), MAKEINTRESOURCEW(navigationPinResource),
                                                      IMAGE_ICON, originalSize, originalSize, LR_DEFAULTCOLOR)), DestroyIcon);
    ICONINFO info{};
    if (!icon || !GetIconInfo(icon.get(), &info)) return {};
    const std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&DeleteObject)>
        color(info.hbmColor, DeleteObject), mask(info.hbmMask, DeleteObject);
    BITMAP size{};
    if (!color || !GetObjectW(color.get(), sizeof(size), &size) || size.bmWidth <= 0 || size.bmHeight <= 0) return {};
    const int width = size.bmWidth, height = size.bmHeight;

    BITMAPINFO bitmap{};
    bitmap.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bitmap.bmiHeader.biWidth = width;
    bitmap.bmiHeader.biHeight = -height;
    bitmap.bmiHeader.biPlanes = 1;
    bitmap.bmiHeader.biBitCount = 32;
    std::vector<DWORD> pixels(static_cast<size_t>(width) * height);
    if (GetDIBits(dc, color.get(), 0, height, pixels.data(), &bitmap, DIB_RGB_COLORS) != height) return {};
    auto ink = VisibleBounds(width, height, [&](size_t i) { return (pixels[i] >> 24) != 0; });
    if (IsRectEmpty(&ink)) {
        std::vector<DWORD> transparency(pixels.size());
        if (!mask || GetDIBits(dc, mask.get(), 0, height, transparency.data(), &bitmap, DIB_RGB_COLORS) != height) return {};
        for (size_t i = 0; i < pixels.size(); ++i) pixels[i] = transparency[i] & 0x00ffffff ? 0 : pixels[i] | 0xff000000;
        ink = VisibleBounds(width, height, [&](size_t i) { return (pixels[i] >> 24) != 0; });
    }
    if (IsRectEmpty(&ink)) return {};

    // Fit the navigation asset's visible pixels to the shortcut overlay footprint.
    NavigationPin pin{{}, ink.right - ink.left, ink.bottom - ink.top};
    pin.pixels.reserve(static_cast<size_t>(pin.width) * pin.height);
    for (int y = ink.top; y < ink.bottom; ++y) {
        const auto row = pixels.begin() + static_cast<size_t>(y) * width;
        for (int x = ink.left; x < ink.right; ++x) pin.pixels.push_back(row[x] >> 24 ? row[x] : 0);
    }
    return pin;
}

bool ScaleNavigationPin(NavigationPin& pin, int width, int height, void* buffer) {
    if (pin.width == width && pin.height == height) {
        std::ranges::copy(pin.pixels, static_cast<DWORD*>(buffer));
        return true;
    }
    Microsoft::WRL::ComPtr<IWICImagingFactory> imaging;
    Microsoft::WRL::ComPtr<IWICBitmap> source;
    Microsoft::WRL::ComPtr<IWICFormatConverter> premultiplied, straight;
    Microsoft::WRL::ComPtr<IWICBitmapScaler> scaler;
    constexpr UINT pixelBytes = sizeof(DWORD);
    const auto interpolation = width < pin.width ? WICBitmapInterpolationModeFant : WICBitmapInterpolationModeCubic;
    const auto convert = [&](IWICBitmapSource* input, REFWICPixelFormatGUID format, auto& output) {
        return SUCCEEDED(imaging->CreateFormatConverter(&output)) &&
               SUCCEEDED(output->Initialize(input, format, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom));
    };
    // Resample premultiplied colors to avoid fringes, then restore the straight alpha expected by HICON.
    return SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&imaging))) &&
           SUCCEEDED(imaging->CreateBitmapFromMemory(pin.width, pin.height, GUID_WICPixelFormat32bppBGRA,
                     pin.width * pixelBytes, static_cast<UINT>(pin.pixels.size()) * pixelBytes,
                     reinterpret_cast<BYTE*>(pin.pixels.data()), &source)) &&
           convert(source.Get(), GUID_WICPixelFormat32bppPBGRA, premultiplied) &&
           SUCCEEDED(imaging->CreateBitmapScaler(&scaler)) &&
           SUCCEEDED(scaler->Initialize(premultiplied.Get(), width, height, interpolation)) &&
           convert(scaler.Get(), GUID_WICPixelFormat32bppBGRA, straight) &&
           SUCCEEDED(straight->CopyPixels(nullptr, width * pixelBytes, width * height * pixelBytes, static_cast<BYTE*>(buffer)));
}

IconHandle CreateNavigationPinIcon(NavigationPin& pin, HDC dc, int width, int height) {
    BITMAPINFO bitmap{};
    bitmap.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bitmap.bmiHeader.biWidth = width;
    bitmap.bmiHeader.biHeight = -height;
    bitmap.bmiHeader.biPlanes = 1;
    bitmap.bmiHeader.biBitCount = 32;
    void* buffer = nullptr;
    const std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&DeleteObject)>
        color(CreateDIBSection(dc, &bitmap, DIB_RGB_COLORS, &buffer, nullptr, 0), DeleteObject);
    const std::vector<WORD> blankMask(static_cast<size_t>((width + 15) / 16) * height);
    const std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&DeleteObject)>
        mask(CreateBitmap(width, height, 1, 1, blankMask.data()), DeleteObject);
    if (!color || !mask || !ScaleNavigationPin(pin, width, height, buffer)) return {nullptr, DestroyIcon};
    ICONINFO pinInfo{TRUE, 0, 0, mask.get(), color.get()};
    return {CreateIconIndirect(&pinInfo), DestroyIcon};
}

int ShortcutOverlaySlot() {
    static std::atomic_int slot;
    if (const int cached = slot.load(std::memory_order_relaxed)) return cached;
    SHSTOCKICONINFO link{};
    link.cbSize = sizeof(link);
    Microsoft::WRL::ComPtr<IImageList> list;
    if (FAILED(SHGetStockIconInfo(SIID_LINK, SHGSI_SYSICONINDEX, &link)) ||
        FAILED(SHGetImageList(SHIL_SMALL, IID_PPV_ARGS(&list)))) return 0;
    for (int i = 1; i <= 15; ++i) {
        int index = -1;
        if (SUCCEEDED(list->GetOverlayImage(i, &index)) && index == link.iSysImageIndex) {
            slot.store(i, std::memory_order_relaxed);
            return i;
        }
    }
    return 0;
}

RECT MeasureShortcutOverlay(const ImageMethods& methods, ImageSource source, HDC dc, int width, int height) {
    const int slot = ShortcutOverlaySlot();
    if (!slot) return {};

    BITMAPINFO bitmap{};
    bitmap.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bitmap.bmiHeader.biWidth = width;
    bitmap.bmiHeader.biHeight = -height;
    bitmap.bmiHeader.biPlanes = 1;
    bitmap.bmiHeader.biBitCount = 32;
    void* buffer = nullptr;
    const std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&DeleteObject)>
        surface(CreateDIBSection(dc, &bitmap, DIB_RGB_COLORS, &buffer, nullptr, 0), DeleteObject);
    const std::unique_ptr<std::remove_pointer_t<HDC>, decltype(&DeleteDC)>
        canvas(CreateCompatibleDC(dc), DeleteDC);
    if (!surface || !canvas || !SelectObject(canvas.get(), surface.get())) return {};

    // Render a stock icon with and without the shell's link overlay. The native
    // compositor supplies the overlay footprint for this size, including rounding.
    IMAGELISTDRAWPARAMS params{};
    params.cbSize = sizeof(params);
    params.i = SIID_DOCNOASSOC;
    params.hdcDst = canvas.get();
    params.cx = width;
    params.cy = height;
    params.rgbBk = CLR_NONE;
    constexpr UINT nativeDrawStyle = 0x80000 | ILD_ASYNC | ILD_TRANSPARENT;
    const UINT overlayStyle = nativeDrawStyle | INDEXTOOVERLAYMASK(slot);
    const auto count = static_cast<size_t>(width) * height;
    auto* pixels = static_cast<DWORD*>(buffer);
    constexpr DWORD background = 0xff808080;
    const auto render = [&](UINT style) {
        std::fill_n(pixels, count, background);
        params.fStyle = style;
        const auto result = methods.draw(source.services, &params);
        GdiFlush();
        return result;
    };
    const auto overlayResult = render(overlayStyle);
    constexpr HRESULT missingOverlay = 0x10;
    if (SUCCEEDED(overlayResult) && (overlayResult & missingOverlay)) {
        // Use Explorer's own cache-miss path when this folder has no ready link overlay.
        constexpr DWORD loadOverlayOnly = 2;
        DWORD state = 0;
        if (source.item) methods.fill(source.services, source.item, overlayResult, loadOverlayOnly, &params, &state);
        GdiFlush();
    }
    if (FAILED(render(nativeDrawStyle))) return {};
    const std::vector<DWORD> plain(pixels, pixels + count);
    if (FAILED(render(overlayStyle))) return {};
    const auto bounds = VisibleBounds(width, height, [&](size_t i) {
        return ((pixels[i] ^ plain[i]) & 0x00ffffff) != 0;
    });
    // A placeholder icon can change while the overlay is loaded asynchronously.
    if (bounds.right > width / 2 || bounds.top < height / 2) return {};
    return bounds;
}

RECT ShortcutOverlayBounds(const ImageMethods& methods, ImageSource source, HDC dc, const RECT& icon) {
    const auto cache = source.services;
    const int width = icon.right - icon.left, height = icon.bottom - icon.top;
    if (!cache || width <= 0 || height <= 0 || width > 1024 || height > 1024) return {};
    const auto vtable = *reinterpret_cast<void** const*>(cache);
    if (vtable[16] != reinterpret_cast<void*>(methods.draw) ||
        vtable[17] != reinterpret_cast<void*>(methods.fill)) return {};
    struct Overlay {
        IUnknown* cache = nullptr;
        int width = 0;
        int height = 0;
        RECT bounds{};
        IndicatorRetry retry{};
    };
    static thread_local std::array<Overlay, 32> sizes;
    static thread_local size_t nextSize = 0;
    auto size = std::ranges::find_if(sizes, [&](const auto& entry) {
        return entry.cache == cache && entry.width == width && entry.height == height;
    });
    if (size == sizes.end()) {
        size = sizes.begin() + nextSize++ % sizes.size();
        *size = {cache, width, height};
    }
    const auto now = GetTickCount64();
    if (!IsRectEmpty(&size->bounds) || now < size->retry.time) return size->bounds;
    size->bounds = MeasureShortcutOverlay(methods, source, dc, width, height);
    if (IsRectEmpty(&size->bounds)) size->retry.AfterFailure(dc, now);
    return size->bounds;
}

struct NavigationPinCache {
    struct Image {
        int width = 0;
        int height = 0;
        IconHandle icon{nullptr, DestroyIcon};
        IndicatorRetry retry{};
    };
    std::mutex mutex;
    NavigationPin pin;
    IndicatorRetry retry{};
    std::array<Image, 8> sizes{};
    size_t nextSize = 0;
};

bool DrawPinnedIndicator(HDC dc, const RECT& icon, const RECT& shortcut, NavigationPinCache& asset, auto loadPin) {
    if (!dc || IsRectEmpty(&shortcut)) return false;
    const std::scoped_lock lock(asset.mutex);
    auto& pin = asset.pin;
    if (pin.pixels.empty()) {
        const auto now = GetTickCount64();
        if (now < asset.retry.time) return false;
        pin = loadPin(dc);
        if (pin.pixels.empty()) {
            asset.retry.AfterFailure(dc, now);
            return false;
        }
    }
    const int extent = std::min(shortcut.right - shortcut.left, shortcut.bottom - shortcut.top);
    const int nativeExtent = std::max(pin.width, pin.height);
    const int pinWidth = MulDiv(pin.width, extent, nativeExtent);
    const int pinHeight = MulDiv(pin.height, extent, nativeExtent);
    if (pinWidth <= 0 || pinHeight <= 0) return false;

    // Resample once per output size, then draw the cached icon at native size.
    auto scaled = std::ranges::find_if(asset.sizes, [&](const auto& entry) {
        return entry.width == pinWidth && entry.height == pinHeight;
    });
    if (scaled == asset.sizes.end()) {
        scaled = asset.sizes.begin() + asset.nextSize++ % asset.sizes.size();
        *scaled = {pinWidth, pinHeight};
    }
    if (!scaled->icon) {
        const auto now = GetTickCount64();
        if (now < scaled->retry.time) return false;
        scaled->icon = CreateNavigationPinIcon(pin, dc, pinWidth, pinHeight);
        if (!scaled->icon) {
            scaled->retry.AfterFailure(dc, now);
            return false;
        }
    }
    // Reflect the shortcut overlay's edge offsets onto the pin's visible bounds.
    const int x = icon.right - shortcut.left - pinWidth;
    const int y = icon.bottom - shortcut.bottom;
    const auto draw = [&] { return DrawIconEx(dc, x, y, scaled->icon.get(), pinWidth, pinHeight, 0, nullptr, DI_NORMAL) != FALSE; };
    const auto shortcutRight = icon.left + shortcut.right;
    const auto shortcutTop = icon.top + shortcut.top;
    if (x >= shortcutRight || y + pinHeight <= shortcutTop) return draw();

    // Keep the shortcut corner intact in the smallest views.
    const auto saved = SaveDC(dc);
    if (!saved) return false;
    ExcludeClipRect(dc, icon.left + shortcut.left, shortcutTop, shortcutRight, icon.top + shortcut.bottom);
    const bool painted = draw();
    RestoreDC(dc, saved);
    return painted;
}

bool DrawPinnedIndicator(HDC dc, const RECT& icon, const RECT& shortcut) {
    static NavigationPinCache cache;
    return DrawPinnedIndicator(dc, icon, shortcut, cache, LoadNavigationPin);
}

[[maybe_unused]] bool DrawItemPin(const PinStore& store, IndicatorPins& pins, const ImageMethods& methods,
                                 const ImageSource& source, HDC dc, const RECT& rect) {
    const auto path = ItemImagePath(methods, source);
    return path && pins.Contains(store, *path) &&
           DrawPinnedIndicator(dc, rect, ShortcutOverlayBounds(methods, source, dc, rect));
}

bool HookExplorerCommandBar(HMODULE extensions, auto* original, auto detour) {
    const WindhawkUtils::SYMBOL_HOOK fileExplorerExtensionsDllHooks[]{
        {{LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::CommandBarManager::CommandBar(struct winrt::Microsoft::UI::Xaml::Controls::CommandBar const &))"},
         original, detour},
    };
    return WindhawkUtils::HookSymbols(extensions, fileExplorerExtensionsDllHooks,
                                      std::size(fileExplorerExtensionsDllHooks));
}

#ifndef EXPLORER_ITEM_PINS_TEST
IndicatorPins indicatorPins;
std::optional<PinStore> nativePinStore;

namespace ui = winrt::Microsoft::UI;
namespace xaml = ui::Xaml;
namespace controls = xaml::Controls;
using CommandVector = winrt::Windows::Foundation::Collections::IObservableVector<controls::ICommandBarElement>;
using Microsoft::WRL::ComPtr;

constexpr wchar_t buttonName[] = L"ExplorerItemPinsAction";

// ShellTabWindowClass returns its borrowed IShellBrowser through this shell
// message. Keep the pointer on the tab's owning thread.
ComPtr<IShellView> ActiveShellView(HWND window) {
    constexpr UINT getShellBrowser = WM_USER + 7;
    for (HWND tab = nullptr; (tab = FindWindowExW(window, tab, L"ShellTabWindowClass", nullptr));) {
        if (!IsWindowVisible(tab) || GetWindowThreadProcessId(tab, nullptr) != GetCurrentThreadId()) continue;
        const auto native = reinterpret_cast<IShellBrowser*>(SendMessageW(tab, getShellBrowser, 0, 0));
        if (!native) continue;
        const ComPtr<IShellBrowser> browser(native);
        ComPtr<IShellView> view;
        HWND viewWindow = nullptr;
        if (SUCCEEDED(browser->QueryActiveShellView(&view)) && view && SUCCEEDED(view->GetWindow(&viewWindow)) &&
            IsWindowVisible(viewWindow) && IsChild(tab, viewWindow)) return view;
    }
    return {};
}

std::optional<ExplorerSelection> ViewSelection(const ComPtr<IShellView>& shell) {
    ComPtr<IFolderView2> folder;
    if (!shell || FAILED(shell.As(&folder))) return std::nullopt;
    return CaptureSingleSelection(*folder.Get());
}

void RefreshCommandFolder(HWND window, const fs::path& target) {
    const auto shell = ActiveShellView(window);
    ComPtr<IFolderView2> view;
    ComPtr<IPersistFolder2> folder;
    if (!shell || FAILED(shell.As(&view)) || FAILED(view->GetFolder(IID_PPV_ARGS(&folder)))) return;
    const auto path = FileSystemFolderPath(*folder.Get());
    if (path && CompareNames(FolderKey(*path), FolderKey(target)) == CSTR_EQUAL) shell->Refresh();
}

HWND CommandWindow(const xaml::XamlRoot& root) {
    if (!root) return nullptr;
    const auto island = root.ContentIslandEnvironment();
    if (!island) return nullptr;
    const auto id = reinterpret_cast<HWND>(island.AppWindowId().Value);
    const auto window = GetAncestor(id, GA_ROOTOWNER);
    return GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId() &&
           WindowHasClass(window, L"CabinetWClass") ? window : nullptr;
}

bool HighContrastCommands() {
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
           (contrast.dwFlags & HCF_HIGHCONTRASTON);
}

std::wstring CommandIconAsset(PinAction action, bool dark, bool highContrast) {
    wchar_t windows[MAX_PATH]{};
    const auto length = GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
    if (!length || length >= ARRAYSIZE(windows)) return {};
    std::wstring path = windows;
    path += LR"(\SystemApps\MicrosoftWindows.Client.FileExp_cw5n1h2txyewy\FileExplorerExtensions\Assets\images\)";
    if (highContrast) {
        path += GetRValue(GetSysColor(COLOR_WINDOW)) < 128 ? L"contrast-black\\" : L"contrast-white\\";
    } else {
        path += dark ? L"contrast-standard\\theme-dark\\" : L"contrast-standard\\theme-light\\";
    }
    path += action == PinAction::Pin ? L"PinToStartScreen.svg" : L"windows.unpinfromstartscreen.svg";
    return path;
}

PCWSTR CommandGlyph(PinAction action) { return action == PinAction::Pin ? L"\uE718" : L"\uE77A"; }

xaml::Controls::IconElement CommandSvgIcon(PinAction action, xaml::ElementTheme theme) {
    auto path = CommandIconAsset(action, theme == xaml::ElementTheme::Dark, HighContrastCommands());
    if (path.empty() || GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) return nullptr;
    std::ranges::replace(path, L'\\', L'/');
    xaml::Media::Imaging::SvgImageSource svg;
    svg.UriSource(winrt::Windows::Foundation::Uri(L"file:///" + path));
    controls::ImageIcon icon;
    icon.Source(svg);
    icon.Width(16);
    icon.Height(16);
    return icon;
}

xaml::Controls::IconElement CommandIcon(PinAction action, xaml::ElementTheme theme) {
    try {
        if (const auto svg = CommandSvgIcon(action, theme)) return svg;
    } catch (const winrt::hresult_error&) {
        // Use the system glyph if the packaged asset cannot be loaded.
    }
    controls::FontIcon icon;
    icon.FontFamily(xaml::Media::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(CommandGlyph(action));
    icon.FontSize(16);
    icon.Width(16);
    icon.Height(16);
    return icon;
}

struct CommandPlacement {
    CommandVector items;
    uint32_t index;
    controls::AppBarButton neighbor;
};

void InheritCommandStyle(const controls::AppBarButton& command, const controls::AppBarButton& native) {
    const std::pair<xaml::DependencyProperty, PCWSTR> properties[]{
        {xaml::FrameworkElement::StyleProperty(), L"Style"},
        {controls::Control::TemplateProperty(), L"Template"},
        {controls::Control::CornerRadiusProperty(), L"CornerRadius"},
        {xaml::FrameworkElement::WidthProperty(), L"Width"},
        {xaml::FrameworkElement::HeightProperty(), L"Height"},
        {xaml::FrameworkElement::MinWidthProperty(), L"MinWidth"},
        {xaml::FrameworkElement::MinHeightProperty(), L"MinHeight"},
        {xaml::FrameworkElement::HorizontalAlignmentProperty(), L"HorizontalAlignment"},
        {controls::Control::HorizontalContentAlignmentProperty(), L"HorizontalContentAlignment"},
        {controls::Control::VerticalContentAlignmentProperty(), L"VerticalContentAlignment"},
        {controls::Control::PaddingProperty(), L"Padding"},
        {xaml::FrameworkElement::MarginProperty(), L"Margin"},
    };
    for (const auto& [property, name] : properties) {
        xaml::Data::Binding binding;
        binding.Source(native);
        binding.Path(xaml::PropertyPath(name));
        binding.Mode(xaml::Data::BindingMode::OneWay);
        command.SetBinding(property, binding);
    }
}

std::optional<CommandPlacement> FindCommandPlacement(const controls::CommandBar& bar, bool context) {
    const auto primary = bar.PrimaryCommands();
    if (!context) {
        // Share and Delete end the editing section immediately before Sort and Group.
        for (uint32_t i = 3; i < primary.Size(); ++i) {
            const auto sort = primary.GetAt(i).try_as<controls::AppBarButton>();
            if (!sort || sort.Name() != L"SortAndGroupButton") continue;
            if (!primary.GetAt(i - 1).try_as<controls::AppBarSeparator>()) break;
            const auto share = primary.GetAt(i - 3).try_as<controls::AppBarButton>();
            const auto remove = primary.GetAt(i - 2).try_as<controls::AppBarButton>();
            if (share && remove) return CommandPlacement{primary, i - 2, remove};
            break;
        }
        return std::nullopt;
    }

    for (const auto* verb : {L"PinToStartScreen", L"pintohomefile", L"pintohome", L"Windows.CompressTo"}) {
        for (const auto& items : {primary, bar.SecondaryCommands()}) {
            for (uint32_t i = 0; i < items.Size(); ++i) {
                const auto item = items.GetAt(i).try_as<controls::AppBarButton>();
                if (item && item.Name() == verb) {
                    const auto index = i + (std::wstring_view(verb) == L"Windows.CompressTo" ? 0 : 1);
                    return CommandPlacement{items, index, item};
                }
            }
        }
    }
    return std::nullopt;
}

bool SameSelection(const ExplorerSelection& left, const ExplorerSelection& right) {
    return left.folder == right.folder && left.item == right.item;
}

std::optional<PinAction> CachedPinAction(const ExplorerSelection& target, bool allowPublished = false) {
    const auto cached = indicatorPins.Cached(target.item, allowPublished);
    if (!cached) return std::nullopt;
    return *cached ? PinAction::Unpin : PinAction::Pin;
}

double NativeIconOpacity(const controls::CommandBar& bar, bool enabled) {
    for (const auto& commands : {bar.PrimaryCommands(), bar.SecondaryCommands()}) {
        for (const auto& entry : commands) {
            const auto button = entry.try_as<controls::AppBarButton>();
            if (!button || button.Name() == buttonName || button.IsEnabled() != enabled) continue;
            if (const auto image = button.Icon().try_as<controls::ImageIcon>()) {
                const auto opacity = image.Opacity();
                if (enabled || opacity < 1) return opacity;
            }
        }
    }
    return 1;
}

struct AttachedPinCommand;

void CloseContextMenu(const controls::CommandBar& bar) noexcept try {
    if (!bar) return;
    const auto root = bar.XamlRoot();
    if (!root) return;
    using xaml::Media::VisualTreeHelper;
    const auto popups = VisualTreeHelper::GetOpenPopupsForXamlRoot(root);
    for (auto node = xaml::DependencyObject(bar); node; node = VisualTreeHelper::GetParent(node)) {
        for (const auto& popup : popups) {
            if (popup.Child() == node) {
                popup.IsOpen(false);
                return;
            }
        }
    }
} catch (...) {}

std::atomic_bool commandUiActive;
bool contextCommandEnabled = false;
bool toolbarCommandEnabled = false;
std::mutex commandHooksMutex;
std::mutex commandWindowsMutex;
std::condition_variable commandWindowsChanged;
class CleanupWindow;
struct TrackedCommandWindow {
    DWORD thread = GetCurrentThreadId();
    CleanupWindow* cleanup = nullptr;
    fs::path folder;
};
std::map<HWND, TrackedCommandWindow> commandWindows;

// A nested message loop can remove the subclass while an outer call still
// needs its return address and local destructors in this DLL.
std::atomic_uint commandCallbacks{};
struct CommandCallback {
    CommandCallback() { ++commandCallbacks; }
    ~CommandCallback() { --commandCallbacks; }
};

UINT CommandUiMessage() {
    static const UINT message = RegisterWindowMessageW(L"Windhawk_ExplorerItemPins_CommandUi");
    return message;
}

enum class CommandUiOperation : WPARAM { Update, Remove, CancelClassicMenu, RefreshToolbar };

// A later subclass may consume the registered message without forwarding it.
// Alternate with a tagged no-op during shutdown. Neither a successful send
// nor a timeout is evidence that the owner has released its callbacks.
bool IsStopRequest(UINT message, WPARAM wp, LPARAM lp, CommandUiOperation operation) {
    const auto code = static_cast<WPARAM>(operation);
    return (message == CommandUiMessage() && wp == code) ||
           (message == WM_NULL && stopping && wp == CommandUiMessage() && lp == static_cast<LPARAM>(code));
}

bool SameOwner(HWND window, DWORD thread) {
    DWORD process{};
    return GetWindowThreadProcessId(window, &process) == thread && process == GetCurrentProcessId();
}

// A missed WM_NCDESTROY must not strand WinEvent hooks, XAML handlers or
// dialog state. Keep a private message-only window on the same UI thread.
// Arm only after registration succeeds. Normal cleanup removes the subclass
// first, while external destruction disarms the HWND before calling the owner.
class CleanupWindow {
public:
    CleanupWindow() {
        HANDLE thread{};
        if (!DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &thread,
                             SYNCHRONIZE, FALSE, 0)) return;
        thread_.reset(thread);
        HWND window = CreateWindowExW(0, L"STATIC", nullptr, 0, 0, 0, 0, 0,
                                      HWND_MESSAGE, nullptr, nullptr, nullptr);
        if (!window) return;
        if (!SetWindowSubclass(window, Proc, reinterpret_cast<UINT_PTR>(this), 0)) {
            DestroyWindow(window);
            return;
        }
        window_ = window;
    }

    ~CleanupWindow() { reset(); }

    HWND get() const { return window_.load(); }
    bool OwnerExited() {
        if (thread_ && WaitForSingleObject(thread_.get(), 0) == WAIT_OBJECT_0) thread_.reset();
        return !thread_;
    }

    using Release = void (*)(HWND, DWORD_PTR);
    void Arm(HWND target, Release release, DWORD_PTR data = 0) {
        target_ = target;
        release_ = release;
        data_ = data;
    }

    void reset() {
        if (const auto window = window_.exchange(nullptr)) {
            if (RemoveWindowSubclass(window, Proc, reinterpret_cast<UINT_PTR>(this))) DestroyWindow(window);
        }
    }

private:
    static LRESULT CALLBACK Proc(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR) {
        const CommandCallback callback;
        auto& self = *reinterpret_cast<CleanupWindow*>(id);
        const bool destroying = message == WM_DESTROY || message == WM_NCDESTROY;
        if (destroying) {
            RemoveWindowSubclass(window, Proc, id);
            self.window_ = nullptr;
        }
        if (destroying || (stopping && IsStopRequest(message, wp, lp, CommandUiOperation::Remove))) {
            // Release can delete self and run a nested message loop.
            if (auto release = std::exchange(self.release_, nullptr)) release(self.target_, self.data_);
            if (!destroying) return TRUE;
        }
        return DefSubclassProc(window, message, wp, lp);
    }

    FileHandle thread_{nullptr, CloseHandle};
    std::atomic<HWND> window_{};
    HWND target_{};
    Release release_{};
    DWORD_PTR data_{};
};

void SendStopRequest(HWND window, CommandUiOperation operation, bool fallback) {
    const auto code = static_cast<WPARAM>(operation);
    SendMessageTimeoutW(window, fallback ? WM_NULL : CommandUiMessage(),
                        fallback ? CommandUiMessage() : code, fallback ? static_cast<LPARAM>(code) : 0,
                        SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT, 250, nullptr);
}

void DrainWindows(std::unique_lock<std::mutex>& lock, std::condition_variable& changed,
                  const auto& windows, PCWSTR kind, auto ownerWindows) {
    // No new registrations are accepted. Other windows can close while unlocked.
    for (auto it = windows.begin(); it != windows.end();) {
        const auto window = it->first;
        const auto [thread, endpoint] = ownerWindows(it->second);
        const auto released = [&] { return !windows.contains(window); };
        const auto start = GetTickCount64();
        bool reported = false;
        unsigned attempt = 0;
        do {
            // The registration owns the endpoint until it leaves the map.
            // HWND loss alone does not prove that its UI thread has exited.
            if (endpoint->OwnerExited()) {
                Wh_Log(L"Owner thread exited before releasing %s window %p", kind, window);
                break;
            }
            const HWND cleanup = endpoint->get();
            lock.unlock();
            const bool live = SameOwner(window, thread);
            const bool privateWindow = SameOwner(cleanup, thread);
            // Retry via the private window if the host filters both messages.
            if (live || privateWindow) {
                const bool useCleanup = !live || (privateWindow && attempt % 3 == 2);
                SendStopRequest(useCleanup ? cleanup : window, CommandUiOperation::Remove, attempt % 3 == 1);
                ++attempt;
            }
            lock.lock();
            if (changed.wait_for(lock, std::chrono::milliseconds(reported ? 500 : 50), released)) break;
            if (!reported && GetTickCount64() - start >= 2000) {
                reported = true;
                Wh_Log(L"Waiting for %s window %p to detach its handlers", kind, window);
            }
        } while (!released());
        it = windows.upper_bound(window);
    }
}

void PostCommandUpdate(HWND window, CommandUiOperation operation = CommandUiOperation::Update) {
    if (stopping) return;
    PostMessageW(window, CommandUiMessage(), static_cast<WPARAM>(operation), 0);
}

void NotifyPinChange(const fs::path& folder, HWND pendingWriter = nullptr) {
    SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, folder.c_str(), nullptr);
    // The writer refreshes on completion. Other views can retain their selection
    // across a shell reorder, so a selection-change event alone is insufficient.
    const std::scoped_lock lock(commandWindowsMutex);
    for (const auto& [window, tracked] : commandWindows) {
        if (window != pendingWriter && CompareNames(folder.native(), tracked.folder.native()) == CSTR_EQUAL) {
            PostCommandUpdate(window, CommandUiOperation::RefreshToolbar);
        }
    }
}

struct ViewSelectionEvents : winrt::implements<ViewSelectionEvents, DShellFolderViewEvents> {
    HWND window;

    explicit ViewSelectionEvents(HWND owner) : window(owner) {}

    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* count) noexcept override {
        *count = 0;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) noexcept override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) noexcept override {
        return DISP_E_UNKNOWNNAME;
    }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID member, REFIID, LCID, WORD, DISPPARAMS*, VARIANT*,
                                     EXCEPINFO*, UINT*) noexcept override {
        if (member == DISPID_SELECTIONCHANGED && commandUiActive) PostCommandUpdate(window);
        return S_OK;
    }
};

// Workers exchange data with the window through these records. The window
// subclass receives only a notification and owns every WinUI reference.
struct PinLookup {
    ExplorerSelection target;
    std::optional<PinAction> action;
    std::atomic_bool finished{false};
};

struct PinWrite {
    ExplorerSelection target;
    bool changed = false;
    std::atomic_bool finished{false};
};

struct WindowCommands;

struct AttachedPinCommand {
    const HWND window;
    const bool context;
    winrt::weak_ref<controls::CommandBar> bar;
    winrt::weak_ref<controls::AppBarButton> button;
    winrt::weak_ref<controls::AppBarButton> neighbor;
    winrt::event_token click{};
    winrt::event_token enabledChanged{};
    std::optional<ExplorerSelection> selection;
    std::optional<PinAction> action;
    std::shared_ptr<PinLookup> lookup;
    bool needsLookup = false;
    std::optional<xaml::ElementTheme> appliedTheme;
    controls::IconElement pinIcon{nullptr};
    controls::IconElement unpinIcon{nullptr};

    AttachedPinCommand(HWND owner, bool menu) : window(owner), context(menu) {}
    ~AttachedPinCommand() { Remove(); }

    void Present(bool writing) {
        const auto control = button.get();
        const auto commandBar = bar.get();
        if (!control || !commandBar) return;
        const auto theme = commandBar.ActualTheme();
        const auto title = LocalizedPinText(GetUserDefaultUILanguage());
        const auto label = action == PinAction::Unpin ? title.unpin : title.pin;
        if (appliedTheme != theme) {
            pinIcon = CommandIcon(PinAction::Pin, theme);
            unpinIcon = CommandIcon(PinAction::Unpin, theme);
            appliedTheme = theme;
        }
        if (control.Label() != label) {
            control.Label(label);
            xaml::Automation::AutomationProperties::SetName(control, label);
            if (!context) controls::ToolTipService::SetToolTip(control, winrt::box_value(winrt::hstring(label)));
        }
        const auto& icon = action == PinAction::Unpin ? unpinIcon : pinIcon;
        const bool ready = icon && action && !writing;
        if (icon) {
            const auto opacity = NativeIconOpacity(commandBar, ready);
            if (icon.Opacity() != opacity) icon.Opacity(opacity);
            if (control.Icon() != icon) control.Icon(icon);
        }
        if (control.IsEnabled() != ready) control.IsEnabled(ready);
    }

    void UpdateSelection(const std::optional<ExplorerSelection>& target, bool writing, bool refresh = false) {
        const bool changed = target && selection ? !SameSelection(*target, *selection)
                                                 : target.has_value() != selection.has_value();
        if (changed || refresh) {
            selection = target;
            if (changed) {
                action = target ? CachedPinAction(*target) : std::nullopt;
            } else if (target) {
                // A successful write publishes the new action before notifying other
                // windows. Keep the previous action if a lookup is still needed.
                if (auto published = CachedPinAction(*target, true)) action = published;
            }
            needsLookup = target.has_value();
        }
        if (lookup && lookup->finished.load(std::memory_order_acquire)) {
            if (!needsLookup && target && SameSelection(*target, lookup->target)) action = lookup->action;
            lookup.reset();
        }
        if (target && needsLookup && !lookup && !writing && nativePinStore) {
            auto result = std::make_shared<PinLookup>();
            result->target = *target;
            if (QueueModuleWork([store = *nativePinStore, result, owner = window] {
                    if (!commandUiActive) return;
                    try { result->action = indicatorPins.Lookup(store, result->target); } catch (...) {}
                    result->finished.store(true, std::memory_order_release);
                    PostCommandUpdate(owner);
                })) {
                lookup = std::move(result);
                needsLookup = false;
            }
        }
        Present(writing);
    }

    void Remove() noexcept {
        if (auto anchor = neighbor.get(); anchor && enabledChanged) anchor.IsEnabledChanged(enabledChanged);
        if (auto control = button.get()) {
            if (click) control.Click(click);
            try {
                if (const auto commandBar = bar.get()) {
                    for (const auto& items : {commandBar.PrimaryCommands(), commandBar.SecondaryCommands()}) {
                        uint32_t index = 0;
                        if (items.IndexOf(control, index)) items.RemoveAt(index);
                    }
                }
            } catch (...) {}
        }
    }
};

LRESULT CALLBACK CommandWindowSubclass(HWND window, UINT message, WPARAM wp, LPARAM lp,
                                      UINT_PTR id, DWORD_PTR data);

constexpr UINT_PTR commandSubclassId = 1;
constexpr wchar_t commandWindowProperty[] = L"Windhawk_ExplorerItemPins_CommandWindow";

std::shared_ptr<WindowCommands> CommandsForWindow(HWND window) {
    if (GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId()) return {};
    const auto owner = static_cast<std::shared_ptr<WindowCommands>*>(GetPropW(window, commandWindowProperty));
    return owner ? *owner : std::shared_ptr<WindowCommands>{};
}

void CALLBACK CommandViewVisibilityChanged(HWINEVENTHOOK, DWORD, HWND view, LONG object, LONG child, DWORD, DWORD) {
    if (!commandUiActive || object != OBJID_WINDOW || child != CHILDID_SELF || !view) return;
    if (!WindowHasClass(view, L"ShellTabWindowClass") && !WindowHasClass(view, L"SHELLDLL_DefView")) return;
    const auto window = GetAncestor(view, GA_ROOT);
    if (CommandsForWindow(window)) PostCommandUpdate(window);
}

using Popup = controls::Primitives::Popup;
using FlyoutBase = controls::Primitives::FlyoutBase;

controls::CommandBar FindContextCommandBar(const xaml::DependencyObject& root, int depth = 0) {
    if (!root || depth > 12) return nullptr;
    if (const auto bar = root.try_as<controls::CommandBar>();
        bar && winrt::get_class_name(bar) == L"Microsoft.UI.Xaml.Controls.Primitives.CommandBarFlyoutCommandBar" &&
        FindCommandPlacement(bar, true)) return bar;
    using xaml::Media::VisualTreeHelper;
    for (int i = 0, count = VisualTreeHelper::GetChildrenCount(root); i < count; ++i) {
        if (auto bar = FindContextCommandBar(VisualTreeHelper::GetChild(root, i), depth + 1)) return bar;
    }
    return nullptr;
}

struct WindowCommands {
    const HWND window;
    CleanupWindow cleanup;
    bool closing = false;
    winrt::weak_ref<controls::CommandBar> toolbar;
    winrt::event_token toolbarLoaded{};
    winrt::event_token toolbarThemeChanged{};
    winrt::event_token toolbarItemsChanged{};
    winrt::weak_ref<FlyoutBase> flyout;
    winrt::weak_ref<xaml::XamlRoot> popupRoot;
    winrt::event_token flyoutOpened{};
    winrt::weak_ref<Popup> contextPopup;
    winrt::event_token popupClosed{};
    ComPtr<IConnectionPoint> selectionEvents;
    DWORD selectionCookie = 0;
    HWND observedView = nullptr;
    HWINEVENTHOOK viewEvents = nullptr;
    std::shared_ptr<AttachedPinCommand> toolbarCommand;
    std::shared_ptr<AttachedPinCommand> contextCommand;
    std::shared_ptr<PinWrite> write;

    explicit WindowCommands(HWND owner) : window(owner) {}

    void UnobserveSelection() noexcept {
        if (selectionCookie) selectionEvents->Unadvise(std::exchange(selectionCookie, 0));
        selectionEvents.Reset();
        observedView = nullptr;
    }

    void ObserveSelection(const ComPtr<IShellView>& view) noexcept try {
        HWND current = nullptr;
        if (view) view->GetWindow(&current);
        if (observedView == current && (!current || selectionCookie)) return;
        UnobserveSelection();
        observedView = current;
        if (!current) return;

        ComPtr<IDispatch> automation;
        ComPtr<IConnectionPointContainer> events;
        if (FAILED(view->GetItemObject(SVGIO_BACKGROUND, IID_PPV_ARGS(&automation))) ||
            FAILED(automation.As(&events)) ||
            FAILED(events->FindConnectionPoint(DIID_DShellFolderViewEvents, &selectionEvents))) return;
        const auto sink = winrt::make_self<ViewSelectionEvents>(window);
        selectionEvents->Advise(sink.get(), &selectionCookie);
    } catch (...) {}

    void Invoke(const AttachedPinCommand& command) noexcept try {
        if (closing || !commandUiActive || write || !command.action || !nativePinStore) return;
        const auto current = ViewSelection(ActiveShellView(window));
        if (!current || !command.selection || !SameSelection(*current, *command.selection)) {
            PostCommandUpdate(window);
            return;
        }

        auto operation = std::make_shared<PinWrite>();
        operation->target = *current;
        if (!QueueModuleWork([store = *nativePinStore, operation, owner = window, action = *command.action] {
                try { operation->changed = indicatorPins.Apply(store, operation->target, action); } catch (...) {}
                if (operation->changed) NotifyPinChange(operation->target.folder, owner);
                operation->finished.store(true, std::memory_order_release);
                PostCommandUpdate(owner);
            })) return;
        write = std::move(operation);
        if (command.context) CloseContextMenu(command.bar.get());
        if (toolbarCommand) toolbarCommand->Present(true);
    } catch (...) {}

    std::shared_ptr<AttachedPinCommand> Attach(const controls::CommandBar& bar, bool context) {
        const auto placement = FindCommandPlacement(bar, context);
        if (!placement || closing || !commandUiActive) return {};

        controls::AppBarButton control;
        control.Name(buttonName);
        xaml::Automation::AutomationProperties::SetAutomationId(control, buttonName);
        InheritCommandStyle(control, placement->neighbor);
        control.IsCompact(!context);
        if (!context) control.LabelPosition(controls::CommandBarLabelPosition::Collapsed);
        control.IsEnabled(false);

        const auto command = std::make_shared<AttachedPinCommand>(window, context);
        command->bar = winrt::make_weak(bar);
        command->button = winrt::make_weak(control);
        command->Present(write != nullptr);
        if (!control.Icon()) return {};

        const std::weak_ptr<AttachedPinCommand> weak = command;
        command->click = control.Click([weak, owner = window](auto const&, auto const&) {
            const CommandCallback callback;
            if (!commandUiActive) return;
            const auto state = CommandsForWindow(owner);
            const auto binding = weak.lock();
            if (state && binding) state->Invoke(*binding);
        });
        if (!context) {
            command->neighbor = winrt::make_weak(placement->neighbor);
            command->enabledChanged = placement->neighbor.IsEnabledChanged([owner = window](auto const&, auto const&) {
                PostCommandUpdate(owner);
            });
        }
        placement->items.InsertAt(placement->index, control);
        return command;
    }

    void RemoveToolbar() noexcept {
        if (auto bar = toolbar.get()) {
            if (toolbarLoaded) bar.Loaded(std::exchange(toolbarLoaded, {}));
            if (toolbarThemeChanged) bar.ActualThemeChanged(std::exchange(toolbarThemeChanged, {}));
            if (toolbarItemsChanged) {
                try { bar.PrimaryCommands().VectorChanged(std::exchange(toolbarItemsChanged, {})); } catch (...) {}
            }
        }
        toolbar = {};
        toolbarLoaded = toolbarThemeChanged = toolbarItemsChanged = {};
        toolbarCommand.reset();
        UnobserveSelection();
    }

    void WatchToolbar(const controls::CommandBar& bar) {
        if (closing || bar == toolbar.get()) return;
        RemoveToolbar();
        toolbar = winrt::make_weak(bar);
        auto update = [owner = window](auto const&, auto const&) { PostCommandUpdate(owner); };
        toolbarLoaded = bar.Loaded(update);
        toolbarThemeChanged = bar.ActualThemeChanged(update);
        toolbarItemsChanged = bar.PrimaryCommands().VectorChanged(update);
        if (!viewEvents) {
            viewEvents = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE, nullptr, CommandViewVisibilityChanged,
                                         GetCurrentProcessId(), GetCurrentThreadId(), WINEVENT_OUTOFCONTEXT);
        }
        PostCommandUpdate(window);
    }

    void RemoveContext() noexcept {
        if (auto popup = contextPopup.get(); popup && popupClosed) popup.Closed(popupClosed);
        popupClosed = {};
        contextPopup = {};
        contextCommand.reset();
    }

    void StopWatchingFlyout() noexcept {
        if (auto current = flyout.get(); current && flyoutOpened) current.Opened(flyoutOpened);
        flyoutOpened = {};
        flyout = {};
        popupRoot = {};
    }

    void WatchFlyout(const FlyoutBase& current, const xaml::XamlRoot& root) {
        if (closing) return;
        if (current != flyout.get()) {
            StopWatchingFlyout();
            flyout = winrt::make_weak(current);
            flyoutOpened = current.Opened([owner = window](auto const&, auto const&) { PostCommandUpdate(owner); });
        }
        popupRoot = winrt::make_weak(root);
    }

    void UpdateToolbar(const std::optional<ExplorerSelection>& selection, bool refresh) {
        const auto bar = toolbar.get();
        if (!bar || CommandWindow(bar.XamlRoot()) != window) return;
        if (toolbarCommand) {
            const auto button = toolbarCommand->button.get();
            uint32_t index = 0;
            if (!button || !bar.PrimaryCommands().IndexOf(button, index)) toolbarCommand.reset();
        }
        if (!toolbarCommand) toolbarCommand = Attach(bar, false);
        if (toolbarCommand) toolbarCommand->UpdateSelection(selection, write != nullptr, refresh);
    }

    void UpdateContext(const std::optional<ExplorerSelection>& selection, bool refresh) {
        if (contextCommand) {
            const auto popup = contextPopup.get();
            if (!popup || !popup.IsOpen()) RemoveContext();
        }
        const auto current = flyout.get();
        const auto root = popupRoot.get();
        if (current && current.IsOpen() && root && selection && !contextCommand) {
            using xaml::Media::VisualTreeHelper;
            const auto popups = VisualTreeHelper::GetOpenPopupsForXamlRoot(root);
            for (uint32_t i = popups.Size(); i > 0; --i) {
                const auto popup = popups.GetAt(i - 1);
                if (!popup.IsOpen()) continue;
                const auto bar = FindContextCommandBar(popup.Child());
                if (!bar) continue;
                contextCommand = Attach(bar, true);
                if (contextCommand) {
                    contextPopup = winrt::make_weak(popup);
                    popupClosed = popup.Closed([owner = window](auto const&, auto const&) { PostCommandUpdate(owner); });
                }
                break;
            }
        }
        if (contextCommand) {
            const auto& target = contextCommand->selection;
            contextCommand->UpdateSelection(target ? target : selection, write != nullptr, refresh);
        }
    }

    void Update(bool refresh = false) noexcept try {
        if (closing || !commandUiActive) return;
        if (write && write->finished.load(std::memory_order_acquire)) {
            auto completed = std::move(write);
            if (completed->changed) RefreshCommandFolder(window, completed->target.folder);
            refresh = true;
        }
        const auto view = ActiveShellView(window);
        if (toolbar.get()) ObserveSelection(view);
        const auto selection = ViewSelection(view);
        {
            const std::scoped_lock lock(commandWindowsMutex);
            if (const auto it = commandWindows.find(window); it != commandWindows.end()) {
                auto& folder = it->second.folder;
                if (!selection) folder.clear();
                else if (folder != selection->folder) folder = selection->folder;
            }
        }
        if (toolbarCommandEnabled) UpdateToolbar(selection, refresh);
        if (contextCommandEnabled) UpdateContext(selection, refresh);
    } catch (...) {}

    void Close() noexcept {
        closing = true;
        cleanup.reset();
        if (viewEvents) UnhookWinEvent(std::exchange(viewEvents, nullptr));
        RemoveContext();
        StopWatchingFlyout();
        RemoveToolbar();
        write.reset();
    }
};

void DetachCommands(HWND window, DWORD_PTR data) {
    auto* owner = reinterpret_cast<std::shared_ptr<WindowCommands>*>(data);
    auto state = *owner;
    if (state->closing) return;
    if (SameOwner(window, GetCurrentThreadId())) {
        if (!RemoveWindowSubclass(window, CommandWindowSubclass, commandSubclassId))
            Wh_Log(L"Command subclass already gone from %p", window);
        if (GetPropW(window, commandWindowProperty) == owner) RemovePropW(window, commandWindowProperty);
    }
    state->Close();
    delete owner;
    const std::scoped_lock lock(commandWindowsMutex);
    commandWindows.erase(window);
    commandWindowsChanged.notify_all();
}

LRESULT CALLBACK CommandWindowSubclass(HWND window, UINT message, WPARAM wp, LPARAM lp,
                                      UINT_PTR, DWORD_PTR data) {
    const CommandCallback callback;
    if (message == WM_NCDESTROY || IsStopRequest(message, wp, lp, CommandUiOperation::Remove)) {
        DetachCommands(window, data);
        return message == WM_NCDESTROY ? DefSubclassProc(window, message, wp, lp) : TRUE;
    }
    const auto state = *reinterpret_cast<std::shared_ptr<WindowCommands>*>(data);
    if (message == CommandUiMessage()) {
        state->Update(wp == static_cast<WPARAM>(CommandUiOperation::RefreshToolbar));
        return TRUE;
    } else if (message == WM_ACTIVATE && LOWORD(wp) != WA_INACTIVE) {
        // Recheck changes made in other processes without disabling the
        // current button between mouse-down and mouse-up on activation.
        if (state->toolbarCommand && state->toolbarCommand->selection) state->toolbarCommand->needsLookup = true;
        PostCommandUpdate(window);
    }
    return DefSubclassProc(window, message, wp, lp);
}

std::shared_ptr<WindowCommands> TrackCommandWindow(HWND window) {
    if (!window || !commandUiActive) return {};
    if (auto state = CommandsForWindow(window)) return state;
    auto state = std::make_shared<WindowCommands>(window);
    auto data = std::make_unique<std::shared_ptr<WindowCommands>>(state);
    if (!state->cleanup.get()) return {};
    const std::scoped_lock lock(commandWindowsMutex);
    if (!commandUiActive) return {};
    const auto [entry, added] = commandWindows.try_emplace(window);
    if (!added) return {};
    entry->second.cleanup = &state->cleanup;
    if (!SetPropW(window, commandWindowProperty, data.get()) ||
        !SetWindowSubclass(window, CommandWindowSubclass, commandSubclassId, reinterpret_cast<DWORD_PTR>(data.get()))) {
        RemovePropW(window, commandWindowProperty);
        commandWindows.erase(window);
        return {};
    }
    state->cleanup.Arm(window, [](HWND target, DWORD_PTR owner) {
        DetachCommands(target, owner);
    }, reinterpret_cast<DWORD_PTR>(data.release()));
    return state;
}

FlyoutBase WatchContextFlyout(void* raw, void* target) noexcept try {
    if (!commandUiActive || !contextCommandEnabled || !raw || !target) return nullptr;
    FlyoutBase flyout{nullptr};
    winrt::copy_from_abi(flyout, raw);
    if (!flyout.try_as<controls::CommandBarFlyout>() &&
        winrt::get_class_name(flyout) != L"FileExplorerExtensions.CommandBarFlyout") return nullptr;
    winrt::Windows::Foundation::IInspectable inspectable{nullptr};
    winrt::copy_from_abi(inspectable, target);
    const auto element = inspectable.try_as<xaml::UIElement>();
    const auto root = element ? element.XamlRoot() : nullptr;
    if (const auto state = TrackCommandWindow(CommandWindow(root))) state->WatchFlyout(flyout, root);
    return flyout;
} catch (...) { return nullptr; }

void NotifyContextFlyout(const FlyoutBase& flyout) noexcept try {
    if (flyout && flyout.IsOpen()) {
        const auto root = flyout.XamlRoot();
        if (const auto state = TrackCommandWindow(CommandWindow(root))) {
            state->WatchFlyout(flyout, root);
            PostCommandUpdate(state->window);
        }
    }
} catch (...) {}

using FlyoutShowAt = HRESULT(WINAPI*)(void*, void*);
using FlyoutShowAtWithOptions = HRESULT(WINAPI*)(void*, void*, void*);
FlyoutShowAt flyoutShowAtOriginal;
FlyoutShowAtWithOptions flyoutShowAtWithOptionsOriginal;

HRESULT WINAPI FlyoutShowAtHook(void* self, void* target) {
    const auto flyout = WatchContextFlyout(self, target);
    const HRESULT result = flyoutShowAtOriginal(self, target);
    if (SUCCEEDED(result)) NotifyContextFlyout(flyout);
    return result;
}

HRESULT WINAPI FlyoutShowAtWithOptionsHook(void* self, void* target, void* options) {
    const auto flyout = WatchContextFlyout(self, target);
    const HRESULT result = flyoutShowAtWithOptionsOriginal(self, target, options);
    if (SUCCEEDED(result)) NotifyContextFlyout(flyout);
    return result;
}

std::atomic_flag installingFlyoutHooks;
std::atomic_bool flyoutHooksReady;

void InstallFlyoutHooks() noexcept try {
    if (!contextCommandEnabled || flyoutHooksReady || installingFlyoutHooks.test_and_set()) return;
    struct ResetInstalling {
        ~ResetInstalling() { installingFlyoutHooks.clear(); }
    } reset;
    const std::scoped_lock lock(commandHooksMutex);
    if (!commandUiActive) return;

    // IFlyoutBase derives from IInspectable. ShowAt and ShowAtWithOptions are
    // methods 32 and 33 of the WinUI 3 interface, following its event accessors.
    const controls::CommandBarFlyout probe;
    const auto base = probe.as<controls::Primitives::IFlyoutBase>();
    const auto table = *reinterpret_cast<void***>(winrt::get_abi(base));
    if (!flyoutShowAtOriginal) WindhawkUtils::SetFunctionHook(
        reinterpret_cast<FlyoutShowAt>(table[38]), FlyoutShowAtHook, &flyoutShowAtOriginal);
    if (!flyoutShowAtWithOptionsOriginal) WindhawkUtils::SetFunctionHook(
        reinterpret_cast<FlyoutShowAtWithOptions>(table[39]), FlyoutShowAtWithOptionsHook,
        &flyoutShowAtWithOptionsOriginal);
    if ((flyoutShowAtOriginal || flyoutShowAtWithOptionsOriginal) && Wh_ApplyHookOperations()) flyoutHooksReady = true;
} catch (...) {}

HWND ToolbarWindow(const controls::CommandBar& bar) {
    if (const auto window = CommandWindow(bar.XamlRoot())) return window;
    // A manager can receive its bar before XAML Loaded. Explorer has already
    // created the top-level window by the time it builds its command bar.
    HWND window = nullptr;
    EnumThreadWindows(GetCurrentThreadId(), [](HWND candidate, LPARAM output) -> BOOL {
        if (!WindowHasClass(candidate, L"CabinetWClass")) return TRUE;
        auto& found = *reinterpret_cast<HWND*>(output);
        if (found) { found = nullptr; return FALSE; }
        found = candidate;
        return TRUE;
    }, reinterpret_cast<LPARAM>(&window));
    return window;
}

using CommandBarManagerSetBar = void(WINAPI*)(void*, const controls::CommandBar&);
CommandBarManagerSetBar commandBarManagerSetBarOriginal;

void WINAPI CommandBarManagerSetBarHook(void* self, const controls::CommandBar& bar) {
    commandBarManagerSetBarOriginal(self, bar);
    if (!commandUiActive || !bar) return;
    InstallFlyoutHooks();
    if (!toolbarCommandEnabled) return;
    try {
        if (bar.Name() == L"FileExplorerCommandBar") {
            if (const auto state = TrackCommandWindow(ToolbarWindow(bar))) state->WatchToolbar(bar);
        }
    } catch (...) {}
}

std::atomic_bool commandSymbolsReady;
std::atomic_bool commandSymbolsResolving;
bool commandHookQueued = false;
PTP_TIMER commandSymbolsRetry = nullptr;
unsigned commandSymbolRetries = 0;

void HookCommandSymbols(bool apply) noexcept try {
    if (!commandUiActive || commandSymbolsReady) return;
    const auto extensions = GetModuleHandleW(L"FileExplorerExtensions.dll");
    if (!extensions || commandSymbolsResolving.exchange(true)) return;
    struct ResetResolving {
        ~ResetResolving() { commandSymbolsResolving = false; }
    } resetResolving;
    const std::scoped_lock lock(commandHooksMutex);
    if (!commandUiActive || commandSymbolsReady) return;
    if (!commandHookQueued) {
        commandHookQueued = HookExplorerCommandBar(extensions, &commandBarManagerSetBarOriginal, CommandBarManagerSetBarHook);
    }
    if (commandHookQueued && (!apply || Wh_ApplyHookOperations())) {
        commandSymbolsReady = true;
        if (commandSymbolsRetry) SetThreadpoolTimer(commandSymbolsRetry, nullptr, 0, 0);
        return;
    }
    Wh_Log(L"File Explorer command bar hook is unavailable");
    constexpr std::array retrySeconds{5, 30, 120};
    if (commandSymbolsRetry && commandSymbolRetries < retrySeconds.size()) {
        const auto delay = static_cast<ULONGLONG>(-10'000'000LL * retrySeconds[commandSymbolRetries++]);
        FILETIME due{static_cast<DWORD>(delay), static_cast<DWORD>(delay >> 32)};
        SetThreadpoolTimer(commandSymbolsRetry, &due, 0, 0);
    }
} catch (...) {}

decltype(&LoadLibraryExW) commandLoadLibraryExOriginal;

HMODULE WINAPI CommandLoadLibraryExHook(PCWSTR path, HANDLE file, DWORD flags) {
    const auto module = commandLoadLibraryExOriginal(path, file, flags);
    if (module && path && !(flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE))) {
        const auto name = std::wstring_view(path).substr(std::wstring_view(path).find_last_of(L"\\/") + 1);
        if (commandUiActive && !commandSymbolsReady &&
            (CompareNames(name, L"FileExplorerExtensions.dll") == CSTR_EQUAL ||
             CompareNames(name, L"FileExplorerExtensions") == CSTR_EQUAL)) HookCommandSymbols(true);
    }
    return module;
}

void PrepareNativeCommands(bool contextMenu, bool commandBar) noexcept {
    contextCommandEnabled = contextMenu;
    toolbarCommandEnabled = commandBar;
    if ((!contextCommandEnabled && !toolbarCommandEnabled) || !CommandUiMessage()) return;
    const auto loader = GetModuleHandleW(L"KernelBase.dll");
    const auto load = loader ? reinterpret_cast<decltype(&LoadLibraryExW)>(GetProcAddress(loader, "LoadLibraryExW")) : nullptr;
    if (load) WindhawkUtils::SetFunctionHook(load, CommandLoadLibraryExHook, &commandLoadLibraryExOriginal);
    commandSymbolsRetry = CreateThreadpoolTimer([](PTP_CALLBACK_INSTANCE, void*, PTP_TIMER) {
        HookCommandSymbols(true);
    }, nullptr, nullptr);
    commandUiActive = true;
    if (GetModuleHandleW(L"FileExplorerExtensions.dll")) {
        HookCommandSymbols(false);
    }
}

void StartNativeCommands() noexcept { HookCommandSymbols(true); }

void BeginStopNativeCommands() noexcept {
    PTP_TIMER retry;
    {
        const std::scoped_lock lock(commandHooksMutex);
        retry = std::exchange(commandSymbolsRetry, nullptr);
        if (retry) SetThreadpoolTimer(retry, nullptr, 0, 0);
    }
    if (retry) {
        WaitForThreadpoolTimerCallbacks(retry, TRUE);
        CloseThreadpoolTimer(retry);
    }
}

void StopNativeCommands() noexcept {
    std::unique_lock lock(commandWindowsMutex);
    DrainWindows(lock, commandWindowsChanged, commandWindows, L"Explorer",
                 [](const auto& tracked) { return std::pair{tracked.thread, tracked.cleanup}; });
}

void WaitForCommandCallbacks() noexcept {
    for (unsigned attempt = 0; commandCallbacks; ++attempt) {
        if (attempt == 200) Wh_Log(L"Waiting for active Explorer command callbacks");
        Sleep(10);
    }
}

#endif

using InitializeItemStore = HRESULT (*)(IUnknown*, PCIDLIST_ABSOLUTE);
using CreateCategoryTask = HRESULT (*)(void*, IUnknown*, void*, REFPROPERTYKEY, void*, REFPROPERTYKEY, void*, void**);
using MergeEnumeratedItems = HRESULT (*)(void*, BOOL, IShellFolder*, IUnknown*, void*, IUnknown*, void*);

struct StorageFunctions {
    RunViewSort sort;
    CompareViewItems compare;
    GetComparedItem getComparedItem;
    NativeGrouping grouping;
    DrawItemImage draw;
    ConstructImageRenderer construct;
    DestroyImageRenderer destroy;
    ImageMethods imageMethods;
    InitializeItemStore initializeStore;
    CreateCategoryTask createCategoryTask;
    MergeEnumeratedItems mergeEnumeratedItems;
};

bool IsModuleCode(HMODULE module, const auto address) {
    MEMORY_BASIC_INFORMATION region{};
    return address && VirtualQuery(reinterpret_cast<const void*>(address), &region, sizeof(region)) &&
           region.AllocationBase == module && region.State == MEM_COMMIT &&
           !(region.Protect & PAGE_GUARD) &&
           (region.Protect & (PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY));
}

[[maybe_unused]] std::optional<StorageFunctions> FindStorageFunctions(HMODULE storage, SetGrouping setGrouping, bool indicator) {
    if (!storage || !setGrouping) return std::nullopt;
    StorageFunctions native{};
    native.grouping.setGrouping = setGrouping;
    // windows.storage.dll
    const WindhawkUtils::SYMBOL_HOOK hooks[]{
        {{L"static  _DSA_MergeSort()"}, &native.sort},
        {{L"int __cdecl DVCompareColumns(struct tagITEMKEY const *,struct tagITEMKEY const *,__int64)"}, &native.compare},
        {{L"public: virtual long __cdecl CItemStore::GetItem(struct tagITEMKEY const *,struct IShellFolder *,struct IViewStateInfo *,struct _GUID const &,void * *)"}, &native.getComparedItem},
        {{L"public: virtual long __cdecl CItemStore::Initialize(struct _ITEMIDLIST_ABSOLUTE const *)"}, &native.initializeStore, nullptr, true},
        {{L"long __cdecl CDVCategoryQueueItem_CreateInstance(class CCollectionLock *,struct IItemStore *,struct IItemKeyArray *,struct _tagpropertykey const &,struct IItemCategorizer *,struct _tagpropertykey const &,struct IViewStateInfo *,class CQueueItem * *)"}, &native.createCategoryTask, nullptr, true},
        {{L"private: long __cdecl CEnumTask::_MergeEnumToView(int,struct IShellFolder2 *,struct IItemStore *,class CDSA<struct tagITEMKEY> *,struct IItemStore *,class CDSA<struct tagITEMKEY> *)"}, &native.mergeEnumeratedItems, nullptr, true},
        {{L"public: virtual long __cdecl CDVCategoryQueueItem::Run(struct IServiceProvider *)"}, &native.grouping.batch},
        {{L"public: virtual long __cdecl CBaseCategorizer::SetCategory(struct ICategorizableItem *,struct _tagpropertykey const &,struct IShellFolder2 *,enum SETCAT_FLAGS)"}, &native.grouping.assign},
        {{L"protected: virtual long __cdecl CBaseCategorizer::OnGetCategoryDescription(unsigned long,struct ICategoryDescription * *)"}, &native.grouping.rangeInfo},
        {{L"protected: virtual long __cdecl CDetailCategorizer::OnGetCategoryDescription(unsigned long,struct ICategoryDescription * *)"}, &native.grouping.textInfo},
        {{L"private: long __cdecl CDefCollection::_AddUpdateGroups(struct ICategoryDescriptionArray *,int *)"}, &native.grouping.apply},
        {{L"protected: long __cdecl CBaseCategorizer::AddCategory(unsigned long)"}, &native.grouping.remember},
        {{L"long __cdecl CreateCategoryDescriptionWithUIntSortOrder(unsigned long,unsigned __int64,struct _tagpropertykey const &,enum CATEGORYINFO_FLAGS,struct IFilterCondition *,unsigned short *,struct ICategoryDescription * *)"}, &native.grouping.make},
        {{L"protected: virtual long __cdecl CFilterConditionCategorizer::OnGetItemCategory(struct ICategorizableItem *,struct IShellFolder2 *,struct tagPROPVARIANT *)"}, &native.grouping.rangeCategory},
        {{L"protected: virtual long __cdecl CDetailCategorizer::OnGetItemCategory(struct ICategorizableItem *,struct IShellFolder2 *,struct tagPROPVARIANT *)"}, &native.grouping.textCategory},
        {{L"public: virtual long __cdecl CCategorizableItemOnItemStore::GetValue(struct _tagpropertykey const &,struct tagPROPVARIANT *)"}, &native.grouping.readValue},
        {{L"public: virtual long __cdecl CCategorizableItemOnItemStore::SetCategory(struct _tagpropertykey const &,struct tagPROPVARIANT const &,enum SETCAT_FLAGS)"}, &native.grouping.writeValue},
        {{L"public: virtual long __cdecl CCategoryArray::GetAt(unsigned int,struct ICategoryDescription * *)"}, &native.grouping.getGroupAt},
        {{L"public: virtual long __cdecl CDefImageRenderer::Draw(struct HDC__ *,struct tagRECT const *)"}, &native.draw, nullptr, true},
        {{L"public: __cdecl CDefImageRenderer::CDefImageRenderer(struct IImageServices *,struct IItem *)"}, &native.construct, nullptr, true},
        {{L"public: __cdecl CDefImageRenderer::~CDefImageRenderer(void)"}, &native.destroy, nullptr, true},
        {{L"public: virtual long __cdecl CItem::GetValue(enum VALUE_ACCESS_MODE,struct _tagpropertykey const &,struct tagPROPVARIANT *,enum VALUE_STATE *)"}, &native.imageMethods.readItem, nullptr, true},
        {{L"public: virtual long __cdecl CDefItem::GetValue(enum VALUE_ACCESS_MODE,struct _tagpropertykey const &,struct tagPROPVARIANT *,enum VALUE_STATE *)"}, &native.imageMethods.readFolderItem, nullptr, true},
        {{L"public: virtual long __cdecl CImageManager::Draw(struct _IMAGELISTDRAWPARAMS *)"}, &native.imageMethods.draw, nullptr, true},
        {{L"public: virtual long __cdecl CImageManager::OnIdealImageUnavailable(struct IItem *,long,enum IMAGE_QUALITY_FLAGS,struct _IMAGELISTDRAWPARAMS const *,unsigned long *)"}, &native.imageMethods.fill, nullptr, true},
    };
    constexpr size_t indicatorSymbolCount = 7;
    const auto count = std::size(hooks) - (indicator ? 0 : indicatorSymbolCount);
    if (!WindhawkUtils::HookSymbols(storage, hooks, count)) return std::nullopt;

    const auto valid = [storage](auto... addresses) { return (IsModuleCode(storage, addresses) && ...); };
    if (!valid(native.sort, native.compare, native.getComparedItem, native.grouping.batch, native.grouping.assign,
               native.grouping.rangeInfo, native.grouping.textInfo, native.grouping.apply, native.grouping.remember,
               native.grouping.make, native.grouping.rangeCategory, native.grouping.textCategory,
               native.grouping.readValue, native.grouping.writeValue, native.grouping.getGroupAt)) return std::nullopt;
    if (indicator && !valid(native.draw, native.construct, native.destroy, native.imageMethods.readItem,
                            native.imageMethods.readFolderItem, native.imageMethods.draw, native.imageMethods.fill)) {
        native.draw = nullptr;
        Wh_Log(L"File Explorer indicator symbols are unavailable");
    }
    return native;
}

[[maybe_unused]] SetGrouping FindShellFunctions(HMODULE shell, auto* classicMenu, auto* classicPresenter) {
    SetGrouping setGrouping{};
    const WindhawkUtils::SYMBOL_HOOK shell32DllHooks[]{
        {{L"public: virtual long __cdecl CDefView::SetGroupBy(struct _tagpropertykey const &,int)"}, &setGrouping},
        {{L"private: void __cdecl CDefView::DoClassicMenu(struct IContextMenu *,struct HMENU__ *,struct tagPOINT const &,struct IShellItemArray *)"},
         classicMenu, nullptr, true},
        {{L"unsigned int __cdecl FileExplorerContextMenu::ShowOwnerDrawAppliedHMenu(struct HMENU__ *,struct HWND__ *,struct tagPOINT,bool,bool,enum CONTEXT_MENU_PRESENTER_FLAGS)"},
         classicPresenter, nullptr, true},
    };
    return shell && WindhawkUtils::HookSymbols(shell, shell32DllHooks, std::size(shell32DllHooks)) ? setGrouping : nullptr;
}

[[maybe_unused]] PaintFolderImage FindFolderImagePaint(HMODULE frame) {
    PaintFolderImage paint = nullptr;
    const WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[]{
        {{L"public: virtual void __cdecl UIImage::Paint(struct HDC__ *,struct tagRECT const *,struct tagRECT const *,struct tagRECT *,struct tagRECT *)"},
         &paint},
    };
    return frame && WindhawkUtils::HookSymbols(frame, explorerFrameDllHooks, std::size(explorerFrameDllHooks)) ? paint : nullptr;
}

std::wstring ClassicMenuLabel(std::wstring text) {
    if (const auto tab = text.find(L'\t'); tab != std::wstring::npos) text.resize(tab);
    std::erase(text, L'&');
    return text;
}

UINT ClassicMenuPosition(HMENU menu, bool dialog) {
    const auto shell = GetModuleHandleW(L"shell32.dll");
    const auto shellLabel = [shell](UINT id) {
        wchar_t label[256]{};
        LoadStringW(shell, id, label, ARRAYSIZE(label));
        return ClassicMenuLabel(label);
    };
    // When the Shell offers Quick Access for the item, it takes precedence over Start.
    const std::array quickAccess{shellLabel(51601), shellLabel(51605), shellLabel(51610)};
    const std::array start{shellLabel(51606), shellLabel(51609)};
    const std::array favorites{shellLabel(51608), shellLabel(51603)};
    const auto matches = [](std::wstring_view text, const auto& labels) {
        return std::ranges::any_of(labels, [&](const auto& label) { return CompareNames(text, label) == CSTR_EQUAL; });
    };
    const int count = GetMenuItemCount(menu);
    int upperGroupEnd = count;
    std::optional<UINT> startPosition, favoritesPosition;
    for (int i = 0; i < count; ++i) {
        wchar_t label[256]{};
        MENUITEMINFOW info{};
        info.cbSize = sizeof(info);
        info.fMask = MIIM_FTYPE | MIIM_STRING;
        info.dwTypeData = label;
        info.cch = ARRAYSIZE(label);
        if (!GetMenuItemInfoW(menu, i, TRUE, &info)) continue;
        if (info.fType & MFT_SEPARATOR) {
            // File dialogs can put their standalone Select action above the file commands.
            if (upperGroupEnd == count && !(dialog && i == 1)) upperGroupEnd = i;
            continue;
        }
        if (!label[0]) continue;
        const auto text = ClassicMenuLabel(label);
        if (matches(text, quickAccess)) return i + 1;
        if (!startPosition && matches(text, start)) startPosition = i + 1;
        if (!favoritesPosition && i < upperGroupEnd && matches(text, favorites)) favoritesPosition = i + 1;
    }
    return startPosition.value_or(favoritesPosition.value_or(upperGroupEnd));
}

#ifndef EXPLORER_ITEM_PINS_TEST
RunViewSort nativeSortOriginal = nullptr;
CompareViewItems nativeCompareOriginal = nullptr;
GetComparedItem nativeGetComparedItemOriginal = nullptr;
NativeGrouping nativeGrouping{};
GetGroupAt nativeGetGroupAtOriginal = nullptr;
SetGrouping nativeSetGroupingTarget = nullptr;
DrawItemImage nativeImageOriginal = nullptr;
PaintFolderImage nativeFolderImagePaintOriginal = nullptr;
ConstructImageRenderer nativeConstructImageOriginal = nullptr;
DestroyImageRenderer nativeDestroyImageOriginal = nullptr;
ImageSources nativeImageSources;
ImageMethods nativeImageMethods{};
HMODULE ownedExplorerFrame = nullptr;
HMODULE ownedShell = nullptr;
HMODULE ownedStorage = nullptr;
HMODULE ownedCommonDialogs = nullptr;
std::atomic_bool indicatorHooksReady = false;
std::atomic_bool indicatorEnabled;
std::atomic_bool classicMenuEnabled;
std::atomic_bool classicMenuHooksReady{};

struct ModSettings {
    bool contextMenu;
    bool classicMenu;
    bool commandBar;
    bool indicator;
    unsigned dialogs;
};

ModSettings settings{};
bool explorerProcess{};
enum class DialogKind : unsigned { Open = 1, Save = 2, Folder = 4 };
std::atomic_uint dialogKinds{};

ModSettings ReadSettings() {
    const unsigned dialogs = (Wh_GetIntSetting(L"dialogs.open") != 0 ? 1u : 0u) |
                             (Wh_GetIntSetting(L"dialogs.save") != 0 ? 2u : 0u) |
                             (Wh_GetIntSetting(L"dialogs.folder") != 0 ? 4u : 0u);
    return {Wh_GetIntSetting(L"display.contextMenu") != 0, Wh_GetIntSetting(L"display.classicContextMenu") != 0,
            Wh_GetIntSetting(L"display.commandBar") != 0,
            Wh_GetIntSetting(L"display.pinIndicator") != 0, dialogs};
}

struct DialogScope;
void AttachClassicDialogIndicator(DialogScope& dialog, HWND view);
void DetachClassicDialogIndicator(DialogScope& dialog) noexcept;
void UntrackDialog(HWND window) noexcept;
struct DialogView {
    IUnknown* folder;
    fs::path path;
    HWND window;
};

std::mutex dialogViewsMutex;
std::map<const DialogScope*, DialogView> dialogViews;
std::map<const void*, const DialogScope*> dialogStores;
std::map<const void*, const DialogScope*> dialogCategoryTasks;
std::atomic_uint activeDialogs{};
std::atomic_bool dialogApiActive{};
thread_local DialogScope* currentDialog;
thread_local HWND classicMenuDialog;

struct DialogScope : std::enable_shared_from_this<DialogScope> {
    DialogScope(DialogKind kind, HWND root, IFileDialog* dialog, const PinStore& store)
        : kind(kind), rootWindow(root), dialog(dialog), store(store) {}

    void Link() {
        cleanup.Arm(rootWindow, [](HWND target, DWORD_PTR) { UntrackDialog(target); });
        previous = std::exchange(currentDialog, this);
        ++activeDialogs;
    }

    void Unlink() noexcept {
        if (stopped) return;
        stopped = true;
        if (classicMenuDialog && Owns(classicMenuDialog)) EndMenu();
        DetachClassicDialogIndicator(*this);
        const std::scoped_lock lock(dialogViewsMutex);
        dialogViews.erase(this);
        for (const auto& store : stores) dialogStores.erase(store.Get());
        std::erase_if(dialogCategoryTasks, [this](const auto& entry) { return entry.second == this; });
        for (auto** link = &currentDialog; *link; link = &(*link)->previous) {
            if (*link != this) continue;
            *link = previous;
            break;
        }
        --activeDialogs;
    }

    void Update() noexcept;
    bool Enabled() const {
        return dialogApiActive && (dialogKinds.load(std::memory_order_relaxed) & static_cast<unsigned>(kind)) != 0;
    }

    bool Owns(HWND window) const {
        return GetAncestor(window, GA_ROOT) == rootWindow;
    }

    DialogKind kind;
    HWND rootWindow;
    const DWORD thread = GetCurrentThreadId();
    CleanupWindow cleanup;
    UINT_PTR timer{};
    ComPtr<IFileDialog> dialog;
    PinStore store;
    DialogScope* previous{};
    HWND lastView{};
    HWND classicIndicatorView{};
    std::wstring lastFolder;
    PinNamesSnapshot lastPins;
    std::vector<ComPtr<IUnknown>> stores;
    mutable std::vector<ComPtr<IUnknown>> folderAliases;
    ComPtr<IFolderView2> lastFolderView;
    ComPtr<IShellFolder> lastShellFolder;
    bool updating{};
    bool stopped{};
};

std::mutex dialogTrackersMutex;
std::condition_variable dialogTrackersChanged;
// Process exit can destroy globals after the dialog threads have stopped.
[[clang::no_destroy]] std::optional<std::map<HWND, std::shared_ptr<DialogScope>>> dialogTrackers;
unsigned dialogCallbacks{};

struct DialogCallback {
    explicit DialogCallback(bool drainWhileStopping = false) {
        const std::scoped_lock lock(dialogTrackersMutex);
        active = dialogApiActive;
        counted = active || drainWhileStopping;
        if (counted) ++dialogCallbacks;
    }

    ~DialogCallback() {
        if (!counted) return;
        const std::scoped_lock lock(dialogTrackersMutex);
        --dialogCallbacks;
        dialogTrackersChanged.notify_all();
    }

    bool active{};
    bool counted{};
};

void StartDialogTracking(HWND window, IFileDialog* dialog) noexcept try {
    FILEOPENDIALOGOPTIONS options{};
    if (FAILED(dialog->GetOptions(&options))) return;
    ComPtr<IFileSaveDialog> save;
    const auto kind = (options & FOS_PICKFOLDERS) ? DialogKind::Folder :
                      SUCCEEDED(dialog->QueryInterface(IID_PPV_ARGS(&save))) ? DialogKind::Save : DialogKind::Open;
    if (!CommandUiMessage() || !nativePinStore) return;
    const auto scope = std::make_shared<DialogScope>(kind, window, dialog, *nativePinStore);
    const std::scoped_lock lock(dialogTrackersMutex);
    if (!dialogApiActive || !scope->cleanup.get() || !IsWindow(window)) return;
    const auto [entry, inserted] = dialogTrackers->try_emplace(window, scope);
    if (!inserted) return;
    scope->timer = SetTimer(window, reinterpret_cast<UINT_PTR>(scope.get()), 200, nullptr);
    if (!scope->timer) {
        dialogTrackers->erase(entry);
        return;
    }
    scope->Link();
} catch (...) {}

void UntrackDialog(HWND window) noexcept {
    std::shared_ptr<DialogScope> scope;
    {
        const std::scoped_lock lock(dialogTrackersMutex);
        if (!dialogTrackers) return;
        const auto entry = dialogTrackers->find(window);
        // An HWND recycled after a missed destruction can belong to a new STA.
        if (entry == dialogTrackers->end() || entry->second->thread != GetCurrentThreadId()) return;
        scope = std::move(entry->second);
        dialogTrackers->erase(entry);
        ++dialogCallbacks;
    }
    scope->cleanup.reset();
    if (scope->timer && SameOwner(window, scope->thread)) KillTimer(window, scope->timer);
    scope->Unlink();
    scope.reset();
    const std::scoped_lock lock(dialogTrackersMutex);
    --dialogCallbacks;
    dialogTrackersChanged.notify_all();
}

bool UpdateTrackedDialog(HWND window, UINT_PTR timer) noexcept {
    const DialogCallback callback;
    std::shared_ptr<DialogScope> scope;
    {
        const std::scoped_lock lock(dialogTrackersMutex);
        if (!dialogTrackers) return false;
        const auto entry = dialogTrackers->find(window);
        if (entry == dialogTrackers->end() || entry->second->thread != GetCurrentThreadId() ||
            entry->second->timer != timer) return false;
        scope = entry->second;
    }
    if (callback.active) scope->Update();
    return true;
}

void StopDialogTracking() noexcept {
    std::unique_lock lock(dialogTrackersMutex);
    DrainWindows(lock, dialogTrackersChanged, *dialogTrackers, L"file dialog",
                 [](const auto& scope) { return std::pair{scope->thread, &scope->cleanup}; });
    const auto idle = [] { return dialogCallbacks == 0; };
    if (!dialogTrackersChanged.wait_for(lock, std::chrono::seconds(2), idle)) {
        Wh_Log(L"Waiting for %u file dialog callbacks", dialogCallbacks);
        dialogTrackersChanged.wait(lock, idle);
    }
}

DialogScope* DialogForWindow(HWND window) {
    for (auto* dialog = currentDialog; dialog; dialog = dialog->previous)
        if (!dialog->stopped && dialog->Owns(window)) return dialog;
    return nullptr;
}

DialogScope* DialogForPaint(HDC dc) {
    if (!currentDialog) return nullptr;
    if (const auto window = WindowFromDC(dc)) return DialogForWindow(window);
    for (auto* dialog = currentDialog; dialog; dialog = dialog->previous)
        if (dialog->lastView && IsWindow(dialog->lastView)) return dialog;
    return nullptr;
}

HWND DialogViewForPaint(HDC dc) {
    const auto* dialog = DialogForPaint(dc);
    return dialog && dialog->Enabled() ? dialog->lastView : nullptr;
}

void RedrawDialogItemIcons() {
    const std::scoped_lock lock(dialogViewsMutex);
    for (const auto& [scope, view] : dialogViews) {
        if (scope->Enabled() && WindowHasClass(view.window, L"SHELLDLL_DefView"))
            RedrawWindow(view.window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
    }
}

void DialogScope::Update() noexcept try {
    if (updating || stopped || !dialogApiActive) return;
    ComPtr<IShellBrowser> browser;
    ComPtr<::IServiceProvider> provider;
    if (SUCCEEDED(dialog->QueryInterface(IID_PPV_ARGS(&provider))))
        provider->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser));
    if (!browser) {
        constexpr UINT getShellBrowser = WM_USER + 7;
        browser = reinterpret_cast<IShellBrowser*>(SendMessageW(rootWindow, getShellBrowser, 0, 0));
    }

    ComPtr<IShellView> view;
    ComPtr<IFolderView2> folderView;
    ComPtr<IShellFolder> folder;
    ComPtr<IUnknown> identity;
    ComPtr<IPersistFolder2> persisted;
    HWND viewWindow{};
    if (!browser || FAILED(browser->QueryActiveShellView(&view)) || !view ||
        FAILED(view->GetWindow(&viewWindow)) || !viewWindow || !Owns(viewWindow) ||
        FAILED(view.As(&folderView)) || FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder))) || !folder ||
        FAILED(folder.As(&identity)) || FAILED(folder.As(&persisted))) return;
    const auto path = FileSystemFolderPath(*persisted.Get());
    if (!path) {
        {
            const std::scoped_lock lock(dialogViewsMutex);
            dialogViews.erase(this);
        }
        lastView = nullptr;
        lastFolder.clear();
        lastPins.reset();
        lastFolderView.Reset();
        lastShellFolder.Reset();
        DetachClassicDialogIndicator(*this);
        return;
    }
    const auto key = FolderKey(*path);
    {
        const std::scoped_lock lock(dialogViewsMutex);
        if (stopped || !dialogApiActive) return;
        const auto tracked = dialogViews.find(this);
        if (tracked == dialogViews.end() || tracked->second.folder != identity.Get() || tracked->second.window != viewWindow ||
            CompareNames(tracked->second.path.native(), key) != CSTR_EQUAL) {
            dialogViews.insert_or_assign(this, DialogView{identity.Get(), fs::path(key), viewWindow});
        }
    }
    lastFolderView = folderView;
    lastShellFolder = folder;
    AttachClassicDialogIndicator(*this, viewWindow);
    const bool enabled = Enabled();
    const auto pins = enabled ? indicatorPins.Snapshot(store, *path) : PinNamesSnapshot{};
    const bool sameView = lastView == viewWindow && CompareNames(lastFolder, key) == CSTR_EQUAL;
    if (sameView && (lastPins == pins || (lastPins && pins && *lastPins == *pins))) return;
    // Explorer may have applied pins before the new dialog view was identified.
    const bool refresh = (!enabled && explorerProcess && !sameView) ||
                         (pins && !pins->empty()) || (sameView && lastPins && !lastPins->empty());
    lastView = viewWindow;
    lastFolder = key;
    lastPins = pins;
    if (refresh && !stopped && dialogApiActive) {
        updating = true;
        view->Refresh();
        updating = false;
        if (!stopped) RedrawWindow(viewWindow, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
    }
} catch (...) { updating = false; }

bool NativeFolderAllowed(IUnknown& folder) {
    if (!activeDialogs.load(std::memory_order_relaxed)) return explorerProcess;
    ComPtr<IUnknown> identity;
    if (FAILED(folder.QueryInterface(IID_PPV_ARGS(&identity)))) return false;
    {
        const std::scoped_lock lock(dialogViewsMutex);
        bool matched = false;
        for (const auto& [scope, details] : dialogViews) {
            if (details.folder != identity.Get() &&
                std::ranges::none_of(scope->folderAliases, [&](const auto& alias) { return alias.Get() == identity.Get(); }))
                continue;
            if (!scope->Enabled()) return false;
            matched = true;
        }
        if (matched || explorerProcess) return true;
    }
    // The Shell can use a separate folder object for background sorting or grouping.
    // A disabled dialog for the same folder takes priority over this path fallback.
    ComPtr<IPersistFolder2> persisted;
    if (FAILED(folder.QueryInterface(IID_PPV_ARGS(&persisted)))) return explorerProcess;
    const auto path = FileSystemFolderPath(*persisted.Get());
    if (!path) return explorerProcess;
    const auto key = FolderKey(*path);
    const std::scoped_lock lock(dialogViewsMutex);
    bool matched = false;
    for (const auto& [scope, details] : dialogViews) {
        if (CompareNames(details.path.native(), key) != CSTR_EQUAL) continue;
        if (!scope->Enabled()) return false;
        matched = true;
    }
    return matched || explorerProcess;
}

using DoClassicMenu = void (*)(void*, IContextMenu*, HMENU, const POINT&, IShellItemArray*);
using ShowClassicMenu = UINT (*)(HMENU, HWND, POINT, bool, bool, int);
DoClassicMenu originalDoClassicMenu;
ShowClassicMenu originalShowClassicMenu;
thread_local IShellItemArray* classicMenuItems;
struct ClassicMenuCall {
    HWND owner;
    DWORD thread = GetCurrentThreadId();
    ClassicMenuCall* next{};
    bool cancelOnOwnerThread{};
    bool cancelSent{};
};
thread_local ClassicMenuCall* currentClassicMenu;
std::mutex classicMenuMutex;
std::condition_variable classicMenuClosed;
ClassicMenuCall* classicMenuCalls;

bool StartClassicMenuCall(ClassicMenuCall& call) {
    const std::scoped_lock lock(classicMenuMutex);
    if (!classicMenuHooksReady || !classicMenuEnabled) return false;
    call.next = std::exchange(classicMenuCalls, &call);
    return true;
}

void DoClassicMenuHook(void* view, IContextMenu* contextMenu, HMENU menu, const POINT& point, IShellItemArray* items) {
    ClassicMenuCall call{GetActiveWindow()};
    if (!StartClassicMenuCall(call)) {
        [[clang::musttail]] return originalDoClassicMenu(view, contextMenu, menu, point, items);
    }
    struct RestoreItems {
        IShellItemArray* items;
        ClassicMenuCall* previous;
        ClassicMenuCall& call;
        ~RestoreItems() {
            classicMenuItems = items;
            currentClassicMenu = previous;
            const std::scoped_lock lock(classicMenuMutex);
            for (auto** link = &classicMenuCalls; *link; link = &(*link)->next) {
                if (*link != &call) continue;
                *link = call.next;
                break;
            }
            classicMenuClosed.notify_all();
        }
    } restore{std::exchange(classicMenuItems, items), std::exchange(currentClassicMenu, &call), call};
    originalDoClassicMenu(view, contextMenu, menu, point, items);
}

std::optional<ExplorerSelection> ClassicMenuSelection(HWND owner, HWND& explorerWindow) {
    if (const auto* dialog = DialogForWindow(owner)) {
        if (!dialog->Enabled()) return std::nullopt;
        auto item = SingleFileSystemItem(classicMenuItems);
        if (item) return ExplorerSelection{item->parent_path(), std::move(*item)};
        return std::nullopt;
    }
    if (!explorerProcess) return std::nullopt;
    const auto root = GetAncestor(owner, GA_ROOT);
    if (!WindowHasClass(root, L"CabinetWClass")) return std::nullopt;
    const auto shell = ActiveShellView(root);
    HWND viewWindow{};
    if (!shell || FAILED(shell->GetWindow(&viewWindow)) || viewWindow != owner) return std::nullopt;
    auto selection = ViewSelection(shell);
    const auto item = SingleFileSystemItem(classicMenuItems);
    if (!selection || !item || CompareNames(selection->item.native(), item->native()) != CSTR_EQUAL) return std::nullopt;
    explorerWindow = root;
    return selection;
}

bool RasterizeCommandSvg(PCWSTR path, int size, void* pixels) {
    ComPtr<IStream> stream;
    ComPtr<IWICImagingFactory> imaging;
    ComPtr<IWICBitmap> bitmap;
    ComPtr<ID2D1Factory> factory;
    ComPtr<ID2D1RenderTarget> target;
    ComPtr<ID2D1DeviceContext5> context;
    ComPtr<ID2D1SvgDocument> document;
    const auto properties = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
    if (FAILED(SHCreateStreamOnFileW(path, STGM_READ | STGM_SHARE_DENY_NONE, &stream)) ||
        FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&imaging))) ||
        FAILED(imaging->CreateBitmap(size, size, GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnLoad, &bitmap)) ||
        FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, factory.GetAddressOf())) ||
        FAILED(factory->CreateWicBitmapRenderTarget(bitmap.Get(), properties, &target)) || FAILED(target.As(&context)) ||
        FAILED(context->CreateSvgDocument(stream.Get(), D2D1::SizeF(size, size), &document))) return false;
    context->BeginDraw();
    context->Clear(D2D1::ColorF(0, 0));
    context->DrawSvgDocument(document.Get());
    return SUCCEEDED(context->EndDraw()) && SUCCEEDED(bitmap->CopyPixels(nullptr, size * sizeof(DWORD),
        size * size * sizeof(DWORD), static_cast<BYTE*>(pixels)));
}

bool RasterizeCommandGlyph(HBITMAP bitmap, PinAction action, int size, COLORREF foreground, DWORD* pixels) {
    const std::unique_ptr<std::remove_pointer_t<HFONT>, decltype(&DeleteObject)>
        font(CreateFontW(-size, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                        ANTIALIASED_QUALITY, 0, L"Segoe Fluent Icons"), DeleteObject);
    const std::unique_ptr<std::remove_pointer_t<HDC>, decltype(&DeleteDC)> dc(CreateCompatibleDC(nullptr), DeleteDC);
    if (!font || !dc || !SelectObject(dc.get(), bitmap) || !SelectObject(dc.get(), font.get())) return false;
    std::fill_n(pixels, size * size, 0);
    SetBkMode(dc.get(), TRANSPARENT);
    SetTextColor(dc.get(), RGB(255, 255, 255));
    RECT bounds{0, 0, size, size};
    if (!DrawTextW(dc.get(), CommandGlyph(action), 1, &bounds, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX)) return false;
    GdiFlush();
    for (auto& pixel : std::span(pixels, size * size)) {
        const DWORD alpha = pixel & 0xff;
        pixel = (alpha << 24) | ((GetRValue(foreground) * alpha / 255) << 16) |
                ((GetGValue(foreground) * alpha / 255) << 8) | (GetBValue(foreground) * alpha / 255);
    }
    return true;
}

HBITMAP ClassicMenuIcon(HWND owner, PinAction action) {
    const int size = std::clamp(MulDiv(16, GetDpiForWindow(owner), 96), 16, 64);
    DWORD light = 1, length = sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &length);
    const bool highContrast = HighContrastCommands();
    const auto color = highContrast ? GetSysColor(COLOR_MENUTEXT) : light ? RGB(0, 0, 0) : RGB(255, 255, 255);
    auto key = std::tuple(CommandIconAsset(action, !light, highContrast), action, size, color);
    using Bitmap = std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&DeleteObject)>;
    static std::mutex mutex;
    static std::map<decltype(key), Bitmap> icons;
    {
        const std::scoped_lock lock(mutex);
        if (const auto found = icons.find(key); found != icons.end()) return found->second.get();
    }
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    void* pixels{};
    Bitmap bitmap(CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &pixels, nullptr, 0), DeleteObject);
    if (!bitmap || (!RasterizeCommandSvg(std::get<0>(key).c_str(), size, pixels) &&
                    !RasterizeCommandGlyph(bitmap.get(), action, size, color, static_cast<DWORD*>(pixels)))) return nullptr;
    const std::scoped_lock lock(mutex);
    return icons.try_emplace(std::move(key), std::move(bitmap)).first->second.get();
}

LRESULT CALLBACK ClassicMenuOwnerSubclass(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
                                          UINT_PTR id, DWORD_PTR) {
    constexpr auto cancel = static_cast<WPARAM>(CommandUiOperation::CancelClassicMenu);
    if (currentClassicMenu && id == reinterpret_cast<UINT_PTR>(currentClassicMenu) &&
        IsStopRequest(message, wParam, lParam, CommandUiOperation::CancelClassicMenu)) {
        EndMenu();
        return 0;
    }
    if (message == WM_ENTERMENULOOP && currentClassicMenu && !classicMenuEnabled)
        PostMessageW(window, CommandUiMessage(), cancel, 0);
    if (message == WM_NCDESTROY) RemoveWindowSubclass(window, ClassicMenuOwnerSubclass, id);
    return DefSubclassProc(window, message, wParam, lParam);
}

UINT ShowClassicMenuHook(HMENU menu, HWND owner, POINT point, bool first, bool second, int flags) {
    if (!currentClassicMenu) {
        [[clang::musttail]] return originalShowClassicMenu(menu, owner, point, first, second, flags);
    }
    const auto show = [&] {
        if (!classicMenuEnabled) return 0u;
        const auto id = reinterpret_cast<UINT_PTR>(currentClassicMenu);
        const bool installed = owner && CommandUiMessage() &&
                               SetWindowSubclass(owner, ClassicMenuOwnerSubclass, id, 0);
        struct RemoveCancelSubclass {
            HWND window;
            UINT_PTR id;
            ~RemoveCancelSubclass() {
                if (window && !RemoveWindowSubclass(window, ClassicMenuOwnerSubclass, id) &&
                    SameOwner(window, GetCurrentThreadId()))
                    Wh_Log(L"Classic menu subclass already gone from %p", window);
            }
        } remove{installed ? owner : nullptr, id};
        {
            const std::scoped_lock lock(classicMenuMutex);
            if (!classicMenuEnabled) return 0u;
            if (owner) currentClassicMenu->owner = owner;
            currentClassicMenu->cancelOnOwnerThread = installed;
        }
        return originalShowClassicMenu(menu, owner, point, first, second, flags);
    };
    struct RestoreDialogMenu {
        HWND previous;
        ~RestoreDialogMenu() { classicMenuDialog = previous; }
    } restore{std::exchange(classicMenuDialog, DialogForWindow(owner) ? GetAncestor(owner, GA_ROOT) : nullptr)};
    if (!classicMenuEnabled.load(std::memory_order_relaxed) || !classicMenuItems || !menu || !nativePinStore ||
        !WindowHasClass(owner, L"SHELLDLL_DefView")) return show();
    HWND explorerWindow{};
    std::optional<ExplorerSelection> selection;
    auto action = PinAction::Pin;
    HBITMAP icon{};
    UINT position{};
    try {
        selection = ClassicMenuSelection(owner, explorerWindow);
        if (!selection) return show();
        const auto names = indicatorPins.Snapshot(*nativePinStore, selection->folder);
        if (names && names->contains(selection->item.filename().native())) action = PinAction::Unpin;
        position = ClassicMenuPosition(menu, !explorerWindow);
        icon = ClassicMenuIcon(owner, action);
    } catch (...) { return show(); }
    UINT command = 0xfffe;
    while (command >= 0xff00 && GetMenuState(menu, command, MF_BYCOMMAND) != static_cast<UINT>(-1)) --command;
    if (command < 0xff00) return show();
    const auto text = LocalizedPinText(GetUserDefaultUILanguage());
    MENUITEMINFOW entry{};
    entry.cbSize = sizeof(entry);
    entry.fMask = MIIM_STRING | MIIM_ID | MIIM_BITMAP;
    entry.wID = command;
    entry.dwTypeData = const_cast<PWSTR>(action == PinAction::Pin ? text.pin : text.unpin);
    entry.hbmpItem = icon;
    if (!InsertMenuItemW(menu, position, TRUE, &entry)) return show();
    const UINT picked = show();
    RemoveMenu(menu, command, MF_BYCOMMAND);
    if (picked != command) return picked;
    if (!classicMenuEnabled || !nativePinStore) return 0;
    try {
        QueueModuleWork([store = *nativePinStore, selection = std::move(*selection), action, explorerWindow] {
            try {
                if (indicatorPins.Apply(store, selection, action)) {
                    NotifyPinChange(selection.folder);
                } else if (explorerWindow) {
                    PostCommandUpdate(explorerWindow, CommandUiOperation::RefreshToolbar);
                }
            } catch (...) {}
        });
    } catch (...) {}
    return 0;
}

void StopClassicMenus() noexcept {
    std::unique_lock lock(classicMenuMutex);
    classicMenuEnabled = false;
    const auto start = GetTickCount64();
    bool reported = false;
    bool fallback = false;
    while (classicMenuCalls) {
        auto* call = classicMenuCalls;
        for (; call && call->cancelSent; call = call->next) {}
        if (!call) {
            if (classicMenuClosed.wait_for(lock, std::chrono::milliseconds(reported ? 500 : 100),
                                           [] { return !classicMenuCalls; })) break;
            if (!reported && GetTickCount64() - start >= 2000) {
                reported = true;
                Wh_Log(L"Waiting for classic context menus to close");
            }
            fallback = !fallback;
            // Retry only our own cancel handler. Repeating WM_CANCELMODE could
            // interrupt unrelated operations after the original popup closed.
            for (auto* pending = classicMenuCalls; pending; pending = pending->next) {
                if (pending->cancelOnOwnerThread) pending->cancelSent = false;
            }
            continue;
        }
        call->cancelSent = true;
        const HWND owner = call->owner;
        const DWORD thread = call->thread;
        const bool cancelOnOwnerThread = call->cancelOnOwnerThread;
        lock.unlock();
        if (owner && SameOwner(owner, thread)) {
            if (cancelOnOwnerThread)
                SendStopRequest(owner, CommandUiOperation::CancelClassicMenu, fallback);
            else
                SendMessageTimeoutW(owner, WM_CANCELMODE, 0, 0, SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT, 250, nullptr);
        }
        lock.lock();
    }
}

RECT DialogShortcutBounds(const RECT& icon) {
    const LONG height = icon.bottom - icon.top;
    const LONG width = icon.right - icon.left;
    const LONG size = MulDiv(std::min(width, height), 5, 12);
    return {0, height - size, size, height};
}

void DrawClassicDialogPin(const NMLVCUSTOMDRAW& item, const DialogScope& dialog) {
    if (!dialog.lastFolderView || !dialog.lastShellFolder || item.nmcd.dwItemSpec > INT_MAX) return;
    const int row = static_cast<int>(item.nmcd.dwItemSpec);
    PITEMID_CHILD raw{};
    if (FAILED(dialog.lastFolderView->Item(row, &raw)) || !raw) return;
    const std::unique_ptr<std::remove_pointer_t<PITEMID_CHILD>, decltype(&CoTaskMemFree)> child(raw, CoTaskMemFree);
    STRRET itemName{};
    if (FAILED(dialog.lastShellFolder->GetDisplayNameOf(child.get(), SHGDN_INFOLDER | SHGDN_FORPARSING, &itemName))) return;
    PWSTR result{};
    const auto converted = StrRetToStrW(&itemName, child.get(), &result);
    const std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> name(result, CoTaskMemFree);
    if (FAILED(converted) || !name || !dialog.lastPins->contains(LeafName(name.get()))) return;

    const HWND list = item.nmcd.hdr.hwndFrom;
    RECT icon{LVIR_ICON, 0, 0, 0};
    if (!ListView_GetItemRect(list, row, &icon, LVIR_ICON) || IsRectEmpty(&icon)) return;
    const auto mode = ListView_GetView(list);
    const auto images = ListView_GetImageList(list, mode == LV_VIEW_ICON || mode == LV_VIEW_TILE ? LVSIL_NORMAL : LVSIL_SMALL);
    int width{}, height{};
    if (images && ImageList_GetIconSize(images, &width, &height)) {
        if (height < icon.bottom - icon.top) {
            icon.top += (icon.bottom - icon.top - height) / 2;
            icon.bottom = icon.top + height;
        }
        if (width < icon.right - icon.left) {
            icon.left += (icon.right - icon.left - width) / 2;
            icon.right = icon.left + width;
        }
    }
    DrawPinnedIndicator(item.nmcd.hdc, icon, DialogShortcutBounds(icon));
}

constexpr UINT_PTR classicDialogIndicatorId = 1;
std::mutex classicDialogIndicatorMutex;
// Keep the callback's weak reference stable during nested notifications.
std::map<HWND, std::weak_ptr<DialogScope>> classicDialogIndicatorWindows;

LRESULT CALLBACK ClassicDialogIndicatorSubclass(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
                                                UINT_PTR, DWORD_PTR data) {
    const DialogCallback callback(true);
    auto& owner = *reinterpret_cast<std::weak_ptr<DialogScope>*>(data);
    if (message == WM_NCDESTROY) {
        if (const auto scope = owner.lock()) DetachClassicDialogIndicator(*scope);
        return DefSubclassProc(window, message, wParam, lParam);
    }
    if (message != WM_NOTIFY || !lParam) return DefSubclassProc(window, message, wParam, lParam);
    const auto& notification = *reinterpret_cast<const NMHDR*>(lParam);
    if (notification.code != NM_CUSTOMDRAW || !WindowHasClass(notification.hwndFrom, L"SysListView32"))
        return DefSubclassProc(window, message, wParam, lParam);
    const auto scope = owner.lock();
    if (!scope) return DefSubclassProc(window, message, wParam, lParam);
    auto& dialog = *scope;
    const auto result = DefSubclassProc(window, message, wParam, lParam);
    if (!callback.active || dialog.stopped || window != dialog.classicIndicatorView ||
        !dialog.Enabled() || !indicatorEnabled.load(std::memory_order_relaxed) ||
        !dialog.lastPins || dialog.lastPins->empty()) return result;
    const auto& drawing = *reinterpret_cast<const NMLVCUSTOMDRAW*>(lParam);
    switch (drawing.nmcd.dwDrawStage) {
        case CDDS_PREPAINT: return result | CDRF_NOTIFYITEMDRAW;
        case CDDS_ITEMPREPAINT: return result | CDRF_NOTIFYPOSTPAINT;
        case CDDS_ITEMPOSTPAINT:
            try { DrawClassicDialogPin(drawing, dialog); } catch (...) {}
            break;
    }
    return result;
}

void DetachClassicDialogIndicator(DialogScope& dialog) noexcept {
    const HWND view = std::exchange(dialog.classicIndicatorView, nullptr);
    if (!view) return;
    if (!RemoveWindowSubclass(view, ClassicDialogIndicatorSubclass, classicDialogIndicatorId))
        Wh_Log(L"Classic dialog indicator subclass already gone from %p", view);
    const std::scoped_lock lock(classicDialogIndicatorMutex);
    classicDialogIndicatorWindows.erase(view);
}

void AttachClassicDialogIndicator(DialogScope& dialog, HWND view) {
    if (dialog.classicIndicatorView == view) return;
    DetachClassicDialogIndicator(dialog);
    if (!dialog.Enabled() || !indicatorEnabled.load(std::memory_order_relaxed) ||
        !WindowHasClass(view, L"SHELLDLL_DefView") || !FindWindowExW(view, nullptr, L"SysListView32", nullptr) ||
        !CommandUiMessage()) return;
    const std::scoped_lock lock(classicDialogIndicatorMutex);
    if (!indicatorEnabled.load(std::memory_order_relaxed)) return;
    const auto [entry, added] = classicDialogIndicatorWindows.try_emplace(view, dialog.weak_from_this());
    if (!added) return;
    if (!SetWindowSubclass(view, ClassicDialogIndicatorSubclass, classicDialogIndicatorId,
                           reinterpret_cast<DWORD_PTR>(&entry->second))) {
        classicDialogIndicatorWindows.erase(entry);
        return;
    }
    dialog.classicIndicatorView = view;
}

bool EnsureShellFeatures(bool initial);
std::mutex dialogHookMutex;
std::array<DLGPROC, 2> dialogProcTargets{};
std::array<DLGPROC, 2> originalDialogProcs{};
std::array<const void*, 2> fileDialogVtables{};

const void* FileDialogVtable(HMODULE module, REFCLSID id) {
    using GetClassObject = HRESULT (WINAPI*)(REFCLSID, REFIID, void**);
    const auto getClassObject = reinterpret_cast<GetClassObject>(GetProcAddress(module, "DllGetClassObject"));
    ComPtr<IClassFactory> factory;
    ComPtr<IUnknown> dialog;
    if (!getClassObject || FAILED(getClassObject(id, IID_PPV_ARGS(&factory))) ||
        FAILED(factory->CreateInstance(nullptr, IID_PPV_ARGS(&dialog)))) return nullptr;
    return *reinterpret_cast<const void* const*>(dialog.Get());
}

IUnknown* FileDialogIdentity(LPARAM data) {
    // The dialog procedure receives the complete object. Its public COM interface can
    // follow the object's private primary vtable. Use only a verified interface pointer.
    std::array<const void*, 2> header{};
    if (!data || !ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(data),
                                    header.data(), sizeof(header), nullptr)) return nullptr;
    for (size_t i = 0; i < header.size(); ++i) {
        if (header[i] && std::ranges::find(fileDialogVtables, header[i]) != fileDialogVtables.end()) {
            return reinterpret_cast<IUnknown*>(static_cast<UINT_PTR>(data) + i * sizeof(void*));
        }
    }
    return nullptr;
}

void TrackFileDialog(HWND window, LPARAM data) noexcept {
    const DialogCallback callback;
    if (!callback.active || !WindowHasClass(window, L"#32770")) return;
    IUnknown* identity;
    {
        const std::scoped_lock lock(dialogHookMutex);
        identity = FileDialogIdentity(data);
    }
    ComPtr<IFileDialog> dialog;
    if (identity && SUCCEEDED(identity->QueryInterface(IID_PPV_ARGS(&dialog))))
        StartDialogTracking(window, dialog.Get());
}

template <size_t Slot>
INT_PTR CALLBACK FileDialogProcHook(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_INITDIALOG) TrackFileDialog(window, lParam);
    if (message == WM_NCDESTROY) UntrackDialog(window);
    if (message == WM_TIMER && UpdateTrackedDialog(window, wParam)) return TRUE;
    if (IsStopRequest(message, wParam, lParam, CommandUiOperation::Remove)) {
        UntrackDialog(window);
        return TRUE;
    }
    [[clang::musttail]] return originalDialogProcs[Slot](window, message, wParam, lParam);
}

void HookFileDialogProc(DLGPROC procedure, LPARAM data) noexcept try {
    if (!dialogApiActive || !data) return;
    const auto commonDialogs = GetModuleHandleW(L"comdlg32.dll");
    if (!IsModuleCode(commonDialogs, procedure)) return;

    // Compare the WM_INITDIALOG data with the registered file dialog classes.
    bool resolveVtables;
    {
        const std::scoped_lock lock(dialogHookMutex);
        if (!dialogApiActive || std::ranges::find(dialogProcTargets, procedure) != dialogProcTargets.end()) return;
        resolveVtables = !fileDialogVtables[0] || !fileDialogVtables[1];
    }
    if (resolveVtables) {
        const auto open = FileDialogVtable(commonDialogs, CLSID_FileOpenDialog);
        const auto save = FileDialogVtable(commonDialogs, CLSID_FileSaveDialog);
        const std::scoped_lock lock(dialogHookMutex);
        if (open) fileDialogVtables[0] = open;
        if (save) fileDialogVtables[1] = save;
    }
    {
        const std::scoped_lock lock(dialogHookMutex);
        if (!FileDialogIdentity(data)) return;
    }
    if (!EnsureShellFeatures(false)) return;
    const std::scoped_lock lock(dialogHookMutex);
    if (!dialogApiActive || std::ranges::find(dialogProcTargets, procedure) != dialogProcTargets.end()) return;
    constexpr std::array hooks{FileDialogProcHook<0>, FileDialogProcHook<1>};
    for (size_t i = 0; i < hooks.size(); ++i) {
        if (dialogProcTargets[i]) continue;
        if (!ownedCommonDialogs && !GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                reinterpret_cast<PCWSTR>(procedure), &ownedCommonDialogs)) return;
        if (WindhawkUtils::SetFunctionHook(procedure, hooks[i], &originalDialogProcs[i])) {
            dialogProcTargets[i] = procedure;
            if (!Wh_ApplyHookOperations()) Wh_Log(L"Could not apply the file dialog window procedure hook");
        }
        return;
    }
} catch (...) {}

decltype(&DialogBoxIndirectParamW) originalDialogBox;

INT_PTR WINAPI DialogBoxHook(HINSTANCE instance, LPCDLGTEMPLATEW resource, HWND owner, DLGPROC procedure, LPARAM data) {
    HookFileDialogProc(procedure, data);
    // No frame in the mod may remain on the stack while user32 runs the modal loop.
    [[clang::musttail]] return originalDialogBox(instance, resource, owner, procedure, data);
}

bool PrepareFileDialogs() {
    const auto user = GetModuleHandleW(L"user32.dll");
    const auto create = user ? reinterpret_cast<decltype(&DialogBoxIndirectParamW)>(
                                   GetProcAddress(user, "DialogBoxIndirectParamW")) : nullptr;
    if (!create || !WindhawkUtils::SetFunctionHook(create, DialogBoxHook, &originalDialogBox)) return false;
    dialogApiActive = true;
    return true;
}

PinNamesSnapshot NativeFolderPins(const fs::path& folder) {
    return indicatorPins.Snapshot(*nativePinStore, folder);
}

InitializeItemStore nativeInitializeStore;
CreateCategoryTask nativeCreateCategoryTask;
MergeEnumeratedItems nativeMergeEnumeratedItems;
thread_local bool suppressEnumPins;

HRESULT NativeInitializeStoreHook(IUnknown* store, PCIDLIST_ABSOLUTE folder) {
    // The view initializes its store on the UI thread and later sorts it on a worker.
    {
        const std::scoped_lock lock(dialogViewsMutex);
        if (dialogApiActive && currentDialog && !currentDialog->stopped) {
            try {
                if (!dialogStores.contains(store)) {
                    currentDialog->stores.emplace_back(store);
                    dialogStores.emplace(store, currentDialog);
                }
            } catch (...) {}
        }
    }
    return nativeInitializeStore(store, folder);
}

bool NativeStoreAllowed(IUnknown* store, IShellFolder* folder) {
    ComPtr<IUnknown> identity;
    std::unique_lock lock(dialogViewsMutex);
    auto found = dialogStores.find(store);
    if (found == dialogStores.end()) return true;
    if (!folder) return found->second->Enabled();

    // Resolving the COM identity can reenter Shell code.
    lock.unlock();
    folder->QueryInterface(IID_PPV_ARGS(&identity));
    lock.lock();
    found = dialogStores.find(store);
    if (found == dialogStores.end()) return true;
    const auto* scope = found->second;
    if (identity && std::ranges::none_of(scope->folderAliases, [&](const auto& alias) { return alias.Get() == identity.Get(); })) {
        try { scope->folderAliases.push_back(std::move(identity)); } catch (...) {}
    }
    return scope->Enabled();
}

HRESULT NativeMergeEnumeratedItemsHook(void* task, BOOL append, IShellFolder* folder, IUnknown* firstStore,
                                       void* firstItems, IUnknown* secondStore, void* secondItems) {
    // The enum task sorts a temporary store before merging it into the view's store.
    const bool disabled = activeDialogs.load(std::memory_order_relaxed) &&
                          (!NativeStoreAllowed(firstStore, folder) || !NativeStoreAllowed(secondStore, folder));
    struct RestoreScope {
        bool previous;
        ~RestoreScope() { suppressEnumPins = previous; }
    } restore{std::exchange(suppressEnumPins, disabled || suppressEnumPins)};
    return nativeMergeEnumeratedItems(task, append, folder, firstStore, firstItems, secondStore, secondItems);
}

HRESULT NativeCreateCategoryTaskHook(void* lock, IUnknown* store, void* keys, REFPROPERTYKEY property, void* categorizer,
                                     REFPROPERTYKEY sort, void* viewState, void** task) {
    const auto result = nativeCreateCategoryTask(lock, store, keys, property, categorizer, sort, viewState, task);
    if (SUCCEEDED(result) && task && *task) {
        const std::scoped_lock lock(dialogViewsMutex);
        dialogCategoryTasks.erase(*task);
        const auto found = dialogStores.find(store);
        if (found != dialogStores.end()) {
            try { dialogCategoryTasks.emplace(*task, found->second); } catch (...) {}
        }
    }
    return result;
}

BOOL NativeSortHook(void* request) {
    if (!explorerProcess && !activeDialogs.load(std::memory_order_relaxed)) return nativeSortOriginal(request);
    return RunSortWithPins(NativeFolderPins, nativeSortOriginal, request, NativeFolderAllowed);
}

int NativeCompareHook(const void* left, const void* right, void* context) {
    if (suppressEnumPins) return nativeCompareOriginal(left, right, context);
    return CompareWithPins(nativeCompareOriginal, left, right, context);
}

HRESULT NativeGetComparedItemHook(IUnknown* store, const void* key, IShellFolder* folder, void* viewState,
                                  REFIID iid, void** output) {
    if (explorerProcess && activeDialogs.load(std::memory_order_relaxed) && ViewComparison::current &&
        SortPins::current && !SortPins::current->AllowStore(store, folder, NativeStoreAllowed))
        return nativeGetComparedItemOriginal(store, key, folder, viewState, iid, output);
    return GetComparedItemWithPins(nativeGetComparedItemOriginal, store, key, folder, viewState, iid, output);
}

HRESULT NativeGroupBatchHook(const unsigned char* batch, void* result) {
    if (!explorerProcess && !activeDialogs.load(std::memory_order_relaxed)) return nativeGrouping.batch(batch, result);
    bool allowed = true;
    if (explorerProcess && activeDialogs.load(std::memory_order_relaxed)) {
        const std::scoped_lock lock(dialogViewsMutex);
        const auto found = dialogCategoryTasks.find(batch);
        if (found != dialogCategoryTasks.end()) {
            allowed = found->second->Enabled();
            dialogCategoryTasks.erase(found);
        }
    }
    if (!allowed) return nativeGrouping.batch(batch, result);
    return GroupWithPins(NativeFolderPins, nativeGrouping.batch, batch, result, NativeFolderAllowed);
}

HRESULT NativeAssignGroupHook(IUnknown* category, IUnknown* row, REFPROPERTYKEY property, IShellFolder2* context, DWORD flags) {
    return AssignWithPins(nativeGrouping, category, row, property, context, flags);
}

HRESULT NativeRangeInfoHook(IUnknown* category, DWORD group, IUnknown** output) {
    return GroupInfoWithPins(nativeGrouping.make, nativeGrouping.rangeInfo, category, group, output);
}

HRESULT NativeTextInfoHook(IUnknown* category, DWORD group, IUnknown** output) {
    return GroupInfoWithPins(nativeGrouping.make, nativeGrouping.textInfo, category, group, output);
}

HRESULT NativeApplyGroupsHook(const unsigned char* view, GroupList* groups, UINT* added) {
    return ApplyWithPins(nativeGrouping, view, groups, added);
}

HRESULT NativeGetGroupAtHook(GroupList* groups, UINT index, IUnknown** group) {
    return nativeGetGroupAtOriginal(groups, GroupOrder::Index(groups, index), group);
}

HRESULT NativeSetGroupingHook(IFolderView2* view, REFPROPERTYKEY key, BOOL ascending) {
    constexpr size_t setGroupSlot = 17;
    if (!view || (*reinterpret_cast<SetGrouping* const*>(view))[setGroupSlot] != nativeSetGroupingTarget)
        return nativeGrouping.setGrouping(view, key, ascending);
    if (!explorerProcess || activeDialogs.load(std::memory_order_relaxed)) {
        ComPtr<IShellFolder> folder;
        if (FAILED(view->GetFolder(IID_PPV_ARGS(&folder))) || !folder || !NativeFolderAllowed(*folder.Get()))
            return nativeGrouping.setGrouping(view, key, ascending);
    }
    return SetGroupingWithPins(NativeFolderPins, nativeSetGroupingTarget, nativeGrouping.setGrouping, view, key, ascending);
}

void NativeFolderImagePaintHook(void* image, HDC dc, const RECT* bounds, const RECT* clip, RECT* content, RECT* paint) {
    const FolderImagePaintScope scope;
    nativeFolderImagePaintOriginal(image, dc, bounds, clip, content, paint);
}

HRESULT NativeImageHook(const unsigned char* image, HDC dc, const RECT* rect) {
    const auto result = nativeImageOriginal(image, dc, rect);
    if (FAILED(result) || !rect || !FolderImagePaintScope::Active() ||
        !indicatorEnabled.load(std::memory_order_relaxed)) return result;
    try {
        const auto source = nativeImageSources.Find(image);
        if (!source) return result;
        const auto* dialog = DialogForPaint(dc);
        if (!dialog) {
            if (explorerProcess) DrawItemPin(*nativePinStore, indicatorPins, nativeImageMethods, *source, dc, *rect);
        } else if (dialog->Enabled() && dialog->lastView && dialog->lastPins && !dialog->lastPins->empty()) {
            const auto path = ItemImagePath(nativeImageMethods, *source);
            if (path && CompareNames(FolderKey(path->parent_path()), dialog->lastFolder) == CSTR_EQUAL &&
                dialog->lastPins->contains(path->filename().native())) {
                auto shortcut = ShortcutOverlayBounds(nativeImageMethods, *source, dc, *rect);
                if (IsRectEmpty(&shortcut)) shortcut = DialogShortcutBounds(*rect);
                DrawPinnedIndicator(dc, *rect, shortcut);
            }
        }
    } catch (...) {
        // Keep the stock image when the item or its pin snapshot is unavailable.
    }
    return result;
}

void* NativeConstructImageHook(void* renderer, IUnknown* services, IUnknown* item) {
    const auto result = nativeConstructImageOriginal(renderer, services, item);
    if (indicatorHooksReady && services && item) {
        try { nativeImageSources.Set(renderer, {services, item}); } catch (...) {}
    }
    return result;
}

void NativeDestroyImageHook(void* renderer) {
    nativeImageSources.Erase(renderer);
    nativeDestroyImageOriginal(renderer);
}

bool HookNativeIndicator(const StorageFunctions& native) {
    if (!native.draw) return false;
    auto frame = GetModuleHandleW(L"ExplorerFrame.dll");
    if (!frame) {
        ownedExplorerFrame = LoadLibraryExW(L"ExplorerFrame.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        frame = ownedExplorerFrame;
    }
    const auto paint = FindFolderImagePaint(frame);
    if (!paint) return false;
    nativeImageMethods = native.imageMethods;
    if (!WindhawkUtils::SetFunctionHook(native.destroy, NativeDestroyImageHook, &nativeDestroyImageOriginal) ||
        !WindhawkUtils::SetFunctionHook(native.construct, NativeConstructImageHook, &nativeConstructImageOriginal) ||
        !WindhawkUtils::SetFunctionHook(paint, NativeFolderImagePaintHook, &nativeFolderImagePaintOriginal)) {
        Wh_Log(L"Could not hook the folder image painter");
        return false;
    }
    if (!WindhawkUtils::SetFunctionHook(native.draw, NativeImageHook, &nativeImageOriginal)) {
        Wh_Log(L"Could not hook the pinned indicator renderer");
        return false;
    }
    return true;
}

std::mutex shellHooksMutex;
std::atomic_bool dialogShellReady{};
bool shellSetupAttempted{};

bool EnsureShellFeatures(bool initial) {
    using WindhawkUtils::SetFunctionHook;
    if (dialogShellReady) return true;
    const std::scoped_lock lock(shellHooksMutex);
    if (shellSetupAttempted) return dialogShellReady;
    if (!initial && !dialogApiActive) return false;
    shellSetupAttempted = true;
    using ModuleHandle = std::unique_ptr<std::remove_pointer_t<HMODULE>, decltype(&FreeLibrary)>;
    ModuleHandle storage(LoadLibraryExW(L"Windows.Storage.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), FreeLibrary);
    ModuleHandle shell(LoadLibraryExW(L"Shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), FreeLibrary);
    decltype(originalDoClassicMenu) classicMenu{};
    decltype(originalShowClassicMenu) classicPresenter{};
    const auto setGrouping = FindShellFunctions(shell.get(), &classicMenu, &classicPresenter);
    const auto native = FindStorageFunctions(storage.get(), setGrouping, true);
    if (!native) {
        Wh_Log(L"Compatible sorting and grouping functions are unavailable");
        return FALSE;
    }

    try {
        nativePinStore.emplace(PinStore::DefaultPath());
    } catch (const std::exception& error) {
        Wh_Log(L"Cannot initialize pin storage (%hs)", error.what());
        return FALSE;
    }
    try {
        nativePinStore->PrimeCache();
    } catch (const std::exception& error) {
        Wh_Log(L"Cannot preload pin storage (%hs)", error.what());
    }
    nativeGrouping = native->grouping;
    if (explorerProcess && native->initializeStore &&
        SetFunctionHook(native->initializeStore, NativeInitializeStoreHook, &nativeInitializeStore)) {
        if (native->createCategoryTask)
            SetFunctionHook(native->createCategoryTask, NativeCreateCategoryTaskHook, &nativeCreateCategoryTask);
        if (native->mergeEnumeratedItems)
            SetFunctionHook(native->mergeEnumeratedItems, NativeMergeEnumeratedItemsHook, &nativeMergeEnumeratedItems);
    }
    nativeSetGroupingTarget = setGrouping;
    if (!SetFunctionHook(native->getComparedItem, NativeGetComparedItemHook, &nativeGetComparedItemOriginal) ||
        !SetFunctionHook(native->compare, NativeCompareHook, &nativeCompareOriginal) ||
        !SetFunctionHook(native->sort, NativeSortHook, &nativeSortOriginal) ||
        !SetFunctionHook(native->grouping.batch, NativeGroupBatchHook, &nativeGrouping.batch) ||
        !SetFunctionHook(native->grouping.assign, NativeAssignGroupHook, &nativeGrouping.assign) ||
        !SetFunctionHook(native->grouping.rangeInfo, NativeRangeInfoHook, &nativeGrouping.rangeInfo) ||
        !SetFunctionHook(native->grouping.textInfo, NativeTextInfoHook, &nativeGrouping.textInfo) ||
        !SetFunctionHook(native->grouping.getGroupAt, NativeGetGroupAtHook, &nativeGetGroupAtOriginal) ||
        !SetFunctionHook(native->grouping.apply, NativeApplyGroupsHook, &nativeGrouping.apply) ||
        !SetFunctionHook(setGrouping, NativeSetGroupingHook, &nativeGrouping.setGrouping)) return FALSE;
    if (!moduleWork.Start()) return FALSE;
    ownedStorage = storage.release();
    ownedShell = shell.release();
    indicatorHooksReady = HookNativeIndicator(*native);
    classicMenuHooksReady = IsModuleCode(ownedShell, classicMenu) && IsModuleCode(ownedShell, classicPresenter) &&
                            SetFunctionHook(classicPresenter, ShowClassicMenuHook, &originalShowClassicMenu) &&
                            SetFunctionHook(classicMenu, DoClassicMenuHook, &originalDoClassicMenu);
    if (!classicMenuHooksReady) Wh_Log(L"Compatible classic context menu functions are unavailable");
    dialogShellReady = initial || Wh_ApplyHookOperations();
    return dialogShellReady;
}
#endif

}  // namespace

}  // namespace explorer_item_pins

#ifndef EXPLORER_ITEM_PINS_TEST
void Wh_ModAfterInit() {
    using namespace explorer_item_pins;
    if (explorerProcess) StartNativeCommands();
}
void Wh_ModBeforeUninit() {
    using namespace explorer_item_pins;
    stopping = true;
    commandUiActive = false;
    dialogApiActive = false;
    dialogKinds = 0;
    indicatorEnabled = false;
    StopClassicMenus();
    StopDialogTracking();
    { const std::scoped_lock lock(shellHooksMutex, dialogHookMutex); }
    if (explorerProcess) BeginStopNativeCommands();
}
void Wh_ModUninit() {
    using namespace explorer_item_pins;
    moduleWork.Stop();
    if (explorerProcess) StopNativeCommands();
    WaitForCommandCallbacks();
    {
        const std::scoped_lock lock(dialogTrackersMutex);
        // Never release an exited thread's STA references on the unload thread.
        if (dialogTrackers->empty()) dialogTrackers.reset();
    }
    nativePinStore.reset();
    for (auto* module : {&ownedExplorerFrame, &ownedShell, &ownedStorage, &ownedCommonDialogs}) {
        if (const auto handle = std::exchange(*module, nullptr)) FreeLibrary(handle);
    }
}
BOOL Wh_ModSettingsChanged(BOOL* reload) {
    using namespace explorer_item_pins;
    const auto next = ReadSettings();
    *reload = explorerProcess ? next.contextMenu != settings.contextMenu || next.commandBar != settings.commandBar
                              : next.dialogs == 0;
    if (!*reload) {
        dialogKinds = next.dialogs;
        classicMenuEnabled = next.classicMenu;
        settings = next;
        if (indicatorEnabled.exchange(next.indicator, std::memory_order_relaxed) != next.indicator) {
            if (explorerProcess) RedrawExplorerItemIcons();
            RedrawDialogItemIcons();
        }
    }
    return TRUE;
}
BOOL Wh_ModInit() {
    using namespace explorer_item_pins;
    stopping = false;
    wchar_t image[32768]{};
    const DWORD length = GetModuleFileNameW(nullptr, image, ARRAYSIZE(image));
    if (!length || length == ARRAYSIZE(image)) return FALSE;
    const std::wstring_view path(image, length);
    explorerProcess = CompareNames(path.substr(path.find_last_of(L"\\/") + 1), L"explorer.exe") == CSTR_EQUAL;
    settings = ReadSettings();
    if (!explorerProcess && !settings.dialogs) return FALSE;
    dialogKinds = settings.dialogs;
    indicatorEnabled = settings.indicator;
    classicMenuEnabled = settings.classicMenu;
    if (explorerProcess && !EnsureShellFeatures(true)) return FALSE;
    if (!PrepareFileDialogs() && !explorerProcess) return FALSE;
    dialogTrackers.emplace();
    if (explorerProcess) PrepareNativeCommands(settings.contextMenu, settings.commandBar);
    return TRUE;
}
#endif
