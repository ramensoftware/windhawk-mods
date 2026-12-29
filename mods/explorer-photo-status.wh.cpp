// ==WindhawkMod==
// @id              explorer-photo-status
// @name            Photo Settings in Explorer's Status Bar
// @name:es         Datos de disparo en la barra del Explorador
// @description     Show ISO, shutter speed, aperture, focal length and exposure compensation beside the selected RAW photo's size
// @description:es  Muestra ISO, velocidad, apertura, distancia focal y compensación de exposición junto al tamaño de la foto RAW seleccionada
// @version         1.0.0
// @author          Radiotbo3d
// @github          https://github.com/Radiotbo3d
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lpropsys -luuid -lshell32 -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Photo Settings in Explorer's Status Bar

Select one local RAW photo in Windows 11 File Explorer. The capture settings
appear next to the file size in the native status bar.

    1 item selected  28.1 MB  |  ISO 800  |  1/250 s  |  f/2.8  |  35 mm  |  +0.3 EV

Choose the individual fields under Settings. Camera model, lens and non-RAW
images are optional. Change the selection to see a settings change.
Windows needs a property handler for the format. For RAW, try Microsoft's
Raw Image Extension. Missing values are skipped. Support depends on the
camera and codec, even for files with the same extension. Network shares,
online-only placeholders and multiple selections are skipped.

