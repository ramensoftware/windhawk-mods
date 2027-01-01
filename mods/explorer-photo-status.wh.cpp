// ==WindhawkMod==
// @id              explorer-photo-status
// @name            Photo Settings in Explorer's Status Bar
// @name:es         Datos de disparo en la barra del Explorador
// @description     Show ISO, shutter speed, aperture and focal length beside the selected photo's size, including RAW, JPEG and PNG
// @description:es  Muestra ISO, velocidad, apertura y distancia focal junto al tamaño de la foto seleccionada, incluidos RAW, JPEG y PNG
// @version         1.1.1
// @author          Radiotbo3d
// @github          https://github.com/Radiotbo3d
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lpropsys -luuid -lshell32 -luser32 -lshlwapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Photo Settings in Explorer's Status Bar

Select one local photo in Windows 11 File Explorer. The capture settings
appear next to the file size in the native status bar.

    1 item selected  28.1 MB  |  ISO 800  |  1/250 s  |  f/2.8  |  35 mm

ISO, shutter speed, aperture and focal length are shown by default. Choose
each field under Settings, then reselect a photo. Keep the list short in narrow
windows. RAW, JPEG, PNG, TIFF, WebP and other images are enabled by default.
Missing fields are skipped. Some exports strip all shooting data.
The mod reads EXIF directly from JPEG, PNG, WebP and TIFF-based images
including many RAW formats. It asks Windows for missing fields and other
formats. Support varies by camera and codec.
For RAW, try Microsoft's Raw Image Extension. Network shares, multiple
selections and reparse points (including some synced files) are skipped.
If a window opens in the background, reselect the photo or press F5.
Date taken uses the camera's original clock when available. The color
space field only shows recognized EXIF codes and does not infer a profile
from an uncalibrated tag.