[Explorer Info Bar+](https://windhawk.net/mods/explorer-info-bar) offers a
replacement layout with grouped photo details. This mod keeps the original
counters and lets you choose each exposure field separately, including EV
compensation. [Explorer Status Bar Metadata](https://windhawk.net/mods/explorer-status-metadata)
focuses on file and media information such as dimensions and duration.
Use one status bar mod at a time if their output overlaps.

## Español

Selecciona una sola foto RAW local en el Explorador de Windows 11. Los datos
de disparo aparecen junto al tamaño del archivo, separados por barras.
Elige cada campo en Configuración y cambia de selección para ver el resultado.
También puedes añadir la cámara, el objetivo y las fotos que no sean RAW.

Se muestran los datos que Windows reconoce. Si faltan datos RAW, prueba la
extensión de imágenes RAW de Microsoft. El resultado depende de la cámara
y del códec. Se omiten los campos desconocidos, las rutas de red, los archivos
solo en la nube y las selecciones múltiples.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- iso: true
  $name: ISO sensitivity
  $name:es: Sensibilidad ISO
- shutter: true
  $name: Shutter speed
  $name:es: Velocidad de obturación
- aperture: true
  $name: Aperture
  $name:es: Apertura del diafragma
- focal: true
  $name: Focal length
  $name:es: Distancia focal
- ev: true
  $name: Exposure compensation (EV)
  $name:es: Compensación de exposición (EV)
- camera: false
  $name: Camera model
  $name:es: Modelo de cámara
- lens: false
  $name: Lens model (if reported by Windows)
  $name:es: Modelo de objetivo (si Windows lo reconoce)
- others: false
  $name: Include JPEG, HEIF, TIFF, PNG, WebP and AVIF
  $name:es: Incluir JPEG, HEIF, TIFF, PNG, WebP y AVIF
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <initguid.h>
#include <exdisp.h>
#include <shlobj.h>
#include <shlguid.h>
#include <propsys.h>
#include <propkey.h>
#include <propvarutil.h>
#include <winrt/base.h>
#include <atomic>
#include <cmath>
#include <memory>
#include <mutex>
#include <string>

namespace {
using winrt::com_ptr;
using std::wstring;
using std::wstring_view;

enum Field : unsigned {
    Iso = 1, Shutter = 2, Aperture = 4, Focal = 8, Ev = 16,
    Camera = 32, Lens = 64, Others = 128
};
std::atomic<unsigned> fields;

void LoadSettings() {
    unsigned mask = 0;
    for (auto [key, bit] : {
             std::pair{L"iso", Iso}, {L"shutter", Shutter},
             {L"aperture", Aperture}, {L"focal", Focal}, {L"ev", Ev},
             {L"camera", Camera}, {L"lens", Lens}, {L"others", Others}}) {
        if (Wh_GetIntSetting(key)) {
            mask |= bit;
        }
    }
    fields.store(mask);
}

bool Supported(PCWSTR path, unsigned mask) {
    if (!path || !path[0] || path[1] != L':' || path[2] != L'\\') {
        return false;
    }
    PCWSTR ext = wcsrchr(path, L'.');
    if (!ext) {
        return false;
    }
    for (auto raw : {L".arw", L".sr2", L".srf", L".dng", L".cr2", L".cr3",
                     L".crw", L".nef", L".nrw", L".raf", L".rw2", L".orf",
                     L".ori", L".pef", L".rwl", L".3fr", L".fff", L".iiq",
                     L".erf", L".kdc", L".dcr", L".x3f", L".srw", L".raw",
                     L".mrw", L".mos", L".mef", L".dcs", L".gpr"}) {
        if (!_wcsicmp(ext, raw)) {
            return true;
        }
    }
    if (mask & Others) {
        for (auto other : {L".jpeg", L".jpg", L".jpe", L".heic", L".heif",
                           L".tif", L".tiff", L".png", L".webp", L".avif"}) {
            if (!_wcsicmp(ext, other)) {
                return true;
            }
        }
    }
    return false;
}

struct Value {
    PROPVARIANT data{};
    Value(IPropertyStore* props, REFPROPERTYKEY key) {
        if (FAILED(props->GetValue(key, &data))) {
            PropVariantClear(&data);
        }
    }
    ~Value() { PropVariantClear(&data); }
    Value(const Value&) = delete;
    Value& operator=(const Value&) = delete;

    bool Number(double& n) const {
        return data.vt != VT_EMPTY && data.vt != VT_NULL &&
               SUCCEEDED(PropVariantToDouble(data, &n)) && std::isfinite(n);
    }
    wstring Text() const {
        if (data.vt != VT_LPWSTR || !data.pwszVal) {
            return {};
        }
        wstring s(data.pwszVal, wcsnlen(data.pwszVal, 64));
        for (auto& ch : s) {
            if (ch < 32 || ch == L'|' || (ch >= 0x202a && ch <= 0x202e)) {
                ch = L' ';
            }
        }
        return s;
    }
};

wstring Decimal(double value, int places = 1) {
    WCHAR buf[48]{};
    swprintf_s(buf, L"%.*f", places, value);
    wstring s(buf);
    if (places) {
        while (s.ends_with(L'0')) s.pop_back();
        if (s.ends_with(L'.')) s.pop_back();
    }
    return s;
}

wstring Format(IPropertyStore* store, unsigned mask) {
    wstring result;
    auto add = [&](const wstring& s) {
        if (!s.empty()) {
            result += L"  |  ";
            result += s;
        }
    };
    double n;
    if ((mask & Iso) && Value(store, PKEY_Photo_ISOSpeed).Number(n) &&
        n >= 1 && n <= 10000000) {
        add(L"ISO " + Decimal(n, 0));
    }
    if ((mask & Shutter) && Value(store, PKEY_Photo_ExposureTime).Number(n) &&
        n > 0 && n < 1000000) {
        if (n <= 0.5 && n >= 0.0000001 && std::abs(1/n - std::round(1/n)) < 0.02) {
            add(L"1/" + Decimal(1/n, 0) + L" s");
        } else {
            add(Decimal(n, 7) + L" s");
        }
    }
    if ((mask & Aperture) && Value(store, PKEY_Photo_FNumber).Number(n) &&
        n > 0 && n < 1000) {
        add(L"f/" + Decimal(n));
    }
    if ((mask & Focal) && Value(store, PKEY_Photo_FocalLength).Number(n) &&
        n > 0 && n < 100000) {
        add(Decimal(n) + L" mm");
    }
    if ((mask & Ev) && Value(store, PKEY_Photo_ExposureBias).Number(n) &&
        std::abs(n) < 100) {
        add((n > 0 ? L"+" : L"") + Decimal(n) + L" EV");
    }
    if (mask & Camera) add(Value(store, PKEY_Photo_CameraModel).Text());
    if (mask & Lens) add(Value(store, PKEY_Photo_LensModel).Text());
    return result;
}

// Only keep the last result. A settings, size or timestamp change invalidates it.
struct LastPhoto {
    wstring path;
    ULONGLONG bytes;
    FILETIME modified;
    unsigned mask;
    wstring suffix;
};
std::mutex cacheLock;
LastPhoto last;

wstring ReadPhoto(PCWSTR path, ULONGLONG size, unsigned mask) {
    if (!(mask & ~Others) || !Supported(path, mask)) return {};
    WCHAR root[]{path[0], L':', L'\\', 0};
    UINT drive = GetDriveTypeW(root);
    if (drive != DRIVE_FIXED && drive != DRIVE_REMOVABLE) return {};
    WIN32_FILE_ATTRIBUTE_DATA attrs{};
    if (!GetFileAttributesExW(path, GetFileExInfoStandard, &attrs) ||
        (attrs.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_OFFLINE |
                                    FILE_ATTRIBUTE_REPARSE_POINT |
                                    FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS |
                                    FILE_ATTRIBUTE_RECALL_ON_OPEN)) ||
        size != ((ULONGLONG{attrs.nFileSizeHigh} << 32) | attrs.nFileSizeLow)) {
        return {};
    }
    {
        std::lock_guard lock(cacheLock);
        if (last.bytes == size && last.mask == mask && last.path == path &&
            !CompareFileTime(&last.modified, &attrs.ftLastWriteTime)) {
            return last.suffix;
        }
    }
    com_ptr<IPropertyStore> store;
    if (FAILED(SHGetPropertyStoreFromParsingName(path, nullptr, GPS_HANDLERPROPERTIESONLY,
                                                  IID_PPV_ARGS(store.put()))) || !store) {
        return {};
    }
    auto suffix = Format(store.get(), mask);
    std::lock_guard lock(cacheLock);
    last = {path, size, attrs.ftLastWriteTime, mask, suffix};
    return suffix;
}

wstring SelectedPath(IShellBrowser* browser) {
    com_ptr<IShellView> view;
    com_ptr<IFolderView2> folder;
    com_ptr<IShellItemArray> selection;
    com_ptr<IShellItem> item;
    DWORD count = 0;
    HWND viewWindow = nullptr;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view ||
        FAILED(view->GetWindow(&viewWindow)) || !IsWindowVisible(viewWindow) ||
        FAILED(view->QueryInterface(IID_PPV_ARGS(folder.put()))) || !folder ||
        FAILED(folder->GetSelection(FALSE, selection.put())) || !selection ||
        FAILED(selection->GetCount(&count)) || count != 1 ||
        FAILED(selection->GetItemAt(0, item.put())) || !item) {
        return {};
    }
    PWSTR path = nullptr;
    if (FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) || !path) return {};
    std::unique_ptr<WCHAR, decltype(&CoTaskMemFree)> guard(path, CoTaskMemFree);
    return path;
}

bool IsFrame(HWND window) {
    WCHAR name[64]{};
    DWORD pid = 0;
    return window && GetWindowThreadProcessId(window, &pid) && pid == GetCurrentProcessId() &&
           GetClassNameW(window, name, ARRAYSIZE(name)) && !wcscmp(name, L"CabinetWClass");
}

wstring CurrentPhoto() {
    HWND frame = GetForegroundWindow();
    if (!IsFrame(frame)) return {};
    // Shell size formatting can run on a worker. Obtain COM proxies through
    // the shell windows collection, never borrow a pointer across apartments.
    com_ptr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER,
                                IID_PPV_ARGS(windows.put()))) || !windows) return {};
    long count = 0;
    if (FAILED(windows->get_Count(&count))) return {};
    for (long i = 0; i < count; ++i) {
        VARIANT index{};
        index.vt = VT_I4;
        index.lVal = i;
        com_ptr<IDispatch> dispatch;
        com_ptr<IWebBrowserApp> app;
        com_ptr<IServiceProvider> provider;
        com_ptr<IShellBrowser> browser;
        SHANDLE_PTR hwnd = 0;
        if (SUCCEEDED(windows->Item(index, dispatch.put())) && dispatch &&
            SUCCEEDED(dispatch->QueryInterface(IID_PPV_ARGS(app.put()))) && app &&
            SUCCEEDED(app->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == frame &&
            SUCCEEDED(app->QueryInterface(IID_PPV_ARGS(provider.put()))) && provider &&
            SUCCEEDED(provider->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(browser.put())))) {
            auto path = SelectedPath(browser.get());
            if (!path.empty()) return path;
        }
    }
    return {};
}

// The System.Size hook and shell32 vs explorerframe distinction were inspired
// by VitalS's Explorer Status Bar Metadata (MIT, windhawk.net/mods/explorer-status-metadata).
// Allow intermediate Windhawk hooks such as Better file sizes in Explorer details.
bool FromShell() {
    auto shell = GetModuleHandleW(L"shell32.dll");
    auto details = GetModuleHandleW(L"explorerframe.dll");
    void* frames[8]{};
    auto n = CaptureStackBackTrace(1, ARRAYSIZE(frames), frames, nullptr);
    for (USHORT i = 0; i < n; ++i) {
        MEMORY_BASIC_INFORMATION region{};
        if (!VirtualQuery(frames[i], &region, sizeof(region))) continue;
        if (region.AllocationBase == details) return false;
        if (region.AllocationBase == shell) return true;
    }
    return false;
}

decltype(&PSFormatForDisplayAlloc) original;
HRESULT WINAPI FormatHook(REFPROPERTYKEY key, REFPROPVARIANT value,
                          PROPDESC_FORMAT_FLAGS flags, PWSTR* text) {
    HRESULT hr = original(key, value, flags, text);
    static thread_local bool busy;
    if (busy || FAILED(hr) || !text || !*text || !IsEqualPropertyKey(key, PKEY_Size) ||
        (flags & PDFF_PREFIXNAME) || !IsFrame(GetForegroundWindow()) || !FromShell()) {
        return hr;
    }
    ULONGLONG size = 0;
    if (FAILED(PropVariantToUInt64(value, &size)) || !size) return hr;
    busy = true;
    try {
        auto path = CurrentPhoto();
        auto suffix = ReadPhoto(path.c_str(), size, fields.load());
        if (!suffix.empty()) {
            wstring full(*text);
            full += suffix;
            auto bytes = (full.size() + 1) * sizeof(WCHAR);
            auto replacement = static_cast<PWSTR>(CoTaskMemAlloc(bytes));
            if (replacement) {
                memcpy(replacement, full.c_str(), bytes);
                CoTaskMemFree(*text);
                *text = replacement;
            }
        }
    } catch (...) {
        Wh_Log(L"Photo properties unavailable");
    }
    busy = false;
    return hr;
}
}  // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    return WindhawkUtils::SetFunctionHook(PSFormatForDisplayAlloc, FormatHook, &original);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