[Explorer Info Bar+](https://windhawk.net/mods/explorer-info-bar) offers a
replacement layout with grouped photo details. This mod keeps the original
counters and lets you choose each exposure field separately, including EV
compensation. [Explorer Status Bar Metadata](https://windhawk.net/mods/explorer-status-metadata)
focuses on file and media information such as dimensions and duration.
Use one status bar mod at a time if their output overlaps.

## Español

Selecciona una sola foto local en el Explorador de Windows 11. Los datos
de disparo aparecen junto al tamaño del archivo, separados por barras.
Elige cada campo en Configuración y cambia de selección para ver el resultado.
Por defecto se muestran ISO, velocidad, apertura y distancia focal. En ventanas estrechas
conviene elegir pocos campos. Se admiten RAW, JPEG, PNG, TIFF, WebP y otros
formatos. Algunas exportaciones eliminan los datos de disparo.

El mod lee los datos EXIF en JPEG, PNG, WebP, TIFF y muchos RAW. Consulta
a Windows para otros formatos y campos ausentes. Si faltan datos RAW, prueba la
extensión de imágenes RAW de Microsoft. El resultado depende de la cámara
y del códec. Se omiten los campos desconocidos, las rutas de red, las
selecciones múltiples y los puntos de análisis, incluidos algunos archivos
sincronizados. Si la ventana se abrió en segundo plano, vuelve a seleccionar
la foto o pulsa F5. La fecha respeta la hora original de la cámara si existe.
El espacio de color solo aparece si se reconoce el código EXIF.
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
- equivalent: false
  $name: Equivalent focal length on 35 mm film
  $name:es: Distancia focal equivalente en 35 mm
- ev: false
  $name: Exposure compensation (EV)
  $name:es: Compensación de exposición (EV)
- camera: false
  $name: Camera model
  $name:es: Modelo de cámara
- lens: false
  $name: Lens model
  $name:es: Modelo de objetivo
- program: false
  $name: Exposure program
  $name:es: Programa de exposición
- wb: false
  $name: White balance (auto or manual)
  $name:es: Balance de blancos (automático o manual)
- metering: false
  $name: Metering mode
  $name:es: Modo de medición
- flash: false
  $name: Flash fired
  $name:es: Disparo del flash
- date: false
  $name: Date and time taken
  $name:es: Fecha y hora de captura
- dimensions: false
  $name: Pixel dimensions reported by Windows
  $name:es: Dimensiones en píxeles según Windows
- color: false
  $name: EXIF color space
  $name:es: Espacio de color EXIF
- depth: false
  $name: Bits per pixel for non-RAW images
  $name:es: Bits por píxel en imágenes que no sean RAW
- rawOnly: false
  $name: Limit to RAW photos
  $name:es: Limitar a fotos RAW
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <initguid.h>
#include <exdisp.h>
#include <shlobj.h>
#include <shlguid.h>
#include <shlwapi.h>
#include <propsys.h>
#include <propkey.h>
#include <propvarutil.h>
#include <winrt/base.h>
#include <atomic>
#include <cmath>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include <cstdint>
#include <cstring>

namespace {
using winrt::com_ptr;
using std::wstring;

enum Field : unsigned {
    Iso = 1, Shutter = 2, Aperture = 4, Focal = 8, Ev = 16,
    Camera = 32, Lens = 64, Equivalent = 128, Program = 256, White = 512,
    Metering = 1024, Flash = 2048, Taken = 4096, Dimensions = 8192,
    Color = 16384, Depth = 32768, RawOnly = 65536
};
std::atomic<unsigned> fields;

void LoadSettings() {
    unsigned mask = 0;
    for (auto [key, bit] : {
             std::pair{L"iso", Iso}, {L"shutter", Shutter},
             {L"aperture", Aperture}, {L"focal", Focal}, {L"ev", Ev},
             {L"camera", Camera}, {L"lens", Lens}, {L"equivalent", Equivalent},
             {L"program", Program}, {L"wb", White}, {L"metering", Metering},
             {L"flash", Flash}, {L"date", Taken}, {L"dimensions", Dimensions},
             {L"color", Color}, {L"depth", Depth}, {L"rawOnly", RawOnly}}) {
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
    if (!(mask & RawOnly)) {
        for (auto other : {L".jpeg", L".jpg", L".jpe", L".heic", L".heif",
                           L".tif", L".tiff", L".png", L".webp", L".avif",
                           L".jxl", L".hif", L".jp2", L".jxr", L".avifs"}) {
            if (!_wcsicmp(ext, other)) {
                return true;
            }
        }
        PERCEIVED type{};
        PERCEIVEDFLAG flags{};
        return SUCCEEDED(AssocGetPerceivedType(ext, &type, &flags, nullptr)) &&
               type == PERCEIVED_TYPE_IMAGE;
    }
    return false;
}

struct Value {
    PROPVARIANT data{};
    Value(IPropertyStore* props, REFPROPERTYKEY key) {
        if (props && FAILED(props->GetValue(key, &data))) {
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

struct ExifData {
    unsigned iso = 0, equivalent = 0;
    double seconds = 0, aperture = 0, focal = 0, ev = NAN;
    std::wstring lens, camera, date;
    int program = -1, wb = -1, metering = -1, flash = -1, color = -1;
};

// Byte-at-a-time loads also work on unaligned TIFF entries.
DWORD Exif32(const BYTE* p, bool little) {
    if (little) {
        return p[0] | (DWORD(p[1]) << 8) | (DWORD(p[2]) << 16) | (DWORD(p[3]) << 24);
    }
    return p[3] | (DWORD(p[2]) << 8) | (DWORD(p[1]) << 16) | (DWORD(p[0]) << 24);
}

ExifData ParseExif(const BYTE* base, size_t length) {
    ExifData out;
    if (!base) return out;
    // Some WebP encoders include the six-byte APP1 prefix.
    if (length >= 6 && !std::memcmp(base, "Exif\0\0", 6)) {
        base += 6;
        length -= 6;
    }
    if (length < 8) return out;
    bool little = base[0] == 'I' && base[1] == 'I';
    if (!little && !(base[0] == 'M' && base[1] == 'M')) return out;
    auto u16 = [little](const BYTE* p) {
        return little ? p[0] | (p[1] << 8) : p[1] | (p[0] << 8);
    };
    auto u32 = [little](const BYTE* p) { return Exif32(p, little); };
    auto slice = [=](size_t offset, size_t bytes) -> const BYTE* {
        if (offset < 8 || offset > length || bytes > length - offset) return nullptr;
        return base + offset;
    };
    if (u16(base + 2) != 42) return out;

    // Only IFD0 and its direct ExifIFD. Never follow thumbnails, MakerNotes
    // or an arbitrary chain of potentially cyclic offsets.
    DWORD ifd = u32(base + 4);
    for (int pass = 0; pass < 2 && ifd; ++pass) {
        auto table = slice(ifd, 2);
        if (!table) break;
        int entries = u16(table);
        if (entries > 512 || !slice(ifd, 2 + 12 * entries)) break;
        ifd = 0;
        for (int i = 0; i < entries; ++i) {
            const BYTE* p = table + 2 + i * 12;
            int tag = u16(p), type = u16(p + 2);
            DWORD count = u32(p + 4);
            const BYTE* value = p + 8;
            if (tag == 0x8769 && pass == 0 && type == 4 && count == 1) {
                ifd = u32(value);
            } else if (type == 2 && count && count <= 128 &&
                       (tag == 0x0110 || tag == 0xa434 || tag == 0x9003)) {
                auto s = count <= 4 ? value : slice(u32(value), count);
                if (!s) continue;
                std::wstring text;
                for (DWORD k = 0; k < count && k < 64 && s[k]; ++k) {
                    BYTE c = s[k];
                    text += c >= 32 && c <= 126 && c != '|' ? wchar_t(c) : L' ';
                }
                while (!text.empty() && text.back() == L' ') text.pop_back();
                if (tag == 0x0110) out.camera = text;
                if (tag == 0xa434) out.lens = text;
                if (tag == 0x9003) out.date = text;
            } else if (type == 3 && count == 1) {
                int n = u16(value);
                switch (tag) {
                    case 0x8827: if (!out.iso && n != 65535) out.iso = n; break;
                    case 0x8822: out.program = n; break;
                    case 0x9207: out.metering = n; break;
                    case 0x9209: out.flash = n; break;
                    case 0xa001: out.color = n; break;
                    case 0xa403: out.wb = n; break;
                    case 0xa405: out.equivalent = n; break;
                }
            } else if (type == 4 && count == 1 && tag == 0x8833) {
                DWORD iso = u32(value);
                if (iso && iso <= 10000000) out.iso = iso;
            } else if ((type == 5 || type == 10) && count == 1) {
                auto q = slice(u32(value), 8);
                if (!q) continue;
                auto number = [&](const BYTE* v) -> double {
                    return type == 10 ? double(std::int32_t(u32(v))) : double(u32(v));
                };
                double den = number(q + 4);
                if (!den) continue;
                double n = number(q) / den;
                if (tag == 0x9204 && std::abs(n) < 100) out.ev = n;
                if (n <= 0) continue;
                if (tag == 0x829a && n < 1000000) out.seconds = n;
                if (tag == 0x829d && n < 1000) out.aperture = n;
                if (tag == 0x920a && n < 100000) out.focal = n;
            }
        }
    }
    return out;
}

ExifData ReadExif(PCWSTR path, ULONGLONG fileSize) {
    constexpr DWORD limit = 256 * 1024;
    if (!path || !*path || fileSize < 8 || fileSize > MAXLONGLONG) return {};
    struct File {
        HANDLE h;
        ~File() { if (h != INVALID_HANDLE_VALUE) CloseHandle(h); }
    } file{CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE |
                      FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                      FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_OPEN_NO_RECALL, nullptr)};
    if (file.h == INVALID_HANDLE_VALUE || GetFileType(file.h) != FILE_TYPE_DISK) return {};
    auto read = [&](ULONGLONG pos, BYTE* dst, DWORD bytes) {
        if (pos > fileSize || bytes > fileSize - pos) return false;
        LARGE_INTEGER offset{};
        offset.QuadPart = static_cast<LONGLONG>(pos);
        DWORD got = 0;
        return SetFilePointerEx(file.h, offset, nullptr, FILE_BEGIN) &&
               ReadFile(file.h, dst, bytes, &got, nullptr) && got == bytes;
    };
    auto parse = [&](ULONGLONG pos, ULONGLONG bytes) -> ExifData {
        DWORD n = bytes > limit ? limit : static_cast<DWORD>(bytes);
        if (n < 8) return {};
        std::vector<BYTE> data(n);
        if (!read(pos, data.data(), n)) return {};
        return ParseExif(data.data(), data.size());
    };
    BYTE header[12];
    if (!read(0, header, 8)) return {};
    if (!std::memcmp(header, "II*\0", 4) || !std::memcmp(header, "MM\0*", 4)) {
        return parse(0, fileSize);
    }
    if (header[0] == 0xff && header[1] == 0xd8) {
        // Only inspect JPEG segments before the first scan. APP1 can
        // contain other data such as XMP, so require the EXIF signature.
        ULONGLONG pos = 2;
        for (int i = 0; i < 64 && read(pos, header, 4); ++i) {
            if (header[0] != 0xff || header[1] == 0xda || header[1] == 0xd9) break;
            DWORD length = (header[2] << 8) | header[3];
            pos += 2;
            if (length < 2 || length > fileSize - pos) break;
            if (header[1] == 0xe1 && length >= 16 && read(pos + 2, header, 6) &&
                !std::memcmp(header, "Exif\0\0", 6)) {
                return parse(pos + 8, length - 8);
            }
            pos += length;
        }
        return {};
    }
    bool png = !std::memcmp(header, "\x89PNG\r\n\x1a\n", 8);
    ULONGLONG pos = 8, end = fileSize;
    if (!png) {
        if (std::memcmp(header, "RIFF", 4) || !read(8, header + 8, 4) ||
            std::memcmp(header + 8, "WEBP", 4)) return {};
        end = 8ULL + Exif32(header + 4, true);
        if (end > fileSize) return {};
        pos = 12;
    }
    // Skip compressed image data by seeking. PNG lengths exclude CRC,
    // RIFF lengths exclude the padding after odd-sized chunks.
    for (int i = 0; i < 128 && pos <= end && end - pos >= 8; ++i) {
        if (!read(pos, header, 8)) break;
        DWORD n = Exif32(header + (png ? 0 : 4), !png);
        auto type = header + (png ? 4 : 0);
        pos += 8;
        ULONGLONG span = ULONGLONG(n) + (png ? 4 : n & 1);
        if (span > end - pos) break;
        if (!std::memcmp(type, png ? "eXIf" : "EXIF", 4)) return parse(pos, n);
        if (png && !std::memcmp(type, "IEND", 4)) break;
        pos += span;
    }
    return {};
}

// Preserve the camera clock, even when viewing photos in another time zone.
wstring CameraTime(wstring stamp) {
    if (stamp.size() < 19) return {};
    stamp.resize(19);
    constexpr PCWSTR pattern = L"####:##:## ##:##:##";
    for (size_t i = 0; i < stamp.size(); ++i) {
        if (pattern[i] == L'#') {
            if (stamp[i] < L'0' || stamp[i] > L'9') return {};
        } else if (stamp[i] != pattern[i]) {
            return {};
        }
    }
    if (stamp.starts_with(L"0000")) return {};
    stamp[4] = stamp[7] = L'-';
    return stamp;
}

wstring LocalTimeTaken(const FILETIME& time) {
    SYSTEMTIME utc{}, local{};
    if (!FileTimeToSystemTime(&time, &utc) ||
        !SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local)) return {};
    WCHAR stamp[32]{};
    swprintf_s(stamp, L"%04d-%02d-%02d %02d:%02d:%02d", local.wYear,
               local.wMonth, local.wDay, local.wHour, local.wMinute, local.wSecond);
    return stamp;
}

wstring ShutterTime(double seconds) {
    if (seconds < 1) {
        double d = 1 / seconds;
        if (d >= 2 && std::abs(d - std::round(d)) < 0.02) {
            return L"1/" + Decimal(d, 0) + L" s";
        }
        if (d < 10 && std::abs(d * 10 - std::round(d * 10)) < 0.001) {
            return L"1/" + Decimal(d) + L" s";
        }
    }
    return Decimal(seconds, seconds < 0.01 ? 7 : 3) + L" s";
}

wstring Format(unsigned mask, PCWSTR path, ULONGLONG size) {
    // Avoid starting a RAW codec if the requested fields are already in EXIF.
    auto exif = ReadExif(path, size);
    com_ptr<IPropertyStore> store;
    bool queried = false;
    auto props = [&]() {
        if (!queried) {
            queried = true;
            SHGetPropertyStoreFromParsingName(path, nullptr, GPS_HANDLERPROPERTIESONLY,
                                              IID_PPV_ARGS(store.put()));
        }
        return store.get();
    };
    auto number = [&](REFPROPERTYKEY key, double field, double minimum = 0) -> double {
        if (std::isfinite(field) && field >= minimum) return field;
        double n;
        if (Value(props(), key).Number(n) &&
            !(IsEqualPropertyKey(key, PKEY_Photo_ISOSpeed) && n == 65535)) return n;
        return NAN;
    };
    wstring result;
    auto add = [&](const wstring& s) {
        if (!s.empty()) {
            result += L"  |  ";
            result += s;
        }
    };
    double n;
    if ((mask & Iso) && (n = number(PKEY_Photo_ISOSpeed, exif.iso, 1)) >= 1 &&
        n <= 10000000) {
        add(L"ISO " + Decimal(n, 0));
    }
    if ((mask & Shutter) && (n = number(PKEY_Photo_ExposureTime, exif.seconds, 1e-7)) >= 1e-7 &&
        n < 1000000) {
        add(ShutterTime(n));
    }
    if ((mask & Aperture) && (n = number(PKEY_Photo_FNumber, exif.aperture, 0.1)) >= 0.1 &&
        n < 1000) {
        add(L"f/" + Decimal(n));
    }
    if ((mask & Focal) && (n = number(PKEY_Photo_FocalLength, exif.focal, 0.1)) >= 0.1 &&
        n < 100000) {
        add(Decimal(n) + L" mm");
    }
    if ((mask & Equivalent) &&
        (n = number(PKEY_Photo_FocalLengthInFilm, exif.equivalent, 1)) >= 1 && n < 65535) {
        add(Decimal(n, 0) + L" mm equiv.");
    }
    if ((mask & Ev) && std::abs(n = number(PKEY_Photo_ExposureBias, exif.ev, -100)) < 100) {
        add((n > 0 ? L"+" : L"") + Decimal(n) + L" EV");
    }
    if (mask & Camera) {
        add(exif.camera.empty() ? Value(props(), PKEY_Photo_CameraModel).Text() : exif.camera);
    }
    if (mask & Lens) {
        add(exif.lens.empty() ? Value(props(), PKEY_Photo_LensModel).Text() : exif.lens);
    }
    if (mask & Program) {
        constexpr PCWSTR names[]{L"", L"M", L"P", L"A / Av", L"S / Tv",
                                 L"Creative", L"Action", L"Portrait", L"Landscape"};
        n = number(PKEY_Photo_ExposureProgram, exif.program);
        if (n >= 1 && n < ARRAYSIZE(names)) add(names[int(n)]);
    }
    if (mask & White) {
        n = number(PKEY_Photo_WhiteBalance, exif.wb);
        if (n == 0 || n == 1) add(n == 0 ? L"WB Auto" : L"WB Manual");
    }
    if (mask & Metering) {
        constexpr PCWSTR names[]{L"", L"Average", L"Center-weighted", L"Spot",
                                 L"Multi-spot", L"Matrix", L"Partial"};
        n = number(PKEY_Photo_MeteringMode, exif.metering);
        if (n >= 1 && n < ARRAYSIZE(names)) add(names[int(n)]);
    }
    if (mask & Flash) {
        n = number(PKEY_Photo_Flash, exif.flash);
        if (n >= 0 && n < 128) add((int(n) & 1) ? L"Flash" : L"No flash");
    }
    if (mask & Taken) {
        auto stamp = CameraTime(exif.date);
        if (stamp.empty()) {
            Value time(props(), PKEY_Photo_DateTaken);
            if (time.data.vt == VT_FILETIME) stamp = LocalTimeTaken(time.data.filetime);
        }
        add(stamp);
    }
    if (mask & Dimensions) {
        double w, h;
        if (Value(props(), PKEY_Image_HorizontalSize).Number(w) && w > 0 && w < 1e9 &&
            Value(props(), PKEY_Image_VerticalSize).Number(h) && h > 0 && h < 1e9) {
            add(Decimal(w, 0) + L" × " + Decimal(h, 0) + L" px");
        }
    }
    if (mask & Color) {
        n = number(PKEY_Image_ColorSpace, exif.color);
        if (n == 1 || n == 2) add(n == 1 ? L"sRGB" : L"Adobe RGB");
    }
    // A RAW handler can report the preview's bit depth instead of the sensor's.
    if ((mask & Depth) && !Supported(path, RawOnly) &&
        Value(props(), PKEY_Image_BitDepth).Number(n) && n > 0 && n <= 512) {
        add(Decimal(n, 0) + L" bpp");
    }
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
    if (!(mask & ~RawOnly) || !Supported(path, mask)) return {};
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
    auto suffix = Format(mask, path, size);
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

wstring CurrentPhoto(HWND frame) {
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
    if (busy || hr != S_OK || !text || !*text || !**text || !IsEqualPropertyKey(key, PKEY_Size) ||
        (flags & PDFF_PREFIXNAME) || !FromShell()) {
        return hr;
    }
    ULONGLONG size = 0;
    if (FAILED(PropVariantToUInt64(value, &size)) || !size) return hr;
    busy = true;
    try {
        HWND frame = GetForegroundWindow();
        auto path = CurrentPhoto(frame);
        auto suffix = ReadPhoto(path.c_str(), size, fields.load());
        if (!suffix.empty() && frame == GetForegroundWindow()) {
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
