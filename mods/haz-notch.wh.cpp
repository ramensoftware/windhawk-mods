// ==WindhawkMod==
// @id              haz-notch
// @name            Haz-Notch
// @description     A living notch at the top of the screen: music, file shelf, clipboard history, tasks, pomodoro, Bluetooth, hardware monitor and robot eyes, in real glass
// @description:id  Notch hidup di tepi atas layar: musik, shelf file, riwayat clipboard, tugas, pomodoro, waktu sholat, Bluetooth, monitor hardware dan mata robot, dengan kaca sungguhan
// @version         1.0
// @author          Hazmi
// @github          https://github.com/miualhazmi-hub
// @homepage        https://github.com/miualhazmi-hub/Haz-Notch
// @include         windhawk.exe
// @compilerOptions -ld3d11 -ldxgi -ldcomp -ld2d1 -ldwrite -ldxguid -lwindowscodecs -lole32 -loleaut32 -luuid -lshcore -lshell32 -lshlwapi -lgdi32 -luser32 -ladvapi32 -ldwmapi -lurlmon -lruntimeobject -lpdh -lpowrprof -lwtsapi32 -lcrypt32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Haz-Notch

A living notch at the top of your screen. It stays out of the way until you point at it, then opens
smoothly into music controls, a file shelf, tasks, Bluetooth and a hardware monitor.

![Music page](https://raw.githubusercontent.com/miualhazmi-hub/Haz-Notch/main/images/music.png)

## Pages
- **Music**: album art, title, progress (click to seek), previous / play / next. Works with any app
  that appears in the Windows media controls. The equalizer moves with the sound that is playing.
- **Shelf & clipboard**: drop files, or images straight from a browser, onto the notch, then drag
  copies of them out into another folder or app (an item leaves the shelf once it
  is dropped). Next to it is a text clipboard history; click an entry to copy it again.
- **Tasks & pomodoro**: today's tasks (type "Meeting 13:30" to get a reminder) and a focus timer.
- **Bluetooth**: your paired devices with their status and battery. Audio devices can be connected and
  disconnected from the notch, and a short notification appears when a device connects or drops.
- **Hardware**: CPU, GPU, RAM, disk, network and battery, updated every second.
- **Prayer times** (optional): Islamic prayer times calculated on your PC, with a countdown, a reminder
  and an automatic music pause. Add `prayer` to the list of pages to turn it on.

![Shelf and clipboard](https://raw.githubusercontent.com/miualhazmi-hub/Haz-Notch/main/images/shelf.png)
![Hardware monitor](https://raw.githubusercontent.com/miualhazmi-hub/Haz-Notch/main/images/hardware.png)

## Robot eyes
On an empty desktop, with no music playing, the closed notch shows a pair of robot eyes that blink, follow
the cursor and fall asleep when the PC is idle. Every 10 minutes (adjustable) the robot pops out to wave.
It does not wave during music, a pomodoro or full screen apps.

![Robot waving](https://raw.githubusercontent.com/miualhazmi-hub/Haz-Notch/main/images/robot.png)

## Look
- **Shapes**: Notch (attached to the edge), Island (floating pill) or Line (a thin line when idle).
- **Materials**: Solid, Glass, HyperGlass (clear glass that bends what is behind it), Acrylic, Album color.
- **Greeting**: when Windows starts, the notch writes "hello", or your own text, by hand.

![Materials and quick settings](https://raw.githubusercontent.com/miualhazmi-hub/Haz-Notch/main/images/settings.png)

## Using it
- Point at the notch to open it. Click the icons at its top left, or scroll, to change pages.
- The icon at its top right opens quick settings that apply instantly. They replace the same settings in
  Windhawk until you change those there.
- Over full screen apps the notch can stay, shrink to a thin line, or hide. Exclusive full screen games
  cannot be covered by any window, including this one.
- The interface is available in English and Indonesian.

## Good to know
- **Screenshots**: the glass materials read the screen behind the notch, so the notch is left out of
  screenshots and recordings. Set *Glass source* to *Wallpaper only* if you want it to be visible.
- **Network**: when you drop a link or a web image on the shelf, the notch downloads whatever that `http` or
  `https` address points to (a picture, a page or any other file) and keeps it in the shelf, marked as
  downloaded from the internet. Nothing else goes online, and there is no telemetry. Turn off *Download
  dropped links* to block this; files and images that the browser hands over itself still work.
- **Your data**: tasks, the shelf and its copies of web files are kept in Windhawk's storage for this mod,
  separately for each Windows account, and are deleted when you remove the mod. The clipboard history is not
  kept after a restart unless you turn that on; it is then encrypted for your account. Entries that a
  password manager marks as private are skipped.
- The notch runs in its own process, not inside explorer.exe, so it also works with other shells.

## How it differs from similar mods
[Dynamic Island for Windows](https://windhawk.net/mods/dynamic-island-for-windows) and
[Mac Island & Dock](https://windhawk.net/mods/mac-island-dock) also put an island at the top of the screen, and both
do much more: weather, lyrics, notifications, a dock. Choose Haz-Notch for its glass, which bends the live screen
behind it on the graphics card, for a shelf that takes images straight from web pages, and for prayer times.
The glass has a cost: it uses the GPU, and it keeps the notch out of screenshots.

## Credits
- The glass optics follow [Rusty Files](https://github.com/gelenmedya/rustyfiles) (HyperGlass) and
  [amazing-glass](https://github.com/tomacco/amazing-glass), both MIT.
- Full screen handling was informed by [Dynamic Island for Windows](https://github.com/devcode90) by
  Himanshu, MIT.
- The feel of the notch is inspired by Nusa. Haz-Notch is not affiliated with it.
- Prayer times use the [praytimes.org](https://praytimes.org) method.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: Language
  $name:id: Bahasa
  $description: Language of the text in the notch.
  $description:id: Bahasa teks di notch.
  $options:
  - auto: Same as Windows (Indonesian or English)
  - en: English
  - id: Bahasa Indonesia
  $options:id:
  - auto: Sama dengan Windows (Indonesia atau Inggris)
  - en: English
  - id: Bahasa Indonesia
- shape: notch
  $name: Shape
  $name:id: Mode tampilan
  $options:
  - notch: Notch (attached to the top edge)
  - island: Island (floating pill)
  - line: Line (a thin line when idle)
  $options:id:
  - notch: Notch (menempel di tepi atas)
  - island: Island (pil melayang)
  - line: Garis (garis tipis saat diam)
- material: hyper
  $name: Material
  $name:id: Material
  $options:
  - solid: Solid (black)
  - frost: Glass (frosted)
  - hyper: HyperGlass (clear liquid glass)
  - acrylic: Acrylic
  - tint: Album color (tinted glass)
  $options:id:
  - solid: Pekat (hitam)
  - frost: Kaca (kaca buram)
  - hyper: HyperGlass (kaca cair bening)
  - acrylic: Akrilik
  - tint: Warna album (kaca berwarna aksen)
- glassSource: screen
  $name: Glass source
  $name:id: Sumber kaca
  $description: For the Glass, HyperGlass, Acrylic and Album color materials.
  $description:id: Untuk Kaca, HyperGlass, Akrilik dan Warna album.
  $options:
  - screen: Live screen (the notch is left out of screenshots)
  - wallpaper: Wallpaper only (the notch stays visible in screenshots)
  $options:id:
  - screen: Layar langsung (notch tidak ikut terekam screenshot)
  - wallpaper: Wallpaper saja (notch tetap terlihat di screenshot)
- size: standard
  $name: Size
  $name:id: Ukuran
  $options:
  - compact: Compact
  - standard: Standard
  - large: Large
  $options:id:
  - compact: Ringkas
  - standard: Standar
  - large: Besar
- accent: auto
  $name: Accent color
  $name:id: Warna aksen
  $options:
  - auto: Automatic, from the album cover
  - blue: Blue
  - green: Green
  - purple: Purple
  - orange: Orange
  - pink: Pink
  - white: White
  - custom: Custom
  $options:id:
  - auto: Otomatis dari sampul album
  - blue: Biru
  - green: Hijau
  - purple: Ungu
  - orange: Oranye
  - pink: Merah muda
  - white: Putih
  - custom: Custom
- customAccent: "#7CC4FF"
  $name: Custom accent color
  $name:id: Warna aksen custom
  $description: Hex color, used when Accent color is Custom.
  $description:id: Kode warna hex, dipakai kalau Warna aksen = Custom.
- openWith: hover
  $name: Open the notch with
  $name:id: Buka notch dengan
  $options:
  - hover: Hover (point at it)
  - click: Click
  $options:id:
  - hover: Hover (arahkan kursor)
  - click: Klik
- closedShows: auto
  $name: Shown while closed
  $name:id: Saat tertutup tampilkan
  $options:
  - auto: Automatic (prayer > pomodoro > music)
  - music: Always music
  - pomo: Always pomodoro
  - prayer: Prayer countdown
  - clock: Time and date
  - none: Nothing (plain notch)
  $options:id:
  - auto: Otomatis (sholat > pomodoro > musik)
  - music: Selalu musik
  - pomo: Selalu pomodoro
  - prayer: Hitung mundur sholat
  - clock: Jam dan tanggal
  - none: Tidak ada (notch polos)
- pages: [music, shelf, tasks, bluetooth, hw]
  $name: Pages (in order)
  $name:id: Halaman (urutan)
  $description: Reorder the pages or remove those you do not use. Values - music, shelf, tasks, bluetooth, hw (hardware monitor), prayer (Islamic prayer times).
  $description:id: Urutkan halaman, hapus yang tidak dipakai. Nilai - music, shelf, tasks, bluetooth, hw (hardware), prayer (waktu sholat).
- shelfDownloads: true
  $name: Download dropped links
  $name:id: Unduh tautan yang dijatuhkan
  $description: When a link or web image is dropped on the shelf, download what it points to. Off - only files and images that the browser hands over itself are accepted.
  $description:id: Saat tautan atau gambar web dijatuhkan ke shelf, unduh isinya. Mati - hanya file dan gambar yang diberikan langsung oleh browser yang diterima.
- hello: hello
  $name: Greeting when the PC starts
  $name:id: Sapaan saat PC menyala
  $options:
  - hello: The word "hello"
  - custom: Your own text
  - off: Off
  $options:id:
  - hello: Tulisan "hello"
  - custom: Teks sendiri
  - off: Mati
- helloText: "Hello"
  $name: Your greeting text
  $name:id: Teks sapaan sendiri
  $description: Used when the greeting is set to your own text. Keep it short, for example your name.
  $description:id: Dipakai kalau Sapaan = Teks sendiri. Pendek saja, misalnya nama Anda.
- helloName: ""
  $name: Name in the greeting
  $name:id: Nama untuk sapaan
  $description: For example "Alex" gives "Good morning, Alex". Leave empty for no name.
  $description:id: Contoh "Budi" menjadi "Selamat pagi, Budi". Kosongkan untuk tanpa nama.
- eyes: follow
  $name: Robot eyes
  $name:id: Mata robot
  $description: Shown on the desktop when no window is open and no music is playing.
  $description:id: Tampil di desktop saat tidak ada jendela terbuka dan tidak ada musik.
  $options:
  - off: Off (no waving either)
  - near: Look at the cursor only when it is near the notch
  - follow: Follow the cursor across the whole screen
  $options:id:
  - off: Mati (lambaian juga mati)
  - near: Hanya menatap kursor yang dekat notch
  - follow: Ikuti kursor di seluruh layar
- robotEvery: "10"
  $name: The robot waves every
  $name:id: Robot melambaikan tangan setiap
  $options:
  - "0": Never
  - "5": 5 minutes
  - "10": 10 minutes
  - "30": 30 minutes
  - "60": 60 minutes
  $options:id:
  - "0": Tidak pernah
  - "5": 5 menit
  - "10": 10 menit
  - "30": 30 menit
  - "60": 60 menit
- monitor: 1
  $name: Monitor
  $name:id: Monitor
  $description: 1 = main monitor, 2 = second monitor, and so on.
  $description:id: 1 = monitor utama, 2 = monitor kedua, dan seterusnya.
- fullscreen: peek
  $name: When an app is full screen
  $name:id: Saat aplikasi layar penuh
  $description: A game, video or full screen browser (F11) on the monitor with the notch.
  $description:id: Game, video, atau browser layar penuh (F11) di monitor notch.
  $options:
  - show: Stay visible on top
  - peek: Shrink to a thin line (point at it to open)
  - hide: Hide completely (reminders still appear)
  $options:id:
  - show: Tetap tampil di atas
  - peek: Jadi garis tipis (arahkan kursor ke garis untuk membuka)
  - hide: Sembunyikan total (hanya muncul untuk pengingat)
- fullscreenMaximized: true
  $name: Treat maximized windows as full screen
  $name:id: Jendela maximize juga dihitung layar penuh
  $description: When on, the choice above also applies while the active window is maximized.
  $description:id: Kalau aktif, pilihan di atas juga berlaku saat jendela yang sedang dipakai di-maximize.
- prayer:
  - city: jakarta
    $name: City
    $name:id: Kota
    $description: Indonesian cities are built in. For any other place choose Custom.
    $description:id: Untuk kota lain pilih Custom.
    $options:
    - bandaaceh: Banda Aceh
    - medan: Medan
    - padang: Padang
    - pekanbaru: Pekanbaru
    - palembang: Palembang
    - jakarta: Jakarta
    - bandung: Bandung
    - semarang: Semarang
    - yogyakarta: Yogyakarta
    - surabaya: Surabaya
    - malang: Malang
    - pontianak: Pontianak
    - denpasar: Denpasar
    - mataram: Mataram
    - kupang: Kupang
    - banjarmasin: Banjarmasin
    - balikpapan: Balikpapan
    - samarinda: Samarinda
    - makassar: Makassar
    - palu: Palu
    - manado: Manado
    - gorontalo: Gorontalo
    - kendari: Kendari
    - ambon: Ambon
    - jayapura: Jayapura
    - custom: Custom (coordinates below)
    $options:id:
    - bandaaceh: Banda Aceh
    - medan: Medan
    - padang: Padang
    - pekanbaru: Pekanbaru
    - palembang: Palembang
    - jakarta: Jakarta
    - bandung: Bandung
    - semarang: Semarang
    - yogyakarta: Yogyakarta
    - surabaya: Surabaya
    - malang: Malang
    - pontianak: Pontianak
    - denpasar: Denpasar
    - mataram: Mataram
    - kupang: Kupang
    - banjarmasin: Banjarmasin
    - balikpapan: Balikpapan
    - samarinda: Samarinda
    - makassar: Makassar
    - palu: Palu
    - manado: Manado
    - gorontalo: Gorontalo
    - kendari: Kendari
    - ambon: Ambon
    - jayapura: Jayapura
    - custom: Custom (isi koordinat di bawah)
  - customName: ""
    $name: Custom place name
    $name:id: Nama lokasi custom
  - latitude: "-6.2088"
    $name: Latitude (custom)
    $name:id: Lintang (custom)
    $description: North is positive, south is negative.
    $description:id: Utara positif, selatan negatif.
  - longitude: "106.8456"
    $name: Longitude (custom)
    $name:id: Bujur (custom)
    $description: East is positive, west is negative.
    $description:id: Timur positif, barat negatif.
  - timezone: "auto"
    $name: UTC offset (custom)
    $name:id: Zona waktu UTC (custom)
    $description: auto = the time zone of this PC, daylight saving time included. Or hours, such as 3 or 5.5.
    $description:id: auto = zona waktu PC ini. Atau angka - 7 = WIB, 8 = WITA, 9 = WIT.
  - method: kemenag
    $name: Calculation method
    $name:id: Metode
    $options:
    - kemenag: Kemenag Indonesia (Fajr 20, Isha 18)
    - jakim: JAKIM Malaysia (20, 18)
    - singapore: MUIS Singapore (20, 18)
    - mwl: Muslim World League (18, 17)
    - isna: ISNA North America (15, 15)
    - egypt: Egypt (19.5, 17.5)
    - makkah: Umm al-Qura, Makkah (18.5, Isha 90 min)
    - karachi: Karachi (18, 18)
    - turkey: Diyanet Turkey (18, 17)
    $options:id:
    - kemenag: Kemenag RI (Subuh 20, Isya 18)
    - jakim: JAKIM Malaysia (20, 18)
    - singapore: MUIS Singapura (20, 18)
    - mwl: Muslim World League (18, 17)
    - isna: ISNA Amerika Utara (15, 15)
    - egypt: Mesir (19.5, 17.5)
    - makkah: Umm al-Qura Makkah (18.5, Isya 90 mnt)
    - karachi: Karachi (18, 18)
    - turkey: Diyanet Turki (18, 17)
  - asr: shafi
    $name: Asr
    $name:id: Ashar
    $options:
    - shafi: Shafi, Maliki, Hanbali (shadow 1x)
    - hanafi: Hanafi (shadow 2x)
    $options:id:
    - shafi: Syafi'i (bayangan 1x)
    - hanafi: Hanafi (bayangan 2x)
  - ihtiyat: 2
    $name: Safety margin (minutes)
    $name:id: Ihtiyat (menit)
  - reminder: 15
    $name: Countdown in the notch (minutes before prayer)
    $name:id: Hitung mundur di notch (menit sebelum sholat)
  - alert: true
    $name: Show a reminder at prayer time
    $name:id: Tampilkan pemberitahuan saat waktu sholat
  - pauseMusic: true
    $name: Pause music at prayer time
    $name:id: Jeda musik saat waktu sholat
  $name: Prayer times
  $name:id: Waktu sholat
  $description: Only active when "prayer" is in the list of pages, or when the closed notch shows the prayer countdown.
  $description:id: Hanya aktif kalau "prayer" ada di daftar halaman, atau notch tertutup menampilkan hitung mundur sholat.
- pomodoro:
  - focus: 25
    $name: Focus (minutes)
    $name:id: Fokus (menit)
  - shortBreak: 5
    $name: Short break (minutes)
    $name:id: Istirahat pendek (menit)
  - longBreak: 15
    $name: Long break (minutes)
    $name:id: Istirahat panjang (menit)
  - rounds: 4
    $name: Sessions before a long break
    $name:id: Sesi sebelum istirahat panjang
  - autoNext: false
    $name: Start the next session automatically
    $name:id: Lanjut otomatis ke sesi berikutnya
  - sound: true
    $name: Play a sound when a session ends
    $name:id: Bunyi saat sesi selesai
  $name: Pomodoro
- clipboard:
  - enabled: true
    $name: Keep a clipboard history
    $name:id: Catat riwayat clipboard
  - maxItems: 20
    $name: Number of entries
    $name:id: Jumlah riwayat
  - remember: false
    $name: Keep the history after a restart
    $name:id: Simpan riwayat setelah restart
  $name: Clipboard
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>

#include <d2d1_1.h>
#include <d2d1_1helper.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <urlmon.h>
#include <dxgi1_3.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <ole2.h>
#include <shcore.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <wincodec.h>
#include <d3dcompiler.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <powrprof.h>
#include <sddl.h>
#include <wincrypt.h>
#include <devicetopology.h>
#include <wtsapi32.h>
#include <windows.graphics.capture.interop.h>

#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Security.Authorization.AppCapabilityAccess.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Radios.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

// mingw only forward-declares the peak meter
struct IAudioMeterInformation : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 count, float* peaks) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* mask) = 0;
};
__CRT_UUID_DECL(IAudioMeterInformation, 0xC02216F6, 0x8C67, 0x4B5B, 0x9D, 0x00, 0xD0, 0x08, 0xE7,
                0x3E, 0x00, 0x64)

// WinRT surface -> DXGI texture (windows.graphics.directx.direct3d11.interop.h is not in mingw)
struct IDirect3DDxgiInterfaceAccess : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetInterface(REFIID iid, void** p) = 0;
};
__CRT_UUID_DECL(IDirect3DDxgiInterfaceAccess, 0xA9B3D012, 0x3DF2, 0x4EE3, 0xB8, 0xD1, 0x86, 0x95, 0xF4, 0x57,
                0xD3, 0xC1)

// Kernel-streaming control on a Bluetooth audio filter: one-shot reconnect / disconnect
struct KsPropertyId {
    GUID Set;
    ULONG Id, Flags;
};
struct IKsControlX : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE KsProperty(KsPropertyId* p, ULONG pl, void* d, ULONG dl, ULONG* ret) = 0;
    virtual HRESULT STDMETHODCALLTYPE KsMethod(KsPropertyId* p, ULONG pl, void* d, ULONG dl, ULONG* ret) = 0;
    virtual HRESULT STDMETHODCALLTYPE KsEvent(KsPropertyId* p, ULONG pl, void* d, ULONG dl, ULONG* ret) = 0;
};
__CRT_UUID_DECL(IKsControlX, 0x28F54685, 0x06FD, 0x11D2, 0xB2, 0x7A, 0x00, 0xA0, 0xC9, 0x22, 0x31, 0x96)
static const GUID kKsBtAudio = {0x7FA06C40, 0xB8F6, 0x4C7E, {0x85, 0x56, 0xE8, 0xC3, 0x3A, 0x12, 0xE5, 0x4D}};
static const PROPERTYKEY kPkContainerId = {{0x8C7ED206, 0x3F8A, 0x4827, {0xB3, 0xAB, 0xAE, 0x9E, 0x1F, 0xAE, 0xFC, 0x6C}}, 2};

extern "C" IMAGE_DOS_HEADER __ImageBase;

// ===========================================================================
// Helpers
// ===========================================================================

template <class T>
struct Com {
    T* p = nullptr;
    Com() = default;
    Com(const Com& o) : p(o.p) {
        if (p) p->AddRef();
    }
    Com& operator=(const Com& o) {
        if (this != &o) {
            if (o.p) o.p->AddRef();
            Reset();
            p = o.p;
        }
        return *this;
    }
    Com(Com&& o) noexcept : p(o.p) { o.p = nullptr; }
    Com& operator=(Com&& o) noexcept {
        if (this != &o) {
            Reset();
            p = o.p;
            o.p = nullptr;
        }
        return *this;
    }
    ~Com() { Reset(); }
    void Reset() {
        if (p) {
            p->Release();
            p = nullptr;
        }
    }
    T** Put() {
        Reset();
        return &p;
    }
    T* Get() const { return p; }
    T* operator->() const { return p; }
    explicit operator bool() const { return p != nullptr; }
};

static inline float Clamp(float x, float a = 0.f, float b = 1.f) {
    return x < a ? a : (x > b ? b : x);
}

static double g_qpf = 1;
static double Now() {
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / g_qpf;
}

static D2D1_COLOR_F Rgba(uint32_t rgb, float a = 1.f) {
    return D2D1::ColorF(((rgb >> 16) & 255) / 255.f, ((rgb >> 8) & 255) / 255.f, (rgb & 255) / 255.f,
                        a);
}
static D2D1_COLOR_F WithA(D2D1_COLOR_F c, float a) {
    c.a = a;
    return c;
}
static D2D1_COLOR_F Mix(D2D1_COLOR_F a, D2D1_COLOR_F b, float t) {
    return D2D1::ColorF(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t,
                        a.a + (b.a - a.a) * t);
}
static const D2D1_COLOR_F kWhite = D2D1::ColorF(1, 1, 1, 1);
static D2D1_COLOR_F White(float a) {
    return D2D1::ColorF(1, 1, 1, a);
}

static std::wstring Pad2(int v) {
    wchar_t b[8];
    swprintf(b, 8, L"%02d", v);
    return b;
}
static std::wstring HM(double h) {
    h = fmod(fmod(h, 24.0) + 24.0, 24.0);
    int H = (int)floor(h), M = (int)lround((h - H) * 60);
    if (M == 60) {
        H = (H + 1) % 24;
        M = 0;
    }
    return Pad2(H) + L":" + Pad2(M);
}
static std::wstring MMSS(double s) {
    int v = std::max(0, (int)ceil(s - 0.001));
    return std::to_wstring(v / 60) + L":" + Pad2(v % 60);
}

// Damped spring, same model as Nusa: a = -k(x - t) - d v.
struct Spring {
    float x, v = 0, k, d, t, eps;
    Spring(float x0, float k_, float d_, float e = 0.002f) : x(x0), k(k_), d(d_), t(x0), eps(e) {}
    void Step(float dt) {
        float a = -k * (x - t) - d * v;
        v += a * dt;
        x += v * dt;
    }
    bool Still() const { return fabsf(x - t) < eps && fabsf(v) < eps * 8; }
    void Snap() {
        x = t;
        v = 0;
    }
};

// ===========================================================================
// Settings
// ===========================================================================

enum { SH_NOTCH, SH_ISLAND, SH_LINE };
enum { M_SOLID, M_FROST, M_HYPER, M_ACRYLIC, M_TINT, M_COUNT };
enum { L_AUTO, L_MUSIC, L_POMO, L_PRAYER, L_CLOCK, L_NONE };
// settings: gear only, not a tab
enum { P_MUSIC, P_SHELF, P_PRAYER, P_TASKS, P_BT, P_HW, P_SETTINGS, P_COUNT };
enum { HELLO_WORD, HELLO_CUSTOM, HELLO_OFF };
enum { FS_SHOW, FS_PEEK, FS_HIDE };
enum { EY_OFF, EY_NEAR, EY_FOLLOW };

// Interface language. Written when the settings load, read by every thread.
static std::atomic<bool> g_en{false};
static const wchar_t* Tr(const wchar_t* id, const wchar_t* en) { return g_en ? en : id; }

struct City {
    const wchar_t* key;
    const wchar_t* name;
    double lat, lon, tz;
};
static const City kCities[] = {
    {L"bandaaceh", L"Banda Aceh", 5.5483, 95.3238, 7}, {L"medan", L"Medan", 3.5952, 98.6722, 7},
    {L"padang", L"Padang", -0.9471, 100.4172, 7},      {L"pekanbaru", L"Pekanbaru", 0.5071, 101.4478, 7},
    {L"palembang", L"Palembang", -2.9761, 104.7754, 7}, {L"jakarta", L"Jakarta", -6.2088, 106.8456, 7},
    {L"bandung", L"Bandung", -6.9175, 107.6191, 7},    {L"semarang", L"Semarang", -6.9667, 110.4167, 7},
    {L"yogyakarta", L"Yogyakarta", -7.7956, 110.3695, 7}, {L"surabaya", L"Surabaya", -7.2575, 112.7521, 7},
    {L"malang", L"Malang", -7.9666, 112.6326, 7},      {L"pontianak", L"Pontianak", -0.0263, 109.3425, 7},
    {L"denpasar", L"Denpasar", -8.6705, 115.2126, 8},  {L"mataram", L"Mataram", -8.5833, 116.1167, 8},
    {L"kupang", L"Kupang", -10.1772, 123.607, 8},      {L"banjarmasin", L"Banjarmasin", -3.3186, 114.5944, 8},
    {L"balikpapan", L"Balikpapan", -1.2379, 116.8529, 8}, {L"samarinda", L"Samarinda", -0.5022, 117.1536, 8},
    {L"makassar", L"Makassar", -5.1477, 119.4327, 8},  {L"palu", L"Palu", -0.8917, 119.8707, 8},
    {L"manado", L"Manado", 1.4748, 124.8421, 8},       {L"gorontalo", L"Gorontalo", 0.5435, 123.0568, 8},
    {L"kendari", L"Kendari", -3.9985, 122.513, 8},     {L"ambon", L"Ambon", -3.6954, 128.1814, 9},
    {L"jayapura", L"Jayapura", -2.5337, 140.7181, 9},
};

struct Method {
    const wchar_t* key;
    double fajr, isha;  // isha < 0: minutes after maghrib (abs value)
};
static const Method kMethods[] = {
    {L"kemenag", 20, 18}, {L"jakim", 20, 18},   {L"singapore", 20, 18}, {L"mwl", 18, 17},
    {L"isna", 15, 15},    {L"egypt", 19.5, 17.5}, {L"makkah", 18.5, -90}, {L"karachi", 18, 18},
    {L"turkey", 18, 17},
};

struct Settings {
    int shape = SH_NOTCH, material = M_SOLID;
    float density = 1.f;
    bool accentAuto = true;
    uint32_t accent = 0x7CC4FF;
    bool clickOpen = false;
    int live = L_AUTO;
    std::vector<int> pages{P_MUSIC, P_SHELF, P_TASKS, P_BT, P_HW};
    int monitor = 1;
    int fsMode = FS_SHOW;
    bool fsMaximized = true;
    bool glassLive = true;  // glass reads the screen (true) or only the wallpaper
    int hello = HELLO_WORD;
    std::wstring helloText = L"Hello", helloName;
    int eyes = EY_FOLLOW, robotEvery = 10;  // minutes between waves, 0 = never
    // prayer
    std::wstring cityName = L"Jakarta";
    double lat = -6.2088, lon = 106.8456, tz = 7;
    bool tzAuto = false;    // use the time zone of this PC (follows daylight saving time)
    bool prayerOn = false;  // the prayer page is in use: countdown, reminder and music pause
    double fajrAngle = 20, ishaAngle = 18;
    int asrFactor = 1, ihtiyat = 2, reminder = 15;
    bool prayerAlert = true, pauseMusic = true;
    // pomodoro
    int focus = 25, shortBreak = 5, longBreak = 15, rounds = 4;
    bool autoNext = false, sound = true;
    // clipboard
    bool clipEnabled = true, clipRemember = false;
    bool shelfDownloads = true;
    int clipMax = 20;
};
static Settings g_set;

// Settings changed from the notch itself (gear page). Each entry remembers the Windhawk value it
// replaced (base): once that value is changed in Windhawk, Windhawk wins and the entry is dropped.
struct UiOverride {
    std::wstring value, base;
};
static std::map<std::wstring, UiOverride> g_ui;
static void LoadUi();

static std::wstring SStr(PCWSTR name) {
    auto it = g_ui.find(name);
    if (it != g_ui.end()) return it->second.value;
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring s = v;
    Wh_FreeStringSetting(v);
    return s;
}

static int SInt(PCWSTR name) {
    auto it = g_ui.find(name);
    if (it != g_ui.end()) return _wtoi(it->second.value.c_str());
    return Wh_GetIntSetting(name);
}

static uint32_t ParseHex(const std::wstring& s, uint32_t def) {
    std::wstring h;
    for (wchar_t c : s)
        if (iswxdigit(c)) h += c;
    if (h.size() != 6) return def;
    return (uint32_t)wcstoul(h.c_str(), nullptr, 16);
}

// UTC offset of this PC in hours, daylight saving time included
static double PcTimeZone() {
    TIME_ZONE_INFORMATION z{};
    DWORD k = GetTimeZoneInformation(&z);
    LONG bias = z.Bias + (k == TIME_ZONE_ID_DAYLIGHT ? z.DaylightBias : k == TIME_ZONE_ID_STANDARD ? z.StandardBias : 0);
    return -bias / 60.0;
}

static void LoadSettings() {
    LoadUi();
    Settings s;
    // empty: updated from a version without this setting, which was Indonesian only
    std::wstring v = SStr(L"language");
    g_en = v == L"en" || (v == L"auto" && PRIMARYLANGID(GetUserDefaultUILanguage()) != LANG_INDONESIAN);
    v = SStr(L"shape");
    s.shape = v == L"island" ? SH_ISLAND : v == L"line" ? SH_LINE : SH_NOTCH;
    v = SStr(L"material");
    s.material = v == L"frost"     ? M_FROST
                 : v == L"hyper"   ? M_HYPER
                 : v == L"acrylic" ? M_ACRYLIC
                 : v == L"tint"    ? M_TINT
                                   : M_SOLID;
    s.glassLive = SStr(L"glassSource") != L"wallpaper";
    v = SStr(L"hello");
    s.hello = v == L"custom" ? HELLO_CUSTOM : v == L"off" ? HELLO_OFF : HELLO_WORD;
    s.helloText = SStr(L"helloText");
    if (s.helloText.empty()) s.helloText = Tr(L"Halo", L"Hello");
    if (s.helloText.size() > 24) s.helloText.resize(24);
    s.helloName = SStr(L"helloName");
    if (s.helloName.size() > 24) s.helloName.resize(24);
    v = SStr(L"eyes");
    s.eyes = v == L"off" ? EY_OFF : v == L"near" ? EY_NEAR : EY_FOLLOW;
    v = SStr(L"robotEvery");
    s.robotEvery = v.empty() ? 10 : std::clamp(_wtoi(v.c_str()), 0, 1440);
    v = SStr(L"size");
    s.density = v == L"compact" ? 0.9f : v == L"large" ? 1.14f : 1.f;
    v = SStr(L"accent");
    s.accentAuto = v.empty() || v == L"auto";
    s.accent = v == L"green"    ? 0x3DDC97
               : v == L"purple" ? 0xA78BFA
               : v == L"orange" ? 0xFF9F5A
               : v == L"pink"   ? 0xFF6B8B
               : v == L"white"  ? 0xF5F5F7
               : v == L"custom" ? ParseHex(SStr(L"customAccent"), 0x7CC4FF)
                                : 0x7CC4FF;
    s.clickOpen = SStr(L"openWith") == L"click";
    v = SStr(L"closedShows");
    s.live = v == L"music"    ? L_MUSIC
             : v == L"pomo"   ? L_POMO
             : v == L"prayer" ? L_PRAYER
             : v == L"clock"  ? L_CLOCK
             : v == L"none"   ? L_NONE
                              : L_AUTO;
    std::vector<int> pages;
    for (int i = 0; i < 8; i++) {
        PCWSTR raw = Wh_GetStringSetting(L"pages[%d]", i);
        std::wstring p = raw;
        Wh_FreeStringSetting(raw);
        for (auto& c : p) c = towlower(c);
        int id = p == L"music"    ? P_MUSIC
                 : p == L"shelf"  ? P_SHELF
                 : p == L"prayer" ? P_PRAYER
                 : p == L"tasks"  ? P_TASKS
                 : p == L"bluetooth" ? P_BT
                 : p == L"hw"     ? P_HW
                                  : -1;
        if (id >= 0 && std::find(pages.begin(), pages.end(), id) == pages.end()) pages.push_back(id);
    }
    if (!pages.empty()) s.pages = pages;
    s.prayerOn = s.live == L_PRAYER || std::find(s.pages.begin(), s.pages.end(), (int)P_PRAYER) != s.pages.end();
    s.monitor = std::max(1, Wh_GetIntSetting(L"monitor"));
    v = SStr(L"fullscreen");
    s.fsMode = v == L"peek" ? FS_PEEK : v == L"hide" ? FS_HIDE : FS_SHOW;
    s.fsMaximized = SInt(L"fullscreenMaximized") != 0;

    v = SStr(L"prayer.city");
    if (v == L"custom") {
        s.cityName = SStr(L"prayer.customName");
        if (s.cityName.empty()) s.cityName = Tr(L"Lokasi saya", L"My location");
        auto num = [](std::wstring t) {
            std::replace(t.begin(), t.end(), L',', L'.');
            return _wtof(t.c_str());
        };
        s.lat = std::clamp(num(SStr(L"prayer.latitude")), -89.0, 89.0);
        s.lon = std::clamp(num(SStr(L"prayer.longitude")), -180.0, 180.0);
        v = SStr(L"prayer.timezone");
        s.tzAuto = v == L"auto" || v.empty();
        s.tz = s.tzAuto ? PcTimeZone() : std::clamp(num(v), -12.0, 14.0);
    } else {
        for (auto& c : kCities) {
            if (v == c.key) {
                s.cityName = c.name;
                s.lat = c.lat;
                s.lon = c.lon;
                s.tz = c.tz;
            }
        }
    }
    v = SStr(L"prayer.method");
    for (auto& m : kMethods) {
        if (v == m.key) {
            s.fajrAngle = m.fajr;
            s.ishaAngle = m.isha;
        }
    }
    s.asrFactor = SStr(L"prayer.asr") == L"hanafi" ? 2 : 1;
    s.ihtiyat = std::clamp(Wh_GetIntSetting(L"prayer.ihtiyat"), 0, 10);
    s.reminder = std::clamp(Wh_GetIntSetting(L"prayer.reminder"), 0, 120);
    s.prayerAlert = Wh_GetIntSetting(L"prayer.alert") != 0;
    s.pauseMusic = SInt(L"prayer.pauseMusic") != 0;

    auto posInt = [](PCWSTR n, int def) {
        int x = Wh_GetIntSetting(n);
        return x > 0 ? x : def;
    };
    s.focus = std::min(posInt(L"pomodoro.focus", 25), 240);
    s.shortBreak = std::min(posInt(L"pomodoro.shortBreak", 5), 120);
    s.longBreak = std::min(posInt(L"pomodoro.longBreak", 15), 120);
    s.rounds = std::min(posInt(L"pomodoro.rounds", 4), 12);
    s.autoNext = Wh_GetIntSetting(L"pomodoro.autoNext") != 0;
    s.sound = Wh_GetIntSetting(L"pomodoro.sound") != 0;
    s.clipEnabled = Wh_GetIntSetting(L"clipboard.enabled") != 0;
    s.clipMax = std::clamp(posInt(L"clipboard.maxItems", 20), 4, 100);
    s.clipRemember = Wh_GetIntSetting(L"clipboard.remember") != 0;
    s.shelfDownloads = Wh_GetIntSetting(L"shelfDownloads") != 0;
    g_set = std::move(s);
}

// Persistent mod storage. Windhawk keeps it per PC, so names and folders carry the user's SID.
static const std::wstring& UserSid() {
    static const std::wstring sid = [] {
        std::wstring s;
        HANDLE tok = nullptr;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok)) {
            alignas(TOKEN_USER) BYTE buf[256];
            DWORD n = 0;
            PWSTR str = nullptr;
            if (GetTokenInformation(tok, TokenUser, buf, sizeof(buf), &n) &&
                ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buf)->User.Sid, &str)) {
                s = str;
                LocalFree(str);
            }
            CloseHandle(tok);
        }
        return s;
    }();
    return sid;
}
static std::wstring UserKey(PCWSTR name) {
    return std::wstring(name) + L"_" + UserSid();
}
// The user's own folder in the mod's storage (removed with the mod). Other accounts can't open it.
static const std::wstring& UserDir() {
    static const std::wstring dir = [] {
        wchar_t base[MAX_PATH];
        if (UserSid().empty() || !Wh_GetModStoragePath(base, ARRAYSIZE(base))) return std::wstring();
        SHCreateDirectoryExW(nullptr, base, nullptr);
        std::wstring d = std::wstring(base) + L"\\" + UserSid();
        std::wstring sddl = L"D:P(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)(A;OICI;FA;;;" + UserSid() + L")";
        SECURITY_ATTRIBUTES sa{sizeof(sa)};
        if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1,
                                                                  &sa.lpSecurityDescriptor, nullptr))
            return std::wstring();
        bool ok = CreateDirectoryW(d.c_str(), &sa) || GetLastError() == ERROR_ALREADY_EXISTS;
        LocalFree(sa.lpSecurityDescriptor);
        return ok ? d : std::wstring();
    }();
    return dir;
}
static std::wstring LoadValue(PCWSTR name) {
    std::vector<wchar_t> buf(1 << 16);
    size_t n = Wh_GetStringValue(UserKey(name).c_str(), buf.data(), buf.size());
    std::wstring s(buf.data(), std::min(n, wcslen(buf.data())));
    std::replace(s.begin(), s.end(), L'\xE00A', L'\n');
    std::replace(s.begin(), s.end(), L'\xE00D', L'\r');
    return s;
}
// Portable Windhawk keeps values in an .ini file, where a line break would end the value and
// anything over 32767 characters is damaged
static const size_t VALUE_MAX = 32000;
static void SaveValue(PCWSTR name, std::wstring s) {
    std::replace(s.begin(), s.end(), L'\n', L'\xE00A');
    std::replace(s.begin(), s.end(), L'\r', L'\xE00D');
    Wh_SetStringValue(UserKey(name).c_str(), s.c_str());
}
static std::vector<std::wstring> Split(const std::wstring& s, wchar_t sep);

static bool UiIsInt(const std::wstring& k) {
    return k == L"fullscreenMaximized" || k == L"prayer.pauseMusic";
}
// the value Windhawk itself holds for a setting, as text
static std::wstring RawSetting(const std::wstring& k) {
    if (UiIsInt(k)) return std::to_wstring(Wh_GetIntSetting(k.c_str()));
    PCWSTR v = Wh_GetStringSetting(k.c_str());
    std::wstring s = v;
    Wh_FreeStringSetting(v);
    return s;
}
static void SaveUi() {
    std::wstring s;
    for (auto& [k, o] : g_ui) s += k + L"\x1f" + o.value + L"\x1f" + o.base + L"\x1e";
    if (s.empty()) Wh_DeleteValue(UserKey(L"ui").c_str());
    else SaveValue(L"ui", s);
}
static void LoadUi() {
    g_ui.clear();
    bool dropped = false;
    for (auto& rec : Split(LoadValue(L"ui"), L'\x1e')) {
        auto f = Split(rec, L'\x1f');
        if (f.size() < 2) continue;
        std::wstring base = f.size() > 2 ? f[2] : L"";
        if (RawSetting(f[0]) != base) {
            dropped = true;  // changed in Windhawk since: Windhawk wins
            continue;
        }
        g_ui[f[0]] = {f[1], base};
    }
    if (dropped) SaveUi();
}
static void SetUi(const std::wstring& key, const std::wstring& value) {
    std::wstring base = RawSetting(key);
    if (value == base) g_ui.erase(key);  // same as Windhawk: nothing left to override
    else g_ui[key] = {value, base};
    SaveUi();
}

static std::vector<std::wstring> Split(const std::wstring& s, wchar_t sep) {
    std::vector<std::wstring> out;
    size_t a = 0;
    while (a <= s.size()) {
        size_t b = s.find(sep, a);
        if (b == std::wstring::npos) b = s.size();
        if (b > a) out.push_back(s.substr(a, b - a));
        a = b + 1;
    }
    return out;
}

// ===========================================================================
// Prayer times (praytimes.org algorithm, computed locally)
// ===========================================================================

namespace pray {
static const double D2R = 3.14159265358979323846 / 180.0;
static double dsin(double d) { return sin(d * D2R); }
static double dcos(double d) { return cos(d * D2R); }
static double dtan(double d) { return tan(d * D2R); }
static double fixA(double a) { return a - 360.0 * floor(a / 360.0); }
static double fixH(double a) { return a - 24.0 * floor(a / 24.0); }
static double Julian(int y, int m, int d) {
    if (m <= 2) {
        y--;
        m += 12;
    }
    double A = floor(y / 100.0), B = 2 - A + floor(A / 4);
    return floor(365.25 * (y + 4716)) + floor(30.6001 * (m + 1)) + d + B - 1524.5;
}
static void SunPos(double jd, double& decl, double& eqt) {
    double D = jd - 2451545.0;
    double g = fixA(357.529 + 0.98560028 * D), q = fixA(280.459 + 0.98564736 * D);
    double L = fixA(q + 1.915 * dsin(g) + 0.020 * dsin(2 * g)), e = 23.439 - 0.00000036 * D;
    double RA = fixH(atan2(dcos(e) * dsin(L), dcos(L)) / D2R / 15);
    decl = asin(dsin(e) * dsin(L)) / D2R;
    eqt = q / 15 - RA;
}
struct Times {
    double t[6];  // fajr sunrise dhuhr asr maghrib isha (local hours)
};
static Times Compute(int y, int m, int d, const Settings& s) {
    double jd = Julian(y, m, d) - s.lon / (15 * 24.0), lat = s.lat;
    auto noon = [&](double t) {
        double dc, eq;
        SunPos(jd + t, dc, eq);
        return fixH(12 - eq);
    };
    auto angT = [&](double ang, double t, bool ccw) {
        double dc, eq;
        SunPos(jd + t, dc, eq);
        double n = noon(t);
        double c = (-dsin(ang) - dsin(dc) * dsin(lat)) / (dcos(dc) * dcos(lat));
        double T = acos(std::clamp(c, -1.0, 1.0)) / D2R / 15;
        return n + (ccw ? -T : T);
    };
    auto asrT = [&](double f, double t) {
        double dc, eq;
        SunPos(jd + t, dc, eq);
        double ang = -atan(1.0 / (f + dtan(fabs(lat - dc)))) / D2R;
        return angT(ang, t, false);
    };
    double T[6] = {5, 6, 12, 13, 18, 18};
    for (int it = 0; it < 2; it++) {
        double fa = angT(s.fajrAngle, T[0] / 24, true), sr = angT(0.833, T[1] / 24, true);
        double dh = noon(T[2] / 24), as = asrT(s.asrFactor, T[3] / 24),
               ss = angT(0.833, T[4] / 24, false);
        double is = s.ishaAngle > 0 ? angT(s.ishaAngle, T[5] / 24, false) : ss - s.ishaAngle / 60;
        // Far from the equator twilight can last all night. The usual "angle based" rule then limits
        // Fajr and Isha to angle/60 of the night.
        if (fabs(lat) > 48) {
            double night = 24 - (ss - sr);
            fa = std::max(fa, sr - s.fajrAngle / 60 * night);
            if (s.ishaAngle > 0) is = std::min(is, ss + s.ishaAngle / 60 * night);
        }
        T[0] = fa, T[1] = sr, T[2] = dh, T[3] = as, T[4] = ss, T[5] = is;
    }
    double adj = s.tz - s.lon / 15, ih = s.ihtiyat / 60.0;
    Times r;
    for (int i = 0; i < 6; i++) r.t[i] = T[i] + adj + (i == 1 ? -ih : ih);
    return r;
}
static const wchar_t* Name(int i) {
    static const wchar_t* id[5] = {L"Subuh", L"Dzuhur", L"Ashar", L"Maghrib", L"Isya"};
    static const wchar_t* en[5] = {L"Fajr", L"Dhuhr", L"Asr", L"Maghrib", L"Isha"};
    return Tr(id[i], en[i]);
}
static const int kIdx[5] = {0, 2, 3, 4, 5};

struct CityNow {
    int y, m, d;
    double h;
};
static CityNow NowAt(double tz) {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER u{{ft.dwLowDateTime, ft.dwHighDateTime}};
    u.QuadPart += (LONGLONG)(tz * 3600.0 * 1e7);
    FILETIME f2{u.LowPart, u.HighPart};
    SYSTEMTIME st;
    FileTimeToSystemTime(&f2, &st);
    return {st.wYear, st.wMonth, st.wDay, st.wHour + st.wMinute / 60.0 + st.wSecond / 3600.0};
}

static Times g_times;
static int g_dayKey = 0;
static void Refresh(const CityNow& n) {
    int key = n.y * 10000 + n.m * 100 + n.d;
    if (key != g_dayKey) {
        g_times = Compute(n.y, n.m, n.d, g_set);
        g_dayKey = key;
    }
}
static void Invalidate() { g_dayKey = 0; }

struct Next {
    int i;        // 0..4
    double at;    // hour of day
    double left;  // hours until
    double now;
};
static Next GetNext() {
    CityNow n = NowAt(g_set.tz);
    Refresh(n);
    if (g_times.t[5] >= 24 && g_times.t[5] - 24 > n.h) return {4, g_times.t[5] - 24, g_times.t[5] - 24 - n.h, n.h};
    for (int i = 0; i < 5; i++)
        if (g_times.t[kIdx[i]] > n.h) return {i, g_times.t[kIdx[i]], g_times.t[kIdx[i]] - n.h, n.h};
    return {0, g_times.t[0], g_times.t[0] + 24 - n.h, n.h};
}
}  // namespace pray

static std::wstring DurTxt(double h) {
    int m = std::max(0, (int)lround(h * 60));
    if (m >= 60) return std::to_wstring(m / 60) + Tr(L" j ", L" h ") + std::to_wstring(m % 60) + Tr(L" mnt", L" min");
    return std::to_wstring(m) + Tr(L" mnt", L" min");
}
static std::wstring DurShort(double h) {
    int m = std::max(0, (int)ceil(h * 60 - 0.01));
    if (m >= 60) return L"\x2212" + std::to_wstring(m / 60) + Tr(L"j ", L"h ") + std::to_wstring(m % 60) + L"m";
    return L"\x2212" + std::to_wstring(m) + L"m";
}

// ===========================================================================
// Media (GlobalSystemMediaTransportControls, on its own MTA thread)
// ===========================================================================

namespace MC = winrt::Windows::Media::Control;
static const int ART = 200;
static const UINT WM_APP_MEDIA = WM_APP + 1;
static const UINT WM_APP_RELOAD = WM_APP + 2;
static const UINT WM_APP_SHELFADD = WM_APP + 3;  // lParam: new std::wstring (a downloaded file)

struct MediaSnap {
    bool has = false, playing = false, canSeek = false;
    std::wstring title, artist, source;
    double pos = 0, dur = 0, sampleT = 0;
    std::vector<uint32_t> art;  // ART*ART PBGRA, empty = none
    int artGen = 0;
    uint32_t accent = 0x7CC4FF;
};
static std::mutex g_mediaM;
static MediaSnap g_mediaShared;
struct MediaCmd {
    int op;  // 1 toggle, 2 next, 3 prev, 4 seek, 5 pause
    double v;
};
static std::vector<MediaCmd> g_mediaCmds;
static HANDLE g_mediaWake = nullptr;
static HANDLE g_mediaThread = nullptr;
static std::atomic<bool> g_stop{false};
static std::atomic<HWND> g_hwnd{nullptr};

static void MediaCommand(int op, double v = 0) {
    {
        std::lock_guard<std::mutex> l(g_mediaM);
        g_mediaCmds.push_back({op, v});
    }
    if (g_mediaWake) SetEvent(g_mediaWake);
}

static std::wstring SourceName(std::wstring id) {
    std::wstring l = id;
    for (auto& c : l) c = towlower(c);
    struct {
        const wchar_t* k;
        const wchar_t* n;
    } map[] = {{L"spotify", L"Spotify"},   {L"zunemusic", L"Media Player"}, {L"applemusic", L"Apple Music"},
               {L"msedge", L"Edge"},       {L"chrome", L"Chrome"},          {L"brave", L"Brave"},
               {L"firefox", L"Firefox"},   {L"opera", L"Opera"},            {L"vlc", L"VLC"},
               {L"foobar", L"foobar2000"}, {L"musicbee", L"MusicBee"},      {L"tidal", L"TIDAL"},
               {L"deezer", L"Deezer"},     {L"youtube", L"YouTube Music"},  {L"ytm", L"YouTube Music"},
               {L"aimp", L"AIMP"}};
    for (auto& m : map)
        if (l.find(m.k) != std::wstring::npos) return m.n;
    size_t p = id.find_last_of(L"\\!/");
    if (p != std::wstring::npos) id = id.substr(p + 1);
    if (id.size() > 4 && _wcsicmp(id.c_str() + id.size() - 4, L".exe") == 0) id.resize(id.size() - 4);
    return id;
}

static uint32_t AccentFromArt(const std::vector<uint32_t>& px) {
    double R = 0, G = 0, B = 0, W = 0;
    for (size_t i = 0; i < px.size(); i += 3) {
        uint32_t p = px[i];
        double b = p & 255, g = (p >> 8) & 255, r = (p >> 16) & 255;
        double mx = std::max({r, g, b}), mn = std::min({r, g, b});
        double sat = mx > 0 ? (mx - mn) / mx : 0, val = mx / 255.0;
        double w = sat * sat * val + 0.01;
        R += r * w, G += g * w, B += b * w, W += w;
    }
    if (W <= 0) return 0x7CC4FF;
    double r = R / W / 255, g = G / W / 255, b = B / W / 255;
    double mx = std::max({r, g, b}), mn = std::min({r, g, b}), h = 0, s = mx > 0 ? (mx - mn) / mx : 0;
    double d = mx - mn;
    if (d > 1e-6) {
        if (mx == r) h = fmod((g - b) / d, 6.0);
        else if (mx == g) h = (b - r) / d + 2;
        else h = (r - g) / d + 4;
        h *= 60;
        if (h < 0) h += 360;
    }
    s = s < 0.12 ? 0.08 : std::clamp(s * 1.25, 0.4, 0.8);
    double v = 0.96, c = v * s, x = c * (1 - fabs(fmod(h / 60, 2) - 1)), m = v - c;
    double rr = 0, gg = 0, bb = 0;
    int hi = (int)(h / 60) % 6;
    switch (hi) {
        case 0: rr = c, gg = x; break;
        case 1: rr = x, gg = c; break;
        case 2: gg = c, bb = x; break;
        case 3: gg = x, bb = c; break;
        case 4: rr = x, bb = c; break;
        default: rr = c, bb = x; break;
    }
    auto to = [&](double q) { return (uint32_t)std::clamp((q + m) * 255.0, 0.0, 255.0); };
    return (to(rr) << 16) | (to(gg) << 8) | to(bb);
}

static bool LoadArt(IWICImagingFactory* wic,
                    winrt::Windows::Storage::Streams::IRandomAccessStreamReference const& ref,
                    std::vector<uint32_t>& out) {
    auto st = ref.OpenReadAsync().get();
    Com<IStream> is;
    if (FAILED(CreateStreamOverRandomAccessStream(static_cast<IUnknown*>(winrt::get_abi(st)),
                                                  IID_PPV_ARGS(is.Put()))))
        return false;
    Com<IWICBitmapDecoder> dec;
    if (FAILED(wic->CreateDecoderFromStream(is.Get(), nullptr, WICDecodeMetadataCacheOnLoad, dec.Put())))
        return false;
    Com<IWICBitmapFrameDecode> fr;
    if (FAILED(dec->GetFrame(0, fr.Put()))) return false;
    UINT w = 0, h = 0;
    fr->GetSize(&w, &h);
    if (!w || !h) return false;
    UINT sq = std::min(w, h);
    WICRect rc{(INT)(w - sq) / 2, (INT)(h - sq) / 2, (INT)sq, (INT)sq};
    Com<IWICBitmapClipper> clip;
    Com<IWICBitmapScaler> sc;
    Com<IWICFormatConverter> cv;
    if (FAILED(wic->CreateBitmapClipper(clip.Put())) || FAILED(clip->Initialize(fr.Get(), &rc)) ||
        FAILED(wic->CreateBitmapScaler(sc.Put())) ||
        FAILED(sc->Initialize(clip.Get(), ART, ART, WICBitmapInterpolationModeFant)) ||
        FAILED(wic->CreateFormatConverter(cv.Put())) ||
        FAILED(cv->Initialize(sc.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr,
                              0, WICBitmapPaletteTypeCustom)))
        return false;
    out.assign(ART * ART, 0);
    return SUCCEEDED(cv->CopyPixels(nullptr, ART * 4, ART * ART * 4, (BYTE*)out.data()));
}

static DWORD WINAPI MediaThreadProc(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    {
        Com<IWICImagingFactory> wic;
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(wic.Put()));
        MC::GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
        std::wstring lastKey;
        int artTries = 0;
        bool artLoadedForKey = false;
        uint64_t lastHash = 0;
        MediaSnap prev;
        while (!g_stop) {
            MediaSnap snap;
            bool artChanged = false, artCleared = false;
            std::vector<uint32_t> px;
            try {
                if (!mgr) mgr = MC::GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
                auto s = mgr.GetCurrentSession();
                std::vector<MediaCmd> cmds;
                {
                    std::lock_guard<std::mutex> l(g_mediaM);
                    cmds.swap(g_mediaCmds);
                }
                if (s) {
                    for (auto& c : cmds) {
                        if (c.op == 1) s.TryTogglePlayPauseAsync().get();
                        else if (c.op == 2) s.TrySkipNextAsync().get();
                        else if (c.op == 3) s.TrySkipPreviousAsync().get();
                        else if (c.op == 5) s.TryPauseAsync().get();
                        else if (c.op == 4) {
                            auto tl = s.GetTimelineProperties();
                            s.TryChangePlaybackPositionAsync(tl.StartTime().count() + (int64_t)(c.v * 1e7)).get();
                        }
                    }
                    if (!cmds.empty()) Sleep(120);
                    auto pi = s.GetPlaybackInfo();
                    snap.has = true;
                    snap.playing = pi.PlaybackStatus() == MC::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                    snap.canSeek = pi.Controls().IsPlaybackPositionEnabled();
                    auto tl = s.GetTimelineProperties();
                    double st = tl.StartTime().count() / 1e7, en = tl.EndTime().count() / 1e7;
                    double pos = tl.Position().count() / 1e7 - st;
                    if (snap.playing) {
                        auto lu = tl.LastUpdatedTime();
                        if (lu.time_since_epoch().count() > 0) {
                            double el = (winrt::clock::now() - lu).count() / 1e7;
                            if (el > 0 && el < 6 * 3600) pos += el;
                        }
                    }
                    snap.dur = std::max(0.0, en - st);
                    snap.pos = snap.dur > 0 ? std::clamp(pos, 0.0, snap.dur) : 0;
                    snap.sampleT = Now();
                    auto props = s.TryGetMediaPropertiesAsync().get();
                    snap.title = props.Title().c_str();
                    snap.artist = props.Artist().c_str();
                    if (snap.artist.empty()) snap.artist = props.AlbumArtist().c_str();
                    snap.source = SourceName(s.SourceAppUserModelId().c_str());
                    std::wstring key = snap.title + L"\x1f" + snap.artist;
                    if (key != lastKey) {
                        lastKey = key;
                        artTries = 0;
                        artLoadedForKey = false;
                    }
                    if (artTries < 4) {
                        artTries++;
                        auto th = props.Thumbnail();
                        bool got = false;
                        try {
                            got = th && wic && LoadArt(wic.Get(), th, px);
                        } catch (...) {  // no picture this time, but the title is still good
                        }
                        if (got) {
                            uint64_t hsh = 1469598103934665603ull;
                            for (size_t i = 0; i < px.size(); i += 7) hsh = (hsh ^ px[i]) * 1099511628211ull;
                            artLoadedForKey = true;
                            if (hsh != lastHash) {
                                lastHash = hsh;
                                artChanged = true;
                            }
                        } else if (artTries == 4 && !artLoadedForKey && lastHash) {
                            lastHash = 0;
                            artCleared = true;
                        }
                    }
                }
            } catch (...) {
                mgr = nullptr;
                snap = MediaSnap{};
            }
            if (!snap.has) {  // the same track may come back: load its cover again
                lastKey.clear();
                artTries = 0;
            }
            bool changed = artChanged || artCleared || snap.has != prev.has || snap.playing != prev.playing ||
                           snap.title != prev.title || snap.artist != prev.artist ||
                           snap.source != prev.source || fabs(snap.dur - prev.dur) > 0.5 ||
                           snap.canSeek != prev.canSeek;
            if (!changed && snap.has) {
                double pred = prev.pos + (prev.playing ? snap.sampleT - prev.sampleT : 0);
                changed = fabs(pred - snap.pos) > 1.5;
            }
            if (changed) {
                {
                    std::lock_guard<std::mutex> l(g_mediaM);
                    int gen = g_mediaShared.artGen;
                    std::vector<uint32_t> art = std::move(g_mediaShared.art);
                    uint32_t acc = g_mediaShared.accent;
                    if (artChanged) {
                        art = px;
                        gen++;
                        acc = AccentFromArt(px);
                    } else if (artCleared || !snap.has) {
                        if (!art.empty()) gen++;
                        art.clear();
                        lastHash = 0;
                    }
                    g_mediaShared = snap;
                    g_mediaShared.art = std::move(art);
                    g_mediaShared.artGen = gen;
                    g_mediaShared.accent = acc;
                }
                if (HWND h = g_hwnd) PostMessageW(h, WM_APP_MEDIA, 0, 0);
            }
            prev = snap;
            prev.art.clear();
            WaitForSingleObject(g_mediaWake, snap.has ? 900 : 2000);
        }
    }
    winrt::uninit_apartment();
    return 0;
}

// ===========================================================================
// System: Bluetooth and hardware (own MTA thread)
// ===========================================================================

namespace WDE = winrt::Windows::Devices::Enumeration;
namespace WRA = winrt::Windows::Devices::Radios;
namespace WGC = winrt::Windows::Graphics::Capture;
static const UINT WM_APP_SYS = WM_APP + 4;  // new snapshot / alerts from the system thread
static const UINT WM_APP_BTSETTINGS = WM_APP + 7;  // open Windows' Bluetooth settings
static const UINT WM_APP_CAPEND = WM_APP + 6;  // the captured monitor went away
static const UINT WM_APP_CAP = WM_APP + 5;  // a captured screen frame is waiting

enum { DK_BT, DK_BUDS, DK_HEAD, DK_MOUSE, DK_KEY, DK_PHONE, DK_SPEAKER };

struct BtDev {
    std::wstring name, container;
    std::vector<std::wstring> ids;
    bool conn = false, audio = false;
    int bat = -1, kind = DK_BT;
};
struct HwSnap {
    bool valid = false;
    float cpu = 0, ghz = 0, gpu = 0, diskAct = 0;
    int cores = 0, threads = 0, procs = 0;
    std::wstring gpuName, drive = L"C:";
    double vramUsed = 0, vramTotal = 0, ramUsed = 0, ramTotal = 0, diskUsed = 0, diskTotal = 0;
    double rd = 0, wr = 0, dn = 0, up = 0;  // bytes per second
    bool hasBat = false, charging = false, ac = false;
    int bat = -1, batSecs = -1, fullSecs = -1;
    double uptime = 0;
};
struct SysSnap {
    bool btHw = false, btOn = false, btReady = false;
    std::vector<BtDev> devs;
    std::wstring busyDev;  // container
    HwSnap hw;
    int hwGen = 0;
};
struct SysAlert {
    int kind;
    std::wstring t1, t2, tm;
    float val;
    int dev;
};
struct SysCmd {
    int op;
    std::wstring a, b;
};
enum { SC_BT_TOGGLE = 1, SC_BT_RADIO };
// alert kinds (0..2 are prayer, pomodoro, task)
enum { AK_BT_ON = 3, AK_BT_OFF, AK_BT_FAIL };

static std::mutex g_sysM;
static SysSnap g_sysShared;
static std::vector<SysAlert> g_sysAlerts;
static std::vector<SysCmd> g_sysCmds;
static HANDLE g_sysWake = nullptr, g_sysThread = nullptr;
static std::atomic<int> g_sysWant{0};         // 1 = Bluetooth page open, 2 = hardware page open
static std::atomic<bool> g_capAccess{false};  // borderless capture access has been asked for
static std::atomic<bool> g_capDenied{false};  // ... and Windows refused (Windows 10 has no borderless capture)

static void SysCommand(int op, const std::wstring& a = L"", const std::wstring& b = L"") {
    {
        std::lock_guard<std::mutex> l(g_sysM);
        g_sysCmds.push_back({op, a, b});
    }
    if (g_sysWake) SetEvent(g_sysWake);
}

static std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = towlower(c);
    return s;
}
static int GuessKind(const std::wstring& name, bool audio) {
    std::wstring l = Lower(name);
    auto has = [&](const wchar_t* k) { return l.find(k) != std::wstring::npos; };
    if (has(L"wh-") || has(L"headphone") || has(L"headset") || has(L"tune") || has(L"over-ear") || has(L"max"))
        if (!has(L"bud") && !has(L"tws")) return DK_HEAD;
    if (has(L"bud") || has(L"pods") || has(L"tws") || has(L"earbud") || has(L"earphone") || has(L"wf-") ||
        (audio && (has(L"free") || has(L"air") || has(L"dopes") || has(L"ear"))))
        return DK_BUDS;
    if (has(L"mouse") || has(L"mx master") || has(L"mx anywhere") || has(L"trackpad")) return DK_MOUSE;
    if (has(L"keyboard") || has(L"keychron") || has(L"keys") || has(L"k380") || has(L"k810")) return DK_KEY;
    if (has(L"phone") || has(L"galaxy s") || has(L"galaxy a") || has(L"galaxy z") || has(L"redmi") || has(L"pixel") ||
        has(L"oppo") || has(L"vivo") || has(L"realme") || has(L"poco") || has(L"xiaomi") || has(L"infinix"))
        return DK_PHONE;
    if (has(L"speaker") || has(L"soundbar") || has(L"boombox") || has(L"soundcore") ||
        (has(L"jbl") && (has(L"go") || has(L"flip") || has(L"charge") || has(L"clip") || has(L"xtreme") || has(L"pulse"))))
        return DK_SPEAKER;
    if (audio) return DK_HEAD;
    return DK_BT;
}

// ---------- Bluetooth ----------
struct BtAep {
    std::wstring name, container;
    bool conn = false;
};
static std::map<std::wstring, BtAep> g_btAep;  // AEP id -> state (g_sysM)
static bool g_btEnumDone = false;
static std::vector<std::pair<std::wstring, bool>> g_btChanges;  // container, connected

static std::wstring GuidStr(const winrt::guid& g) {
    wchar_t b[64];
    StringFromGUID2(reinterpret_cast<const GUID&>(g), b, 64);
    return Lower(b);
}
static void ReadAepProps(WDE::DeviceInformation const& di, BtAep& a) {
    auto p = di.Properties();
    if (auto v = p.TryLookup(L"System.Devices.Aep.IsConnected")) a.conn = winrt::unbox_value_or<bool>(v, false);
    if (auto v = p.TryLookup(L"System.Devices.Aep.ContainerId")) a.container = GuidStr(winrt::unbox_value_or<winrt::guid>(v, winrt::guid{}));
}

// containers of Bluetooth audio endpoints (headsets, earbuds, speakers)
static std::map<std::wstring, std::vector<std::wstring>> AudioContainers() {
    std::map<std::wstring, std::vector<std::wstring>> out;
    Com<IMMDeviceEnumerator> en;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(en.Put())))) return out;
    for (EDataFlow flow : {eRender, eCapture}) {
        Com<IMMDeviceCollection> col;
        if (FAILED(en->EnumAudioEndpoints(flow, DEVICE_STATEMASK_ALL, col.Put()))) continue;
        UINT n = 0;
        col->GetCount(&n);
        for (UINT i = 0; i < n; i++) {
            Com<IMMDevice> d;
            Com<IPropertyStore> ps;
            if (FAILED(col->Item(i, d.Put())) || FAILED(d->OpenPropertyStore(STGM_READ, ps.Put()))) continue;
            PROPVARIANT pv;
            PropVariantInit(&pv);
            if (SUCCEEDED(ps->GetValue(kPkContainerId, &pv)) && pv.vt == VT_CLSID && pv.puuid) {
                wchar_t b[64];
                StringFromGUID2(*pv.puuid, b, 64);
                LPWSTR id = nullptr;
                if (SUCCEEDED(d->GetId(&id)) && id) {
                    out[Lower(b)].push_back(id);
                    CoTaskMemFree(id);
                }
            }
            PropVariantClear(&pv);
        }
    }
    return out;
}

// Bluetooth audio: ask the KS filter behind the endpoint to (re)connect or disconnect
static bool KsBtToggle(const std::vector<std::wstring>& endpoints, bool connect) {
    Com<IMMDeviceEnumerator> en;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(en.Put())))) return false;
    for (auto& eid : endpoints) {
        Com<IMMDevice> dev;
        Com<IDeviceTopology> topo;
        Com<IConnector> c0, to;
        Com<IPart> part;
        if (FAILED(en->GetDevice(eid.c_str(), dev.Put())) ||
            FAILED(dev->Activate(__uuidof(IDeviceTopology), CLSCTX_ALL, nullptr, (void**)topo.Put())) ||
            FAILED(topo->GetConnector(0, c0.Put())) || FAILED(c0->GetConnectedTo(to.Put())) ||
            FAILED(to->QueryInterface(__uuidof(IPart), (void**)part.Put())))
            continue;
        Com<IKsControlX> ks;
        if (FAILED(part->Activate(CLSCTX_ALL, __uuidof(IKsControlX), (void**)ks.Put())) || !ks) {
            Com<IDeviceTopology> ft;
            LPWSTR fid = nullptr;
            Com<IMMDevice> fd;
            if (SUCCEEDED(part->GetTopologyObjects(ft.Put())  /* mingw spelling */) && SUCCEEDED(ft->GetDeviceId(&fid)) && fid) {
                if (SUCCEEDED(en->GetDevice(fid, fd.Put())))
                    fd->Activate(__uuidof(IKsControlX), CLSCTX_ALL, nullptr, (void**)ks.Put());
                CoTaskMemFree(fid);
            }
        }
        if (!ks) continue;
        KsPropertyId p{kKsBtAudio, connect ? 0u : 1u, 1u /* KSPROPERTY_TYPE_GET */};
        ULONG ret = 0;
        if (SUCCEEDED(ks->KsProperty(&p, sizeof(p), nullptr, 0, &ret))) return true;
    }
    return false;
}

static int BtBattery(const std::wstring& container) {
    if (container.empty()) return -1;
    try {
        const wchar_t* key = L"{104EA319-6EE2-4701-BD47-8DDBF425BBE5} 2";
        auto props = winrt::single_threaded_vector<winrt::hstring>({winrt::hstring(key)});
        auto list = WDE::DeviceInformation::FindAllAsync(L"System.Devices.ContainerId:=\"" + container + L"\"", props,
                                                         WDE::DeviceInformationKind::Device)
                        .get();
        for (auto di : list) {
            if (auto v = di.Properties().TryLookup(key)) {
                auto r = v.try_as<winrt::Windows::Foundation::IReference<uint8_t>>();
                if (r && r.Value() <= 100) return r.Value();
            }
        }
    } catch (...) {
    }
    return -1;
}

// ---------- hardware ----------
struct PdhSet {
    PDH_HQUERY q = nullptr;
    PDH_HCOUNTER cpu = nullptr, perf = nullptr, gpu = nullptr, vramD = nullptr, vramS = nullptr, idle = nullptr,
                 rd = nullptr, wr = nullptr, rx = nullptr, tx = nullptr, procs = nullptr;
    double baseMhz = 0, vramTotal = 0, sharedTotal = 0;
    int cores = 0, threads = 0;
    std::wstring gpuName;
    bool primed = false;
};
static double PdhOne(PDH_HCOUNTER c) {
    PDH_FMT_COUNTERVALUE v{};
    DWORD t = 0;
    if (!c || PdhGetFormattedCounterValue(c, PDH_FMT_DOUBLE | PDH_FMT_NOCAP100, &t, &v) != ERROR_SUCCESS) return -1;
    if (v.CStatus != PDH_CSTATUS_VALID_DATA && v.CStatus != PDH_CSTATUS_NEW_DATA) return -1;
    return v.doubleValue;
}
// sum of all instances; for GPU engines: the busiest engine type (what Task Manager shows)
static double PdhArr(PDH_HCOUNTER c, bool byEngine) {
    if (!c) return -1;
    DWORD bytes = 0, n = 0;
    if (PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE | PDH_FMT_NOCAP100, &bytes, &n, nullptr) != PDH_MORE_DATA)
        return -1;
    std::vector<BYTE> buf(bytes);
    auto* items = (PDH_FMT_COUNTERVALUE_ITEM_W*)buf.data();
    if (PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE | PDH_FMT_NOCAP100, &bytes, &n, items) != ERROR_SUCCESS)
        return -1;
    double sum = 0;
    std::map<std::wstring, double> eng;
    for (DWORD i = 0; i < n; i++) {
        if (items[i].FmtValue.CStatus != PDH_CSTATUS_VALID_DATA) continue;
        double v = items[i].FmtValue.doubleValue;
        if (!byEngine) {
            sum += v;
            continue;
        }
        std::wstring nm = items[i].szName ? items[i].szName : L"";
        size_t p = nm.find(L"engtype_");
        std::wstring luid = nm.find(L"luid_") != std::wstring::npos ? nm.substr(nm.find(L"luid_"), 24) : L"";
        eng[luid + (p == std::wstring::npos ? L"?" : nm.substr(p))] += v;
    }
    if (byEngine)
        for (auto& e : eng) sum = std::max(sum, e.second);
    return sum;
}
static std::wstring ShortGpuName(std::wstring n) {
    for (const wchar_t* k : {L"(TM)", L"(R)", L"(tm)", L"(r)", L"NVIDIA ", L"GeForce ", L"AMD ", L"Intel ", L" Graphics",
                             L" Series", L"Microsoft "}) {
        size_t p;
        while ((p = n.find(k)) != std::wstring::npos) n.erase(p, wcslen(k));
    }
    while (!n.empty() && n.back() == L' ') n.pop_back();
    while (!n.empty() && n.front() == L' ') n.erase(0, 1);
    return n.empty() ? L"GPU" : n;
}
static double DriverVram(const wchar_t* name) {
    static const wchar_t kClassKey[] = L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}";
    for (int i = 0; i < 16; i++) {
        wchar_t key[160], desc[256]{};
        swprintf_s(key, L"%s\\%04d", kClassKey, i);
        DWORD n = sizeof(desc);
        if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"DriverDesc", RRF_RT_REG_SZ, nullptr, desc, &n) || wcscmp(desc, name)) continue;
        ULONGLONG v = 0;
        n = sizeof(v);
        if (!RegGetValueW(HKEY_LOCAL_MACHINE, key, L"HardwareInformation.qwMemorySize", RRF_RT_ANY, nullptr, &v, &n)) return (double)v;
    }
    return 0;
}
static void HwInit(PdhSet& p) {
    if (PdhOpenQueryW(nullptr, 0, &p.q) != ERROR_SUCCESS) {
        p.q = nullptr;
        return;
    }
    auto add = [&](PCWSTR path, PDH_HCOUNTER& c) {
        if (PdhAddEnglishCounterW(p.q, path, 0, &c) != ERROR_SUCCESS) c = nullptr;
    };
    add(L"\\Processor Information(_Total)\\% Processor Utility", p.cpu);
    if (!p.cpu) add(L"\\Processor(_Total)\\% Processor Time", p.cpu);
    add(L"\\Processor Information(_Total)\\% Processor Performance", p.perf);
    add(L"\\GPU Engine(*)\\Utilization Percentage", p.gpu);
    add(L"\\GPU Adapter Memory(*)\\Dedicated Usage", p.vramD);
    add(L"\\GPU Adapter Memory(*)\\Shared Usage", p.vramS);
    add(L"\\PhysicalDisk(_Total)\\% Idle Time", p.idle);
    add(L"\\PhysicalDisk(_Total)\\Disk Read Bytes/sec", p.rd);
    add(L"\\PhysicalDisk(_Total)\\Disk Write Bytes/sec", p.wr);
    add(L"\\Network Interface(*)\\Bytes Received/sec", p.rx);
    add(L"\\Network Interface(*)\\Bytes Sent/sec", p.tx);
    add(L"\\System\\Processes", p.procs);
    DWORD mhz = 0, cb = sizeof(mhz);
    RegGetValueW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", L"~MHz", RRF_RT_REG_DWORD,
                 nullptr, &mhz, &cb);
    p.baseMhz = mhz;
    DWORD len = 0;
    GetLogicalProcessorInformationEx(RelationProcessorCore, nullptr, &len);
    std::vector<BYTE> buf(len);
    if (len && GetLogicalProcessorInformationEx(RelationProcessorCore, (PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX)buf.data(), &len)) {
        for (DWORD off = 0; off < len;) {
            auto* e = (PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX)(buf.data() + off);
            p.cores++;
            for (WORD gi = 0; gi < e->Processor.GroupCount; gi++) {
                KAFFINITY m = e->Processor.GroupMask[gi].Mask;
                while (m) {
                    p.threads += (int)(m & 1);
                    m >>= 1;
                }
            }
            off += e->Size;
        }
    }
    Com<IDXGIFactory1> f;
    if (SUCCEEDED(CreateDXGIFactory1(IID_PPV_ARGS(f.Put())))) {
        Com<IDXGIAdapter1> a;
        for (UINT i = 0; f->EnumAdapters1(i, a.Put()) != DXGI_ERROR_NOT_FOUND; i++) {
            DXGI_ADAPTER_DESC1 d{};
            a->GetDesc1(&d);
            if ((d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) || d.VendorId == 0x1414) continue;
            // SIZE_T is 32-bit here, so 4 GB and more come from the driver's registry key
            double ded = std::max((double)d.DedicatedVideoMemory, DriverVram(d.Description));
            if (p.gpuName.empty() || ded > p.vramTotal) {
                p.gpuName = ShortGpuName(d.Description);
                p.vramTotal = ded;
                p.sharedTotal = (double)d.SharedSystemMemory;
            }
        }
    }
}
static void HwSample(PdhSet& p, HwSnap& h) {
    if (p.q) PdhCollectQueryData(p.q);
    h.cores = p.cores;
    h.threads = p.threads;
    h.gpuName = p.gpuName;
    if (p.q && p.primed) {
        double c = PdhOne(p.cpu);
        if (c >= 0) h.cpu = (float)std::clamp(c, 0.0, 100.0);
        double pf = PdhOne(p.perf);
        h.ghz = pf > 0 && p.baseMhz > 0 ? (float)(p.baseMhz * pf / 100.0 / 1000.0) : (float)(p.baseMhz / 1000.0);
        double gpu = PdhArr(p.gpu, true);
        if (gpu >= 0) h.gpu = (float)std::clamp(gpu, 0.0, 100.0);
        // integrated GPUs have (almost) no dedicated memory: show the shared memory they use
        bool igpu = p.vramTotal < 1.5e9;
        double vu = PdhArr(igpu ? p.vramS : p.vramD, false);
        if (vu >= 0) h.vramUsed = vu;
        h.vramTotal = igpu ? p.sharedTotal : p.vramTotal;
        double idle = PdhOne(p.idle);
        if (idle >= 0) h.diskAct = (float)std::clamp(100.0 - idle, 0.0, 100.0);
        h.rd = std::max(0.0, PdhOne(p.rd));
        h.wr = std::max(0.0, PdhOne(p.wr));
        h.dn = std::max(0.0, PdhArr(p.rx, false));
        h.up = std::max(0.0, PdhArr(p.tx, false));
        double pr = PdhOne(p.procs);
        if (pr >= 0) h.procs = (int)pr;
        h.valid = true;
    }
    p.primed = true;
    MEMORYSTATUSEX ms{sizeof(ms)};
    if (GlobalMemoryStatusEx(&ms)) {
        h.ramTotal = (double)ms.ullTotalPhys;
        h.ramUsed = (double)(ms.ullTotalPhys - ms.ullAvailPhys);
    }
    wchar_t win[MAX_PATH] = L"C:\\";
    GetSystemWindowsDirectoryW(win, MAX_PATH);
    std::wstring root = std::wstring(win).substr(0, 3);
    h.drive = root.substr(0, 2);
    ULARGE_INTEGER fr{}, tot{};
    if (GetDiskFreeSpaceExW(root.c_str(), nullptr, &tot, &fr)) {
        h.diskTotal = (double)tot.QuadPart;
        h.diskUsed = (double)(tot.QuadPart - fr.QuadPart);
    }
    SYSTEM_POWER_STATUS ps{};
    h.hasBat = false;
    if (GetSystemPowerStatus(&ps) && !(ps.BatteryFlag & 128) && ps.BatteryFlag != 255 && ps.BatteryLifePercent <= 100) {
        h.hasBat = true;
        h.bat = ps.BatteryLifePercent;
        h.ac = ps.ACLineStatus == 1;
        h.charging = (ps.BatteryFlag & 8) != 0;
        h.batSecs = ps.BatteryLifeTime == (DWORD)-1 ? -1 : (int)ps.BatteryLifeTime;
        h.fullSecs = -1;
        SYSTEM_BATTERY_STATE sb{};
        if (h.charging && CallNtPowerInformation(SystemBatteryState, nullptr, 0, &sb, sizeof(sb)) == 0 && sb.Rate > 0 &&
            sb.MaxCapacity > sb.RemainingCapacity)
            h.fullSecs = (int)((double)(sb.MaxCapacity - sb.RemainingCapacity) * 3600.0 / sb.Rate);
    }
    h.uptime = GetTickCount64() / 1000.0;
}

static void SysAlertPush(int kind, std::wstring t1, std::wstring t2, std::wstring tm, float val = 0, int dev = 0) {
    std::lock_guard<std::mutex> l(g_sysM);
    g_sysAlerts.push_back({kind, std::move(t1), std::move(t2), std::move(tm), val, dev});
}

static DWORD WINAPI SysThreadProc(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    {
        // borderless screen capture (no yellow frame around the screen) for the glass materials
        try {
            using Status = winrt::Windows::Security::Authorization::AppCapabilityAccess::AppCapabilityAccessStatus;
            auto st = WGC::GraphicsCaptureAccess::RequestAccessAsync(WGC::GraphicsCaptureAccessKind::Borderless).get();
            g_capDenied = st != Status::Allowed;
        } catch (...) {
            g_capDenied = true;
        }
        g_capAccess = true;
        if (HWND h = g_hwnd) PostMessageW(h, WM_APP_SYS, 0, 0);

        SysSnap s;
        WRA::Radio radioBt{nullptr};
        winrt::event_token tokB{};
        try {
            WRA::Radio::RequestAccessAsync().get();
            for (auto r : WRA::Radio::GetRadiosAsync().get()) {
                if (r.Kind() == WRA::RadioKind::Bluetooth && !radioBt) radioBt = r;
            }
            auto wake = [](WRA::Radio const&, winrt::Windows::Foundation::IInspectable const&) {
                if (g_sysWake) SetEvent(g_sysWake);
            };
            if (radioBt) tokB = radioBt.StateChanged(wake);
        } catch (...) {
        }
        WDE::DeviceWatcher watcher{nullptr};
        try {
            namespace WB = winrt::Windows::Devices::Bluetooth;
            std::wstring sel = L"(" + std::wstring(WB::BluetoothDevice::GetDeviceSelectorFromPairingState(true).c_str()) +
                               L") OR (" +
                               std::wstring(WB::BluetoothLEDevice::GetDeviceSelectorFromPairingState(true).c_str()) + L")";
            auto props = winrt::single_threaded_vector<winrt::hstring>(
                {L"System.Devices.Aep.IsConnected", L"System.Devices.Aep.ContainerId"});
            watcher = WDE::DeviceInformation::CreateWatcher(sel, props, WDE::DeviceInformationKind::AssociationEndpoint);
            watcher.Added([](WDE::DeviceWatcher const&, WDE::DeviceInformation const& di) {
                BtAep a;
                a.name = di.Name().c_str();
                ReadAepProps(di, a);
                std::lock_guard<std::mutex> l(g_sysM);
                g_btAep[di.Id().c_str()] = a;
                if (g_btEnumDone && a.conn) g_btChanges.push_back({a.container, true});
                if (g_sysWake) SetEvent(g_sysWake);
            });
            watcher.Updated([](WDE::DeviceWatcher const&, WDE::DeviceInformationUpdate const& u) {
                std::lock_guard<std::mutex> l(g_sysM);
                auto it = g_btAep.find(u.Id().c_str());
                if (it == g_btAep.end()) return;
                if (auto v = u.Properties().TryLookup(L"System.Devices.Aep.IsConnected")) {
                    bool c = winrt::unbox_value_or<bool>(v, it->second.conn);
                    if (c != it->second.conn) {
                        it->second.conn = c;
                        if (g_btEnumDone) g_btChanges.push_back({it->second.container, c});
                    }
                }
                if (g_sysWake) SetEvent(g_sysWake);
            });
            watcher.Removed([](WDE::DeviceWatcher const&, WDE::DeviceInformationUpdate const& u) {
                std::lock_guard<std::mutex> l(g_sysM);
                g_btAep.erase(u.Id().c_str());
                if (g_sysWake) SetEvent(g_sysWake);
            });
            watcher.EnumerationCompleted([](WDE::DeviceWatcher const&, winrt::Windows::Foundation::IInspectable const&) {
                std::lock_guard<std::mutex> l(g_sysM);
                g_btEnumDone = true;
                if (g_sysWake) SetEvent(g_sysWake);
            });
            watcher.Start();
        } catch (...) {
            watcher = nullptr;
        }

        PdhSet pdh;
        HwInit(pdh);
        std::map<std::wstring, std::vector<std::wstring>> audio = AudioContainers();
        std::map<std::wstring, int> bat;  // container -> battery %
        double lastHw = -100, lastAudio = Now(), lastBat = -100;
        std::wstring busyDev;
        bool busyDevConnect = false;
        double busyDevUntil = 0;

        while (!g_stop) {
            double now = Now();
            int want = g_sysWant;
            std::vector<SysCmd> cmds;
            std::vector<std::pair<std::wstring, bool>> btCh;
            {
                std::lock_guard<std::mutex> l(g_sysM);
                cmds.swap(g_sysCmds);
                btCh.swap(g_btChanges);
            }
            for (auto& c : cmds) {
                try {
                    if (c.op == SC_BT_RADIO) {
                        if (radioBt) radioBt.SetStateAsync(c.a == L"1" ? WRA::RadioState::On : WRA::RadioState::Off).get();
                    } else if (c.op == SC_BT_TOGGLE) {
                        audio = AudioContainers();
                        lastAudio = now;
                        auto it = audio.find(c.a);
                        bool connect = c.b == L"1";
                        if (it != audio.end() && KsBtToggle(it->second, connect)) {
                            busyDev = c.a;
                            busyDevConnect = connect;
                            busyDevUntil = now + 15;
                        } else {
                            if (HWND h = g_hwnd) PostMessageW(h, WM_APP_BTSETTINGS, 0, 0);
                        }
                    }
                } catch (...) {
                }
            }
            bool btPage = (want & 1) != 0;
            // radios
            try {
                s.btHw = (bool)radioBt;
                s.btOn = radioBt ? radioBt.State() == WRA::RadioState::On : false;
            } catch (...) {
            }
            // Bluetooth
            if (now - lastAudio > 30) {
                audio = AudioContainers();
                lastAudio = now;
            }
            for (auto& ch : btCh) {
                std::wstring name;
                int kind = DK_BT;
                {
                    std::lock_guard<std::mutex> l(g_sysM);
                    for (auto& [id, a] : g_btAep)
                        if (a.container == ch.first && (name.empty() || name.size() < a.name.size())) name = a.name;
                }
                if (name.empty()) continue;
                bool isAudio = audio.count(ch.first) > 0;
                kind = GuessKind(name, isAudio);
                if (busyDev == ch.first) busyDev.clear();
                if (ch.second) {
                    Sleep(400);  // the battery level shows up a moment after the link
                    int b = BtBattery(ch.first);
                    if (b >= 0) bat[ch.first] = b;
                    SysAlertPush(AK_BT_ON, name, Tr(L"Tersambung", L"Connected"), b >= 0 ? std::to_wstring(b) + L"%" : L"", (float)b, kind);
                } else {
                    SysAlertPush(AK_BT_OFF, name, Tr(L"Terputus", L"Disconnected"), L"", 0, kind);
                }
            }
            if (!busyDev.empty() && now > busyDevUntil) {
                std::wstring name;
                {
                    std::lock_guard<std::mutex> l(g_sysM);
                    for (auto& [id, a] : g_btAep)
                        if (a.container == busyDev) name = a.name;
                }
                SysAlertPush(AK_BT_FAIL, name, busyDevConnect ? Tr(L"Gagal menyambung", L"Could not connect") : Tr(L"Gagal memutuskan", L"Could not disconnect"), L"");
                busyDev.clear();
            }
            {
                std::vector<BtDev> devs;
                std::lock_guard<std::mutex> l(g_sysM);
                s.btReady = g_btEnumDone;
                for (auto& [id, a] : g_btAep) {
                    std::wstring key = a.container.empty() ? id : a.container;
                    auto it = std::find_if(devs.begin(), devs.end(), [&](const BtDev& d) { return d.container == key; });
                    if (it == devs.end()) {
                        devs.push_back({});
                        it = devs.end() - 1;
                        it->container = key;
                    }
                    it->ids.push_back(id);
                    if (it->name.empty() || (a.conn && !it->conn)) it->name = a.name;
                    it->conn = it->conn || a.conn;
                }
                for (auto& d : devs) {
                    d.audio = audio.count(d.container) > 0;
                    d.kind = GuessKind(d.name, d.audio);
                    auto b = bat.find(d.container);
                    d.bat = d.conn && b != bat.end() ? b->second : -1;
                }
                std::stable_sort(devs.begin(), devs.end(), [](const BtDev& a, const BtDev& b) {
                    if (a.conn != b.conn) return a.conn;
                    return a.name < b.name;
                });
                s.devs = std::move(devs);
            }
            s.busyDev = busyDev;
            if (btPage && now - lastBat > 60) {
                lastBat = now;
                for (auto& d : s.devs)
                    if (d.conn) {
                        int b = BtBattery(d.container);
                        if (b >= 0) bat[d.container] = b, d.bat = b;
                    }
            }
            // hardware: every second while the page is open, every 5 s otherwise (sparkline history)
            bool hwPage = (want & 2) != 0;
            if (now - lastHw >= (hwPage ? 0.95 : 5.0)) {
                lastHw = now;
                HwSample(pdh, s.hw);
                s.hwGen++;
            }
            {
                std::lock_guard<std::mutex> l(g_sysM);
                g_sysShared = s;
            }
            if (HWND h = g_hwnd) PostMessageW(h, WM_APP_SYS, 0, 0);
            double wait = hwPage ? std::max(0.05, lastHw + 1.0 - Now()) : btPage ? 1.0 : 2.5;
            if (!busyDev.empty()) wait = std::min(wait, 0.5);
            WaitForSingleObject(g_sysWake, (DWORD)(wait * 1000));
        }
        try {
            if (watcher) watcher.Stop();
        } catch (...) {
        }
        watcher = nullptr;
        try {
            if (radioBt) radioBt.StateChanged(tokB);
        } catch (...) {
        }
        radioBt = nullptr;
        if (pdh.q) PdhCloseQuery(pdh.q);
        std::lock_guard<std::mutex> l(g_sysM);
        g_btAep.clear();
        g_btEnumDone = false;
    }
    winrt::uninit_apartment();
    return 0;
}

// ===========================================================================
// Graphics
// ===========================================================================

static const float WIN_W = 760.f, WIN_H = 344.f, CX = 380.f, GAP = 10.f;

struct Gfx {
    Com<ID2D1Factory1> d2f;
    Com<IDWriteFactory> dw;
    Com<IWICImagingFactory> wic;
    Com<ID3D11Device> d3d;
    Com<IDXGIDevice> dxgi;
    Com<ID2D1Device> dev;
    Com<ID2D1DeviceContext> dc;
    Com<IDXGISwapChain1> sc;
    HANDLE waitable = nullptr;
    Com<IDCompositionDevice> dcomp;
    Com<IDCompositionTarget> target;
    Com<IDCompositionVisual> visual;
    Com<ID2D1Bitmap1> backbuf;
    Com<ID2D1SolidColorBrush> br;
    Com<ID2D1StrokeStyle> round;
    Com<ID2D1Effect> blurFx[P_COUNT], shadowFx;
    Com<IDWriteTypography> tnum;
    int pw = 0, ph = 0;
    float s = 1.f;  // physical px per design px
    std::wstring family = L"Segoe UI";
};
static Gfx g;

// also decides which font draws Chinese, Japanese and Korean titles
static PCWSTR UserLocale() {
    static wchar_t name[LOCALE_NAME_MAX_LENGTH];
    if (!name[0] && !GetUserDefaultLocaleName(name, ARRAYSIZE(name))) wcscpy_s(name, L"en-US");
    return name;
}
static std::map<int, Com<IDWriteTextFormat>> g_fmt;
static IDWriteTextFormat* Fmt(float size, int weight) {
    int key = (int)lround(size * 10) * 1000 + weight;
    auto it = g_fmt.find(key);
    if (it != g_fmt.end()) return it->second.Get();
    Com<IDWriteTextFormat> f;
    g.dw->CreateTextFormat(g.family.c_str(), nullptr, (DWRITE_FONT_WEIGHT)weight, DWRITE_FONT_STYLE_NORMAL,
                           DWRITE_FONT_STRETCH_NORMAL, size, UserLocale(), f.Put());
    if (!f) return nullptr;
    f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    Com<IDWriteInlineObject> sign;
    g.dw->CreateEllipsisTrimmingSign(f.Get(), sign.Put());
    DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    f->SetTrimming(&tr, sign.Get());
    IDWriteTextFormat* raw = f.Get();
    g_fmt[key] = std::move(f);
    return raw;
}

static Com<IDWriteTextLayout> Layout(const std::wstring& s, float w, float h, float size, int weight,
                                     int align, bool tab, bool wrap = false) {
    Com<IDWriteTextLayout> l;
    IDWriteTextFormat* f = Fmt(size, weight);
    if (!f) return l;
    g.dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, std::max(1.f, w), std::max(1.f, h), l.Put());
    if (!l) return l;
    l->SetTextAlignment(align == 1 ? DWRITE_TEXT_ALIGNMENT_CENTER
                        : align == 2 ? DWRITE_TEXT_ALIGNMENT_TRAILING
                                     : DWRITE_TEXT_ALIGNMENT_LEADING);
    l->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    if (wrap) l->SetWordWrapping(DWRITE_WORD_WRAPPING_EMERGENCY_BREAK);
    if (tab && g.tnum) l->SetTypography(g.tnum.Get(), {0, (UINT32)s.size()});
    return l;
}

// Draws text vertically centred in [x, y, x+w, y+h]. Returns the drawn width.
static float Text(const std::wstring& s, float x, float y, float w, float h, float size, int weight,
                  D2D1_COLOR_F c, int align = 0, bool tab = false) {
    if (s.empty() || c.a <= 0.001f) return 0;
    auto l = Layout(s, w, h, size, weight, align, tab);
    if (!l) return 0;
    g.br->SetColor(c);
    g.dc->DrawTextLayout({x, y}, l.Get(), g.br.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
    DWRITE_TEXT_METRICS m{};
    l->GetMetrics(&m);
    return m.width;
}
static float Measure(const std::wstring& s, float size, int weight, bool tab = false) {
    auto l = Layout(s, 4000, 100, size, weight, 0, tab);
    if (!l) return 0;
    DWRITE_TEXT_METRICS m{};
    l->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

static void FillRR(float x, float y, float w, float h, float r, D2D1_COLOR_F c) {
    if (c.a <= 0.001f) return;
    g.br->SetColor(c);
    g.dc->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), r, r), g.br.Get());
}
static void FillCircle(float cx, float cy, float r, D2D1_COLOR_F c) {
    if (c.a <= 0.001f) return;
    g.br->SetColor(c);
    g.dc->FillEllipse(D2D1::Ellipse({cx, cy}, r, r), g.br.Get());
}

// ---------- tiny SVG path parser -> D2D geometry (icons are 24x24 paths) ----------

static Com<ID2D1PathGeometry> ParsePath(const char* d) {
    Com<ID2D1PathGeometry> geo;
    g.d2f->CreatePathGeometry(geo.Put());
    Com<ID2D1GeometrySink> sk;
    geo->Open(sk.Put());
    const char* p = d;
    char cmd = 0;
    float cx = 0, cy = 0, sx = 0, sy = 0;
    bool open = false;
    auto skip = [&] {
        while (*p == ' ' || *p == ',' || *p == '\n') p++;
    };
    auto num = [&](float& v) -> bool {
        skip();
        char* e = nullptr;
        v = strtof(p, &e);
        if (e == p) return false;
        p = e;
        return true;
    };
    auto flag = [&](bool& v) -> bool {
        skip();
        if (*p != '0' && *p != '1') return false;
        v = *p == '1';
        p++;
        return true;
    };
    auto begin = [&](float x, float y) {
        if (open) sk->EndFigure(D2D1_FIGURE_END_OPEN);
        sk->BeginFigure({x, y}, D2D1_FIGURE_BEGIN_FILLED);
        open = true;
        sx = x, sy = y;
    };
    while (true) {
        skip();
        if (!*p) break;
        if (isalpha((unsigned char)*p)) cmd = *p++;
        bool rel = islower((unsigned char)cmd);
        char C = (char)toupper((unsigned char)cmd);
        float a, b, c2, d2, e, f;
        if (C == 'Z') {
            if (open) sk->EndFigure(D2D1_FIGURE_END_CLOSED);
            open = false;
            cx = sx, cy = sy;
            cmd = 0;
            continue;
        }
        if (C == 'M') {
            if (!num(a) || !num(b)) break;
            if (rel) a += cx, b += cy;
            cx = a, cy = b;
            begin(cx, cy);
            cmd = rel ? 'l' : 'L';
        } else if (C == 'L') {
            if (!num(a) || !num(b)) break;
            if (rel) a += cx, b += cy;
            if (!open) begin(cx, cy);
            cx = a, cy = b;
            sk->AddLine({cx, cy});
        } else if (C == 'H') {
            if (!num(a)) break;
            cx = rel ? cx + a : a;
            sk->AddLine({cx, cy});
        } else if (C == 'V') {
            if (!num(a)) break;
            cy = rel ? cy + a : a;
            sk->AddLine({cx, cy});
        } else if (C == 'C') {
            if (!num(a) || !num(b) || !num(c2) || !num(d2) || !num(e) || !num(f)) break;
            if (rel) a += cx, b += cy, c2 += cx, d2 += cy, e += cx, f += cy;
            sk->AddBezier({{a, b}, {c2, d2}, {e, f}});
            cx = e, cy = f;
        } else if (C == 'A') {
            float rx, ry, rot;
            bool large, sweep;
            if (!num(rx) || !num(ry) || !num(rot) || !flag(large) || !flag(sweep) || !num(e) || !num(f)) break;
            if (rel) e += cx, f += cy;
            if (fabsf(e - cx) > 1e-4f || fabsf(f - cy) > 1e-4f)
                sk->AddArc({{e, f}, {rx, ry}, rot,
                            sweep ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                            large ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL});
            cx = e, cy = f;
        } else {
            break;
        }
    }
    if (open) sk->EndFigure(D2D1_FIGURE_END_OPEN);
    sk->Close();
    return geo;
}

enum Ico {
    I_MUSIC, I_SHELF, I_MOON, I_TASKS, I_PLAY, I_PAUSE, I_PREV, I_NEXT, I_RESET, I_SKIP, I_CHECK,
    I_TEXT, I_LINK, I_PIN, I_X, I_TIMER, I_SLIDERS, I_TRASH,
    I_BUDS, I_HEAD, I_MOUSE, I_PHONE, I_KEY, I_BT, I_CHIP,
    I_SPEAKER, I_BOLT, I_COUNT
};
static const char* kIcoPath[I_COUNT] = {
    "M9 18V5.5l11-2V16M4 18a2.5 2.5 0 1 0 5 0a2.5 2.5 0 1 0-5 0M15 16a2.5 2.5 0 1 0 5 0a2.5 2.5 0 1 0-5 0",
    "M4 13.5h4.5l1.5 2.5h4l1.5-2.5H20M6 5h12l2.2 8.5V19H3.8v-5.5z",
    "M20 14.5A8 8 0 1 1 9.5 4a6.5 6.5 0 0 0 10.5 10.5z",
    "M8.5 11.5l3 3 8-8M20 12.5V19a1 1 0 0 1-1 1H5a1 1 0 0 1-1-1V5a1 1 0 0 1 1-1h10",
    "M8 5.2v13.6L19 12z",
    "M7 5h3.5v14H7zM13.5 5H17v14h-3.5z",
    "M6 5h2.2v14H6zM9.6 12L19 5.2v13.6z",
    "M15.8 5H18v14h-2.2zM14.4 12L5 18.8V5.2z",
    "M4 12a8 8 0 1 0 2.4-5.7M4 4v4.5h4.5",
    "M5 5.2L15 12L5 18.8zM16.5 5h2.2v14h-2.2z",
    "M5 12l5 5 9-10",
    "M5 7h14M5 12h14M5 17h9",
    "M10 14a4 4 0 0 0 5.7 0l3-3a4 4 0 0 0-5.7-5.7l-1 1M14 10a4 4 0 0 0-5.7 0l-3 3a4 4 0 0 0 5.7 5.7l1-1",
    "M12 21C12 21 5 14.8 5 9.5a7 7 0 0 1 14 0C19 14.8 12 21 12 21zM9.7 9.5a2.3 2.3 0 1 0 4.6 0a2.3 2.3 0 1 0-4.6 0",
    "M7 7l10 10M17 7L7 17",
    "M12 9v4l2.5 2.5M5 13a7 7 0 1 0 14 0a7 7 0 1 0-14 0M10 3h4",
    "M4 7h8.8M17.2 7H20M4 17h2.8M11.2 17H20M12.8 7a2.2 2.2 0 1 0 4.4 0a2.2 2.2 0 1 0-4.4 0M6.8 17a2.2 2.2 0 1 0 4.4 0a2.2 2.2 0 1 0-4.4 0",
    "M4 7h16M10 11v6M14 11v6M6 7l1 12a1 1 0 0 0 1 1h8a1 1 0 0 0 1-1l1-12M9 7V4h6v3",
    "M8 4.5a3 3 0 0 0-3 3V9a3 3 0 0 0 3 3h1V4.5zM9 12v7.5M16 4.5a3 3 0 0 1 3 3V9a3 3 0 0 1-3 3h-1V4.5zM15 12v7.5",
    "M4 15v-3a8 8 0 0 1 16 0v3M4 15h3v5H5a1 1 0 0 1-1-1zM20 15h-3v5h2a1 1 0 0 0 1-1z",
    "M12 3a5 5 0 0 0-5 5v8a5 5 0 0 0 10 0V8a5 5 0 0 0-5-5zM12 7v3",
    "M8 3h8a1 1 0 0 1 1 1v16a1 1 0 0 1-1 1H8a1 1 0 0 1-1-1V4a1 1 0 0 1 1-1zM11 18h2",
    "M3 7h18v10H3zM7 11h.01M11 11h.01M15 11h.01M8 14h8",
    "M7 7l10 10-5 4V3l5 4L7 17",
    "M7 7h10v10H7zM10 3v4M14 3v4M10 17v4M14 17v4M3 10h4M3 14h4M17 10h4M17 14h4M10 10h4v4h-4z",
    "M7 3h10a1 1 0 0 1 1 1v16a1 1 0 0 1-1 1H7a1 1 0 0 1-1-1V4a1 1 0 0 1 1-1zM9 15a3 3 0 1 0 6 0a3 3 0 1 0-6 0M11.4 7.5a.6.6 0 1 0 1.2 0a.6.6 0 1 0-1.2 0",
    "M13 3L6 13.5h5L10 21l7-10.5h-5z",
};
static int DevIcon(int kind) {
    switch (kind) {
        case DK_BUDS: return I_BUDS;
        case DK_HEAD: return I_HEAD;
        case DK_MOUSE: return I_MOUSE;
        case DK_KEY: return I_KEY;
        case DK_PHONE: return I_PHONE;
        case DK_SPEAKER: return I_SPEAKER;
    }
    return I_BT;
}
static Com<ID2D1PathGeometry> g_ico[I_COUNT];

// Icon centred at (cx, cy), `size` design px for the 24-unit box.
static void Icon(int id, float cx, float cy, float size, D2D1_COLOR_F c, bool fill = false,
                 float stroke = 2.f) {
    if (c.a <= 0.001f) return;
    if (!g_ico[id]) g_ico[id] = ParsePath(kIcoPath[id]);
    D2D1_MATRIX_3X2_F old;
    g.dc->GetTransform(&old);
    float k = size / 24.f;
    g.dc->SetTransform(D2D1::Matrix3x2F::Scale(k, k) *
                       D2D1::Matrix3x2F::Translation(cx - size / 2, cy - size / 2) * old);
    g.br->SetColor(c);
    if (fill) g.dc->FillGeometry(g_ico[id].Get(), g.br.Get());
    else g.dc->DrawGeometry(g_ico[id].Get(), g.br.Get(), stroke, g.round.Get());
    g.dc->SetTransform(old);
}

// ===========================================================================
// Wallpaper (for the glass materials)
// ===========================================================================

enum { kFill, kFit, kStretch, kTile, kCenter, kSpan };
struct WallInfo {
    std::wstring path;
    FILETIME stamp{};
    int mode = kFill;
    UINT iw = 0, ih = 0;
    uint32_t fill = 0xFF000000;
    bool valid = false;
};
static WallInfo g_wall;

static std::wstring RegStr(LPCWSTR key, LPCWSTR value) {
    wchar_t buf[2048];
    DWORD cb = sizeof(buf);
    if (RegGetValueW(HKEY_CURRENT_USER, key, value, RRF_RT_REG_SZ, nullptr, buf, &cb) == ERROR_SUCCESS)
        return buf;
    return L"";
}
static bool FileStamp(const std::wstring& path, FILETIME* ft) {
    WIN32_FILE_ATTRIBUTE_DATA fa;
    if (path.empty() || !GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa)) return false;
    *ft = fa.ftLastWriteTime;
    return true;
}
static bool OpenImage(const std::wstring& path, Com<IWICBitmapSource>& out, UINT& w, UINT& h) {
    Com<IWICBitmapDecoder> dec;
    if (!g.wic || FAILED(g.wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                                          WICDecodeMetadataCacheOnDemand, dec.Put())))
        return false;
    Com<IWICBitmapFrameDecode> frame;
    if (FAILED(dec->GetFrame(0, frame.Put()))) return false;
    Com<IWICFormatConverter> conv;
    if (FAILED(g.wic->CreateFormatConverter(conv.Put())) ||
        FAILED(conv->Initialize(frame.Get(), GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr,
                                0.0, WICBitmapPaletteTypeCustom)))
        return false;
    conv->GetSize(&w, &h);
    out.Reset();
    out.p = conv.p;
    conv.p = nullptr;
    return w > 0 && h > 0;
}
static void ResolveWallpaper() {
    WallInfo wi;
    COLORREF c = GetSysColor(COLOR_BACKGROUND);
    wi.fill = 0xFF000000u | (GetRValue(c) << 16) | (GetGValue(c) << 8) | GetBValue(c);
    const wchar_t* kDesk = L"Control Panel\\Desktop";
    int style = _wtoi(RegStr(kDesk, L"WallpaperStyle").c_str());
    int tile = _wtoi(RegStr(kDesk, L"TileWallpaper").c_str());
    wi.mode = style == 0 ? (tile ? kTile : kCenter) : style == 2 ? kStretch : style == 6 ? kFit
              : style == 22 ? kSpan : kFill;
    std::vector<std::wstring> cands{RegStr(kDesk, L"WallPaper")};
    wchar_t appdata[MAX_PATH];
    if (GetEnvironmentVariableW(L"APPDATA", appdata, MAX_PATH))
        cands.push_back(std::wstring(appdata) + L"\\Microsoft\\Windows\\Themes\\TranscodedWallpaper");
    for (auto& p : cands) {
        FILETIME ft{};
        if (!FileStamp(p, &ft)) continue;
        Com<IWICBitmapSource> src;
        UINT w = 0, h = 0;
        if (OpenImage(p, src, w, h)) {
            wi.path = p, wi.stamp = ft, wi.iw = w, wi.ih = h, wi.valid = true;
            break;
        }
    }
    g_wall = std::move(wi);
}
static bool WallpaperChangedOnDisk() {
    if (!g_wall.valid) return false;
    FILETIME ft{};
    if (!FileStamp(g_wall.path, &ft)) return true;
    return CompareFileTime(&ft, &g_wall.stamp) != 0;
}
struct DispRect {
    double x = 0, y = 0, w = 1, h = 1;
    bool tile = false;
};
static DispRect ComputeDispRect(const RECT& mon) {
    DispRect r;
    RECT cv = mon;
    if (g_wall.mode == kSpan) {
        cv.left = GetSystemMetrics(SM_XVIRTUALSCREEN);
        cv.top = GetSystemMetrics(SM_YVIRTUALSCREEN);
        cv.right = cv.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
        cv.bottom = cv.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    }
    double cw = cv.right - cv.left, ch = cv.bottom - cv.top;
    double iw = std::max(1u, g_wall.iw), ih = std::max(1u, g_wall.ih), s = 1;
    if (g_wall.mode == kStretch) return {(double)cv.left, (double)cv.top, cw, ch, false};
    if (g_wall.mode == kTile) return {(double)cv.left, (double)cv.top, iw, ih, true};
    if (g_wall.mode == kFit) s = std::min(cw / iw, ch / ih);
    else if (g_wall.mode != kCenter) s = std::max(cw / iw, ch / ih);
    r.w = iw * s, r.h = ih * s;
    r.x = cv.left + (cw - r.w) / 2, r.y = cv.top + (ch - r.h) / 2;
    return r;
}
static bool RenderImageRegion(const DispRect& dr, const RECT& region, std::vector<uint32_t>& out, int& ow,
                              int& oh) {
    ow = std::max(1L, region.right - region.left);
    oh = std::max(1L, region.bottom - region.top);
    out.assign((size_t)ow * oh, g_wall.fill);
    if (!g_wall.valid) return false;
    Com<IWICBitmapSource> src;
    UINT iw = 0, ih = 0;
    if (!OpenImage(g_wall.path, src, iw, ih)) return false;
    UINT sw = (UINT)std::max(1L, std::lround(dr.w)), sh = (UINT)std::max(1L, std::lround(dr.h));
    Com<IWICBitmapSource> img;
    if (sw != iw || sh != ih) {
        Com<IWICBitmapScaler> sc;
        if (FAILED(g.wic->CreateBitmapScaler(sc.Put())) ||
            FAILED(sc->Initialize(src.Get(), sw, sh,
                                  sw < iw ? WICBitmapInterpolationModeFant : WICBitmapInterpolationModeCubic)))
            return false;
        img.p = sc.p;
        sc.p = nullptr;
    } else {
        img = std::move(src);
    }
    int ox0 = (int)std::floor(region.left - dr.x + 0.5), oy0 = (int)std::floor(region.top - dr.y + 0.5);
    if (!dr.tile) {
        int x0 = std::max(0, ox0), y0 = std::max(0, oy0);
        int x1 = std::min((int)sw, ox0 + ow), y1 = std::min((int)sh, oy0 + oh);
        if (x1 <= x0 || y1 <= y0) return true;
        WICRect rc{x0, y0, x1 - x0, y1 - y0};
        size_t off = (size_t)(y0 - oy0) * ow + (x0 - ox0);
        return SUCCEEDED(img->CopyPixels(&rc, ow * 4, (UINT)((out.size() - off) * 4), (BYTE*)(out.data() + off)));
    }
    std::vector<uint32_t> tile((size_t)sw * sh);
    if (FAILED(img->CopyPixels(nullptr, sw * 4, (UINT)(tile.size() * 4), (BYTE*)tile.data()))) return false;
    for (int y = 0; y < oh; y++)
        for (int x = 0; x < ow; x++)
            out[(size_t)y * ow + x] = tile[(size_t)(((oy0 + y) % (int)sh + sh) % sh) * sw + ((ox0 + x) % (int)sw + sw) % sw];
    return true;
}

// ===========================================================================
// App state
// ===========================================================================

struct ClipItem {
    int type;  // 0 text, 1 link, 2 colour
    std::wstring v;
    double t;  // unix seconds
};
struct Task {
    std::wstring text;
    int hm = -1;  // minutes after midnight
    bool done = false;
};
struct Alert {
    int kind;  // 0 prayer, 1 pomodoro, 2 task, AK_* connections
    std::wstring t1, t2, tm;
    double dur;
    float val = 0;  // battery % / signal bars
    int dev = 0;    // device kind
};

struct App {
    HWND hwnd = nullptr;
    RECT mon{}, win{};
    bool visible = false, hiddenFull = false;
    // fullscreen / z-order: fullscreen = a fullscreen app is in front on our monitor,
    // tucked = the notch is retracted into the top edge (peek/hide modes)
    bool fullscreen = false, tucked = false, zCheck = true;
    HWND raisedOver = nullptr;
    int raiseCount = 0;
    double raiseT0 = 0, raiseBackoffUntil = 0, lastTick = 0;
    // springs
    Spring W{196, 230, 19, 0.05f}, H{32, 230, 19, 0.05f}, DET{0, 170, 15.5f};
    Spring OPEN{0, 200, 26}, LIVE{0, 220, 26}, ALERT{0, 200, 26}, WAVE{0, 60, 15.5f}, HELLO{0, 160, 24}, EYE{0, 220, 26}, ROBO{0, 200, 26};
    Spring PG[P_COUNT]{{0, 210, 25}, {0, 210, 25}, {0, 210, 25}, {0, 210, 25},
                       {0, 210, 25}, {0, 210, 25}, {0, 210, 25}};
    bool open = false;
    int page = P_MUSIC, prevPage = P_MUSIC;  // prevPage: where the gear returns to
    double openAt = 0, closeAt = 0;
    bool mouseIn = false, tracking = false;
    float mx = -100, my = -100;
    int wheelAcc = 0;
    bool dragHot = false;
    // interaction
    struct Zone {
        D2D1_RECT_F r;
        int id, arg;
    };
    std::vector<Zone> zones, zonesNext;
    std::map<int, float> hov;
    int downId = -1, downArg = 0;
    float downX = 0, downY = 0;
    bool pressing = false;
    // accent
    D2D1_COLOR_F acc = Rgba(0x7CC4FF), accT = Rgba(0x7CC4FF);
    // media
    MediaSnap media;
    Com<ID2D1Bitmap1> artBmp;
    int artGen = -1;
    float level = 0, eq[5]{};
    Com<IAudioMeterInformation> meter;
    double meterAt = -100;
    bool optimisticPlay = false;
    double optimisticUntil = 0;
    // shelf + clipboard
    std::vector<std::wstring> shelf;
    std::map<std::wstring, Com<ID2D1Bitmap1>> shelfIcons;
    double clearArm = 0, shelfClearAt = 0;  // "Hapus semua": armed until / fade-out ends at
    std::vector<ClipItem> clips;
    int clipFlash = -1;
    double clipFlashUntil = 0;
    bool selfCopy = false;
    // tasks
    std::vector<Task> tasks;
    int taskDay = 0, lastTaskMin = -1;
    bool editing = false;
    std::wstring input;
    double caretT = 0;
    // Bluetooth + hardware (from the system thread)
    SysSnap sys;
    int hwGen = -1;
    std::deque<float> hCpu, hGpu, hNet;
    float scroll = 0, scrollT = 0, contentH = 0, viewH = 0;  // Bluetooth list
    D2D1_RECT_F listR{};
    // boot greeting
    double helloT0 = -1, helloBootAt = 0;
    // robot eyes: gaze x/y, lid (1 open), bend (-1 asleep, 1 smile), big; value and target
    float ev[5]{0, 0, 1, 0, 0}, et[5]{0, 0, 1, 0, 0};
    int eyeMood = 0;
    double eyeMoodEnd = 0, blinkAt = 0, blinkEnd = 0, lookAt = 0, lookEnd = 0, eyePollAt = 0, eyeMoved = 0;
    bool blinkTwice = false, desktop = false;
    POINT eyeCur{};
    double waveT0 = -1, waveAt = 0, dragOpenAt = 0, tzAt = 0;
    double retryAt = 0;              // after a lost graphics device: no drawing before this
    double capNext = 0;              // systems without dirty regions: next time to look at the screen
    bool capWait = false;
    double clipArm = 0;              // clipboard "Clear all": armed until
    int waveEvery = -1;
    Com<ID2D1PathGeometry> helloGeo;
    D2D1_RECT_F helloBox{};
    float helloLen = 1;
    std::wstring helloSub;
    // screen capture
    bool capFrame = false;
    double alertT0 = 0;
    // pomodoro
    bool pFocus = true, pRun = false;
    int pSes = 1;
    double pTotal = 25 * 60, pLeft = 25 * 60, pEnd = 0;
    // prayer
    int pdLast = 0;
    double phLast = -1;
    // alerts
    std::deque<Alert> alerts;
    bool alertOn = false;
    double alertUntil = 0;
    Alert cur;
    // glass
    bool glassDirty = true;
    double wallCheckAt = 0;
    // timing
    double last = 0, T = 0, lastRender = 0, fullCheckAt = 0, topAt = 0;
    bool dirty = true;
    RECT rgn{};
};
static App A;

static const D2D1_COLOR_F& Acc() {
    return A.acc;
}

// ---------- persistence ----------
static void SaveTasks() {
    std::wstring s;
    for (auto& t : A.tasks) {
        std::wstring tx = t.text;
        std::replace(tx.begin(), tx.end(), L'\n', L' ');
        std::replace(tx.begin(), tx.end(), L'|', L'/');
        std::wstring one = std::wstring(t.done ? L"1" : L"0") + L"|" + std::to_wstring(t.hm) + L"|" + tx + L"\n";
        if (s.size() + one.size() > VALUE_MAX) break;
        s += one;
    }
    SaveValue(L"tasks", s);
    Wh_SetIntValue(UserKey(L"taskDay").c_str(), A.taskDay);
}
static int TodayKey() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    return st.wYear * 10000 + st.wMonth * 100 + st.wDay;
}
static void LoadTasks() {
    A.tasks.clear();
    for (auto& line : Split(LoadValue(L"tasks"), L'\n')) {
        auto f = Split(line, L'|');
        if (f.size() < 3) continue;
        Task t;
        t.done = f[0] == L"1";
        t.hm = _wtoi(f[1].c_str());
        t.text = line.substr(f[0].size() + f[1].size() + 2);
        A.tasks.push_back(t);
    }
    A.taskDay = Wh_GetIntValue(UserKey(L"taskDay").c_str(), 0);
}
static void NewDayTasks() {
    int k = TodayKey();
    if (A.taskDay == k) return;
    if (A.taskDay != 0)
        A.tasks.erase(std::remove_if(A.tasks.begin(), A.tasks.end(), [](const Task& t) { return t.done; }),
                      A.tasks.end());
    A.taskDay = k;
    SaveTasks();
}
static void SaveShelf() {
    std::wstring s;
    for (auto& p : A.shelf) {
        if (s.size() + p.size() + 1 > VALUE_MAX) break;
        s += p + L"\n";
    }
    SaveValue(L"shelf", s);
}
static void LoadShelf() {
    A.shelf.clear();
    for (auto& p : Split(LoadValue(L"shelf"), L'\n'))
        if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES) A.shelf.push_back(p);
}
static double UnixNow() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER u{{ft.dwLowDateTime, ft.dwHighDateTime}};
    return u.QuadPart / 1e7 - 11644473600.0;
}
static const size_t CLIP_MAX_LEN = 20000;
// The history lives in a file, encrypted for the user (DPAPI)
static std::wstring ClipFile() {
    return UserDir().empty() ? L"" : UserDir() + L"\\clips.dat";
}
static void ForgetClips() {
    if (std::wstring f = ClipFile(); !f.empty()) DeleteFileW(f.c_str());
}
static void SaveClips() {
    if (!g_set.clipRemember || A.clips.empty()) {
        ForgetClips();
        return;
    }
    std::wstring file = ClipFile(), s;
    if (file.empty()) return;
    for (auto& c : A.clips) s += std::to_wstring((long long)c.t) + L"\x1f" + c.v + L"\x1e";
    DATA_BLOB in{(DWORD)(s.size() * sizeof(wchar_t)), (BYTE*)s.data()}, out{};
    if (!CryptProtectData(&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return;
    // written next to the old file first, so that a crash can't leave half a file
    std::wstring tmp = file + L".new";
    HANDLE f = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f != INVALID_HANDLE_VALUE) {
        DWORD w = 0;
        bool ok = WriteFile(f, out.pbData, out.cbData, &w, nullptr) && w == out.cbData;
        CloseHandle(f);
        if (!ok || !MoveFileExW(tmp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING)) DeleteFileW(tmp.c_str());
    }
    LocalFree(out.pbData);
}
static std::wstring ReadClipFile() {
    std::wstring file = ClipFile(), s;
    if (file.empty()) return s;
    HANDLE f = CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return s;
    LARGE_INTEGER size{};
    GetFileSizeEx(f, &size);
    std::vector<BYTE> buf((size_t)std::clamp<LONGLONG>(size.QuadPart, 0, 16 << 20));
    DWORD n = 0;
    bool ok = !buf.empty() && ReadFile(f, buf.data(), (DWORD)buf.size(), &n, nullptr) && n == buf.size();
    CloseHandle(f);
    DATA_BLOB in{n, buf.data()}, out{};
    if (ok && CryptUnprotectData(&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) {
        s.assign((const wchar_t*)out.pbData, out.cbData / sizeof(wchar_t));
        SecureZeroMemory(out.pbData, out.cbData);
        LocalFree(out.pbData);
    }
    return s;
}
static int ClipType(const std::wstring& v) {
    if (v.rfind(L"http://", 0) == 0 || v.rfind(L"https://", 0) == 0 || v.rfind(L"www.", 0) == 0) return 1;
    if (v.size() == 7 && v[0] == L'#' && std::all_of(v.begin() + 1, v.end(), iswxdigit)) return 2;
    return 0;
}
static void LoadClips() {
    A.clips.clear();
    if (!g_set.clipRemember) return;
    for (auto& rec : Split(ReadClipFile(), L'\x1e')) {
        size_t p = rec.find(L'\x1f');
        if (p == std::wstring::npos) continue;
        std::wstring v = rec.substr(p + 1);
        A.clips.push_back({ClipType(v), v, _wtof(rec.substr(0, p).c_str())});
    }
}

// ---------- alerts ----------
static void PushAlert(int kind, std::wstring t1, std::wstring t2, std::wstring tm, double dur, float val = 0,
                      int dev = 0) {
    A.alerts.push_back({kind, std::move(t1), std::move(t2), std::move(tm), dur, val, dev});
    A.dirty = true;
}

// ---------- pomodoro ----------
static double PomoLeft() {
    return A.pRun ? std::max(0.0, A.pEnd - Now()) : A.pLeft;
}
static void PomoReset() {
    A.pTotal = 60.0 * (A.pFocus ? g_set.focus : (A.pSes % g_set.rounds == 0 ? g_set.longBreak : g_set.shortBreak));
    A.pLeft = A.pTotal;
    if (A.pRun) A.pEnd = Now() + A.pLeft;
}
static void PomoToggle() {
    if (A.pRun) {
        A.pLeft = PomoLeft();
        A.pRun = false;
    } else {
        A.pEnd = Now() + A.pLeft;
        A.pRun = true;
    }
}
static void PomoNext(bool finished) {
    bool wasFocus = A.pFocus;
    if (A.pFocus) A.pFocus = false;
    else {
        A.pFocus = true;
        A.pSes = A.pSes % g_set.rounds + 1;
    }
    bool run = finished ? g_set.autoNext : A.pRun;
    A.pRun = false;
    PomoReset();
    if (run) PomoToggle();
    if (finished) {
        int mins = (int)lround(A.pTotal / 60);
        if (wasFocus)
            PushAlert(1, Tr(L"Fokus selesai", L"Focus finished"), Tr(L"Waktunya istirahat ", L"Time for a break, ") + std::to_wstring(mins) + Tr(L" mnt", L" min"), L"", 6);
        else
            PushAlert(1, Tr(L"Istirahat selesai", L"Break finished"), Tr(L"Lanjut fokus sesi ", L"Back to focus, session ") + std::to_wstring(A.pSes), L"", 6);
        if (g_set.sound) MessageBeep(MB_ICONASTERISK);
    }
}

// ---------- shelf ----------
static void AddShelf(const std::wstring& p) {
    A.shelf.erase(std::remove(A.shelf.begin(), A.shelf.end(), p), A.shelf.end());
    A.shelf.insert(A.shelf.begin(), p);
    if (A.shelf.size() > 24) A.shelf.resize(24);
}

// Things dropped from a browser (images, virtual files, links) have no file on disk; the shelf
// keeps its own copy in the mod's storage. Only files in this folder are ever deleted.
static std::wstring ShelfDir() {
    if (UserDir().empty()) return L"";
    std::wstring dir = UserDir() + L"\\shelf";
    CreateDirectoryW(dir.c_str(), nullptr);  // inherits the permissions of the user's folder
    return dir;
}
static bool InDir(const std::wstring& path, const std::wstring& dir) {
    return !dir.empty() && path.size() > dir.size() + 1 && !_wcsnicmp(path.c_str(), dir.c_str(), dir.size()) &&
           path[dir.size()] == L'\\';
}
static bool OwnedByShelf(const std::wstring& path) {
    return InDir(path, ShelfDir());
}
// a removed item that is the shelf's own copy goes away with it
static void DropShelfFile(const std::wstring& path) {
    if (OwnedByShelf(path)) DeleteFileW(path.c_str());
}
// Files left behind in the shelf folder (dragged out, or pushed off the end of the list). They are
// kept for a week, because the app they were dropped on may only have stored the path.
static void CleanShelfDir() {
    std::wstring dir = ShelfDir();
    if (dir.empty()) return;
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    WIN32_FIND_DATAW fd;
    HANDLE f = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (f == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        std::wstring p = dir + L"\\" + fd.cFileName;
        ULONGLONG age = (((ULONGLONG)now.dwHighDateTime << 32) | now.dwLowDateTime) -
                        (((ULONGLONG)fd.ftCreationTime.dwHighDateTime << 32) | fd.ftCreationTime.dwLowDateTime);
        if ((LONGLONG)age < 7ll * 86400 * 10000000) continue;
        bool used = false;
        for (auto& s : A.shelf)
            if (!_wcsicmp(s.c_str(), p.c_str())) used = true;
        if (!used) DeleteFileW(p.c_str());
    } while (FindNextFileW(f, &fd));
    FindClose(f);
}
static std::wstring SafeFileName(std::wstring n) {
    for (auto& c : n)
        if (c < 32 || wcschr(L"\\/:*?\"<>|", c)) c = L'_';
    while (!n.empty() && (n.back() == L' ' || n.back() == L'.')) n.pop_back();
    while (!n.empty() && n.front() == L' ') n.erase(0, 1);
    if (n.empty()) n = L"image";
    if (n.size() > 120) {
        size_t dot = n.rfind(L'.');
        std::wstring ext = dot != std::wstring::npos && n.size() - dot <= 8 ? n.substr(dot) : L"";
        n = n.substr(0, 120 - ext.size()) + ext;
    }
    return n;
}
static std::wstring UniquePath(const std::wstring& dir, const std::wstring& name) {
    std::wstring p = dir + L"\\" + name;
    if (GetFileAttributesW(p.c_str()) == INVALID_FILE_ATTRIBUTES) return p;
    size_t dot = name.rfind(L'.');
    std::wstring base = dot == std::wstring::npos || dot == 0 ? name : name.substr(0, dot);
    std::wstring ext = dot == std::wstring::npos || dot == 0 ? L"" : name.substr(dot);
    for (int i = 2; i < 10000; i++) {
        p = dir + L"\\" + base + L" (" + std::to_wstring(i) + L")" + ext;
        if (GetFileAttributesW(p.c_str()) == INVALID_FILE_ATTRIBUTES) return p;
    }
    return p;
}
// image type from the first bytes, for downloads whose name carries no usable extension
static const wchar_t* SniffImageExt(const std::wstring& path) {
    BYTE b[32]{};
    DWORD n = 0;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return nullptr;
    ReadFile(f, b, sizeof(b), &n, nullptr);
    CloseHandle(f);
    if (n >= 8 && !memcmp(b, "\x89PNG", 4)) return L".png";
    if (n >= 3 && b[0] == 0xFF && b[1] == 0xD8 && b[2] == 0xFF) return L".jpg";
    if (n >= 6 && !memcmp(b, "GIF8", 4)) return L".gif";
    if (n >= 12 && !memcmp(b, "RIFF", 4) && !memcmp(b + 8, "WEBP", 4)) return L".webp";
    if (n >= 12 && !memcmp(b + 4, "ftypavif", 8)) return L".avif";
    if (n >= 2 && b[0] == 'B' && b[1] == 'M') return L".bmp";
    if (n >= 4 && !memcmp(b, "\0\0\1\0", 4)) return L".ico";
    if (n >= 4 && (!memcmp(b, "<svg", 4) || !memcmp(b, "<?xm", 4))) return L".svg";
    return nullptr;
}
static std::wstring FixImageExt(const std::wstring& path) {
    size_t slash = path.rfind(L'\\'), dot = path.rfind(L'.');
    std::wstring ext = dot != std::wstring::npos && dot > slash ? path.substr(dot) : L"";
    for (auto& c : ext) c = towlower(c);
    static const wchar_t* known[] = {L".png", L".jpg", L".jpeg", L".gif", L".webp", L".avif", L".bmp", L".ico", L".svg"};
    for (auto* k : known)
        if (ext == k) return path;
    const wchar_t* sniff = SniffImageExt(path);
    if (!sniff) return path;
    std::wstring dir = path.substr(0, slash), name = path.substr(slash + 1);
    if (!ext.empty() && ext.size() <= 6) name = name.substr(0, name.size() - ext.size());  // ".php", ".aspx", ...
    std::wstring np = UniquePath(dir, name + sniff);
    return MoveFileW(path.c_str(), np.c_str()) ? np : path;
}
// a link to a page is saved as that page's HTML, often under a name without an extension
static std::wstring FixPageExt(const std::wstring& path) {
    std::wstring ext = PathFindExtensionW(path.c_str());
    if (!_wcsicmp(ext.c_str(), L".html") || !_wcsicmp(ext.c_str(), L".htm")) return path;
    char b[512]{};
    DWORD n = 0;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return path;
    ReadFile(f, b, sizeof(b) - 1, &n, nullptr);
    CloseHandle(f);
    for (char& c : b) c = (char)tolower((unsigned char)c);
    if (!strstr(b, "<!doctype html") && !strstr(b, "<html")) return path;
    size_t slash = path.rfind(L'\\');
    std::wstring np = UniquePath(path.substr(0, slash), path.substr(slash + 1) + L".html");
    return MoveFileW(path.c_str(), np.c_str()) ? np : path;
}
static bool WriteBytes(const std::wstring& path, const void* data, size_t n) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD w = 0;
    bool ok = WriteFile(f, data, (DWORD)n, &w, nullptr) && w == n;
    CloseHandle(f);
    if (!ok) DeleteFileW(path.c_str());
    return ok;
}
static bool WriteStream(const std::wstring& path, IStream* st) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER zero{};
    st->Seek(zero, STREAM_SEEK_SET, nullptr);  // some sources hand out a stream that is not at the start
    std::vector<BYTE> buf(1 << 16);
    bool ok = true;
    size_t total = 0;
    while (true) {
        ULONG got = 0;
        HRESULT hr = st->Read(buf.data(), (ULONG)buf.size(), &got);
        if (FAILED(hr)) {
            ok = false;
            break;
        }
        if (got == 0) break;
        DWORD w = 0;
        if (!WriteFile(f, buf.data(), got, &w, nullptr) || w != got) {
            ok = false;
            break;
        }
        total += got;
        if (hr == S_FALSE) break;
    }
    CloseHandle(f);
    if (!ok || total == 0) {
        DeleteFileW(path.c_str());
        return false;
    }
    return true;
}
static int Base64Val(wchar_t c) {
    if (c >= L'A' && c <= L'Z') return c - L'A';
    if (c >= L'a' && c <= L'z') return c - L'a' + 26;
    if (c >= L'0' && c <= L'9') return c - L'0' + 52;
    if (c == L'+' || c == L'-') return 62;
    if (c == L'/' || c == L'_') return 63;
    return -1;
}
// data:image/png;base64,....  (Google Images and many pages inline their thumbnails like this)
static std::wstring SaveDataUrl(const std::wstring& url) {
    size_t comma = url.find(L',');
    if (url.rfind(L"data:", 0) != 0 || comma == std::wstring::npos) return L"";
    std::wstring head = url.substr(5, comma - 5);
    if (head.find(L";base64") == std::wstring::npos) return L"";
    std::string bytes;
    int acc = 0, bits = 0;
    for (size_t i = comma + 1; i < url.size(); i++) {
        int v = Base64Val(url[i]);
        if (v < 0) continue;
        acc = (acc << 6) | v;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            bytes.push_back((char)((acc >> bits) & 0xFF));
        }
    }
    if (bytes.empty()) return L"";
    std::wstring mime = head.substr(0, head.find(L';'));
    std::wstring ext = mime == L"image/jpeg" ? L".jpg" : mime == L"image/gif" ? L".gif" : mime == L"image/webp" ? L".webp"
                     : mime == L"image/svg+xml" ? L".svg" : mime == L"image/avif" ? L".avif" : mime == L"image/bmp" ? L".bmp"
                     : L".png";
    std::wstring dir = ShelfDir();
    if (dir.empty()) return L"";
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t name[64];
    swprintf_s(name, L"image %04d%02d%02d-%02d%02d%02d", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond);
    std::wstring p = UniquePath(dir, name + ext);
    return WriteBytes(p, bytes.data(), bytes.size()) ? FixImageExt(p) : L"";
}
static std::wstring NameFromUrl(const std::wstring& url) {
    std::wstring u = url.substr(0, url.find_first_of(L"?#"));
    size_t s = u.find(L"://");
    u = s == std::wstring::npos ? u : u.substr(s + 3);
    size_t slash = u.rfind(L'/');
    std::wstring last = slash == std::wstring::npos ? L"" : u.substr(slash + 1);
    if (!last.empty()) {
        std::vector<wchar_t> buf(last.begin(), last.end());
        buf.push_back(0);
        DWORD n = (DWORD)buf.size();
        if (SUCCEEDED(UrlUnescapeW(buf.data(), nullptr, &n, URL_UNESCAPE_INPLACE))) last = buf.data();
    }
    return SafeFileName(last);
}
// Mark of the Web: Windows then treats the file like any other download (SmartScreen, Protected View)
static void MarkFromInternet(const std::wstring& path) {
    HANDLE f = CreateFileW((path + L":Zone.Identifier").c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    static const char z[] = "[ZoneTransfer]\r\nZoneId=3\r\n";
    DWORD w = 0;
    WriteFile(f, z, sizeof(z) - 1, &w, nullptr);
    CloseHandle(f);
}
static DWORD WINAPI DownloadThread(void* p) {
    std::unique_ptr<std::wstring> url((std::wstring*)p);
    std::wstring dir = ShelfDir();
    if (dir.empty()) return 0;
    std::wstring tmp = UniquePath(dir, NameFromUrl(*url));
    HRESULT hr = URLDownloadToFileW(nullptr, url->c_str(), tmp.c_str(), 0, nullptr);
    if (FAILED(hr)) {
        Wh_Log(L"Download failed (0x%08X)", (unsigned)hr);
        DeleteFileW(tmp.c_str());
        return 0;
    }
    MarkFromInternet(tmp);
    auto* done = new std::wstring(FixPageExt(FixImageExt(tmp)));
    HWND h = g_hwnd;
    if (!h || !PostMessageW(h, WM_APP_SHELFADD, 0, (LPARAM)done)) {
        DeleteFileW(done->c_str());
        delete done;
    }
    return 0;
}

static Com<ID2D1Bitmap1> ShellIcon(const std::wstring& path) {
    auto it = A.shelfIcons.find(path);
    if (it != A.shelfIcons.end()) return it->second;
    Com<ID2D1Bitmap1> bmp;
    Com<IShellItemImageFactory> f;
    int px = (int)ceilf(44 * g.s);
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(f.Put())))) {
        HBITMAP hb = nullptr;
        if (SUCCEEDED(f->GetImage({px, px}, SIIGBF_BIGGERSIZEOK, &hb)) && hb) {
            Com<IWICBitmap> wb;
            Com<IWICFormatConverter> cv;
            if (SUCCEEDED(g.wic->CreateBitmapFromHBITMAP(hb, nullptr, WICBitmapUsePremultipliedAlpha, wb.Put())) &&
                SUCCEEDED(g.wic->CreateFormatConverter(cv.Put())) &&
                SUCCEEDED(cv->Initialize(wb.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr,
                                         0, WICBitmapPaletteTypeCustom))) {
                g.dc->CreateBitmapFromWicBitmap(cv.Get(), nullptr, bmp.Put());
            }
            DeleteObject(hb);
        }
    }
    A.shelfIcons[path] = bmp;
    return bmp;
}

// ---------- clipboard ----------
static UINT g_cfExclude, g_cfHistory, g_cfIgnore;
static void ReadClipboard() {
    if (!g_set.clipEnabled) return;
    if (A.selfCopy) {
        A.selfCopy = false;
        return;
    }
    if (IsClipboardFormatAvailable(g_cfExclude) || IsClipboardFormatAvailable(g_cfIgnore)) return;
    if (!IsClipboardFormatAvailable(CF_UNICODETEXT)) return;
    bool ok = false;
    for (int i = 0; i < 4 && !(ok = OpenClipboard(A.hwnd)); i++) Sleep(15);
    if (!ok) return;
    std::wstring text;
    bool skip = false;
    if (HANDLE hh = GetClipboardData(g_cfHistory)) {
        if (auto* d = (DWORD*)GlobalLock(hh)) {
            skip = *d == 0;
            GlobalUnlock(hh);
        }
    }
    if (!skip) {
        if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
            if (auto* p = (const wchar_t*)GlobalLock(h)) {
                // very long text is left out rather than cut short
                size_t n = wcsnlen(p, CLIP_MAX_LEN + 1);
                if (n <= CLIP_MAX_LEN) text.assign(p, n);
                GlobalUnlock(h);
            }
        }
    }
    CloseClipboard();
    size_t a = text.find_first_not_of(L" \t\r\n"), b = text.find_last_not_of(L" \t\r\n");
    if (skip || a == std::wstring::npos) return;
    text = text.substr(a, b - a + 1);
    A.clips.erase(std::remove_if(A.clips.begin(), A.clips.end(), [&](const ClipItem& c) { return c.v == text; }),
                  A.clips.end());
    A.clips.insert(A.clips.begin(), {ClipType(text), text, UnixNow()});
    if ((int)A.clips.size() > g_set.clipMax) A.clips.resize(g_set.clipMax);
    SaveClips();
    A.dirty = true;
}
static void CopyText(const std::wstring& s) {
    if (!OpenClipboard(A.hwnd)) return;
    EmptyClipboard();
    if (HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, (s.size() + 1) * sizeof(wchar_t))) {
        memcpy(GlobalLock(h), s.c_str(), (s.size() + 1) * sizeof(wchar_t));
        GlobalUnlock(h);
        SetClipboardData(CF_UNICODETEXT, h);
    }
    CloseClipboard();
}

// ===========================================================================
// Layout model
// ===========================================================================

struct PageDim {
    float w, h;
};
static const PageDim kPage[P_COUNT] = {{520, 176}, {600, 192}, {560, 184}, {620, 212},
                                       {640, 254}, {640, 230}, {640, 311}};

static bool PageEnabled(int p) {
    return std::find(g_set.pages.begin(), g_set.pages.end(), p) != g_set.pages.end();
}

static int Activity() {
    int L = g_set.live;
    if (L == L_NONE) return -1;
    if (L == L_MUSIC) return A.media.has ? L_MUSIC : -1;
    if (L == L_POMO) return L_POMO;
    if (L == L_PRAYER) return L_PRAYER;
    if (L == L_CLOCK) return L_CLOCK;
    if (g_set.prayerOn && g_set.reminder > 0 && pray::GetNext().left * 60 <= g_set.reminder) return L_PRAYER;
    if (A.pRun) return L_POMO;
    if (A.media.has && A.media.playing) return L_MUSIC;
    return -1;
}
static PageDim ClosedSize(int act) {
    if (g_set.shape == SH_LINE) return act >= 0 ? PageDim{act == L_CLOCK ? 236.f : 250.f, 28} : PageDim{150, 6};
    return act >= 0 ? PageDim{act == L_CLOCK ? 250.f : 290.f, 32} : PageDim{196, 32};
}

struct Geo {
    float x0, x1, dy, w, h, q, E, r, rt;
};
static Geo MakeGeo(float w, float h, float det) {
    Geo o{};
    h = std::max(0.01f, h);
    float t = Clamp((h - 30) / 110);
    float r = std::min({14 + 18 * t, h / 2, w / 2});
    float e = std::min(10 + 12 * t, std::max(0.f, h - r));
    float d = std::max(0.f, det), p1 = std::min(1.f, d * 2);
    float q0 = std::min(1.1f, std::max(0.f, (d - 0.5f) * 2)), qs = std::min(1.f, q0);
    float q = qs * qs * (3 - 2 * qs) + (q0 - qs);
    o.dy = GAP * q, o.x0 = CX - w / 2, o.x1 = CX + w / 2, o.w = w, o.h = h, o.q = q, o.r = r;
    if (q > 0.001f) {
        float rc = std::min({std::max(r, h / 2 * (1 - t)), h / 2, w / 2});
        o.rt = std::max(0.01f, std::min({rc * q, h / 2, w / 2}));
        o.E = 0;
    } else {
        o.E = std::max(0.01f, e * (1 - p1));
    }
    return o;
}
static Com<ID2D1PathGeometry> ShapeGeom(const Geo& G) {
    Com<ID2D1PathGeometry> geo;
    g.d2f->CreatePathGeometry(geo.Put());
    Com<ID2D1GeometrySink> s;
    geo->Open(s.Put());
    auto arc = [&](float x, float y, float r, bool cw) {
        s->AddArc({{x, y}, {r, r}, 0, cw ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                   D2D1_ARC_SIZE_SMALL});
    };
    float x0 = G.x0, x1 = G.x1, dy = G.dy, h = G.h, r = G.r;
    if (G.q > 0.001f) {
        float rt = G.rt;
        s->BeginFigure({x0 + rt, dy}, D2D1_FIGURE_BEGIN_FILLED);
        s->AddLine({x1 - rt, dy});
        arc(x1, dy + rt, rt, true);
        s->AddLine({x1, dy + h - r});
        arc(x1 - r, dy + h, r, true);
        s->AddLine({x0 + r, dy + h});
        arc(x0, dy + h - r, r, true);
        s->AddLine({x0, dy + rt});
        arc(x0 + rt, dy, rt, true);
    } else {
        float E = G.E;
        s->BeginFigure({x0 - E, 0}, D2D1_FIGURE_BEGIN_FILLED);
        s->AddLine({x1 + E, 0});
        arc(x1, E, E, false);
        s->AddLine({x1, h - r});
        arc(x1 - r, h, r, true);
        s->AddLine({x0 + r, h});
        arc(x0, h - r, r, true);
        s->AddLine({x0, E});
        arc(x0 - E, 0, E, false);
    }
    s->EndFigure(D2D1_FIGURE_END_CLOSED);
    s->Close();
    return geo;
}

// ===========================================================================
// Zones & hover
// ===========================================================================

enum ZoneId {
    Z_TAB = 1, Z_MU_PREV, Z_MU_PLAY, Z_MU_NEXT, Z_MU_BAR, Z_FILE, Z_FILE_X, Z_CLIP, Z_TASK_CHK, Z_TASK_X,
    Z_INPUT, Z_PO_RESET, Z_PO_PLAY, Z_PO_SKIP, Z_ALERT, Z_ROW, Z_GEAR, Z_SET, Z_SET_WH, Z_SHELF_CLR, Z_CLIP_CLR,
    Z_BT_TG, Z_BT_ROW, Z_BT_SET, Z_HELLO
};
static bool g_zonesOn = true;
static void AddZone(float x, float y, float w, float h, int id, int arg = 0) {
    if (g_zonesOn) A.zonesNext.push_back({D2D1::RectF(x, y, x + w, y + h), id, arg});
}
static int HoverKey(int id, int arg) {
    return id * 1000 + arg;
}
static const App::Zone* ZoneAt(float x, float y) {
    for (auto it = A.zones.rbegin(); it != A.zones.rend(); ++it)
        if (x >= it->r.left && x < it->r.right && y >= it->r.top && y < it->r.bottom) return &*it;
    return nullptr;
}
static float Hov(int id, int arg = 0) {
    auto it = A.hov.find(HoverKey(id, arg));
    return it == A.hov.end() ? 0.f : it->second;
}

// round icon button with hover halo
static void Btn(int id, float cx, float cy, float d, int ico, float icoSize, bool fill, bool big = false,
                float alpha = 1.f) {
    AddZone(cx - d / 2, cy - d / 2, d, d, id);
    float h = Hov(id);
    if (big) {
        FillCircle(cx, cy, d / 2, White(alpha * (1 - 0.08f * h)));
        Icon(ico, cx, cy, icoSize, D2D1::ColorF(0, 0, 0, alpha), fill);
    } else {
        FillCircle(cx, cy, d / 2, White(0.12f * h * alpha));
        Icon(ico, cx, cy, icoSize, White(alpha), fill);
    }
}

static void Eq(float x, float bottom, int n, float bw, float gap, float maxH, D2D1_COLOR_F c) {
    for (int i = 0; i < n; i++) {
        float v = A.media.playing ? A.eq[i % 5] : 0.22f;
        float hh = std::max(2.f, maxH * v);
        FillRR(x + i * (bw + gap), bottom - hh, bw, hh, bw / 2, c);
    }
}

static void ArtAt(float x, float y, float sz, float r) {
    if (A.artBmp) {
        Com<ID2D1BitmapBrush1> bb;
        D2D1_BITMAP_BRUSH_PROPERTIES1 bp{D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP,
                                         D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC};
        g.dc->CreateBitmapBrush(A.artBmp.Get(), &bp, nullptr, bb.Put());
        if (bb) {
            D2D1_SIZE_F bs = A.artBmp->GetSize();
            bb->SetTransform(D2D1::Matrix3x2F::Scale(sz / bs.width, sz / bs.height) * D2D1::Matrix3x2F::Translation(x, y));
            g.dc->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y, x + sz, y + sz), r, r), bb.Get());
            return;
        }
    }
    // placeholder: accent gradient + note
    D2D1_GRADIENT_STOP st[2] = {{0, Mix(Acc(), kWhite, 0.15f)}, {1, Mix(Acc(), D2D1::ColorF(0.1f, 0.05f, 0.3f), 0.6f)}};
    Com<ID2D1GradientStopCollection> sc;
    g.dc->CreateGradientStopCollection(st, 2, sc.Put());
    Com<ID2D1LinearGradientBrush> lb;
    g.dc->CreateLinearGradientBrush({{x, y}, {x + sz, y + sz}}, sc.Get(), lb.Put());
    if (lb) g.dc->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y, x + sz, y + sz), r, r), lb.Get());
    if (sz > 40) Icon(I_MUSIC, x + sz / 2, y + sz / 2, sz * 0.36f, White(0.85f));
}

// ===========================================================================
// Pages
// ===========================================================================

static const wchar_t* kDays[7] = {L"Min", L"Sen", L"Sel", L"Rab", L"Kam", L"Jum", L"Sab"};
static const wchar_t* kDaysEn[7] = {L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat"};
static const wchar_t* kMonths[12] = {L"Jan", L"Feb", L"Mar", L"Apr", L"Mei", L"Jun",
                                     L"Jul", L"Agu", L"Sep", L"Okt", L"Nov", L"Des"};
static const wchar_t* kMonthsEn[12] = {L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun",
                                       L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec"};
static std::wstring DateShort() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    return std::wstring(Tr(kDays[st.wDayOfWeek], kDaysEn[st.wDayOfWeek])) + L", " + std::to_wstring(st.wDay) + L" " +
           Tr(kMonths[st.wMonth - 1], kMonthsEn[st.wMonth - 1]);
}
static std::wstring TimeShort() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    return Pad2(st.wHour) + L":" + Pad2(st.wMinute);
}

static double MediaPos() {
    double p = A.media.pos + (A.media.playing ? Now() - A.media.sampleT : 0);
    return A.media.dur > 0 ? std::clamp(p, 0.0, A.media.dur) : 0;
}

static void DrawMusic(float L, float T) {
    float ax = L + 18, ay = T + 44, as = 106;
    // soft shadow under the art
    for (int i = 0; i < 4; i++) FillRR(ax - i, ay + 4 + i, as + 2 * i, as, 18 + i, D2D1::ColorF(0, 0, 0, 0.07f));
    ArtAt(ax, ay, as, 18);
    float rx = L + 140, rw = 362;
    bool has = A.media.has;
    std::wstring title = has ? (A.media.title.empty() ? Tr(L"Tanpa judul", L"Untitled") : A.media.title) : Tr(L"Tidak ada yang diputar", L"Nothing playing");
    std::wstring artist = has ? A.media.artist : Tr(L"Putar lagu di Spotify, YouTube, atau pemutar lain", L"Play something in Spotify, YouTube or any player");
    Text(title, rx, ay - 2, rw - 44, 24, 16, 650, kWhite);
    Text(artist, rx, ay + 21, rw - 10, 18, 12.5f, 400, White(0.62f));
    if (has && !A.media.source.empty()) {
        bool sp = A.media.source == L"Spotify";
        FillCircle(rx + 3.5f, ay + 49, 3.5f, sp ? Rgba(0x1ED760) : Acc());
        Text(A.media.source, rx + 12, ay + 41, 200, 16, 10.5f, 400, White(0.5f));
    }
    Eq(L + 502 - 26, ay + 24, 5, 3.5f, 2.5f, 22, Acc());

    // progress
    float py = T + 116;
    double pos = MediaPos(), dur = A.media.dur;
    float bx = rx + 38, bw = rw - 38 - 46;
    if (has && dur > 0) {
        Text(MMSS(pos), rx, py - 8, 34, 16, 11, 400, White(0.6f), 0, true);
        Text(L"-" + MMSS(dur - pos), L + 502 - 42, py - 8, 42, 16, 11, 400, White(0.6f), 2, true);
        float hv = Hov(Z_MU_BAR);
        float bh = 5 + 2 * hv;
        FillRR(bx, py - bh / 2, bw, bh, bh / 2, White(0.18f));
        FillRR(bx, py - bh / 2, std::max(bh, (float)(bw * pos / dur)), bh, bh / 2, kWhite);
        if (A.media.canSeek) AddZone(bx, py - 8, bw, 16, Z_MU_BAR);
    } else {
        FillRR(bx, py - 2.5f, bw, 5, 2.5f, White(0.1f));
    }
    // controls
    float cy = T + 145, ccx = rx + rw / 2;
    float al = has ? 1.f : 0.35f;
    bool playing = A.optimisticUntil > Now() ? A.optimisticPlay : A.media.playing;
    Btn(Z_MU_PREV, ccx - 56, cy, 34, I_PREV, 18, true, false, al);
    Btn(Z_MU_PLAY, ccx, cy, 40, playing ? I_PAUSE : I_PLAY, 19, true, true, al);
    Btn(Z_MU_NEXT, ccx + 56, cy, 34, I_NEXT, 18, true, false, al);
}

static std::wstring Ago(double t) {
    int m = (int)((UnixNow() - t) / 60);
    if (m < 1) return Tr(L"baru", L"now");
    if (m < 60) return std::to_wstring(m) + Tr(L" mnt", L" min");
    if (m < 60 * 24) return std::to_wstring(m / 60) + Tr(L" j", L" h");
    return std::to_wstring(m / 1440) + Tr(L" hr", L" d");
}

static void Card(float x, float y, float w, float h, bool hot = false) {
    FillRR(x, y, w, h, 16, White(0.06f));
    if (hot) {
        g.br->SetColor(WithA(Acc(), 0.9f));
        g.dc->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x + 0.75f, y + 0.75f, x + w - 0.75f, y + h - 0.75f), 15.5f, 15.5f),
                                   g.br.Get(), 1.5f);
    }
}
static void Label(const std::wstring& l, const std::wstring& r, float x, float y, float w) {
    Text(l, x, y, w, 16, 11, 600, White(0.5f));
    if (!r.empty()) Text(r, x, y, w, 16, 11, 500, White(0.5f), 2);
}

static std::wstring FileName(const std::wstring& p) {
    size_t s = p.find_last_of(L"\\/");
    std::wstring n = s == std::wstring::npos ? p : p.substr(s + 1);
    return n.empty() ? p : n;
}

static void LayerBegin(float opacity, ID2D1Geometry* mask);

// "Clear all": the first click arms it, a second click within 2.6 s clears. Returns its width.
static float ClearButton(float right, float y, bool armed, int zone) {
    std::wstring t = armed ? Tr(L"Klik lagi untuk hapus", L"Click again to clear") : Tr(L"Hapus semua", L"Clear all");
    float tw = Measure(t, 10.5f, 500), w = 6 + 11 + 4 + tw + 8, h = 18, x = right - w, hv = Hov(zone);
    FillRR(x, y, w, h, 7, armed ? D2D1::ColorF(1.f, 0.353f, 0.353f, 0.85f) : White(0.07f + 0.07f * hv));
    D2D1_COLOR_F fg = armed ? kWhite : White(0.6f + 0.4f * hv);
    Icon(I_TRASH, x + 11.5f, y + h / 2, 11, fg);
    Text(t, x + 21, y, tw + 2, h, 10.5f, 500, fg);
    AddZone(x, y, w, h, zone);
    return w;
}

static void DrawShelf(float L, float T) {
    float y = T + 44, h = 132;
    float sx = L + 18, sw = 300, cx = sx + sw + 12, cw = 252;
    Card(sx, y, sw, h, A.dragHot);
    Text(L"SHELF", sx + 12, y + 9, sw - 24, 16, 11, 600, White(0.5f));
    if (!A.shelf.empty()) {
        float bw = ClearButton(sx + sw - 12, y + 8, A.clearArm > 0, Z_SHELF_CLR), bx = sx + sw - 12 - bw;
        std::wstring cnt = std::to_wstring(A.shelf.size()) + (A.shelf.size() == 1 ? L" file" : Tr(L" file", L" files"));
        float cw2 = Measure(cnt, 11, 500) + 1;
        Text(cnt, bx - 8 - cw2, y + 9, cw2, 16, 11, 500, White(0.5f));
    }
    if (A.shelf.empty()) {
        D2D1_RECT_F r = D2D1::RectF(sx + 12, y + 32, sx + sw - 12, y + h - 12);
        Com<ID2D1StrokeStyle> dash;
        float dashes[] = {4, 3};
        g.d2f->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                                             D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND, 10,
                                                             D2D1_DASH_STYLE_CUSTOM, 0),
                                 dashes, 2, dash.Put());
        g.br->SetColor(A.dragHot ? Acc() : White(0.22f));
        g.dc->DrawRoundedRectangle(D2D1::RoundedRect(r, 12, 12), g.br.Get(), 1.5f, dash.Get());
        Text(Tr(L"Seret file atau gambar ke sini", L"Drop files or images here"), r.left, r.top + 18, r.right - r.left, 18, 12, 500, White(A.dragHot ? 1.f : 0.55f), 1);
        Text(Tr(L"simpan sementara, lalu seret keluar", L"keep them for a moment, then drag them out"), r.left, r.top + 38, r.right - r.left, 16, 10.5f, 400, White(0.38f), 1);
    } else {
        float fade = A.shelfClearAt > 0 ? Clamp((float)(A.shelfClearAt - Now()) / 0.28f) : 1.f;
        if (fade < 1) LayerBegin(fade, nullptr);
        int n = (int)std::min<size_t>(4, A.shelf.size());
        for (int i = 0; i < n; i++) {
            float tx = sx + 12 + i * 70, ty = y + 30 - 6 * (1 - fade), tw = 64, th = 92;
            float hv = Hov(Z_FILE, i);
            FillRR(tx, ty, tw, th, 10, White(0.08f * hv));
            bool more = i == 3 && A.shelf.size() > 4;
            if (more) {
                FillRR(tx + 12, ty + 6, 40, 40, 10, White(0.1f));
                Text(L"+" + std::to_wstring(A.shelf.size() - 3), tx, ty + 6, tw, 40, 14, 600, kWhite, 1);
                Text(Tr(L"lainnya", L"more"), tx, ty + 52, tw, 16, 10.5f, 400, White(0.6f), 1);
                continue;
            }
            const std::wstring& p = A.shelf[i];
            auto ic = ShellIcon(p);
            if (ic) {
                D2D1_SIZE_F bs = ic->GetSize();
                float k = 42.f / std::max(bs.width, bs.height);
                float iw = bs.width * k, ih = bs.height * k;
                g.dc->DrawBitmap(ic.Get(), D2D1::RectF(tx + (tw - iw) / 2, ty + 5 + (42 - ih) / 2, tx + (tw + iw) / 2, ty + 5 + (42 + ih) / 2),
                                 1.f, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
            }
            auto l = Layout(FileName(p), tw - 4, 28, 10.5f, 400, 1, false, true);
            if (l) {
                l->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
                g.dc->PushAxisAlignedClip(D2D1::RectF(tx, ty + 50, tx + tw, ty + 78), D2D1_ANTIALIAS_MODE_ALIASED);
                g.br->SetColor(White(0.82f));
                g.dc->DrawTextLayout({tx + 2, ty + 50}, l.Get(), g.br.Get());
                g.dc->PopAxisAlignedClip();
            }
            AddZone(tx, ty, tw, th - 12, Z_FILE, i);
            if (hv > 0.01f) {
                float xx = tx + tw - 9, xy = ty + 8;
                float xh = Hov(Z_FILE_X, i);
                FillCircle(xx, xy, 8, D2D1::ColorF(0.18f + 0.1f * xh, 0.18f + 0.1f * xh, 0.2f + 0.1f * xh, hv));
                Icon(I_X, xx, xy, 11, White(0.9f * hv), false, 2.4f);
                AddZone(xx - 9, xy - 9, 18, 18, Z_FILE_X, i);
            }
        }
        if (fade < 1) g.dc->PopLayer();
    }

    Card(cx, y, cw, h);
    Label(L"CLIPBOARD", L"", cx + 12, y + 9, cw - 24);
    if (!A.clips.empty()) ClearButton(cx + cw - 12, y + 8, A.clipArm > 0, Z_CLIP_CLR);
    if (A.clips.empty()) {
        Text(g_set.clipEnabled ? Tr(L"Salin teks apa saja,", L"Copy any text,") : Tr(L"Riwayat clipboard nonaktif", L"Clipboard history is off"), cx, y + 52, cw, 18, 12, 400, White(0.5f), 1);
        if (g_set.clipEnabled) Text(Tr(L"riwayatnya muncul di sini", L"its history shows up here"), cx, y + 70, cw, 18, 12, 400, White(0.5f), 1);
    }
    int n = (int)std::min<size_t>(4, A.clips.size());
    for (int i = 0; i < n; i++) {
        const ClipItem& c = A.clips[i];
        float rx = cx + 6, ry = y + 30 + i * 25, rw = cw - 12, rh = 24;
        bool flash = A.clipFlash == i && Now() < A.clipFlashUntil;
        FillRR(rx, ry, rw, rh, 8, flash ? WithA(Acc(), 0.2f) : White(0.09f * Hov(Z_CLIP, i)));
        float bx = rx + 6, by = ry + 3;
        if (c.type == 2) FillRR(bx, by, 18, 18, 5, Rgba(ParseHex(c.v, 0)));
        else {
            FillRR(bx, by, 18, 18, 5, White(0.1f));
            Icon(c.type == 1 ? I_LINK : I_TEXT, bx + 9, by + 9, 11, White(0.85f));
        }
        std::wstring one = c.v;
        std::replace(one.begin(), one.end(), L'\n', L' ');
        std::replace(one.begin(), one.end(), L'\r', L' ');
        std::replace(one.begin(), one.end(), L'\t', L' ');
        std::wstring ago = flash ? Tr(L"disalin", L"copied") : Ago(c.t);
        float aw = Measure(ago, 10.5f, 400) + 2;
        Text(one, bx + 26, ry, rw - 26 - aw - 14, rh, 12, 400, White(0.88f));
        Text(ago, rx + rw - aw - 6, ry, aw, rh, 10.5f, 400, flash ? Acc() : White(0.4f), 2, true);
        AddZone(rx, ry, rw, rh, Z_CLIP, i);
    }
}

static void DrawPrayer(float L, float T) {
    auto nx = pray::GetNext();
    const auto& t = pray::g_times.t;
    float ax = L + 18, ay = T + 44;
    // arc: ellipse centre (107, 80), rx 99, ry 68 in a 214x92 box
    double ih = g_set.ihtiyat / 60.0;
    double sr = t[1] + ih, ss = t[4] - ih;
    bool day = nx.now >= sr && nx.now <= ss;
    double f = day ? (nx.now - sr) / (ss - sr) : fmod(nx.now - ss + 24, 24.0) / (sr + 24 - ss);
    float ff = Clamp((float)f);
    float ecx = ax + 107, ecy = ay + 80;
    g.br->SetColor(White(0.18f));
    g.dc->DrawLine({ax, ecy}, {ax + 214, ecy}, g.br.Get(), 1);
    // dotted full arc
    for (int i = 0; i <= 36; i++) {
        float a = 3.14159265f * i / 36;
        FillCircle(ecx - 99 * cosf(a), ecy - 68 * sinf(a), 1, White(0.28f));
    }
    // travelled arc
    float sx = ecx - 99 * cosf(3.14159265f * ff), sy = ecy - 68 * sinf(3.14159265f * ff);
    if (ff > 0.002f) {
        Com<ID2D1PathGeometry> pg;
        g.d2f->CreatePathGeometry(pg.Put());
        Com<ID2D1GeometrySink> sk;
        pg->Open(sk.Put());
        sk->BeginFigure({ax + 8, ecy}, D2D1_FIGURE_BEGIN_HOLLOW);
        sk->AddArc({{sx, sy}, {99, 68}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL});
        sk->EndFigure(D2D1_FIGURE_END_OPEN);
        sk->Close();
        if (day) {
            D2D1_GRADIENT_STOP st[2] = {{0, Rgba(0xFFD27A)}, {1, Rgba(0xFF8A5C)}};
            Com<ID2D1GradientStopCollection> sc;
            g.dc->CreateGradientStopCollection(st, 2, sc.Put());
            Com<ID2D1LinearGradientBrush> lb;
            g.dc->CreateLinearGradientBrush({{ax, 0}, {ax + 214, 0}}, sc.Get(), lb.Put());
            g.dc->DrawGeometry(pg.Get(), lb.Get(), 2.5f, g.round.Get());
        } else {
            g.br->SetColor(Rgba(0x9FB0FF));
            g.dc->DrawGeometry(pg.Get(), g.br.Get(), 2.5f, g.round.Get());
        }
    }
    D2D1_COLOR_F sunC = day ? Rgba(0xFFD27A) : Rgba(0xDFE5FF);
    FillCircle(sx, sy, day ? 15.f : 11.f, WithA(sunC, 0.18f));
    FillCircle(sx, sy, day ? 7.f : 5.5f, sunC);
    std::wstring l1 = day ? Tr(L"Terbit ", L"Sunrise ") + HM(sr) : Tr(L"Terbenam ", L"Sunset ") + HM(ss);
    std::wstring l2 = day ? Tr(L"Terbenam ", L"Sunset ") + HM(ss) : Tr(L"Terbit ", L"Sunrise ") + HM(sr);
    Text(l1, ax, ay + 92, 120, 16, 10.5f, 400, White(0.55f), 0, true);
    Text(l2, ax + 94, ay + 92, 120, 16, 10.5f, 400, White(0.55f), 2, true);
    Icon(I_PIN, ax + 5.5f, ay + 118, 11, White(0.5f));
    std::wstring tzs;
    if (!g_en && g_set.tz >= 7 && g_set.tz <= 9 && g_set.tz == floor(g_set.tz) && g_set.lon > 90) {
        tzs = g_set.tz == 7 ? L"WIB" : g_set.tz == 8 ? L"WITA" : L"WIT";
    } else {
        int tzm = (int)lround(fabs(g_set.tz) * 60);
        tzs = std::wstring(g_set.tz < 0 ? L"UTC\x2212" : L"UTC+") + std::to_wstring(tzm / 60);
        if (tzm % 60) tzs += L":" + Pad2(tzm % 60);
    }
    Text(g_set.cityName + L" \x00B7 " + tzs, ax + 15, ay + 110, 200, 16, 11, 400, White(0.5f));

    float rx = L + 248, rw = 294;
    Label(Tr(L"SHOLAT BERIKUTNYA", L"NEXT PRAYER"), L"", rx, ay - 2, rw);
    float nw = Text(pray::Name(nx.i), rx, ay + 14, rw, 34, 26, 650, kWhite);
    Text(HM(nx.at), rx + nw + 7, ay + 20, 80, 26, 15, 500, White(0.6f), 0, true);
    Text(Tr(L"dalam ", L"in ") + DurTxt(nx.left), rx, ay + 48, rw, 18, 12.5f, 600, Acc());
    float cw = (rw - 20) / 5, cy = ay + 84;
    for (int i = 0; i < 5; i++) {
        float x = rx + i * (cw + 5);
        bool isNext = i == nx.i, past = !isNext && t[pray::kIdx[i]] < nx.now && !(nx.i == 0 && nx.now > t[5]);
        if (nx.i == 0 && nx.now > t[5]) past = true;
        if (isNext) past = false;
        float a = past ? 0.45f : 1.f;
        FillRR(x, cy, cw, 40, 11, isNext ? Acc() : White(0.06f * a));
        D2D1_COLOR_F c1 = isNext ? D2D1::ColorF(0, 0, 0, 0.65f) : White(0.6f * a);
        D2D1_COLOR_F c2 = isNext ? D2D1::ColorF(0, 0, 0, 1) : White(a);
        Text(pray::Name(i), x, cy + 4, cw, 15, 10.5f, 400, c1, 1);
        Text(HM(t[pray::kIdx[i]]), x, cy + 19, cw, 17, 12.5f, 600, c2, 1, true);
    }
}

static std::vector<int> TaskOrder() {
    std::vector<int> o;
    for (int i = 0; i < (int)A.tasks.size(); i++)
        if (!A.tasks[i].done) o.push_back(i);
    for (int i = 0; i < (int)A.tasks.size(); i++)
        if (A.tasks[i].done) o.push_back(i);
    return o;
}

static void DrawTasks(float L, float T) {
    float y = T + 44, h = 152;
    float tx = L + 18, tw = 382, px = tx + tw + 12, pw = 190;
    Card(tx, y, tw, h);
    int done = 0;
    for (auto& t : A.tasks) done += t.done;
    auto order = TaskOrder();
    Label(Tr(L"TUGAS HARI INI", L"TODAY'S TASKS"), A.tasks.empty() ? L"" : (order.size() > 3 ? L"+" + std::to_wstring(order.size() - 3) + Tr(L" lagi", L" more") + L" \x00B7 " : L"") + std::to_wstring(done) + L"/" + std::to_wstring(A.tasks.size()),
          tx + 12, y + 9, tw - 24);
    int n = (int)std::min<size_t>(3, order.size());
    if (order.empty())
        Text(Tr(L"Belum ada tugas. Ketik di bawah untuk menambah.", L"No tasks yet. Type below to add one."), tx + 12, y + 50, tw - 24, 18, 12, 400, White(0.45f));
    for (int k = 0; k < n; k++) {
        int i = order[k];
        const Task& t = A.tasks[i];
        float ry = y + 29 + k * 27, rx = tx + 6, rw = tw - 12;
        float hv = Hov(Z_ROW, i);
        AddZone(rx, ry, rw, 26, Z_ROW, i);
        FillRR(rx, ry, rw, 26, 8, White(0.06f * hv));
        float ccx = rx + 15, ccy = ry + 13;
        if (t.done) {
            FillCircle(ccx, ccy, 9, Acc());
            Icon(I_CHECK, ccx, ccy, 11, D2D1::ColorF(0, 0, 0, 1), false, 3);
        } else {
            g.br->SetColor(White(0.45f + 0.3f * Hov(Z_TASK_CHK, i)));
            g.dc->DrawEllipse(D2D1::Ellipse({ccx, ccy}, 8.2f, 8.2f), g.br.Get(), 1.6f);
        }
        AddZone(rx, ry, 30, 26, Z_TASK_CHK, i);
        std::wstring tm = t.hm >= 0 ? Pad2(t.hm / 60) + L":" + Pad2(t.hm % 60) : L"";
        float right = rx + rw - 8 - (hv > 0.01f ? 22 : 0);
        float tmw = tm.empty() ? 0 : Measure(tm, 11, 400, true) + 8;
        Text(t.text, rx + 33, ry, right - (rx + 33) - tmw, 26, 13, 400, t.done ? White(0.4f) : kWhite);
        if (t.done) {
            float lw = std::min(Measure(t.text, 13, 400), right - (rx + 33) - tmw);
            FillRR(rx + 33, ry + 13, lw, 1.2f, 0.6f, White(0.4f));
        }
        if (!tm.empty()) Text(tm, right - tmw, ry, tmw, 26, 11, 400, White(0.5f), 2, true);
        if (hv > 0.01f) {
            Icon(I_X, rx + rw - 15, ccy, 12, White(0.5f * hv + 0.4f * Hov(Z_TASK_X, i)));
            AddZone(rx + rw - 26, ry, 22, 26, Z_TASK_X, i);
        }
    }
    // input
    float ix = tx + 12, iy = y + h - 12 - 30, iw = tw - 24;
    FillRR(ix, iy, iw, 30, 9, White(A.editing ? 0.12f : 0.07f + 0.03f * Hov(Z_INPUT)));
    AddZone(ix, iy, iw, 30, Z_INPUT);
    if (A.input.empty() && !A.editing) {
        Text(Tr(L"+ Tambah tugas\x2026 (contoh: Rapat 13:30)", L"+ Add a task\x2026 (e.g. Meeting 13:30)"), ix + 10, iy, iw - 20, 30, 12.5f, 400, White(0.4f));
    } else {
        float w = 0;
        if (!A.input.empty()) {
            float full = Measure(A.input, 12.5f, 400);
            float shift = std::max(0.f, full - (iw - 24));
            g.dc->PushAxisAlignedClip(D2D1::RectF(ix + 8, iy, ix + iw - 8, iy + 30), D2D1_ANTIALIAS_MODE_ALIASED);
            auto l = Layout(A.input, 4000, 30, 12.5f, 400, 0, false);
            g.br->SetColor(kWhite);
            if (l) g.dc->DrawTextLayout({ix + 10 - shift, iy}, l.Get(), g.br.Get());
            g.dc->PopAxisAlignedClip();
            w = full - shift;
        } else {
            Text(Tr(L"Ketik tugas, Enter untuk simpan", L"Type a task, Enter to save"), ix + 10, iy, iw - 20, 30, 12.5f, 400, White(0.3f));
        }
        if (A.editing && fmod(Now() - A.caretT, 1.0) < 0.55)
            FillRR(ix + 10 + w + 1, iy + 8, 1.5f, 14, 0.5f, Acc());
    }

    // pomodoro
    Card(px, y, pw, h);
    float rcx = px + pw / 2, rcy = y + 54;
    double left = PomoLeft();
    float frac = (float)(A.pTotal > 0 ? left / A.pTotal : 0);
    g.br->SetColor(White(0.12f));
    g.dc->DrawEllipse(D2D1::Ellipse({rcx, rcy}, 42, 42), g.br.Get(), 6);
    D2D1_COLOR_F rc = A.pFocus ? Acc() : Rgba(0x3DDC97);
    if (frac > 0.002f) {
        Com<ID2D1PathGeometry> pg;
        g.d2f->CreatePathGeometry(pg.Put());
        Com<ID2D1GeometrySink> sk;
        pg->Open(sk.Put());
        float a0 = -1.5707963f, a1 = a0 + 6.2831853f * std::min(frac, 0.9999f);
        sk->BeginFigure({rcx + 42 * cosf(a0), rcy + 42 * sinf(a0)}, D2D1_FIGURE_BEGIN_HOLLOW);
        sk->AddArc({{rcx + 42 * cosf(a1), rcy + 42 * sinf(a1)}, {42, 42}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                    frac > 0.5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL});
        sk->EndFigure(D2D1_FIGURE_END_OPEN);
        sk->Close();
        g.br->SetColor(rc);
        g.dc->DrawGeometry(pg.Get(), g.br.Get(), 6, g.round.Get());
    }
    Text(MMSS(left), rcx - 45, rcy - 15, 90, 30, 21, 650, kWhite, 1, true);
    std::wstring lbl = A.pFocus ? Tr(L"Fokus", L"Focus") : Tr(L"Istirahat", L"Break");
    float lw = Measure(lbl, 11, 400);
    float dotsW = g_set.rounds * 8.f - 3;
    float lx = rcx - (lw + 6 + dotsW) / 2;
    Text(lbl, lx, y + 102, lw + 4, 14, 11, 400, White(0.6f));
    for (int i = 0; i < g_set.rounds; i++)
        FillCircle(lx + lw + 6 + 2.5f + i * 8, y + 109, 2.5f, i < A.pSes ? Acc() : White(0.22f));
    float by = y + 131;
    Btn(Z_PO_RESET, rcx - 34, by, 30, I_RESET, 15, false);
    Btn(Z_PO_PLAY, rcx, by, 30, A.pRun ? I_PAUSE : I_PLAY, 15, true);
    Btn(Z_PO_SKIP, rcx + 34, by, 30, I_SKIP, 15, true);
}

// ---------- settings (gear) ----------
struct Label2 {
    const wchar_t* id;
    const wchar_t* en = nullptr;  // null: the same in both languages
    const wchar_t* Get() const { return en ? Tr(id, en) : id; }
};
struct SetRow {
    Label2 label;
    const wchar_t* key;  // Windhawk setting it overrides
    int kind;            // 0 segmented, 1 toggle, 2 accent swatches, 3 material chips
    int n;
    Label2 names[5];
    const wchar_t* values[5];
};
// rows 0-4 left column, 5-9 right column, 10 = the material chips above them
static const int SET_ROWS = 11, SET_MAT = 10, SET_HELLO = 3, SET_ROBOT = 9, SET_GRID = 5;
static const SetRow kSetRows[SET_ROWS] = {
    {{L"Tampilan", L"Shape"}, L"shape", 0, 3, {{L"Notch"}, {L"Island"}, {L"Garis", L"Line"}},
     {L"notch", L"island", L"line"}},
    {{L"Ukuran", L"Size"}, L"size", 0, 3, {{L"S"}, {L"M"}, {L"L"}}, {L"compact", L"standard", L"large"}},
    {{L"Aksen", L"Accent"}, L"accent", 2, 7, {}, {}},
    {{L"Sapaan saat menyala", L"Startup greeting"}, L"hello", 0, 3,
     {{L"Hello"}, {L"Custom"}, {L"Mati", L"Off"}}, {L"hello", L"custom", L"off"}},
    {{L"Mata robot", L"Robot eyes"}, L"eyes", 0, 3,
     {{L"Mati", L"Off"}, {L"Dekat", L"Near"}, {L"Ikuti", L"Follow"}}, {L"off", L"near", L"follow"}},
    {{L"Layar penuh", L"Full screen"}, L"fullscreen", 0, 3,
     {{L"Tampil", L"Show"}, {L"Garis", L"Line"}, {L"Sembunyi", L"Hide"}}, {L"show", L"peek", L"hide"}},
    {{L"Maximize = layar penuh", L"Maximized = full screen"}, L"fullscreenMaximized", 1, 0, {}, {}},
    {{L"Buka dengan", L"Open with"}, L"openWith", 0, 2, {{L"Hover"}, {L"Klik", L"Click"}}, {L"hover", L"click"}},
    {{L"Jeda musik saat adzan", L"Pause music at prayer"}, L"prayer.pauseMusic", 1, 0, {}, {}},
    {{L"Robot muncul (menit)", L"Robot waves (min)"}, L"robotEvery", 0, 5,
     {{L"Mati", L"Off"}, {L"5"}, {L"10"}, {L"30"}, {L"60"}}, {L"0", L"5", L"10", L"30", L"60"}},
    {{L"Material"}, L"material", 3, 5,
     {{L"Pekat", L"Solid"}, {L"Kaca", L"Glass"}, {L"Hyper"}, {L"Akrilik", L"Acrylic"}, {L"Album"}},
     {L"solid", L"frost", L"hyper", L"acrylic", L"tint"}},
};
static const uint32_t kSwatch[7] = {0, 0x7CC4FF, 0x3DDC97, 0xA78BFA, 0xFF9F5A, 0xFF6B8B, 0xF5F5F7};
static const wchar_t* kSwatchKey[7] = {L"auto", L"blue", L"green", L"purple", L"orange", L"pink", L"white"};

static int SetCurrent(int row) {
    switch (row) {
        case 0: return g_set.shape;
        case 1: return g_set.density < 0.95f ? 0 : g_set.density > 1.05f ? 2 : 1;
        case 2:
            if (g_set.accentAuto) return 0;
            for (int i = 1; i < 7; i++)
                if (kSwatch[i] == g_set.accent) return i;
            return -1;
        case 3: return g_set.hello;
        case 4: return g_set.eyes;
        case 5: return g_set.fsMode;
        case 6: return g_set.fsMaximized ? 1 : 0;
        case 7: return g_set.clickOpen ? 1 : 0;
        case 8: return g_set.pauseMusic ? 1 : 0;
        case 9:
            for (int i = 0; i < 5; i++)
                if (_wtoi(kSetRows[SET_ROBOT].values[i]) == g_set.robotEvery) return i;
            return -1;
        case 10: return g_set.material;
    }
    return -1;
}

// "auto" swatch: a little colour wheel
static void AutoSwatch(float cx, float cy, float r) {
    static const uint32_t cols[6] = {0xFF7A59, 0xFFD166, 0x3DDC97, 0x7CC4FF, 0xA78BFA, 0xFF6B8B};
    for (int k = 0; k < 6; k++) {
        float a0 = -1.5707963f + k * 1.0471976f, a1 = a0 + 1.0471976f;
        Com<ID2D1PathGeometry> pg;
        g.d2f->CreatePathGeometry(pg.Put());
        Com<ID2D1GeometrySink> sk;
        pg->Open(sk.Put());
        sk->BeginFigure({cx, cy}, D2D1_FIGURE_BEGIN_FILLED);
        sk->AddLine({cx + r * cosf(a0), cy + r * sinf(a0)});
        sk->AddArc({{cx + r * cosf(a1), cy + r * sinf(a1)}, {r, r}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL});
        sk->EndFigure(D2D1_FIGURE_END_CLOSED);
        sk->Close();
        g.br->SetColor(Rgba(cols[k]));
        g.dc->FillGeometry(pg.Get(), g.br.Get());
    }
}

static void FillGrad(float x, float y, float w, float h, float r, D2D1_COLOR_F a, D2D1_COLOR_F b,
                     D2D1_POINT_2F p0, D2D1_POINT_2F p1) {
    D2D1_GRADIENT_STOP st[2] = {{0, a}, {1, b}};
    Com<ID2D1GradientStopCollection> sc;
    g.dc->CreateGradientStopCollection(st, 2, sc.Put());
    Com<ID2D1LinearGradientBrush> lb;
    if (sc) g.dc->CreateLinearGradientBrush({p0, p1}, sc.Get(), lb.Put());
    if (lb) g.dc->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), r, r), lb.Get());
}

// material chips: a small swatch of each look
static void DrawMatChips(float x1, float y) {
    const SetRow& R = kSetRows[SET_MAT];
    const float cw = 86, chh = 40, gap = 6;
    float x = x1 - (5 * cw + 4 * gap);
    int cur = SetCurrent(SET_MAT);
    for (int i = 0; i < 5; i++, x += cw + gap) {
        float hv = Hov(Z_SET, SET_MAT * 16 + i), yy = y - hv;
        switch (i) {
            case M_SOLID: FillRR(x, yy, cw, chh, 11, D2D1::ColorF(0, 0, 0, 1)); break;
            case M_FROST:
                FillRR(x, yy, cw, chh, 11, White(0.08f));
                FillGrad(x, yy, cw, chh, 11, White(0.26f), White(0.06f), {x, yy}, {x + cw, yy + chh});
                break;
            case M_HYPER: {
                D2D1_GRADIENT_STOP st[3] = {{0, White(0.42f)}, {0.45f, White(0.02f)}, {1, White(0.18f)}};
                Com<ID2D1GradientStopCollection> sc;
                g.dc->CreateGradientStopCollection(st, 3, sc.Put());
                Com<ID2D1LinearGradientBrush> lb;
                if (sc) g.dc->CreateLinearGradientBrush({{x, yy}, {x + cw, yy + chh}}, sc.Get(), lb.Put());
                if (lb) g.dc->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, yy, x + cw, yy + chh), 11, 11), lb.Get());
                g.br->SetColor(White(0.35f));
                g.dc->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x + 1, yy + 1, x + cw - 1, yy + chh - 1), 10, 10), g.br.Get(), 1);
                break;
            }
            case M_ACRYLIC:
                FillRR(x, yy, cw, chh, 11, D2D1::ColorF(40 / 255.f, 44 / 255.f, 54 / 255.f, 0.85f));
                for (int k = 0; k < 40; k++)
                    FillRR(x + 6 + (k * 37 % 74), yy + 4 + (k * 23 % 30), 1, 1, 0, White(0.05f + 0.04f * (k % 3)));
                break;
            default:
                FillGrad(x, yy, cw, chh, 11, Acc(), D2D1::ColorF(0.08f, 0.08f, 0.12f, 0.7f), {x, yy}, {x + cw, yy + chh});
                break;
        }
        Text(R.names[i].Get(), x + 8, yy + chh - 20, cw - 10, 16, 11, 600, White(0.9f));
        if (i == cur) {
            g.br->SetColor(kWhite);
            g.dc->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x + 0.75f, yy + 0.75f, x + cw - 0.75f, yy + chh - 0.75f), 10.5f, 10.5f),
                                       g.br.Get(), 1.5f);
        }
        AddZone(x, y, cw, chh, Z_SET, SET_MAT * 16 + i);
    }
}

static void DrawSettings(float L, float T) {
    const float colW = 291, gapX = 22, rowH = 31, pitch = 35;
    Text(kSetRows[SET_MAT].label.Get(), L + 18, T + 44, 120, 40, 12, 400, White(0.62f));
    DrawMatChips(L + 18 + 604, T + 44);
    for (int r = 0; r < 2 * SET_GRID; r++) {
        const SetRow& R = kSetRows[r];
        int col = r / SET_GRID, row = r % SET_GRID;
        float x0 = L + 18 + col * (colW + gapX), x1 = x0 + colW, y = T + 94 + row * pitch, cy = y + rowH / 2;
        Text(R.label.Get(), x0, y, colW, rowH, 12, 400, White(0.62f));
        int cur = SetCurrent(r);
        if (R.kind == 0) {
            float bw[5], total = 4 + 2.f * (R.n - 1);
            for (int i = 0; i < R.n; i++) total += bw[i] = Measure(R.names[i].Get(), 11.5f, 600) + 18;
            float bx = x1 - total;
            FillRR(bx, cy - 13, total, 26, 9, White(0.07f));
            float xx = bx + 2;
            for (int i = 0; i < R.n; i++) {
                bool on = i == cur;
                float hv = Hov(Z_SET, r * 16 + i);
                if (on) FillRR(xx, cy - 11, bw[i], 22, 7, White(0.18f));
                Text(R.names[i].Get(), xx, cy - 11, bw[i], 22, 11.5f, on ? 600 : 500, White(on ? 1.f : 0.68f + 0.32f * hv), 1);
                AddZone(xx, cy - 11, bw[i], 22, Z_SET, r * 16 + i);
                xx += bw[i] + 2;
            }
        } else if (R.kind == 1) {
            float tw = 34, th = 20, tx = x1 - tw, ty = cy - 10;
            float hv = Hov(Z_SET, r * 16);
            FillRR(tx, ty, tw, th, 10, cur ? Acc() : White(0.18f + 0.06f * hv));
            FillCircle(tx + 10 + (cur ? 14.f : 0.f), cy, 8, kWhite);
            AddZone(tx - 4, ty - 4, tw + 8, th + 8, Z_SET, r * 16);
        } else {
            float d = 18, gap = 5, sx = x1 - (7 * d + 6 * gap);
            for (int i = 0; i < 7; i++) {
                float cx = sx + i * (d + gap) + d / 2, hv = Hov(Z_SET, r * 16 + i), rr = d / 2 * (1 + 0.12f * hv);
                if (i == 0) AutoSwatch(cx, cy, rr);
                else FillCircle(cx, cy, rr, Rgba(kSwatch[i]));
                if (i == cur) {
                    g.br->SetColor(kWhite);
                    g.dc->DrawEllipse(D2D1::Ellipse({cx, cy}, rr - 1, rr - 1), g.br.Get(), 2.f);
                }
                AddZone(cx - d / 2 - 1, cy - d / 2 - 1, d + 2, d + 2, Z_SET, r * 16 + i);
            }
        }
    }
    float fy = T + 94 + SET_GRID * pitch + 4;
    FillRR(L + 18, fy, 604, 1, 0, White(0.08f));
    std::wstring bt = Tr(L"Buka Windhawk \x2197", L"Open Windhawk \x2197");
    float hv = Hov(Z_SET_WH), bw = Measure(bt, 11, 500) + 16, bx = L + 18 + 604 - bw, by = fy + 9;
    FillRR(bx, by, bw, 22, 7, White(0.07f + 0.07f * hv));
    Text(bt, bx, by, bw, 22, 11, 500, White(0.72f + 0.28f * hv), 1);
    AddZone(bx, by, bw, 22, Z_SET_WH);
    Text(Tr(L"Berlaku langsung \x00B7 teks sapaan, kota & halaman diatur di Windhawk", L"Applies instantly \x00B7 greeting text, city & pages are set in Windhawk"), L + 18, by, bx - L - 28, 22, 11, 400,
         White(0.42f));
}

// ---------- connections ----------
static void Toggle(float x, float cy, bool on, int zone) {
    float tw = 30, th = 17, hv = Hov(zone);
    FillRR(x, cy - th / 2, tw, th, th / 2, on ? Acc() : White(0.18f + 0.06f * hv));
    FillCircle(x + 8.5f + (on ? 13.f : 0.f), cy, 6.5f, kWhite);
    AddZone(x - 4, cy - th / 2 - 4, tw + 8, th + 8, zone);
}
static void Spinner(float cx, float cy, float r) {
    g.br->SetColor(White(0.2f));
    g.dc->DrawEllipse(D2D1::Ellipse({cx, cy}, r, r), g.br.Get(), 1.6f);
    float a0 = (float)fmod(A.T * 9.0, 6.2831853), a1 = a0 + 1.6f;
    Com<ID2D1PathGeometry> pg;
    g.d2f->CreatePathGeometry(pg.Put());
    Com<ID2D1GeometrySink> sk;
    pg->Open(sk.Put());
    sk->BeginFigure({cx + r * cosf(a0), cy + r * sinf(a0)}, D2D1_FIGURE_BEGIN_HOLLOW);
    sk->AddArc({{cx + r * cosf(a1), cy + r * sinf(a1)}, {r, r}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL});
    sk->EndFigure(D2D1_FIGURE_END_OPEN);
    sk->Close();
    g.br->SetColor(kWhite);
    g.dc->DrawGeometry(pg.Get(), g.br.Get(), 1.6f, g.round.Get());
}
static bool PulseRow(float cx, float cy) {
    float t = (float)fmod(A.T, 1.0);
    g.br->SetColor(WithA(Acc(), 0.9f * (1 - t)));
    float k = 13 + 5 * t;
    g.dc->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - k, cy - k, cx + k, cy + k), 8 + 2 * t, 8 + 2 * t), g.br.Get(), 1.5f);
    return true;
}

// one list row: icon tile, name + status, right side drawn by the caller. Returns the hover.
static float DevRow(float x, float y, float w, int zone, int arg, int ico, bool cur, bool busy,
                     const std::wstring& name, const std::wstring& st, float alpha) {
    float hv = Hov(zone, arg);
    FillRR(x, y, w, 36, 9, White((cur ? 0.1f : 0.f) + 0.08f * hv));
    float ix = x + 7, iy = y + 5;
    FillRR(ix, iy, 26, 26, 8, cur ? Acc() : White(0.09f));
    Icon(ico, ix + 13, iy + 13, 15, cur ? D2D1::ColorF(0, 0, 0, alpha) : White(alpha), false, 2);
    if (busy) PulseRow(ix + 13, iy + 13);
    Text(name, x + 42, y + 3, w - 42 - 64, 18, 12.5f, 500, White(alpha));
    Text(st, x + 42, y + 19, w - 42 - 64, 14, 10.5f, 400, White(0.5f * alpha));
    return hv;
}

static void ListBegin(float x, float y, float w, float h) {
    A.listR = D2D1::RectF(x, y, x + w, y + h);
    A.viewH = h;
    g.dc->PushAxisAlignedClip(A.listR, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
}
static void ListEnd(float content) {
    g.dc->PopAxisAlignedClip();
    A.contentH = content;
    float maxS = std::max(0.f, content - A.viewH);
    A.scrollT = std::clamp(A.scrollT, 0.f, maxS);
    if (maxS > 0) {
        // thin scroll indicator
        const D2D1_RECT_F& r = A.listR;
        float vh = r.bottom - r.top, th = std::max(18.f, vh * vh / content);
        float ty = r.top + (vh - th) * (A.scroll / maxS);
        FillRR(r.right - 3, ty, 2.5f, th, 1.25f, White(0.22f));
    }
}
// rows fade out at the edges of a scrolled list
static float EdgeFade(float y, float h) {
    const D2D1_RECT_F& r = A.listR;
    float a = Clamp((y + h - r.top) / 14) * Clamp((r.bottom - y) / 14);
    if (A.scroll < 1 && y < r.top + 2) a = 1;
    return std::max(0.f, a);
}

// Bluetooth: every paired device in two columns, scrollable
static void DrawBt(float L, float T) {
    const SysSnap& s = A.sys;
    float x = L + 18, y = T + 44, w = 604, h = kPage[P_BT].h - 44 - 12;
    Card(x, y, w, h);
    int conn = 0;
    for (auto& d : s.devs) conn += d.conn;
    float tw = Text(L"BLUETOOTH", x + 12, y + 9, 100, 16, 11, 600, White(0.5f));
    if (s.btOn && !s.devs.empty())
        Text((conn ? std::to_wstring(conn) + Tr(L" tersambung \x00B7 ", L" connected \x00B7 ") : L"") + std::to_wstring(s.devs.size()) + Tr(L" perangkat", L" devices"),
             x + 12 + tw + 10, y + 9, 220, 16, 11, 400, White(0.4f));
    float right = x + w - 12;
    if (s.btHw) {
        Toggle(right - 30, y + 17, s.btOn, Z_BT_TG);
        right -= 42;
    }
    std::wstring b = Tr(L"Pengaturan \x2197", L"Settings \x2197");
    float bw = Measure(b, 11, 500) + 16, bh = Hov(Z_BT_SET);
    FillRR(right - bw, y + 7, bw, 20, 7, White(0.07f + 0.08f * bh));
    Text(b, right - bw, y + 7, bw, 20, 11, 500, White(0.75f + 0.25f * bh), 1);
    AddZone(right - bw, y + 7, bw, 20, Z_BT_SET);

    const wchar_t* msg = !s.btHw && s.devs.empty() ? (s.btReady ? Tr(L"Bluetooth tidak tersedia", L"Bluetooth is not available") : Tr(L"Memuat perangkat\x2026", L"Loading devices\x2026"))
                         : s.btHw && !s.btOn       ? Tr(L"Bluetooth mati", L"Bluetooth is off")
                         : !s.devs.empty()         ? nullptr
                         : s.btReady               ? Tr(L"Belum ada perangkat yang dipasangkan", L"No paired devices yet")
                                                   : Tr(L"Memuat perangkat\x2026", L"Loading devices\x2026");
    if (msg) {
        A.listR = {};
        Text(msg, x, y + h / 2 - 4, w, 20, 12, 400, White(0.45f), 1);
        return;
    }
    float lx = x + 6, ly = y + 33, lw = w - 12, lh = h - 39, cw = (lw - 8 - 6) / 2;
    ListBegin(lx, ly, lw, lh);
    int i = 0;
    for (auto& d : s.devs) {
        float rx0 = lx + (i % 2) * (cw + 6), yy = ly - A.scroll + (i / 2) * 38;
        bool busy = s.busyDev == d.container;
        float a = EdgeFade(yy, 36);
        if (yy + 36 > ly - 2 && yy < ly + lh + 2 && a > 0.02f) {
            std::wstring st = busy ? (d.conn ? Tr(L"Memutuskan\x2026", L"Disconnecting\x2026") : Tr(L"Menyambungkan\x2026", L"Connecting\x2026"))
                              : d.conn ? Tr(L"Tersambung", L"Connected") : Tr(L"Tidak tersambung", L"Not connected");
            DevRow(rx0, yy, cw, Z_BT_ROW, i, DevIcon(d.kind), d.conn && !busy, busy, d.name, st, a);
            float rx = rx0 + cw - 8;
            if (busy) {
                Spinner(rx - 6, yy + 18, 6);
            } else if (d.conn && d.bat >= 0) {
                std::wstring bt = std::to_wstring(d.bat) + L"%";
                float bwid = Measure(bt, 11, 400, true) + 2;
                Text(bt, rx - bwid, yy, bwid, 36, 11, 400, White(0.6f * a), 2, true);
                float bx = rx - bwid - 24;
                g.br->SetColor(White(0.5f * a));
                g.dc->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(bx, yy + 14, bx + 17, yy + 22), 2.5f, 2.5f), g.br.Get(), 1);
                FillRR(bx + 17.5f, yy + 16.5f, 1.5f, 3, 0.7f, White(0.5f * a));
                FillRR(bx + 1.5f, yy + 15.5f, 14 * d.bat / 100.f, 5, 1, d.bat < 20 ? Rgba(0xFF6B6B, a) : Rgba(0x3DDC97, a));
            }
            if (a > 0.6f) AddZone(rx0, std::max(yy, ly), cw, std::min(yy + 36, ly + lh) - std::max(yy, ly), Z_BT_ROW, i);
        }
        i++;
    }
    ListEnd(((i + 1) / 2) * 38.f - 2);
}

// ---------- hardware ----------
static std::wstring Num1(double v) {
    wchar_t b[32];
    swprintf(b, 32, L"%.1f", v);
    if (!g_en)
        for (wchar_t* p = b; *p; p++)
            if (*p == L'.') *p = L',';
    return b;
}
static std::wstring Rate(double bps) {
    double mb = bps / 1048576.0;
    if (mb >= 1) return Num1(mb) + L" MB/s";
    return std::to_wstring((int)lround(bps / 1024.0)) + L" KB/s";
}
static std::wstring Dur(int secs) {
    int m = secs / 60, hh = m / 60;
    m %= 60;
    return hh > 0 ? std::to_wstring(hh) + Tr(L" j ", L" h ") + std::to_wstring(m) + Tr(L" mnt", L" min")
                  : std::to_wstring(m) + Tr(L" mnt", L" min");
}
static void Spark(const std::deque<float>& v, float x, float y, float w, float h, float maxV, D2D1_COLOR_F c) {
    if (v.size() < 2) return;
    Com<ID2D1PathGeometry> line, area;
    g.d2f->CreatePathGeometry(line.Put());
    g.d2f->CreatePathGeometry(area.Put());
    Com<ID2D1GeometrySink> sl, sa;
    line->Open(sl.Put());
    area->Open(sa.Put());
    size_t n = v.size();
    float mx = maxV;
    if (mx <= 0) {
        for (float f : v) mx = std::max(mx, f);
        mx = std::max(mx * 1.15f, 1e-3f);
    }
    auto pt = [&](size_t i) {
        return D2D1::Point2F(x + w * i / (float)(60 - 1) + w * (60 - (float)n) / (60 - 1), y + h - std::min(1.f, v[i] / mx) * (h - 2));
    };
    sl->BeginFigure(pt(0), D2D1_FIGURE_BEGIN_HOLLOW);
    sa->BeginFigure({pt(0).x, y + h}, D2D1_FIGURE_BEGIN_FILLED);
    sa->AddLine(pt(0));
    for (size_t i = 1; i < n; i++) {
        sl->AddLine(pt(i));
        sa->AddLine(pt(i));
    }
    sa->AddLine({x + w, y + h});
    sl->EndFigure(D2D1_FIGURE_END_OPEN);
    sa->EndFigure(D2D1_FIGURE_END_CLOSED);
    sl->Close();
    sa->Close();
    g.br->SetColor(WithA(c, 0.14f));
    g.dc->FillGeometry(area.Get(), g.br.Get());
    g.br->SetColor(c);
    g.dc->DrawGeometry(line.Get(), g.br.Get(), 1.6f, g.round.Get());
}
static void Tile(float x, float y, float w, float h, const std::wstring& label, const std::wstring& right) {
    FillRR(x, y, w, h, 14, White(0.06f));
    Text(label, x + 11, y + 7, w - 22, 14, 10.5f, 600, White(0.5f));
    if (!right.empty()) Text(right, x + 11, y + 7, w - 22, 14, 10.5f, 500, White(0.5f), 2);
}
static void BigVal(float x, float y, const std::wstring& v, const std::wstring& unit, float size = 20) {
    float w = Text(v, x, y, 160, 26, size, 650, kWhite, 0, true);
    if (!unit.empty()) Text(unit, x + w + 3, y + 5, 120, 20, 11.5f, 500, White(0.55f));
}
static void Bar(float x, float y, float w, float f, D2D1_COLOR_F c) {
    FillRR(x, y, w, 5, 2.5f, White(0.14f));
    if (f > 0.001f) FillRR(x, y, std::max(5.f, w * Clamp(f)), 5, 2.5f, c);
}

static void DrawHw(float L, float T) {
    const HwSnap& h = A.sys.hw;
    float gx = L + 18, gy = T + 44, gap = 8, tw = (604 - 2 * gap) / 3, th = (kPage[P_HW].h - 44 - 12 - gap) / 2;
    D2D1_COLOR_F acc = Acc();
    auto tx = [&](int i) { return gx + (i % 3) * (tw + gap); };
    auto ty = [&](int i) { return gy + (i / 3) * (th + gap); };
    auto sub = [&](int i, const std::wstring& s) { Text(s, tx(i) + 11, ty(i) + th - 22, tw - 22, 16, 10.5f, 400, White(0.5f), 0, true); };
    if (!h.valid) {
        Text(Tr(L"Membaca sensor\x2026", L"Reading sensors\x2026"), L, T + 100, kPage[P_HW].w, 20, 12, 400, White(0.5f), 1);
        return;
    }
    // CPU
    Tile(tx(0), ty(0), tw, th, L"CPU", h.cores ? std::to_wstring(h.cores) + Tr(L" inti", L" cores") : L"");
    BigVal(tx(0) + 11, ty(0) + 22, std::to_wstring((int)lround(h.cpu)), L"%");
    Spark(A.hCpu, tx(0) + tw - 96, ty(0) + 26, 86, 28, 100, acc);
    sub(0, (h.ghz > 0 ? Num1(h.ghz) + L" GHz \x00B7 " : L"") + std::to_wstring(h.procs) + Tr(L" proses", L" processes"));
    // GPU
    Tile(tx(1), ty(1), tw, th, L"GPU", L"");
    Text(h.gpuName, tx(1) + 40, ty(1) + 7, tw - 51, 14, 10.5f, 500, White(0.5f), 2);
    BigVal(tx(1) + 11, ty(1) + 22, std::to_wstring((int)lround(h.gpu)), L"%");
    Spark(A.hGpu, tx(1) + tw - 96, ty(1) + 26, 86, 28, 100, Rgba(0xA78BFA));
    sub(1, h.vramTotal > 0 ? L"VRAM " + Num1(h.vramUsed / 1073741824.0) + L" / " + Num1(h.vramTotal / 1073741824.0) + L" GB" : L"");
    // RAM
    double gb = 1073741824.0;
    Tile(tx(2), ty(2), tw, th, L"RAM", h.ramTotal > 0 ? std::to_wstring((int)lround(h.ramUsed / h.ramTotal * 100)) + L"%" : L"");
    BigVal(tx(2) + 11, ty(2) + 22, Num1(h.ramUsed / gb), L"/ " + std::to_wstring((int)lround(h.ramTotal / gb)) + L" GB");
    Bar(tx(2) + 11, ty(2) + 52, tw - 22, h.ramTotal > 0 ? (float)(h.ramUsed / h.ramTotal) : 0, acc);
    sub(2, Tr(L"Tersedia ", L"Free ") + Num1((h.ramTotal - h.ramUsed) / gb) + L" GB");
    // Disk
    Tile(tx(3), ty(3), tw, th, L"DISK " + h.drive,
         std::to_wstring((int)lround(h.diskUsed / gb)) + L" / " + std::to_wstring((int)lround(h.diskTotal / gb)) + L" GB");
    BigVal(tx(3) + 11, ty(3) + 22, std::to_wstring((int)lround(h.diskAct)), Tr(L"% aktif", L"% active"));
    Bar(tx(3) + 11, ty(3) + 52, tw - 22, h.diskTotal > 0 ? (float)(h.diskUsed / h.diskTotal) : 0, Rgba(0xFFC145));
    sub(3, Tr(L"Baca ", L"Read ") + Rate(h.rd) + Tr(L" \x00B7 Tulis ", L" \x00B7 Write ") + Rate(h.wr));
    // Network
    Tile(tx(4), ty(4), tw, th, Tr(L"JARINGAN", L"NETWORK"), L"");
    Text(L"\x2193 " + Rate(h.dn), tx(4) + 11, ty(4) + 24, tw - 110, 22, 15.5f, 650, kWhite, 0, true);
    Spark(A.hNet, tx(4) + tw - 96, ty(4) + 26, 86, 28, 0, Rgba(0x3DDC97));
    sub(4, L"\x2191 " + Rate(h.up));
    // Battery / uptime
    if (h.hasBat) {
        Tile(tx(5), ty(5), tw, th, Tr(L"BATERAI", L"BATTERY"), h.charging ? Tr(L"mengisi", L"charging") : h.ac ? Tr(L"tersambung", L"plugged in") : Tr(L"baterai", L"on battery"));
        BigVal(tx(5) + 11, ty(5) + 22, std::to_wstring(h.bat), L"%");
        if (h.charging) Icon(I_BOLT, tx(5) + 11 + Measure(std::to_wstring(h.bat), 20, 650, true) + 26, ty(5) + 34, 13, Rgba(0x3DDC97), true);
        Bar(tx(5) + 11, ty(5) + 52, tw - 22, h.bat / 100.f, h.bat < 20 ? Rgba(0xFF6B6B) : Rgba(0x3DDC97));
        std::wstring left = h.charging && h.fullSecs > 0 ? Tr(L"Penuh \x00B1 ", L"Full in \x00B1 ") + Dur(h.fullSecs)
                            : !h.ac && h.batSecs > 0 ? Tr(L"Sisa \x00B1 ", L"Left \x00B1 ") + Dur(h.batSecs) : L"";
        sub(5, left + (left.empty() ? L"" : L" \x00B7 ") + Tr(L"nyala ", L"up ") + Dur((int)h.uptime));
    } else {
        Tile(tx(5), ty(5), tw, th, Tr(L"NYALA", L"UPTIME"), L"");
        BigVal(tx(5) + 11, ty(5) + 22, std::to_wstring((int)(h.uptime / 3600)), Tr(L"jam ", L"h ") + std::to_wstring((int)fmod(h.uptime / 60, 60)) + Tr(L" mnt", L" min"));
        sub(5, Tr(L"sejak Windows menyala", L"since Windows started"));
    }
}

static void DrawPage(int p, float L, float T) {
    switch (p) {
        case P_SETTINGS: DrawSettings(L, T); break;
        case P_MUSIC: DrawMusic(L, T); break;
        case P_SHELF: DrawShelf(L, T); break;
        case P_PRAYER: DrawPrayer(L, T); break;
        case P_TASKS: DrawTasks(L, T); break;
        case P_BT: DrawBt(L, T); break;
        case P_HW: DrawHw(L, T); break;
    }
}

// ---------- boot greeting ----------
static const double HELLO_LEN = 5.6;
static std::wstring GreetText() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    int h = st.wHour;
    std::wstring g = h < 11 ? Tr(L"Selamat pagi", L"Good morning") : h < 15 ? Tr(L"Selamat siang", L"Good afternoon") : h < 18 ? Tr(L"Selamat sore", L"Good afternoon") : Tr(L"Selamat malam", L"Good evening");
    return g_set.helloName.empty() ? g : g + L", " + g_set.helloName;
}
// outline of the greeting word in a handwriting font (the stroke is drawn in like a pen)
static void BuildHelloGeo() {
    A.helloGeo.Reset();
    std::wstring word = g_set.hello == HELLO_CUSTOM ? g_set.helloText : L"hello";
    Com<IDWriteFontCollection> fc;
    g.dw->GetSystemFontCollection(fc.Put());
    if (!fc) return;
    Com<IDWriteFontFace> face;
    for (const wchar_t* fam : {L"Segoe Script", L"Ink Free", L"Segoe Print", L"Segoe UI"}) {
        UINT32 idx;
        BOOL ex = FALSE;
        if (FAILED(fc->FindFamilyName(fam, &idx, &ex)) || !ex) continue;
        Com<IDWriteFontFamily> ff;
        Com<IDWriteFont> f;
        if (SUCCEEDED(fc->GetFontFamily(idx, ff.Put())) &&
            SUCCEEDED(ff->GetFirstMatchingFont(DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STRETCH_NORMAL, DWRITE_FONT_STYLE_NORMAL, f.Put())) &&
            SUCCEEDED(f->CreateFontFace(face.Put())))
            break;
    }
    if (!face) return;
    std::vector<UINT32> cps;
    for (size_t i = 0; i < word.size(); i++) {
        UINT32 c = word[i];
        if (IS_HIGH_SURROGATE(word[i]) && i + 1 < word.size()) c = 0x10000 + ((c - 0xD800) << 10) + (word[++i] - 0xDC00);
        cps.push_back(c);
    }
    std::vector<UINT16> gi(cps.size());
    face->GetGlyphIndices(cps.data(), (UINT32)cps.size(), gi.data());
    DWRITE_FONT_METRICS fm{};
    face->GetMetrics(&fm);
    std::vector<DWRITE_GLYPH_METRICS> gm(gi.size());
    face->GetDesignGlyphMetrics(gi.data(), (UINT32)gi.size(), gm.data(), FALSE);
    float em = 64;
    float total = 0;
    for (auto& m : gm) total += m.advanceWidth * em / fm.designUnitsPerEm;
    if (total > 440) em *= 440 / total, total = 440;
    std::vector<float> adv(gi.size());
    for (size_t i = 0; i < gi.size(); i++) adv[i] = gm[i].advanceWidth * em / fm.designUnitsPerEm;
    Com<ID2D1PathGeometry> pg;
    g.d2f->CreatePathGeometry(pg.Put());
    Com<ID2D1GeometrySink> sk;
    pg->Open(sk.Put());
    face->GetGlyphRunOutline(em, gi.data(), adv.data(), nullptr, (UINT32)gi.size(), FALSE, FALSE, sk.Get());
    sk->Close();
    D2D1_RECT_F b{};
    pg->GetBounds(nullptr, &b);
    A.helloBox = b;
    float len = 1;
    pg->ComputeLength(nullptr, &len);
    A.helloLen = std::max(1.f, len);
    A.helloGeo = std::move(pg);
}
static void PlayHello() {
    if (g_set.hello == HELLO_OFF || !g.d2f) return;
    BuildHelloGeo();
    A.helloSub = GreetText();
    A.helloT0 = Now();
    A.open = false;
    A.dirty = true;
}
static void DrawHello(const Geo& G, double t) {
    if (!A.helloGeo) return;
    float draw = Clamp((float)(t - 0.45) / 2.1f), fill = Clamp((float)(t - 2.2) / 0.6f), sub = Clamp((float)(t - 2.7) / 0.5f);
    float ease = 1 - powf(1 - draw, 2.2f);
    const D2D1_RECT_F& b = A.helloBox;
    float bw = b.right - b.left, cx = CX, cy = G.dy + G.h / 2 - 12;
    D2D1_MATRIX_3X2_F old;
    g.dc->GetTransform(&old);
    g.dc->SetTransform(D2D1::Matrix3x2F::Translation(cx - bw / 2 - b.left, cy - (b.top + b.bottom) / 2) * old);
    if (fill > 0.001f) {
        g.br->SetColor(White(fill));
        g.dc->FillGeometry(A.helloGeo.Get(), g.br.Get());
    }
    // dash lengths and offset are in stroke widths (1.3): one dash as long as the whole outline
    float L = A.helloLen / 1.3f;
    float dashes[2] = {L, L};
    Com<ID2D1StrokeStyle> ss;
    g.d2f->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                                         D2D1_LINE_JOIN_ROUND, 10, D2D1_DASH_STYLE_CUSTOM, L * (1 - ease)),
                             dashes, 2, ss.Put());
    g.br->SetColor(White(1 - 0.7f * fill));
    if (ss && ease > 0.001f) g.dc->DrawGeometry(A.helloGeo.Get(), g.br.Get(), 1.3f, ss.Get());
    g.dc->SetTransform(old);
    if (sub > 0.001f)
        Text(A.helloSub, G.x0, G.dy + G.h - 40 + 4 * (1 - sub), G.w, 20, 14, 400, White(0.75f * sub), 1);
    AddZone(G.x0, G.dy, G.w, G.h, Z_HELLO);
}

static void DrawHeader(const Geo& G) {
    float x = G.x0 + 16, y = G.dy + 8;
    for (size_t i = 0; i < g_set.pages.size(); i++) {
        int p = g_set.pages[i];
        float bx = x + i * 34;
        bool on = p == A.page;
        float hv = Hov(Z_TAB, (int)i);
        FillRR(bx, y, 30, 26, 9, White(on ? 0.15f : 0.08f * hv));
        int ico = p == P_MUSIC    ? I_MUSIC
                  : p == P_SHELF  ? I_SHELF
                  : p == P_PRAYER ? I_MOON
                  : p == P_BT   ? I_BT
                  : p == P_HW     ? I_CHIP
                                  : I_TASKS;
        Icon(ico, bx + 15, y + 13, 16, White(on ? 1.f : 0.55f + 0.45f * hv));
        AddZone(bx, y, 30, 26, Z_TAB, (int)i);
    }
    // gear: quick settings page (not one of the tabs)
    float gx = G.x1 - 16 - 30, ghv = Hov(Z_GEAR);
    bool gon = A.page == P_SETTINGS;
    FillRR(gx, y, 30, 26, 9, White(gon ? 0.15f : 0.08f * ghv));
    Icon(I_SLIDERS, gx + 15, y + 13, 16, White(gon ? 1.f : 0.55f + 0.45f * ghv));
    AddZone(gx, y, 30, 26, Z_GEAR);
    std::wstring tm = TimeShort();
    float tw = Measure(tm, 12.5f, 600, true);
    float right = gx - 8;
    Text(tm, right - tw, y, tw + 1, 26, 12.5f, 600, kWhite, 0, true);
    std::wstring dt = DateShort();
    float dw = Measure(dt, 12.5f, 400);
    Text(dt, right - tw - 6 - dw, y, dw + 1, 26, 12.5f, 400, White(0.72f));
}

static void DrawLive(const Geo& G, int act) {
    float cy = G.dy + G.h / 2, lx = G.x0 + 11, rx = G.x1 - 11;
    if (act == L_MUSIC) {
        ArtAt(lx, cy - 10, 20, 6);
        Eq(rx - 4 * 5.5f + 2.5f, cy + 7, 4, 3, 2.5f, 14, Acc());
    } else if (act == L_POMO) {
        double left = PomoLeft();
        float frac = (float)(A.pTotal > 0 ? left / A.pTotal : 0);
        g.br->SetColor(White(0.2f));
        g.dc->DrawEllipse(D2D1::Ellipse({lx + 9, cy}, 7.5f, 7.5f), g.br.Get(), 2.6f);
        if (frac > 0.002f) {
            Com<ID2D1PathGeometry> pg;
            g.d2f->CreatePathGeometry(pg.Put());
            Com<ID2D1GeometrySink> sk;
            pg->Open(sk.Put());
            float a0 = -1.5707963f, a1 = a0 + 6.2831853f * std::min(frac, 0.9999f);
            sk->BeginFigure({lx + 9 + 7.5f * cosf(a0), cy + 7.5f * sinf(a0)}, D2D1_FIGURE_BEGIN_HOLLOW);
            sk->AddArc({{lx + 9 + 7.5f * cosf(a1), cy + 7.5f * sinf(a1)}, {7.5f, 7.5f}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                        frac > 0.5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL});
            sk->EndFigure(D2D1_FIGURE_END_OPEN);
            sk->Close();
            g.br->SetColor(A.pFocus ? Acc() : Rgba(0x3DDC97));
            g.dc->DrawGeometry(pg.Get(), g.br.Get(), 2.6f, g.round.Get());
        }
        Text(MMSS(left), rx - 80, cy - 10, 80, 20, 12.5f, 600, kWhite, 2, true);
    } else if (act == L_PRAYER) {
        auto nx = pray::GetNext();
        Icon(I_MOON, lx + 7, cy, 15, Acc());
        Text(pray::Name(nx.i), lx + 20, cy - 10, 100, 20, 12.5f, 600, kWhite);
        Text(DurShort(nx.left), rx - 90, cy - 10, 90, 20, 12.5f, 600, Acc(), 2, true);
    } else if (act == L_CLOCK) {
        Text(DateShort(), lx, cy - 10, 120, 20, 12.5f, 500, White(0.7f));
        Text(TimeShort(), rx - 80, cy - 10, 80, 20, 12.5f, 600, kWhite, 2, true);
    }
}

static void DrawAlert(const Geo& G) {
    float cy = G.dy + G.h / 2, x = G.x0 + 20;
    int k = A.cur.kind;
    float age = (float)(Now() - A.alertT0);
    if (k == AK_BT_ON) {
        // device icon inside a ring that fills up to the battery level
        FillCircle(x + 20, cy, 20, White(0.12f));
        Icon(DevIcon(A.cur.dev), x + 20, cy, 21, kWhite);
        g.br->SetColor(White(0.15f));
        g.dc->DrawEllipse(D2D1::Ellipse({x + 20, cy}, 22, 22), g.br.Get(), 3);
        float f = A.cur.val > 0 ? A.cur.val / 100.f : 0;
        float e = Clamp((age - 0.25f) / 1.1f);
        e = 1 - powf(1 - e, 3);
        float frac = f * e;
        if (frac > 0.002f) {
            Com<ID2D1PathGeometry> pg;
            g.d2f->CreatePathGeometry(pg.Put());
            Com<ID2D1GeometrySink> sk;
            pg->Open(sk.Put());
            float a0 = -1.5707963f, a1 = a0 + 6.2831853f * std::min(frac, 0.9999f);
            sk->BeginFigure({x + 20 + 22 * cosf(a0), cy + 22 * sinf(a0)}, D2D1_FIGURE_BEGIN_HOLLOW);
            sk->AddArc({{x + 20 + 22 * cosf(a1), cy + 22 * sinf(a1)}, {22, 22}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                        frac > 0.5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL});
            sk->EndFigure(D2D1_FIGURE_END_OPEN);
            sk->Close();
            g.br->SetColor(f < 0.2f ? Rgba(0xFF6B6B) : Rgba(0x3DDC97));
            g.dc->DrawGeometry(pg.Get(), g.br.Get(), 3, g.round.Get());
        }
    } else if (k >= AK_BT_OFF) {
        FillRR(x, cy - 20, 40, 40, 14, White(0.12f));
        int ico = k == AK_BT_OFF ? DevIcon(A.cur.dev) : I_BT;
        Icon(ico, x + 20, cy, 21, k == AK_BT_FAIL ? Rgba(0xFF8A8A) : White(0.6f));
    } else {
        FillRR(x, cy - 20, 40, 40, 14, White(0.12f));
        int ico = k == 0 ? I_MOON : k == 1 ? I_TIMER : I_TASKS;
        Icon(ico, x + 20, cy, 22, k == 0 ? kWhite : Acc());
    }
    float tmw = A.cur.tm.empty() ? 0 : Measure(A.cur.tm, 22, 600, true) + 4;
    Text(A.cur.t1, x + 54, cy - 21, G.x1 - 20 - tmw - (x + 54) - 8, 24, 17, 650, kWhite);
    Text(A.cur.t2, x + 54, cy + 1, G.x1 - 20 - tmw - (x + 54) - 8, 18, 12, 400, White(0.7f));
    if (!A.cur.tm.empty()) Text(A.cur.tm, G.x1 - 20 - tmw, cy - 14, tmw, 28, 22, 600, kWhite, 2, true);
    AddZone(G.x0, G.dy, G.w, G.h, Z_ALERT);
}

static void DrawWave(const Geo& G, float o) {
    // soft blue -> violet light flowing along the base (prayer)
    float gh = G.h * 0.95f, bottom = G.dy + G.h, w = G.w;
    float br = 0.5f - 0.5f * cosf(6.2831853f * (float)A.T / 2.8f);
    float flow = 0.5f + 0.35f * sinf((float)A.T * 1.1f);
    struct B {
        float cx, rx, ry;
        D2D1_COLOR_F c;
    } blobs[2] = {{G.x0 + w * flow, w * 0.6f, gh * 0.9f, D2D1::ColorF(0.47f, 0.59f, 1.f, 0.95f)},
                  {G.x0 + w * (1 - flow), w * 0.4f, gh * 0.8f, D2D1::ColorF(0.67f, 0.47f, 1.f, 0.8f)}};
    for (auto& b : blobs) {
        D2D1_GRADIENT_STOP st[2] = {{0, WithA(b.c, b.c.a * o * (0.55f + 0.3f * br))}, {1, WithA(b.c, 0)}};
        Com<ID2D1GradientStopCollection> sc;
        g.dc->CreateGradientStopCollection(st, 2, sc.Put());
        Com<ID2D1RadialGradientBrush> rb;
        g.dc->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties({b.cx, bottom}, {0, 0}, b.rx, b.ry),
                                        sc.Get(), rb.Put());
        if (rb) g.dc->FillRectangle(D2D1::RectF(G.x0, bottom - gh, G.x1, bottom), rb.Get());
    }
}

// ===========================================================================
// Device
// ===========================================================================

static void GlassRelease();
static void ReleaseDevice() {
    if (g.dc) g.dc->SetTarget(nullptr);
    g.backbuf.Reset();
    for (auto& f : g.blurFx) f.Reset();
    g.shadowFx.Reset();
    g.br.Reset();
    A.artBmp.Reset();
    A.artGen = -1;
    A.shelfIcons.clear();
    A.helloGeo.Reset();
    GlassRelease();
    A.glassDirty = true;
    if (g.waitable) {
        CloseHandle(g.waitable);
        g.waitable = nullptr;
    }
    g.visual.Reset();
    g.target.Reset();
    g.dcomp.Reset();
    g.sc.Reset();
    g.dc.Reset();
    g.dev.Reset();
    g.dxgi.Reset();
    g.d3d.Reset();
}

static bool CreateContext() {
    if (g.dev) return true;
    UINT fl = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, fl, nullptr, 0, D3D11_SDK_VERSION,
                                 g.d3d.Put(), nullptr, nullptr)) &&
        FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, fl, nullptr, 0, D3D11_SDK_VERSION,
                                 g.d3d.Put(), nullptr, nullptr)))
        return false;
    if (FAILED(g.d3d->QueryInterface(IID_PPV_ARGS(g.dxgi.Put())))) return false;
    if (FAILED(g.d2f->CreateDevice(g.dxgi.Get(), g.dev.Put()))) return false;
    if (FAILED(g.dev->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, g.dc.Put()))) return false;
    g.dc->CreateSolidColorBrush(kWhite, g.br.Put());
    for (auto& f : g.blurFx) {
        g.dc->CreateEffect(CLSID_D2D1GaussianBlur, f.Put());
        if (f) f->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, (UINT32)0);  // speed
    }
    g.dc->CreateEffect(CLSID_D2D1Shadow, g.shadowFx.Put());
    g.dc->SetUnitMode(D2D1_UNIT_MODE_DIPS);
    return (bool)g.br;
}

static bool CreateBackbuffer() {
    g.dc->SetTarget(nullptr);
    g.backbuf.Reset();
    Com<IDXGISurface> surf;
    if (FAILED(g.sc->GetBuffer(0, IID_PPV_ARGS(surf.Put())))) return false;
    float dpi = 96.f * g.s;
    auto bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                                      D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), dpi, dpi);
    if (FAILED(g.dc->CreateBitmapFromDxgiSurface(surf.Get(), &bp, g.backbuf.Put()))) return false;
    g.dc->SetTarget(g.backbuf.Get());
    g.dc->SetDpi(dpi, dpi);
    return true;
}

static bool CreateSwapchain(HWND hwnd) {
    if (!CreateContext()) return false;
    Com<IDXGIFactory2> fac;
    if (FAILED(CreateDXGIFactory2(0, IID_PPV_ARGS(fac.Put())))) return false;
    DXGI_SWAP_CHAIN_DESC1 sd{};
    sd.Width = g.pw;
    sd.Height = g.ph;
    sd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    sd.SampleDesc.Count = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2;
    sd.Scaling = DXGI_SCALING_STRETCH;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    sd.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT;
    if (FAILED(fac->CreateSwapChainForComposition(g.d3d.Get(), &sd, nullptr, g.sc.Put()))) return false;
    Com<IDXGISwapChain2> sc2;
    if (SUCCEEDED(g.sc->QueryInterface(IID_PPV_ARGS(sc2.Put())))) {
        sc2->SetMaximumFrameLatency(1);
        g.waitable = sc2->GetFrameLatencyWaitableObject();
    }
    if (FAILED(DCompositionCreateDevice(g.dxgi.Get(), IID_PPV_ARGS(g.dcomp.Put()))) ||
        FAILED(g.dcomp->CreateTargetForHwnd(hwnd, TRUE, g.target.Put())) ||
        FAILED(g.dcomp->CreateVisual(g.visual.Put())) || FAILED(g.visual->SetContent(g.sc.Get())) ||
        FAILED(g.target->SetRoot(g.visual.Get())) || FAILED(g.dcomp->Commit()))
        return false;
    return CreateBackbuffer();
}

static void ResizeSwapchain() {
    if (!g.sc) return;
    g.dc->SetTarget(nullptr);
    g.backbuf.Reset();
    DXGI_SWAP_CHAIN_DESC1 d{};
    g.sc->GetDesc1(&d);
    if ((int)d.Width != g.pw || (int)d.Height != g.ph)
        g.sc->ResizeBuffers(2, g.pw, g.ph, DXGI_FORMAT_UNKNOWN, DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT);
    CreateBackbuffer();
}

// ===========================================================================
// Glass: the screen behind the notch (Windows Graphics Capture, or the wallpaper), a blur pyramid
// made with Direct2D, and a Direct3D pixel shader with the HyperGlass optical model (rounded-box
// height profile, Snell refraction with IOR 1.5, dispersion, frost, grade, rim light). The optics
// follow Rusty Files' HyperGlass and amazing-glass:
//   Copyright (c) 2026 Ozer Guzel (gelenmedya), https://github.com/gelenmedya/rustyfiles
//   Copyright (c) 2026 Ivan Tomac, https://github.com/tomacco/amazing-glass
// Both are under the MIT License:
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
// ===========================================================================

struct MatP {
    float m1[4];  // frost sigma (DIP), rim width (DIP), thickness (x rim), zoom
    float m2[4];  // dispersion, saturation, luminance, contrast
    float m3[4];  // rim light, inner shade, light angle (deg), grain
    float tint[4];
    float adapt;  // extra tint over bright backgrounds (keeps text readable)
};
static const MatP kMat[M_COUNT] = {
    {},
    {{14, 18, .55f, 1}, {0, 1.45f, .92f, .96f}, {.85f, .22f, -135, 0}, {14, 14, 20, .30f}, .35f},          // Kaca
    {{1.6f, 30, 1, 1.035f}, {.05f, 1.7f, .97f, 1.02f}, {1.25f, .42f, -135, 0}, {12, 12, 18, .18f}, .6f},  // HyperGlass
    {{26, 10, 0, 1}, {0, 1.28f, .80f, .85f}, {.55f, .08f, -135, .02f}, {30, 34, 42, .32f}, .25f},          // Akrilik
    {{16, 16, .5f, 1}, {0, 1.4f, .9f, .95f}, {.8f, .2f, -135, 0}, {0, 0, 0, .38f}, .3f},                   // Album
};
static const float kBlurLv[4] = {3, 8, 18, 36};  // blur pyramid, DIPs

static const char kGlassHlsl[] = R"(
Texture2D t0 : register(t0);
Texture2D t1 : register(t1);
Texture2D t2 : register(t2);
Texture2D t3 : register(t3);
Texture2D t4 : register(t4);
SamplerState sm : register(s0);
cbuffer C : register(b0) {
    float2 uSize;
    float2 uC;
    float2 uH;
    float uR;
    float uTop;
    float4 uM1;
    float4 uM2;
    float4 uM3;
    float4 uTint;
    float uAdapt;
    float uS;
    float uRt;
    float uE;
};
float4 VS(uint id : SV_VertexID) : SV_Position {
    float2 p = float2((id << 1) & 2, id & 2);
    return float4(p.x * 2 - 1, 1 - p.y * 2, 0, 1);
}
float sdB(float2 p, float2 h, float r, out float2 n) {
    float2 q = abs(p) - (h - r);
    float2 sg = float2(p.x >= 0 ? 1 : -1, p.y >= 0 ? 1 : -1);
    if (q.x > 0 && q.y > 0) {
        float l = length(q);
        n = q / l * sg;
        return l - r;
    }
    n = (q.x > q.y) ? float2(sg.x, 0) : float2(0, sg.y);
    return max(q.x, q.y) - r;
}
// the outline drawn by ShapeGeom: top radius uRt, bottom radius uR, concave shoulders uE
float sdS(float2 p, float lift, out float2 n) {
    float hm = min(uH.x, uH.y);
    float2 c = float2(uH.x + uE, uE - uC.y);
    float2 q = float2(abs(p.x), p.y);
    if (uE > .5 && q.y < c.y) {
        float2 v = c - q;
        float l = max(length(v), 1e-4);
        n = float2(v.x * (p.x >= 0 ? 1 : -1), v.y) / l;
        return uE - l;
    }
    return sdB(p, uH, min(max(p.y < 0 ? uRt : uR, lift), hm), n);
}
float prof(float t) {
    float q = t * (4 - t * (6 - t * (4 - t)));
    return pow(max(q, 1e-6), .25);
}
float rimShift(float t, float B, float T) {
    if (t >= 1 || T <= 0) return 0;
    float a = max(t, .001), b = min(a + .001, 1);
    float sl = (prof(b) - prof(a)) / .001 * T / B;
    float inc = atan(sl);
    float rf = asin(sin(inc) / 1.5);
    return T * tan(inc - rf);
}
float3 lv(float2 uv, float s) {
    float3 a, b;
    float f;
    if (s < 3) {
        a = t0.SampleLevel(sm, uv, 0).rgb;
        b = t1.SampleLevel(sm, uv, 0).rgb;
        f = s / 3;
    } else if (s < 8) {
        a = t1.SampleLevel(sm, uv, 0).rgb;
        b = t2.SampleLevel(sm, uv, 0).rgb;
        f = (s - 3) / 5;
    } else if (s < 18) {
        a = t2.SampleLevel(sm, uv, 0).rgb;
        b = t3.SampleLevel(sm, uv, 0).rgb;
        f = (s - 8) / 10;
    } else {
        a = t3.SampleLevel(sm, uv, 0).rgb;
        b = t4.SampleLevel(sm, uv, 0).rgb;
        f = saturate((s - 18) / 18);
    }
    return lerp(a, b, f);
}
float4 PS(float4 pos : SV_Position) : SV_Target {
    float2 sp = pos.xy;
    float2 p = sp - uC;
    float vis = min(uC.y + uH.y, 2 * uH.y);
    float B = max(2 * uS, min(uM1.y, min(uH.x, vis * lerp(.5, 1, uTop)) * .9));
    float2 n, nT;
    sdS(p, B, n);
    float D = -sdS(p, 0, nT);
    float2 nw = nT * nT;
    float ew = saturate(nw.x + nw.y * (nT.y < 0 ? 1 - uTop : 1));
    float t = saturate(D / B);
    float rim = rimShift(t, B, B * uM1.z) * ew * step(0, D);
    float2 v = -n * rim - p * (1 - 1 / uM1.w);
    float sg = uM1.x * lerp(.3, 1, smoothstep(0, 1, t));
    float3 k = float3(1 + uM2.x, 1, 1 - uM2.x);
    float3 c;
    c.r = lv((sp + v * k.r) / uSize, sg).r;
    c.g = lv((sp + v * k.g) / uSize, sg).g;
    c.b = lv((sp + v * k.b) / uSize, sg).b;
    float l = dot(c, float3(.2126, .7152, .0722));
    c = saturate(lerp(l.xxx, c, uM2.y));
    c = saturate(c * (uM2.z * uM2.w) + .5 * (1 - uM2.w));
    float bl = dot(t4.SampleLevel(sm, sp / uSize, 0).rgb, float3(.2126, .7152, .0722));
    // text stays readable: bright backgrounds are dimmed down to a ceiling (never below darker ones)
    float ceil_ = max(.2, 1 - uTint.a - uAdapt);
    float ta = clamp(max(uTint.a, 1 - ceil_ / max(bl, .01)), 0, .94);
    c = lerp(c, uTint.rgb, ta);
    if (uM3.w > 0) {
        float g = frac(52.9829189 * frac(dot(floor(sp), float2(.06711056, .00583715))));
        c = saturate(c + (g - .5) * uM3.w);
    }
    float an = radians(uM3.z);
    float fc = dot(n, float2(cos(an), sin(an)));
    float lit = pow(max(0, fc), 1.6), bk = pow(max(0, -fc), 2.2) * .55;
    float rw = 1.15 * uS, aa = saturate(D + 1);
    float ln = exp(-(D / rw) * (D / rw)) * (.22 + .78 * (lit + bk));
    float so = exp(-max(D, 0) / (.55 * B)) * .22 * (lit + .6 * bk);
    float al = min(1, (ln + so) * aa * uM3.x) * ew;
    float dz = (D - 1.6 * rw) / (.9 * rw);
    float sh = exp(-dz * dz) * uM3.y * aa * (1 - lit) * ew;
    c = lerp(c, 1, al);
    c = lerp(c, 0, sh);
    return float4(c, 1);
}
)";

struct GlassCB {
    float size[2], c[2], hh[2], r, top;
    float m1[4], m2[4], m3[4], tint[4];
    float adapt, s, rt, e;
};

struct GlassGpu {
    bool tried = false, ok = false;  // shader pipeline compiled
    Com<ID3D11DeviceContext> ctx;
    Com<ID3D11VertexShader> vs;
    Com<ID3D11PixelShader> ps;
    Com<ID3D11Buffer> cb;
    Com<ID3D11SamplerState> smp;
    Com<ID3D11RasterizerState> rs;
    int w = 0, h = 0;
    Com<ID3D11Texture2D> src, lv[4], out;
    Com<ID3D11ShaderResourceView> srcV, lvV[4];
    Com<ID3D11RenderTargetView> outR;
    Com<ID2D1Bitmap1> srcB, lvB[4], outB;
    Com<ID2D1BitmapBrush1> brush, fallback;
    Com<ID2D1Effect> blur;
    int srcKind = 0;  // 0 none, 1 wallpaper, 2 screen
    bool blurDirty = true;
};
static GlassGpu g_gl;

// screen capture of the notch's monitor (the notch itself is excluded from capture)
struct CapState {
    winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice dev{nullptr};
    WGC::GraphicsCaptureItem item{nullptr};
    WGC::Direct3D11CaptureFramePool pool{nullptr};
    WGC::GraphicsCaptureSession session{nullptr};
    winrt::event_token tok{};
    winrt::Windows::Graphics::SizeInt32 size{};
    RECT mon{};
    bool failed = false;  // retried after a display change, a device reset or a settings change
    bool never = false;   // this PC cannot capture without a border: use the wallpaper for good
    bool excluded = false, noDirty = false, fresh = false;
    double unwantedSince = 0, lastPull = 0;
};
static CapState g_cap;
static std::atomic<bool> g_capPending{false};

static void GlassReleaseTargets() {
    g_gl.brush.Reset();
    g_gl.fallback.Reset();
    g_gl.outB.Reset();
    g_gl.outR.Reset();
    g_gl.out.Reset();
    g_gl.srcB.Reset();
    g_gl.srcV.Reset();
    g_gl.src.Reset();
    for (int i = 0; i < 4; i++) {
        g_gl.lvB[i].Reset();
        g_gl.lvV[i].Reset();
        g_gl.lv[i].Reset();
    }
    g_gl.w = g_gl.h = 0;
    g_gl.srcKind = 0;
    g_gl.blurDirty = true;
}

static void CapStop() {
    try {
        if (g_cap.pool) g_cap.pool.FrameArrived(g_cap.tok);
        if (g_cap.session) g_cap.session.Close();
        if (g_cap.pool) g_cap.pool.Close();
    } catch (...) {
    }
    g_cap.session = nullptr;
    g_cap.pool = nullptr;
    g_cap.item = nullptr;
    g_capPending = false;
}

// a failure may have been temporary (monitor unplugged, driver reset): allow another try
static void CapRetry() {
    CapStop();
    g_cap.failed = g_cap.never;
}

static void GlassRelease() {
    CapStop();
    g_cap.dev = nullptr;
    GlassReleaseTargets();
    g_gl.blur.Reset();
    g_gl.vs.Reset();
    g_gl.ps.Reset();
    g_gl.cb.Reset();
    g_gl.smp.Reset();
    g_gl.rs.Reset();
    g_gl.ctx.Reset();
    g_gl.tried = g_gl.ok = false;
}

typedef HRESULT(WINAPI* D3DCompile_t)(LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO*, ID3DInclude*, LPCSTR, LPCSTR,
                                      UINT, UINT, ID3DBlob**, ID3DBlob**);

static bool GlassPipeline() {
    if (g_gl.tried) return g_gl.ok;
    g_gl.tried = true;
    if (!g.d3d) return false;
    g.d3d->GetImmediateContext(g_gl.ctx.Put());
    // capture frames arrive on another thread: serialize access to the device
    Com<ID3D10Multithread> mt;
    if (SUCCEEDED(g.d3d->QueryInterface(IID_PPV_ARGS(mt.Put())))) mt->SetMultithreadProtected(TRUE);
    HMODULE dc = LoadLibraryExW(L"d3dcompiler_47.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto compile = dc ? (D3DCompile_t)GetProcAddress(dc, "D3DCompile") : nullptr;
    if (!compile) {
        Wh_Log(L"D3dcompiler_47.dll not available, glass uses the simple blur");
        return false;
    }
    Com<ID3DBlob> vsb, psb, err;
    if (FAILED(compile(kGlassHlsl, sizeof(kGlassHlsl) - 1, "glass", nullptr, nullptr, "VS", "vs_4_0",
                       D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, vsb.Put(), err.Put())) ||
        FAILED(compile(kGlassHlsl, sizeof(kGlassHlsl) - 1, "glass", nullptr, nullptr, "PS", "ps_4_0",
                       D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, psb.Put(), err.Put()))) {
        if (err) Wh_Log(L"Shader: %S", (const char*)err->GetBufferPointer());
        return false;
    }
    if (FAILED(g.d3d->CreateVertexShader(vsb->GetBufferPointer(), vsb->GetBufferSize(), nullptr, g_gl.vs.Put())) ||
        FAILED(g.d3d->CreatePixelShader(psb->GetBufferPointer(), psb->GetBufferSize(), nullptr, g_gl.ps.Put())))
        return false;
    D3D11_BUFFER_DESC bd{};
    bd.ByteWidth = (sizeof(GlassCB) + 15) & ~15u;
    bd.Usage = D3D11_USAGE_DEFAULT;
    bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    if (FAILED(g.d3d->CreateBuffer(&bd, nullptr, g_gl.cb.Put()))) return false;
    D3D11_SAMPLER_DESC sd{};
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.MaxLOD = D3D11_FLOAT32_MAX;
    if (FAILED(g.d3d->CreateSamplerState(&sd, g_gl.smp.Put()))) return false;
    D3D11_RASTERIZER_DESC rd{};
    rd.FillMode = D3D11_FILL_SOLID;
    rd.CullMode = D3D11_CULL_NONE;
    rd.ScissorEnable = TRUE;
    rd.DepthClipEnable = TRUE;
    if (FAILED(g.d3d->CreateRasterizerState(&rd, g_gl.rs.Put()))) return false;
    g_gl.ok = true;
    return true;
}

static bool MakeTex(int w, int h, UINT bind, Com<ID3D11Texture2D>& t) {
    D3D11_TEXTURE2D_DESC td{};
    td.Width = w;
    td.Height = h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = bind;
    return SUCCEEDED(g.d3d->CreateTexture2D(&td, nullptr, t.Put()));
}
static bool WrapTex(ID3D11Texture2D* t, bool target, Com<ID2D1Bitmap1>& b) {
    Com<IDXGISurface> s;
    if (FAILED(t->QueryInterface(IID_PPV_ARGS(s.Put())))) return false;
    float dpi = 96.f * g.s;
    auto bp = D2D1::BitmapProperties1(target ? D2D1_BITMAP_OPTIONS_TARGET : D2D1_BITMAP_OPTIONS_NONE,
                                      D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), dpi, dpi);
    return SUCCEEDED(g.dc->CreateBitmapFromDxgiSurface(s.Get(), &bp, b.Put()));
}

// textures the size of the window: source, four blur levels, and the shaded glass
static bool GlassTargets() {
    if (g_gl.w == g.pw && g_gl.h == g.ph && g_gl.srcB) return true;
    GlassReleaseTargets();
    CapStop();  // a fresh session delivers a full first frame for the new size
    if (!g.d3d || !g.dc || g.pw <= 0 || g.ph <= 0) return false;
    const UINT rw = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    if (!MakeTex(g.pw, g.ph, rw, g_gl.src) || !WrapTex(g_gl.src.Get(), true, g_gl.srcB) ||
        FAILED(g.d3d->CreateShaderResourceView(g_gl.src.Get(), nullptr, g_gl.srcV.Put())))
        return false;
    for (int i = 0; i < 4; i++)
        if (!MakeTex(g.pw, g.ph, rw, g_gl.lv[i]) || !WrapTex(g_gl.lv[i].Get(), true, g_gl.lvB[i]) ||
            FAILED(g.d3d->CreateShaderResourceView(g_gl.lv[i].Get(), nullptr, g_gl.lvV[i].Put())))
            return false;
    if (g_gl.ok) {
        if (!MakeTex(g.pw, g.ph, rw, g_gl.out) || !WrapTex(g_gl.out.Get(), false, g_gl.outB) ||
            FAILED(g.d3d->CreateRenderTargetView(g_gl.out.Get(), nullptr, g_gl.outR.Put())))
            return false;
        g.dc->CreateBitmapBrush(g_gl.outB.Get(), nullptr, nullptr, g_gl.brush.Put());
    }
    g.dc->CreateBitmapBrush(g_gl.lvB[2].Get(), nullptr, nullptr, g_gl.fallback.Put());
    if (!g_gl.blur) {
        g.dc->CreateEffect(CLSID_D2D1GaussianBlur, g_gl.blur.Put());
        if (g_gl.blur) g_gl.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
    }
    g_gl.w = g.pw;
    g_gl.h = g.ph;
    return (bool)g_gl.blur;
}

// wallpaper slice under the window -> source texture
static void GlassFromWallpaper() {
    A.glassDirty = false;
    if (!GlassTargets()) return;
    std::vector<uint32_t> px;
    int w = 0, h = 0;
    RenderImageRegion(ComputeDispRect(A.mon), A.win, px, w, h);
    for (auto& p : px) p |= 0xFF000000u;
    if (w != g_gl.w || h != g_gl.h) return;
    g_gl.ctx ? (void)0 : g.d3d->GetImmediateContext(g_gl.ctx.Put());
    g_gl.ctx->UpdateSubresource(g_gl.src.Get(), 0, nullptr, px.data(), w * 4, 0);
    g_gl.srcKind = 1;
    g_gl.blurDirty = true;
}

static bool CapStart() {
    if (g_cap.session) return true;
    if (g_cap.failed || !g_capAccess || !g.dxgi) return false;
    try {
        if (g_capDenied || !WGC::GraphicsCaptureSession::IsSupported()) {
            g_cap.failed = g_cap.never = true;
            return false;
        }
        if (!g_cap.dev) {
            typedef HRESULT(WINAPI * Create_t)(IDXGIDevice*, IInspectable**);
            auto create = (Create_t)GetProcAddress(GetModuleHandleW(L"d3d11.dll"), "CreateDirect3D11DeviceFromDXGIDevice");
            winrt::com_ptr<IInspectable> insp;
            if (!create || FAILED(create(g.dxgi.Get(), insp.put()))) {
                g_cap.failed = true;
                return false;
            }
            g_cap.dev = insp.as<winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice>();
        }
        auto interop = winrt::get_activation_factory<WGC::GraphicsCaptureItem, IGraphicsCaptureItemInterop>();
        HMONITOR hm = MonitorFromRect(&A.mon, MONITOR_DEFAULTTONEAREST);
        WGC::GraphicsCaptureItem item{nullptr};
        winrt::check_hresult(interop->CreateForMonitor(hm, winrt::guid_of<WGC::GraphicsCaptureItem>(), winrt::put_abi(item)));
        g_cap.item = item;
        g_cap.size = item.Size();
        g_cap.mon = A.mon;
        g_cap.pool = WGC::Direct3D11CaptureFramePool::CreateFreeThreaded(
            g_cap.dev, winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, g_cap.size);
        g_cap.session = g_cap.pool.CreateCaptureSession(item);
        try {
            g_cap.session.IsCursorCaptureEnabled(false);
        } catch (...) {
        }
        try {
            g_cap.session.IsBorderRequired(false);
        } catch (...) {  // Windows would frame the whole monitor in yellow
            Wh_Log(L"Borderless capture unavailable, glass uses the wallpaper");
            CapStop();
            g_cap.failed = g_cap.never = true;
            return false;
        }
        try {  // 24H2+: report what changed, and no more than ~30 frames a second
            g_cap.session.DirtyRegionMode(WGC::GraphicsCaptureDirtyRegionMode::ReportAndRender);
            g_cap.session.MinUpdateInterval(std::chrono::milliseconds(33));
        } catch (...) {
            g_cap.noDirty = true;
        }
        g_cap.tok = g_cap.pool.FrameArrived([](WGC::Direct3D11CaptureFramePool const&, winrt::Windows::Foundation::IInspectable const&) {
            if (!g_capPending.exchange(true))
                if (HWND h = g_hwnd) PostMessageW(h, WM_APP_CAP, 0, 0);
        });
        item.Closed([](WGC::GraphicsCaptureItem const&, winrt::Windows::Foundation::IInspectable const&) {
            if (HWND h = g_hwnd) PostMessageW(h, WM_APP_CAPEND, 0, 0);
        });
        g_cap.session.StartCapture();
        g_cap.fresh = true;
        return true;
    } catch (...) {
        Wh_Log(L"Screen capture unavailable, glass uses the wallpaper");
        CapStop();
        g_cap.failed = true;
        return false;
    }
}

// What a captured frame changed: 0 = nothing near us, 1 = under the window but away from the visible
// notch (keep the copy fresh, no redraw), 2 = behind the visible notch. Frames report their dirty
// regions on Windows 11 24H2+; older systems count every frame as a change.
static int CapFrameTouch(const WGC::Direct3D11CaptureFrame& f) {
    if (g_cap.noDirty) return 2;
    try {
        LONG ox = A.win.left - g_cap.mon.left, oy = A.win.top - g_cap.mon.top;
        RECT win{ox, oy, ox + A.win.right - A.win.left, oy + A.win.bottom - A.win.top}, vis = A.rgn, self, x;
        OffsetRect(&vis, ox, oy);
        self = vis;
        InflateRect(&vis, (int)(24 * g.s), (int)(24 * g.s));  // the blur reads a little around the notch
        int touch = 0;
        for (auto const& r : f.DirtyRegions()) {
            RECT d{r.X, r.Y, r.X + r.Width, r.Y + r.Height};
            // our own Present is reported as a change of exactly the notch's region, although the
            // notch is excluded from the picture: reacting to it would redraw forever
            if (labs(d.left - self.left) <= 2 && labs(d.top - self.top) <= 2 && labs(d.right - self.right) <= 2 &&
                labs(d.bottom - self.bottom) <= 2)
                continue;
            if (IntersectRect(&x, &d, &vis)) return 2;
            if (IntersectRect(&x, &d, &win)) touch = 1;
        }
        return touch;
    } catch (...) {
        g_cap.noDirty = true;
        return 2;
    }
}

// newest captured frame -> source texture (the part of the monitor under the window).
// Returns true when the backdrop behind the visible notch changed.
static bool CapPull() {
    g_capPending = false;
    // GlassTargets ends the capture session when the window size changed
    if (!g_cap.pool || !GlassTargets() || !g_cap.pool) return false;
    try {
        WGC::Direct3D11CaptureFrame last{nullptr};
        int touched = g_gl.srcKind != 2 || g_cap.fresh ? 2 : 0;
        g_cap.fresh = false;
        while (auto f = g_cap.pool.TryGetNextFrame()) {
            if (touched < 2) touched = std::max(touched, CapFrameTouch(f));
            if (last) last.Close();
            last = f;
        }
        if (!last) return false;
        auto cs = last.ContentSize();
        if (cs.Width != g_cap.size.Width || cs.Height != g_cap.size.Height) {
            g_cap.size = cs;
            g_cap.pool.Recreate(g_cap.dev, winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, cs);
            touched = 2;
        }
        if (!touched) {
            last.Close();
            return false;
        }
        auto access = last.Surface().as<IDirect3DDxgiInterfaceAccess>();
        Com<ID3D11Texture2D> tex;
        if (FAILED(access->GetInterface(IID_PPV_ARGS(tex.Put())))) {
            last.Close();
            return false;
        }
        D3D11_TEXTURE2D_DESC td{};
        tex->GetDesc(&td);
        LONG ox = A.win.left - g_cap.mon.left, oy = A.win.top - g_cap.mon.top;
        D3D11_BOX box{(UINT)std::max(0L, ox), (UINT)std::max(0L, oy), 0, (UINT)std::min<LONG>(td.Width, ox + g_gl.w),
                      (UINT)std::min<LONG>(td.Height, oy + g_gl.h), 1};
        bool ok = false;
        if (box.right > box.left && box.bottom > box.top) {
            g_gl.ctx->CopySubresourceRegion(g_gl.src.Get(), 0, box.left - ox, box.top - oy, 0, tex.Get(), 0, &box);
            g_gl.srcKind = 2;
            g_gl.blurDirty = true;
            ok = true;
        }
        last.Close();
        g_cap.lastPull = Now();
        return ok && touched == 2;
    } catch (...) {
        CapStop();
        return false;
    }
}

static void GlassBlur() {
    g_gl.blurDirty = false;
    if (!g_gl.blur || !g_gl.srcB) return;
    Com<ID2D1Image> old;
    g.dc->GetTarget(old.Put());
    for (int i = 0; i < 4; i++) {
        g.dc->SetTarget(g_gl.lvB[i].Get());
        g.dc->BeginDraw();
        g.dc->SetTransform(D2D1::Matrix3x2F::Identity());
        g.dc->Clear(D2D1::ColorF(0, 0, 0, 1));
        g_gl.blur->SetInput(0, g_gl.srcB.Get());
        g_gl.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, kBlurLv[i]);
        g.dc->DrawImage(g_gl.blur.Get());
        g.dc->EndDraw();
    }
    g_gl.blur->SetInput(0, nullptr);
    g.dc->SetTarget(old.Get());
}

// shades the glass for the current shape into g_gl.out (window pixels)
static void GlassShade(const Geo& G, int mat, D2D1_COLOR_F acc, float openK) {
    const MatP& P = kMat[mat];
    float s = g.s;
    // same outline as ShapeGeom; attached to the screen edge the box continues above the screen
    bool free = G.q > 0.001f;
    float top = free ? G.dy : -40.f, bottom = G.dy + G.h;
    GlassCB cb{};
    cb.size[0] = (float)g_gl.w, cb.size[1] = (float)g_gl.h;
    cb.c[0] = CX * s, cb.c[1] = (top + bottom) / 2 * s;
    cb.hh[0] = G.w / 2 * s, cb.hh[1] = (bottom - top) / 2 * s;
    cb.r = G.r * s;
    cb.rt = free ? G.rt * s : 0.f;
    cb.e = free ? 0.f : G.E * s;
    cb.top = 1 - Clamp(G.q);
    memcpy(cb.m1, P.m1, sizeof(cb.m1));
    cb.m1[1] *= s;
    memcpy(cb.m2, P.m2, sizeof(cb.m2));
    memcpy(cb.m3, P.m3, sizeof(cb.m3));
    if (mat == M_TINT) {
        cb.tint[0] = acc.r * .45f, cb.tint[1] = acc.g * .45f, cb.tint[2] = acc.b * .45f;
    } else {
        cb.tint[0] = P.tint[0] / 255, cb.tint[1] = P.tint[1] / 255, cb.tint[2] = P.tint[2] / 255;
    }
    cb.tint[3] = std::min(.9f, P.tint[3] + (mat == M_HYPER ? .30f : .12f) * openK);
    // an open page has small text: soften what is behind the middle, the rim stays clear
    if (mat == M_HYPER) cb.m1[0] += 6.5f * openK;
    cb.adapt = P.adapt;
    cb.s = s;
    auto* c = g_gl.ctx.Get();
    c->UpdateSubresource(g_gl.cb.Get(), 0, nullptr, &cb, 0, 0);
    D3D11_VIEWPORT vp{0, 0, (float)g_gl.w, (float)g_gl.h, 0, 1};
    D3D11_RECT sc{(LONG)floorf((G.x0 - 24) * s), 0, (LONG)ceilf((G.x1 + 24) * s), (LONG)ceilf((G.dy + G.h + 2) * s)};
    sc.left = std::max(0L, sc.left), sc.right = std::min((LONG)g_gl.w, sc.right), sc.bottom = std::min((LONG)g_gl.h, sc.bottom);
    ID3D11RenderTargetView* rt = g_gl.outR.Get();
    c->OMSetRenderTargets(1, &rt, nullptr);
    c->RSSetViewports(1, &vp);
    c->RSSetScissorRects(1, &sc);
    c->RSSetState(g_gl.rs.Get());
    c->OMSetBlendState(nullptr, nullptr, 0xffffffff);
    c->OMSetDepthStencilState(nullptr, 0);
    c->IASetInputLayout(nullptr);
    c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    c->VSSetShader(g_gl.vs.Get(), nullptr, 0);
    c->PSSetShader(g_gl.ps.Get(), nullptr, 0);
    ID3D11Buffer* b = g_gl.cb.Get();
    c->PSSetConstantBuffers(0, 1, &b);
    ID3D11ShaderResourceView* srv[5] = {g_gl.srcV.Get(), g_gl.lvV[0].Get(), g_gl.lvV[1].Get(), g_gl.lvV[2].Get(), g_gl.lvV[3].Get()};
    c->PSSetShaderResources(0, 5, srv);
    ID3D11SamplerState* sm = g_gl.smp.Get();
    c->PSSetSamplers(0, 1, &sm);
    c->Draw(3, 0);
    ID3D11ShaderResourceView* none[5] = {};
    c->PSSetShaderResources(0, 5, none);
    c->OMSetRenderTargets(0, nullptr, nullptr);
}

static bool CapWanted();

// Prepares the glass for this frame. Returns the brush to fill the notch with, or null (solid).
static ID2D1Brush* GlassPrepare(const Geo& G, int mat, D2D1_COLOR_F acc, float openK) {
    if (mat == M_SOLID || !g.d3d) return nullptr;
    GlassPipeline();
    if (!GlassTargets()) return nullptr;
    if (CapWanted()) CapStart();  // frames are pulled in WM_APP_CAP
    if (g_gl.srcKind == 0 || (A.glassDirty && !(CapWanted() && g_cap.session)))
        GlassFromWallpaper();
    if (g_gl.srcKind == 0) return nullptr;
    if (g_gl.blurDirty) GlassBlur();
    if (g_gl.ok && g_gl.brush) {
        GlassShade(G, mat, acc, openK);
        return g_gl.brush.Get();
    }
    return g_gl.fallback.Get();
}

// ===========================================================================
// Frame
// ===========================================================================

static Geo g_geo, g_geoT;
static int g_act = -1;

// ---------- robot eyes ----------
// Idle cost matters here: the eyes are redrawn only while something moves. The cursor is polled
// (cheap, no drawing), and a new gaze target is taken only when the eyes would shift by a pixel.
enum { MO_NONE, MO_HAPPY, MO_SLEEP, MO_WOW };
static const double WAVE_LEN = 2.9;
static const float EYE_RX = 30, EYE_RY = 3.2f;

static bool EyesOn() {
    return g_set.eyes != EY_OFF && A.desktop && g_set.shape != SH_LINE && g_act < 0 && !A.media.playing && !A.open &&
           !A.alertOn && !A.fullscreen && A.helloT0 < 0 && A.waveT0 < 0;
}
static float Rnd(float a, float b) { return a + (b - a) * (float)rand() / RAND_MAX; }
static DWORD IdleMs() {
    LASTINPUTINFO li{sizeof(li)};
    return GetLastInputInfo(&li) ? GetTickCount() - li.dwTime : 0;
}
static void EyeMood(int m, double secs = 0) {
    A.eyeMood = m;
    A.eyeMoodEnd = secs > 0 ? Now() + secs : 0;
    A.blinkEnd = 0;
    A.et[2] = m == MO_HAPPY || m == MO_SLEEP ? 0.f : 1.f;
    A.et[3] = m == MO_HAPPY ? 1.f : m == MO_SLEEP ? -1.f : 0.f;
    A.et[4] = m == MO_WOW ? 1.f : 0.f;
    if (m == MO_HAPPY || m == MO_SLEEP) A.et[0] = A.et[1] = 0;
    A.dirty = true;
}
static void EyeAim(float x, float y) {
    if (fabsf(x - A.et[0]) * EYE_RX < 1 && fabsf(y - A.et[1]) * EYE_RY < 0.6f) return;
    A.et[0] = x, A.et[1] = y;
    A.dirty = true;
}
// Looks at the cursor, blinks, falls asleep and wakes up. Called from the message loop.
static void EyePoll(double now) {
    if (now < A.eyePollAt) return;
    if (!EyesOn()) {
        A.eyePollAt = now + 0.25;
        return;
    }
    if (IdleMs() > 60000) {
        if (A.eyeMood != MO_SLEEP) EyeMood(MO_SLEEP);
        A.eyePollAt = now + 0.4;
        return;
    }
    if (A.eyeMood == MO_SLEEP) {
        EyeMood(MO_NONE);
        A.blinkAt = now + 0.35;
        A.blinkTwice = true;
    }
    POINT c{};
    GetCursorPos(&c);
    if (c.x != A.eyeCur.x || c.y != A.eyeCur.y) A.eyeCur = c, A.eyeMoved = now;
    A.eyePollAt = now + (now - A.eyeMoved < 3 ? 0.033 : 0.1);
    if (A.eyeMood != MO_NONE) return;
    float dx = c.x - (A.win.left + CX * g.s), dy = c.y - (A.win.top + (g_geo.dy + g_geo.h / 2) * g.s);
    bool look = g_set.eyes == EY_FOLLOW ||
                hypotf(std::max(0.f, fabsf(dx) - g_geo.w / 2 * g.s), dy) < 230 * g.s;
    if (look) {
        auto f = [](float n, float s) { return (n < 0 ? -1.f : 1.f) * std::min(1.f, powf(fabsf(n) / std::max(1.f, s), 0.65f)); };
        EyeAim(f(dx, (A.mon.right - A.mon.left) / 2.f), f(dy, (A.mon.bottom - A.mon.top) * 0.6f));
        A.lookEnd = 0;
    } else if (A.lookEnd > 0) {
        if (now >= A.lookEnd) A.lookEnd = 0, A.lookAt = now + Rnd(7, 13);
    } else if (A.lookAt > 0 && now >= A.lookAt) {
        A.lookEnd = now + Rnd(0.7f, 1.3f);  // a glance to the side
        EyeAim(Rnd(0.35f, 1) * (rand() & 1 ? 1 : -1), Rnd(-0.6f, 0.8f));
    } else {
        if (A.lookAt == 0) A.lookAt = now + Rnd(7, 13);
        EyeAim(0, 0);
    }
    if (A.blinkAt == 0) A.blinkAt = now + Rnd(4, 7);
    if (now >= A.blinkAt && A.blinkEnd == 0) {
        A.et[2] = 0;
        A.blinkEnd = now + 0.085;
        A.dirty = true;
    }
}
// 2 = lids / wave (vsync), 1 = gaze (~30 fps), 0 = still
static int EyeMode() {
    if (A.waveT0 >= 0 || A.dragOpenAt > 0) return 2;
    if (A.EYE.x < 0.01f && !EyesOn()) return 0;
    if (A.blinkEnd > 0) return 2;
    for (int i = 2; i < 5; i++)
        if (A.ev[i] != A.et[i]) return 2;
    return A.ev[0] != A.et[0] || A.ev[1] != A.et[1] || A.eyeMoodEnd > 0 ? 1 : 0;
}
static bool IsFullscreenOnMonitor();
static void OpenNow();
static void StartWave() {
    A.open = false;
    A.openAt = 0;
    A.waveT0 = Now();
    A.dirty = true;
}
static void EyeTick(double now, float dt) {
    if (A.waveEvery != g_set.robotEvery) A.waveEvery = g_set.robotEvery, A.waveAt = now + g_set.robotEvery * 60.0;
    if (g_set.robotEvery > 0 && now >= A.waveAt) {
        A.waveAt = now + g_set.robotEvery * 60.0;
        // stay away while something else matters or nobody is there; a missed wave is not made up for
        bool busy = A.open || A.mouseIn || A.alertOn || !A.alerts.empty() || A.helloT0 >= 0 || A.dragHot || A.fullscreen ||
                    A.media.playing || A.pRun || (g_set.live == L_AUTO && g_act == L_PRAYER);
        if (g_set.eyes != EY_OFF && !busy && IdleMs() < 60000 && !IsFullscreenOnMonitor()) StartWave();
    }
    if (A.waveT0 >= 0) {
        double a = now - A.waveT0;
        if (a > WAVE_LEN || A.open || A.alertOn || A.helloT0 >= 0) {
            A.waveT0 = -1;
            EyeMood(MO_NONE);
        } else {
            bool smile = a > 0.6 && a < 2.1;
            if (A.eyeMood != (smile ? MO_HAPPY : MO_NONE)) EyeMood(smile ? MO_HAPPY : MO_NONE);
            A.et[0] = A.et[1] = 0;
        }
    }
    if (A.eyeMoodEnd > 0 && now >= A.eyeMoodEnd) EyeMood(MO_NONE);
    if (A.blinkEnd > 0 && now >= A.blinkEnd) {
        A.blinkEnd = 0;
        if (A.eyeMood == MO_NONE) A.et[2] = 1;
        A.blinkAt = now + (A.blinkTwice ? 0.2 : Rnd(4, 7));
        A.blinkTwice = A.blinkTwice ? false : rand() % 7 == 0;
        if (A.blinkTwice) A.blinkAt = now + 0.2, A.blinkTwice = false;
    }
    if (A.dragOpenAt > 0 && now >= A.dragOpenAt) {
        A.dragOpenAt = 0;
        if (A.dragHot) OpenNow();
    }
    static const float k[5] = {13, 13, 32, 18, 18};
    bool seen = A.EYE.x > 0.01f || A.waveT0 >= 0 || EyesOn();
    for (int i = 0; i < 5; i++) {
        float d = A.et[i] - A.ev[i];
        A.ev[i] = !seen || fabsf(d) < 0.006f ? A.et[i] : A.ev[i] + d * (1 - expf(-dt * k[i]));
    }
}
static D2D1_COLOR_F EyeColor() { return Mix(Acc(), kWhite, 0.5f); }
static void DrawEyes(float cx, float cy, float z, float rx) {
    D2D1_COLOR_F c = EyeColor();
    float gx = A.ev[0], big = A.ev[4];
    for (int side = -1; side <= 1; side += 2) {
        float near_ = 1 + side * gx * 0.13f;  // the eye on the side of the gaze is a little larger
        float w = (9 + big * 2.5f) * z * near_, h = (15 + big * 3) * z * near_ * Clamp(A.ev[2]);
        float x = cx + gx * rx + side * (10.5f + big) * z, y = cy + A.ev[1] * EYE_RY * z;
        if (h > 3.4f * z) {
            FillRR(x - w / 2, y - h / 2, w, h, std::min(w, h) / 2 * (0.82f + 0.18f * big), c);
            continue;
        }
        float b = A.ev[3] * 4.2f * z, l = w * 0.56f;
        Com<ID2D1PathGeometry> pg;
        g.d2f->CreatePathGeometry(pg.Put());
        Com<ID2D1GeometrySink> sk;
        pg->Open(sk.Put());
        sk->BeginFigure({x - l, y + b * 0.5f}, D2D1_FIGURE_BEGIN_HOLLOW);
        sk->AddQuadraticBezier({{x, y - b * 1.5f}, {x + l, y + b * 0.5f}});
        sk->EndFigure(D2D1_FIGURE_END_OPEN);
        sk->Close();
        g.br->SetColor(c);
        g.dc->DrawGeometry(pg.Get(), g.br.Get(), 2.7f * z, g.round.Get());
    }
}
// eyes on the left, a hand that comes up from the edge, waves and goes down again
static void DrawRobotWave(const Geo& G, float a) {
    auto sm = [](float x) { x = Clamp(x); return x * x * (3 - 2 * x); };
    float up = sm((a - 0.25f) / 0.4f) * (1 - sm((a - 2.35f) / 0.4f)), env = sm((a - 0.5f) / 0.25f) * (1 - sm((a - 2.1f) / 0.3f));
    DrawEyes(CX - 30, G.dy + 33, 1.65f, 0);
    if (up < 0.01f) return;
    D2D1_MATRIX_3X2_F old;
    g.dc->GetTransform(&old);
    g.dc->SetTransform(D2D1::Matrix3x2F::Rotation(1 + sinf((a - 0.5f) * 3.1415927f * 3.4f) * 20 * env) *
                       D2D1::Matrix3x2F::Translation(CX + 54, G.dy + 66 + (1 - up) * 48) * old);
    D2D1_COLOR_F c = EyeColor();
    FillRR(-5.5f, -7.5f, 11, 14, 3, WithA(c, 0.45f));  // wrist
    FillRR(-10, -33, 20, 22, 8, c);                    // palm
    g.br->SetColor(c);
    const float fingers[4][4] = {{-7, -29, -9.5f, -45}, {0, -29, 0, -49}, {7, -29, 9.5f, -45}, {-8, -18, -16.5f, -26}};
    for (auto& f : fingers) g.dc->DrawLine({f[0], f[1]}, {f[2], f[3]}, g.br.Get(), 5.6f, g.round.Get());
    g.dc->SetTransform(old);
}

static void UpdateArt() {
    if (A.artGen == A.media.artGen && (A.artBmp || A.media.art.empty())) return;
    A.artGen = A.media.artGen;
    A.artBmp.Reset();
    if (A.media.art.empty() || !g.dc) return;
    auto bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                                      D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
    g.dc->CreateBitmap({ART, ART}, A.media.art.data(), ART * 4, &bp, A.artBmp.Put());
}

static void UpdateMeter(double now) {
    bool want = A.media.playing && ((A.open && A.page == P_MUSIC) || g_act == L_MUSIC);
    if (!want) {
        A.level *= 0.9f;
        return;
    }
    if (!A.meter || now - A.meterAt > 5) {
        A.meterAt = now;
        A.meter.Reset();
        Com<IMMDeviceEnumerator> en;
        Com<IMMDevice> dev;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(en.Put()))) &&
            SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, dev.Put())))
            dev->Activate(__uuidof(IAudioMeterInformation), CLSCTX_ALL, nullptr, (void**)A.meter.Put());
    }
    float p = 0;
    if (A.meter) A.meter->GetPeakValue(&p);
    A.level = std::max(p, A.level * 0.86f);
}

// Model updates that do not depend on drawing.
static void Tick(double now, float dt) {
    A.T += dt;
    // pending hover open / close
    if (A.openAt > 0 && now >= A.openAt) {
        A.openAt = 0;
        if (!g_set.pages.empty()) A.open = true;
    }
    if (A.closeAt > 0 && now >= A.closeAt) {
        A.closeAt = 0;
        if (!A.editing && !A.dragHot && !A.pressing) A.open = false;
    }
    // pomodoro
    if (A.pRun && PomoLeft() <= 0) PomoNext(true);
    // prayer crossing
    if (g_set.prayerOn) {
        if (g_set.tzAuto && now >= A.tzAt) {
            A.tzAt = now + 60;
            double tz = PcTimeZone();
            if (tz != g_set.tz) {
                g_set.tz = tz;
                pray::Invalidate();
            }
        }
        pray::CityNow cn = pray::NowAt(g_set.tz);
        pray::Refresh(cn);
        int dk = cn.y * 10000 + cn.m * 100 + cn.d;
        if (dk == A.pdLast && A.phLast >= 0) {
            for (int i = 0; i < 5; i++) {
                double t = pray::g_times.t[pray::kIdx[i]];
                if (t >= 24) t -= 24;  // Isha after midnight (far north in summer)
                // not when the time was skipped over: PC asleep, clock changed
                if (A.phLast < t && cn.h >= t && cn.h - t < 3.0 / 60) {
                    bool paused = false;
                    if (g_set.pauseMusic && A.media.playing) {
                        MediaCommand(5);
                        paused = true;
                    }
                    if (g_set.prayerAlert)
                        PushAlert(0, pray::Name(i), paused ? Tr(L"Waktunya sholat \x00B7 musik dijeda", L"Time to pray \x00B7 music paused") : Tr(L"Waktunya sholat", L"Time to pray"),
                                  HM(t), 9);
                }
            }
        }
        A.pdLast = dk;
        A.phLast = cn.h;
    }
    // task reminders + new day
    {
        SYSTEMTIME st;
        GetLocalTime(&st);
        int m = st.wHour * 60 + st.wMinute;
        if (A.lastTaskMin >= 0 && m != A.lastTaskMin) {
            NewDayTasks();
            for (auto& t : A.tasks)
                if (!t.done && t.hm == m) PushAlert(2, t.text, Tr(L"Pengingat tugas", L"Task reminder"), Pad2(m / 60) + L":" + Pad2(m % 60), 7);
        }
        A.lastTaskMin = m;
    }
    // shelf "Hapus semua"
    if (A.clipArm > 0 && now >= A.clipArm) {
        A.clipArm = 0;
        A.dirty = true;
    }
    if (A.clearArm > 0 && now >= A.clearArm) {
        A.clearArm = 0;
        A.dirty = true;
    }
    if (A.shelfClearAt > 0 && now >= A.shelfClearAt) {
        A.shelfClearAt = 0;
        for (auto& p : A.shelf) DropShelfFile(p);
        A.shelf.clear();
        A.shelfIcons.clear();
        SaveShelf();
        A.dirty = true;
    }
    // alerts
    if (A.alertOn && now >= A.alertUntil) {
        A.alertOn = false;
        if (A.cur.kind == AK_BT_ON) EyeMood(MO_HAPPY, 2.0);
    }
    // boot greeting
    if (A.helloBootAt > 0 && now >= A.helloBootAt) {
        A.helloBootAt = 0;
        PlayHello();
    }
    bool helloOn = A.helloT0 >= 0;
    if (helloOn && now - A.helloT0 > HELLO_LEN) {
        A.helloT0 = -1;
        helloOn = false;
    }
    if (!A.alertOn && !A.alerts.empty() && !helloOn) {
        A.cur = A.alerts.front();
        A.alerts.pop_front();
        A.alertOn = true;
        A.alertUntil = now + A.cur.dur;
        A.alertT0 = now;
    }
    // what the system thread should watch closely
    int want = (A.open && A.page == P_BT ? 1 : 0) | (A.open && A.page == P_HW ? 2 : 0);
    if (want != g_sysWant.exchange(want) && g_sysWake) SetEvent(g_sysWake);
    // list scrolling
    float sd = A.scrollT - A.scroll;
    A.scroll = fabsf(sd) < 0.3f ? A.scrollT : A.scroll + sd * (1 - expf(-dt * 16));
    // media level + eq
    UpdateMeter(now);
    for (int i = 0; i < 5; i++) {
        float tt = (float)A.T;
        float wob = fabsf(sinf(tt * (5.3f + i * 1.7f) + i * 1.3f) * sinf(tt * (2.1f + i * 0.6f)));
        float lv = std::min(1.f, A.level * 1.6f);
        float target = A.media.playing ? 0.25f + 0.75f * lv * (0.45f + 0.55f * wob) : 0.22f;
        if (A.media.playing && !A.meter) target = 0.35f + 0.65f * wob;
        A.eq[i] += (target - A.eq[i]) * (1 - expf(-dt * 18));
    }
    // accent
    A.accT = g_set.accentAuto ? (A.media.has && A.artBmp ? Rgba(A.media.accent) : Rgba(0x7CC4FF)) : Rgba(g_set.accent);
    A.acc = Mix(A.acc, A.accT, 1 - expf(-dt * 6));

    // targets
    g_act = Activity();
    PageDim cs = ClosedSize(g_act);
    bool alertOn = A.alertOn;
    EyeTick(now, dt);
    bool waveOn = A.waveT0 >= 0;
    // over a fullscreen app (peek / hide modes) the closed notch retracts into the top edge;
    // the cursor touching the edge (peek), an alert or a drag brings it back out
    A.tucked = A.fullscreen && g_set.fsMode != FS_SHOW && !A.open && !alertOn && !A.mouseIn && !A.dragHot &&
               !A.editing && !A.pressing && !helloOn && !waveOn;
    A.DET.t = g_set.shape == SH_NOTCH || A.tucked ? 0.f : 1.f;
    if (helloOn) {
        A.W.t = 500, A.H.t = 150;
    } else if (alertOn) {
        A.W.t = 400, A.H.t = 76;
    } else if (waveOn) {
        A.W.t = 236, A.H.t = 68;
    } else if (A.open) {
        A.W.t = kPage[A.page].w, A.H.t = kPage[A.page].h;
    } else if (A.tucked) {
        // "garis": a thin bar stays on the edge (like Nusa); "sembunyi": retract completely
        if (g_set.fsMode == FS_PEEK) A.W.t = 150, A.H.t = 5;
        else A.W.t = std::max(90.f, cs.w * 0.5f), A.H.t = 0;
    } else {
        A.W.t = cs.w, A.H.t = cs.h;
    }
    A.OPEN.t = A.open && !alertOn && !helloOn ? 1.f : 0.f;
    A.ALERT.t = alertOn ? 1.f : 0.f;
    A.WAVE.t = alertOn && A.cur.kind == 0 ? 1.f : 0.f;
    A.HELLO.t = helloOn ? 1.f : 0.f;
    A.LIVE.t = !A.open && !alertOn && !A.tucked && !helloOn && !waveOn && g_act >= 0 ? 1.f : 0.f;
    A.EYE.t = EyesOn() ? 1.f : 0.f;
    A.ROBO.t = waveOn ? 1.f : 0.f;
    for (int p = 0; p < P_COUNT; p++) A.PG[p].t = A.open && !alertOn && !helloOn && p == A.page ? 1.f : 0.f;
    std::vector<Spring*> all{&A.W, &A.H, &A.DET, &A.OPEN, &A.LIVE, &A.ALERT, &A.WAVE, &A.HELLO, &A.EYE, &A.ROBO};
    for (auto& p : A.PG) all.push_back(&p);
    int n = std::max(1, (int)ceilf(dt * 240));
    for (int i = 0; i < n; i++)
        for (auto* s : all) s->Step(dt / n);
    for (auto* s : all)
        if (s->Still()) s->Snap();
    // hover easing
    const App::Zone* z = A.mouseIn ? ZoneAt(A.mx, A.my) : nullptr;
    int hk = z ? HoverKey(z->id, z->arg) : -1;
    if (z && (z->id == Z_FILE_X || z->id == Z_TASK_X || z->id == Z_TASK_CHK)) {
        // keep the parent tile/row highlighted
        int parent = z->id == Z_FILE_X ? Z_FILE : Z_ROW;
        A.hov[HoverKey(parent, z->arg)] += (1 - A.hov[HoverKey(parent, z->arg)]) * (1 - expf(-dt * 18));
    }
    if (hk >= 0 && !A.hov.count(hk)) A.hov[hk] = 0;
    for (auto it = A.hov.begin(); it != A.hov.end();) {
        bool parentHeld = z && ((z->id == Z_FILE_X && it->first == HoverKey(Z_FILE, z->arg)) ||
                                ((z->id == Z_TASK_X || z->id == Z_TASK_CHK) && it->first == HoverKey(Z_ROW, z->arg)));
        float tgt = (it->first == hk || parentHeld) ? 1.f : 0.f;
        it->second += (tgt - it->second) * (1 - expf(-dt * 18));
        if (tgt == 0 && it->second < 0.01f) it = A.hov.erase(it);
        else ++it;
    }
    g_geo = MakeGeo(A.W.x, A.H.x, A.DET.x);
    g_geoT = MakeGeo(A.W.t, A.H.t, A.DET.t);
}

static bool Animating() {
    Spring* all[] = {&A.W, &A.H, &A.DET, &A.OPEN, &A.LIVE, &A.ALERT, &A.WAVE, &A.HELLO, &A.EYE, &A.ROBO};
    for (auto* s : all)
        if (!s->Still()) return true;
    for (auto& p : A.PG)
        if (!p.Still()) return true;
    for (auto& h : A.hov)
        if (h.second > 0.01f && h.second < 0.99f) return true;
    if (A.scroll != A.scrollT) return true;
    auto d = [](float a, float b) { return fabsf(a - b) > 0.004f; };
    if (d(A.acc.r, A.accT.r) || d(A.acc.g, A.accT.g) || d(A.acc.b, A.accT.b)) return true;
    if (A.helloT0 >= 0) return true;
    if (A.alertOn && A.cur.kind == AK_BT_ON && Now() - A.alertT0 < 1.6) return true;
    return A.alertOn && A.cur.kind == 0;
}
static bool BtBusy() {
    return A.open && A.page == P_BT && !A.sys.busyDev.empty();
}
// 2 = vsync, 1 = ~30 fps ambient (bars, caret, timers), 0 = once per second
static int FrameMode() {
    int eye = EyeMode();
    if (Animating() || A.shelfClearAt > 0 || eye == 2) return 2;
    if (eye == 1) return 1;
    if (A.clearArm > 0 || A.clipArm > 0) return 1;
    bool bars = A.media.playing && ((A.open && A.page == P_MUSIC) || (g_act == L_MUSIC && A.LIVE.x > 0.5f));
    if (bars || A.editing || A.openAt > 0 || A.closeAt > 0 || A.alertOn || BtBusy()) return 1;
    return 0;
}

static void UpdateRegion() {
    if (!A.hwnd) return;
    if (A.tucked && g_set.fsMode == FS_HIDE && A.H.x < 1.5f) {
        // fully retracted (hide mode): no input at all; the line mode keeps its normal hit area
        RECT rc{0, 0, 0, 0};
        if (EqualRect(&rc, &A.rgn)) return;
        A.rgn = rc;
        SetWindowRgn(A.hwnd, CreateRectRgnIndirect(&rc), FALSE);
        return;
    }
    float ext = std::max(g_geo.E, g_geoT.E);
    float l = std::min(g_geo.x0, g_geoT.x0) - ext - 16, r = std::max(g_geo.x1, g_geoT.x1) + ext + 16;
    float b = std::max({g_geo.dy + g_geo.h, g_geoT.dy + g_geoT.h, 8.f}) + (g_geo.q > 0.01f ? 18 : 12);
    RECT rc{(LONG)floorf(l * g.s), 0, (LONG)ceilf(r * g.s), (LONG)ceilf(std::min(b, WIN_H) * g.s)};
    if (EqualRect(&rc, &A.rgn)) return;
    A.rgn = rc;
    SetWindowRgn(A.hwnd, CreateRectRgnIndirect(&rc), FALSE);
}

// Draws a faded/blurred layer. Pages blur in like Nusa's content.
static Com<ID2D1CommandList> RecordPage(int p, float L, float T, float o) {
    Com<ID2D1CommandList> cl;
    if (FAILED(g.dc->CreateCommandList(cl.Put()))) return cl;
    Com<ID2D1Image> old;
    g.dc->GetTarget(old.Put());
    g.dc->SetTarget(cl.Get());
    g.dc->BeginDraw();
    float k = 0.97f + 0.03f * o, pcx = L + kPage[p].w / 2, pcy = T + kPage[p].h / 2;
    g.dc->SetTransform(D2D1::Matrix3x2F::Scale(k, k, {pcx, pcy}) * D2D1::Matrix3x2F::Translation(0, (1 - o) * -6));
    g_zonesOn = o > 0.6f;
    DrawPage(p, L, T);
    g_zonesOn = true;
    g.dc->EndDraw();
    g.dc->SetTarget(old.Get());
    cl->Close();
    return cl;
}

static void LayerBegin(float opacity, ID2D1Geometry* mask) {
    g.dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), mask, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                           D2D1::IdentityMatrix(), opacity, nullptr, D2D1_LAYER_OPTIONS1_NONE),
                    nullptr);
}

static bool Render() {
    if (!g.dc || !g.backbuf) return false;
    UpdateArt();
    A.zonesNext.clear();
    const Geo& G = g_geo;
    float gate = Clamp((A.H.x - 70) / 70);
    // material: the thin fullscreen line stays solid (it is too small to show glass)
    int mat = A.tucked && A.H.x < 14 ? M_SOLID : g_set.material;
    D2D1_COLOR_F acc = Acc();
    ID2D1Brush* glass = GlassPrepare(G, mat, acc, Clamp(A.OPEN.x));
    if (!glass) mat = M_SOLID;

    // prepass: pages that are fading get recorded and blurred
    Com<ID2D1CommandList> rec[P_COUNT];
    float po[P_COUNT];
    for (int p = 0; p < P_COUNT; p++) {
        po[p] = Clamp(A.PG[p].x * gate);
        if (po[p] > 0.01f && po[p] < 0.985f) rec[p] = RecordPage(p, CX - kPage[p].w / 2, G.dy, po[p]);
    }
    auto shape = ShapeGeom(G);
    // island shadow
    Com<ID2D1CommandList> shadowCl;
    float shadowA = 0.5f * Clamp(G.q) * Clamp((A.H.x - 8) / 30);
    if (shadowA > 0.01f && g.shadowFx) {
        g.dc->CreateCommandList(shadowCl.Put());
        Com<ID2D1Image> old;
        g.dc->GetTarget(old.Put());
        g.dc->SetTarget(shadowCl.Get());
        g.dc->BeginDraw();
        g.dc->SetTransform(D2D1::Matrix3x2F::Identity());
        g.br->SetColor(D2D1::ColorF(0, 0, 0, 1));
        g.dc->FillGeometry(shape.Get(), g.br.Get());
        g.dc->EndDraw();
        g.dc->SetTarget(old.Get());
        shadowCl->Close();
    }

    g.dc->BeginDraw();
    g.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    g.dc->SetTransform(D2D1::Matrix3x2F::Identity());
    if (shadowCl) {
        g.shadowFx->SetInput(0, shadowCl.Get());
        g.shadowFx->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, 7.f);
        g.shadowFx->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, shadowA));
        g.dc->DrawImage(g.shadowFx.Get(), D2D1::Point2F(0, 8));
    }
    // material
    if (!glass) {
        g.br->SetColor(D2D1::ColorF(0, 0, 0, 1));
        g.dc->FillGeometry(shape.Get(), g.br.Get());
    } else {
        g.dc->FillGeometry(shape.Get(), glass);
        if (glass == g_gl.fallback.Get()) {
            // no shader (very old GPU / missing compiler): blurred backdrop with a tint
            g.br->SetColor(mat == M_TINT ? WithA(Mix(D2D1::ColorF(0.03f, 0.03f, 0.05f), acc, 0.24f), 0.7f)
                                         : D2D1::ColorF(0.04f, 0.04f, 0.06f, 0.55f));
            g.dc->FillGeometry(shape.Get(), g.br.Get());
        }
    }
    LayerBegin(1.f, shape.Get());
    float wo = Clamp(A.WAVE.x);
    if (wo > 0.005f) DrawWave(G, wo);
    // closed live activity
    PageDim cs = ClosedSize(g_act);
    float lo = Clamp(A.LIVE.x * Clamp(1 - (A.H.x - cs.h) / 20) * Clamp(1 - fabsf(A.W.x - cs.w) / 60));
    if (lo > 0.01f && g_act >= 0) {
        LayerBegin(lo, nullptr);
        g_zonesOn = false;
        DrawLive(G, g_act);
        g_zonesOn = true;
        g.dc->PopLayer();
    }
    float eo = Clamp(A.EYE.x * Clamp(1 - (A.H.x - 32) / 20) * Clamp(1 - fabsf(A.W.x - 196) / 60));
    if (eo > 0.01f) {
        LayerBegin(eo, nullptr);
        DrawEyes(CX, G.dy + G.h / 2, 1, EYE_RX);
        g.dc->PopLayer();
    }
    float ro = Clamp(A.ROBO.x * Clamp((A.H.x - 38) / 24));
    if (ro > 0.01f) {
        LayerBegin(ro, nullptr);
        DrawRobotWave(G, A.waveT0 >= 0 ? (float)(Now() - A.waveT0) : (float)WAVE_LEN);
        g.dc->PopLayer();
    }
    float ao = Clamp(A.ALERT.x * Clamp((A.H.x - 44) / 28));
    if (ao > 0.01f) {
        LayerBegin(ao, nullptr);
        g_zonesOn = ao > 0.6f;
        DrawAlert(G);
        g_zonesOn = true;
        g.dc->PopLayer();
    }
    float hlo = Clamp(A.HELLO.x * Clamp((A.H.x - 90) / 50));
    if (hlo > 0.01f && A.helloT0 >= 0) {
        LayerBegin(hlo, nullptr);
        DrawHello(G, Now() - A.helloT0);
        g.dc->PopLayer();
    }
    float ho = Clamp(A.OPEN.x * gate);
    if (ho > 0.01f) {
        LayerBegin(ho, nullptr);
        g_zonesOn = ho > 0.6f;
        DrawHeader(G);
        g_zonesOn = true;
        g.dc->PopLayer();
    }
    for (int p = 0; p < P_COUNT; p++) {
        if (po[p] <= 0.01f) continue;
        float L = CX - kPage[p].w / 2;
        if (rec[p]) {
            auto& fx = g.blurFx[p];
            LayerBegin(po[p], nullptr);
            if (fx) {
                fx->SetInput(0, rec[p].Get());
                fx->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, (1 - po[p]) * 6.f);
                g.dc->DrawImage(fx.Get());
            } else {
                g.dc->DrawImage(rec[p].Get());
            }
            g.dc->PopLayer();
        } else {
            DrawPage(p, L, G.dy);
        }
    }
    g.dc->PopLayer();
    // rim
    // glass draws its own rim light in the shader; only a faint outline is added
    float rimA = (mat == M_SOLID ? 0.10f * G.q : glass == g_gl.fallback.Get() ? 0.22f : 0.06f) * Clamp(A.H.x / 4);
    // the fullscreen line keeps a light edge so it stays visible on dark video
    if (A.fullscreen && g_set.fsMode == FS_PEEK) rimA = std::max(rimA, 0.3f * Clamp(1 - (A.H.x - 5) / 26));
    if (rimA > 0.005f) {
        g.br->SetColor(mat == M_TINT ? WithA(acc, rimA) : White(rimA));
        g.dc->DrawGeometry(shape.Get(), g.br.Get(), 1.f);
    }
    HRESULT hr = g.dc->EndDraw();
    A.zones.swap(A.zonesNext);
    if (hr == D2DERR_RECREATE_TARGET) return false;
    return SUCCEEDED(hr);
}

// ===========================================================================
// Window
// ===========================================================================

static const wchar_t kClass[] = L"HazNotchWnd";

struct MonitorEntry {
    RECT r;
    bool primary;
};
// CALLBACK (stdcall) matters: windhawk.exe, which hosts the notch, is a 32-bit process
static BOOL CALLBACK CollectMonitor(HMONITOR hm, HDC, LPRECT, LPARAM lp) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(hm, &mi);
    ((std::vector<MonitorEntry>*)lp)->push_back({mi.rcMonitor, (mi.dwFlags & MONITORINFOF_PRIMARY) != 0});
    return TRUE;
}
static RECT PickMonitor() {
    using M = MonitorEntry;
    std::vector<M> ms;
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitor, (LPARAM)&ms);
    std::stable_sort(ms.begin(), ms.end(), [](const M& a, const M& b) {
        if (a.primary != b.primary) return a.primary;
        return a.r.left < b.r.left;
    });
    if (ms.empty()) return {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    return ms[std::min((size_t)g_set.monitor - 1, ms.size() - 1)].r;
}

static void Relayout() {
    A.mon = PickMonitor();
    UINT dx = 96, dy = 96;
    GetDpiForMonitor(MonitorFromRect(&A.mon, MONITOR_DEFAULTTOPRIMARY), MDT_EFFECTIVE_DPI, &dx, &dy);
    g.s = dx / 96.f * g_set.density;
    g.pw = (int)ceilf(WIN_W * g.s);
    g.ph = (int)ceilf(WIN_H * g.s);
    int x = A.mon.left + ((A.mon.right - A.mon.left) - g.pw) / 2;
    A.win = {x, A.mon.top, x + g.pw, A.mon.top + g.ph};
    if (A.hwnd)
        SetWindowPos(A.hwnd, HWND_TOPMOST, A.win.left, A.win.top, g.pw, g.ph, SWP_NOACTIVATE);
    ResizeSwapchain();
    A.rgn = {-1, -1, -1, -1};  // force the next UpdateRegion (an empty region is a valid state)
    A.glassDirty = true;
    A.shelfIcons.clear();
    A.dirty = true;
}

static bool ClassIs(HWND h, std::initializer_list<const wchar_t*> names) {
    wchar_t cls[128]{};
    if (GetClassNameW(h, cls, 128) <= 0) return false;
    for (auto* n : names)
        if (!_wcsicmp(cls, n)) return true;
    return false;
}

static bool IsCloaked(HWND h) {
    DWORD c = 0;
    return SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &c, sizeof(c))) && c != 0;
}

// True when the foreground window really is fullscreen on the notch's monitor: its client area
// covers the whole monitor. GetWindowRect is not enough - a maximized window's invisible resize
// borders reach past the screen, so with an auto-hidden taskbar (or a monitor without one) every
// maximized window used to count as fullscreen.
static bool IsFullscreenOnMonitor() {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == A.hwnd || fg == GetDesktopWindow() || fg == GetShellWindow()) return false;
    if (!IsWindowVisible(fg) || IsIconic(fg) || IsCloaked(fg)) return false;
    if (ClassIs(fg, {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
                     L"XamlExplorerHostIslandWindow", L"MultitaskingViewFrame", L"ForegroundStaging",
                     L"Windows.UI.Core.CoreWindow", L"LockScreenControllerProxyWindow"}))
        return false;
    if (MonitorFromWindow(fg, MONITOR_DEFAULTTONULL) != MonitorFromRect(&A.mon, MONITOR_DEFAULTTONEAREST))
        return false;
    // a maximized window fills the monitor's work area (the taskbar stays visible), so its client
    // rect never covers the whole monitor: count it on its own when the setting asks for it
    if (IsZoomed(fg)) {
        if (g_set.fsMaximized) return true;
        // a normal maximized window keeps its caption; fullscreen apps drop it
        if ((GetWindowLongW(fg, GWL_STYLE) & WS_CAPTION) == WS_CAPTION) return false;
    }
    RECT r;
    if (!GetClientRect(fg, &r)) return false;
    POINT o{0, 0};
    if (!ClientToScreen(fg, &o)) return false;
    OffsetRect(&r, o.x, o.y);
    return r.left <= A.mon.left && r.top <= A.mon.top && r.right >= A.mon.right && r.bottom >= A.mon.bottom;
}

// Shell surfaces are meant to sit above the notch (Start, flyouts, Alt+Tab, menus, tooltips).
static bool IsShellSurface(HWND h) {
    return ClassIs(h, {L"Windows.UI.Core.CoreWindow", L"Xaml_WindowedPopupClass", L"XamlExplorerHostIslandWindow",
                       L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd", L"TopLevelWindowForOverflowXamlIsland",
                       L"MultitaskingViewFrame", L"ForegroundStaging", L"Shell_InputSwitchTopLevelWindow",
                       L"Shell_LightDismissOverlay", L"NotifyIconOverflowWindow", L"TaskListThumbnailWnd",
                       L"#32768", L"tooltips_class32", L"NarratorHelperWindow", L"SysShadow"});
}

// Is the desktop what the user sees on the notch's monitor? Windows are walked front to back: an
// ordinary app window before the desktop window means no; after "show desktop" the desktop window
// itself comes first. Tool windows, overlays and shell surfaces do not count as open windows.
static BOOL CALLBACK DesktopEnum(HWND h, LPARAM lp) {
    if (!IsWindowVisible(h) || IsIconic(h)) return TRUE;
    if (h == GetShellWindow() || ClassIs(h, {L"Progman"})) return FALSE;
    LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
    if ((ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT)) && !(ex & WS_EX_APPWINDOW)) {
        // the raised desktop is a full-size WorkerW holding the icons
        return !(ClassIs(h, {L"WorkerW"}) && FindWindowExW(h, nullptr, L"SHELLDLL_DefView", nullptr));
    }
    if (ClassIs(h, {L"WorkerW"}) || IsShellSurface(h) || IsCloaked(h) || !GetWindowTextLengthW(h)) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    RECT r, x;
    if (pid == GetCurrentProcessId() || !GetWindowRect(h, &r) || !IntersectRect(&x, &r, &A.mon)) return TRUE;
    if (x.right - x.left < 80 || x.bottom - x.top < 60) return TRUE;
    *(bool*)lp = false;
    return FALSE;
}
static bool DesktopVisible() {
    bool d = true;
    EnumWindows(DesktopEnum, (LPARAM)&d);
    return d;
}

// Keeps the notch at the top of the topmost band. Fullscreen video players and games often make
// themselves topmost too; when one of them (or any other always-on-top window) covers the notch,
// raise the notch again. Shell surfaces are left alone, and a window that keeps re-raising itself
// over us is given up on for a while instead of fighting over the z-order every frame.
static void KeepOnTop(double now) {
    if (!A.hwnd || !IsWindowVisible(A.hwnd)) return;
    auto raise = [] {
        SetWindowPos(A.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    };
    if (!(GetWindowLongW(A.hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
        raise();
        return;
    }
    RECT me = A.rgn;
    if (me.right <= me.left || me.bottom <= me.top) me = {0, 0, g.pw, std::max(4, (int)(8 * g.s))};
    OffsetRect(&me, A.win.left, A.win.top);
    long area = std::max(1L, (me.right - me.left) * (me.bottom - me.top));
    long minOverlap = std::max(1L, std::min(64L, area / 8));
    DWORD self = GetCurrentProcessId();
    HWND cover = nullptr;
    for (HWND h = GetWindow(A.hwnd, GW_HWNDPREV); h; h = GetWindow(h, GW_HWNDPREV)) {
        // everything above a topmost window is topmost; a non-topmost one means we are on top
        if (!(GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_TOPMOST)) break;
        if (!IsWindowVisible(h) || IsIconic(h) || IsCloaked(h)) continue;
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == self || IsShellSurface(h)) continue;
        RECT r, x;
        if (!GetWindowRect(h, &r) || !IntersectRect(&x, &me, &r)) continue;
        if ((x.right - x.left) * (x.bottom - x.top) < minOverlap) continue;
        cover = h;
        break;
    }
    if (!cover) return;
    if (cover != A.raisedOver || (now - A.raiseT0 > 10 && now >= A.raiseBackoffUntil)) {
        A.raisedOver = cover;
        A.raiseT0 = now;
        A.raiseCount = 0;
        A.raiseBackoffUntil = 0;
    }
    if (now < A.raiseBackoffUntil) return;
    if (++A.raiseCount > 6) {
        A.raiseBackoffUntil = now + 30;  // another overlay keeps re-asserting itself: stop the tug of war
        Wh_Log(L"Another topmost window keeps covering the notch, backing off");
        return;
    }
    raise();
}

// The glass reads the screen; the notch must not see itself, so it is excluded from capture.
// That also hides it from screenshots, which is why "wallpaper only" exists.
static void UpdateAffinity() {
    if (!A.hwnd) return;
    bool want = g_set.material != M_SOLID && g_set.glassLive && !g_cap.never;
    if (want == g_cap.excluded) return;
    if (SetWindowDisplayAffinity(A.hwnd, want ? 0x11 /* WDA_EXCLUDEFROMCAPTURE */ : WDA_NONE)) {
        g_cap.excluded = want;
    } else if (want) {
        Wh_Log(L"Cannot exclude the notch from capture (%lu), glass uses the wallpaper", GetLastError());
        g_cap.failed = true;
    }
    if (!g_cap.excluded) CapStop();
}

static bool CapWanted() {
    return g_set.material != M_SOLID && g_set.glassLive && g_cap.excluded && !g_cap.failed && A.visible &&
           !A.hiddenFull && !(A.tucked && A.H.x < 14);
}

// Fullscreen state, hide/show and topmost upkeep. Runs twice a second and on every foreground
// change, independent of rendering (so a hidden notch still notices when fullscreen ends).
static void CheckScreen(double now) {
    if (g_cap.never && g_cap.excluded) UpdateAffinity();  // nothing to hide from: be visible in screenshots
    // stop capturing the screen when the glass is not shown for a while
    if (g_cap.session && !CapWanted()) {
        if (g_cap.unwantedSince == 0) g_cap.unwantedSince = now;
        else if (now - g_cap.unwantedSince > 2) CapStop();
    } else {
        g_cap.unwantedSince = 0;
    }
    if (g_cap.session && (g_cap.mon.left != A.mon.left || g_cap.mon.top != A.mon.top || g_cap.mon.right != A.mon.right))
        CapStop();  // the notch moved to another monitor
    A.fullCheckAt = now + 0.5;
    A.zCheck = false;
    bool full = g_set.fsMode != FS_SHOW && IsFullscreenOnMonitor();
    if (full != A.fullscreen) {
        A.fullscreen = full;
        A.dirty = true;
    }
    bool desk = g_set.eyes != EY_OFF && !full && DesktopVisible();
    if (desk != A.desktop) {
        A.desktop = desk;
        A.dirty = true;
    }
    // hide mode: once the notch has fully retracted into the edge, take the window away entirely
    bool hide = full && g_set.fsMode == FS_HIDE && A.tucked && A.H.x < 1.f && A.H.Still() && !A.alertOn &&
                A.alerts.empty();
    if (hide != A.hiddenFull) {
        A.hiddenFull = hide;
        if (hide) {
            ShowWindow(A.hwnd, SW_HIDE);
            A.visible = false;
            A.mouseIn = A.tracking = false;
        } else {
            A.dirty = true;  // the next Frame shows the window again, on top
        }
    }
    if (now >= A.wallCheckAt) {
        A.wallCheckAt = now + 30;
        if (g_set.material != M_SOLID && WallpaperChangedOnDisk()) {
            ResolveWallpaper();
            A.glassDirty = true;
            A.dirty = true;
        }
    }
    if (!A.hiddenFull && now >= A.topAt) {
        A.topAt = now + 0.5;
        KeepOnTop(now);
    }
}

static HWINEVENTHOOK g_fgHook = nullptr;
static void CALLBACK OnWinEvent(HWINEVENTHOOK, DWORD, HWND, LONG idObject, LONG, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW) return;
    A.zCheck = true;  // foreground changed: re-check fullscreen and z-order right away
    A.topAt = 0;
}

static void OpenNow() {
    if (!g_set.pages.empty()) {
        if (!PageEnabled(A.page)) A.page = g_set.pages[0];
        A.open = true;
        pray::Invalidate();
    }
    A.openAt = 0;
    A.closeAt = 0;
}

static void ScheduleClose(double delay) {
    if (A.editing || A.dragHot) return;
    A.openAt = 0;
    if (A.open && A.closeAt == 0) A.closeAt = Now() + delay;
}

static void CommitTask() {
    std::wstring v = A.input;
    size_t a = v.find_first_not_of(L' '), b = v.find_last_not_of(L' ');
    if (a == std::wstring::npos) return;
    v = v.substr(a, b - a + 1);
    Task t;
    // trailing "13:30" / "13.30" sets a reminder time
    size_t n = v.size();
    if (n >= 4 && iswdigit(v[n - 1]) && iswdigit(v[n - 2]) && (v[n - 3] == L':' || v[n - 3] == L'.')) {
        size_t s = n - 3;
        size_t hs = s;
        while (hs > 0 && iswdigit(v[hs - 1]) && s - hs < 2) hs--;
        if (hs < s) {
            int hh = _wtoi(v.substr(hs, s - hs).c_str()), mm = _wtoi(v.substr(s + 1).c_str());
            if (hh < 24 && mm < 60) {
                t.hm = hh * 60 + mm;
                v = v.substr(0, hs);
                while (!v.empty() && v.back() == L' ') v.pop_back();
            }
        }
    }
    if (v.empty()) return;
    t.text = v.substr(0, 120);
    A.tasks.insert(A.tasks.begin(), t);
    SaveTasks();
    A.input.clear();
}

static void EndEditing() {
    A.editing = false;
    POINT pt;
    GetCursorPos(&pt);
    RECT wr;
    GetWindowRect(A.hwnd, &wr);
    if (!PtInRect(&A.rgn, {pt.x - wr.left, pt.y - wr.top})) ScheduleClose(0.2);
}

static void OpenWindhawk() {
    // the notch runs inside windhawk.exe; starting it again brings up Windhawk's window
    wchar_t exe[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    if (n && n < MAX_PATH) ShellExecuteW(nullptr, nullptr, exe, nullptr, nullptr, SW_SHOWNORMAL);
}

static void PlayHello();
static void ApplySetting(int row, int opt) {
    if (row < 0 || row >= SET_ROWS) return;
    const SetRow& R = kSetRows[row];
    std::wstring v;
    if (R.kind == 0 || R.kind == 3) {
        if (opt >= R.n) return;
        v = R.values[opt];
    } else if (R.kind == 1) {
        v = SetCurrent(row) ? L"0" : L"1";
    } else {
        if (opt >= 7) return;
        v = kSwatchKey[opt];
    }
    SetUi(R.key, v);
    LoadSettings();
    Relayout();
    UpdateAffinity();
    A.glassDirty = true;
    A.zCheck = true;
    // picking (or picking again) a greeting shows it
    if (row == SET_HELLO && g_set.hello != HELLO_OFF) PlayHello();
    if (row == SET_ROBOT && opt > 0 && g_set.eyes != EY_OFF) StartWave();
}

static void Activate(const App::Zone& z) {
    switch (z.id) {
        case Z_GEAR:
            if (A.page == P_SETTINGS) {
                A.page = PageEnabled(A.prevPage) ? A.prevPage : g_set.pages.empty() ? P_MUSIC : g_set.pages[0];
            } else {
                A.prevPage = A.page;
                A.page = P_SETTINGS;
            }
            break;
        case Z_SET: ApplySetting(z.arg / 16, z.arg % 16); break;
        case Z_BT_TG: SysCommand(SC_BT_RADIO, A.sys.btOn ? L"0" : L"1"); break;
        case Z_BT_SET: ShellExecuteW(nullptr, nullptr, L"ms-settings:bluetooth", nullptr, nullptr, SW_SHOWNORMAL); break;
        case Z_BT_ROW:
            if (z.arg < (int)A.sys.devs.size()) {
                const BtDev& d = A.sys.devs[z.arg];
                if (A.sys.busyDev == d.container) break;
                // audio devices connect from here; other devices only from Windows' Bluetooth page
                if (d.audio) SysCommand(SC_BT_TOGGLE, d.container, d.conn ? L"0" : L"1");
                else ShellExecuteW(nullptr, nullptr, L"ms-settings:bluetooth", nullptr, nullptr, SW_SHOWNORMAL);
            }
            break;
        case Z_HELLO: A.helloT0 = -1; break;
        case Z_SET_WH:
            OpenWindhawk();
            A.open = false;
            break;
        case Z_SHELF_CLR:
            if (A.shelfClearAt > 0) break;
            if (A.clearArm > 0) {
                A.clearArm = 0;
                A.shelfClearAt = Now() + 0.28;  // tiles fade out, then the shelf empties
            } else {
                A.clearArm = Now() + 2.6;
            }
            break;
        case Z_CLIP_CLR:
            if (A.clipArm > 0) {
                A.clipArm = 0;
                A.clips.clear();
                SaveClips();
            } else {
                A.clipArm = Now() + 2.6;
            }
            break;
        case Z_TAB:
            if (z.arg < (int)g_set.pages.size()) A.page = g_set.pages[z.arg];
            break;
        case Z_MU_PLAY:
            A.optimisticPlay = !A.media.playing;
            A.optimisticUntil = Now() + 1.5;
            MediaCommand(1);
            break;
        case Z_MU_NEXT: MediaCommand(2); break;
        case Z_MU_PREV: MediaCommand(3); break;
        case Z_MU_BAR: {
            float f = Clamp((A.mx - z.r.left) / (z.r.right - z.r.left));
            A.media.pos = f * A.media.dur;
            A.media.sampleT = Now();
            MediaCommand(4, A.media.pos);
            break;
        }
        case Z_FILE:
            if (z.arg < (int)A.shelf.size())
                ShellExecuteW(nullptr, L"open", A.shelf[z.arg].c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            break;
        case Z_FILE_X:
            if (z.arg < (int)A.shelf.size()) {
                DropShelfFile(A.shelf[z.arg]);
                A.shelf.erase(A.shelf.begin() + z.arg);
                SaveShelf();
            }
            break;
        case Z_CLIP:
            if (z.arg < (int)A.clips.size()) {
                ClipItem c = A.clips[z.arg];
                A.selfCopy = true;
                CopyText(c.v);
                A.clipFlash = z.arg;
                A.clipFlashUntil = Now() + 0.9;
            }
            break;
        case Z_TASK_CHK:
        case Z_ROW:
            if (z.arg < (int)A.tasks.size()) {
                A.tasks[z.arg].done = !A.tasks[z.arg].done;
                SaveTasks();
            }
            break;
        case Z_TASK_X:
            if (z.arg < (int)A.tasks.size()) {
                A.tasks.erase(A.tasks.begin() + z.arg);
                SaveTasks();
            }
            break;
        case Z_INPUT:
            A.editing = true;
            A.caretT = Now();
            SetForegroundWindow(A.hwnd);
            SetFocus(A.hwnd);
            break;
        case Z_PO_PLAY: PomoToggle(); break;
        case Z_PO_RESET:
            A.pRun = false;
            PomoReset();
            break;
        case Z_PO_SKIP: PomoNext(false); break;
        case Z_ALERT: A.alertOn = false; break;
    }
    A.dirty = true;
}

// ---------- drag & drop into the shelf ----------
// Accepts real files (Explorer, file managers), virtual files (an image dragged out of a browser,
// attachments from mail apps) and links (an image or page URL - the image is downloaded).
static UINT g_cfDesc, g_cfContents, g_cfUrl, g_cfHtml;
static void InitDropFormats() {
    if (g_cfDesc) return;
    g_cfDesc = RegisterClipboardFormatW(CFSTR_FILEDESCRIPTORW);
    g_cfContents = RegisterClipboardFormatW(CFSTR_FILECONTENTS);
    g_cfUrl = RegisterClipboardFormatW(CFSTR_INETURLW);
    g_cfHtml = RegisterClipboardFormatW(L"HTML Format");
}
static bool HasFormat(IDataObject* d, UINT cf, DWORD tymed = TYMED_HGLOBAL) {
    FORMATETC fe{(CLIPFORMAT)cf, nullptr, DVASPECT_CONTENT, -1, tymed};
    return SUCCEEDED(d->QueryGetData(&fe));
}
static std::wstring GetTextFormat(IDataObject* d, UINT cf) {
    FORMATETC fe{(CLIPFORMAT)cf, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM sm{};
    std::wstring out;
    if (FAILED(d->GetData(&fe, &sm))) return out;
    if (auto* t = (const wchar_t*)GlobalLock(sm.hGlobal)) {
        out.assign(t, wcsnlen(t, GlobalSize(sm.hGlobal) / sizeof(wchar_t)));
        GlobalUnlock(sm.hGlobal);
    }
    ReleaseStgMedium(&sm);
    return out;
}
// data: links carry the image themselves; the others need a download, which can be turned off
static bool CanFetch(const std::wstring& u) {
    if (u.rfind(L"data:image/", 0) == 0) return true;
    return g_set.shelfDownloads && (u.rfind(L"http://", 0) == 0 || u.rfind(L"https://", 0) == 0);
}
static std::wstring HtmlDecode(std::wstring s) {
    static const std::pair<const wchar_t*, const wchar_t*> ents[] = {{L"&amp;", L"&"}, {L"&quot;", L"\""},
                                                                     {L"&#39;", L"'"}, {L"&lt;", L"<"}, {L"&gt;", L">"}};
    for (auto& e : ents)
        for (size_t p; (p = s.find(e.first)) != std::wstring::npos;) s.replace(p, wcslen(e.first), e.second);
    return s;
}
// the src of the first <img> in the CF_HTML fragment: the dragged image itself, even when it sits
// inside a link (the plain URL format would then be the link's page)
static std::wstring ImgSrcFromHtml(IDataObject* d) {
    FORMATETC fe{(CLIPFORMAT)g_cfHtml, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM sm{};
    if (FAILED(d->GetData(&fe, &sm))) return L"";
    std::string html;
    if (auto* t = (const char*)GlobalLock(sm.hGlobal)) {
        html.assign(t, strnlen(t, GlobalSize(sm.hGlobal)));
        GlobalUnlock(sm.hGlobal);
    }
    ReleaseStgMedium(&sm);
    std::string low = html;
    for (auto& c : low) c = (char)tolower((unsigned char)c);
    size_t img = low.find("<img");
    if (img == std::string::npos) return L"";
    size_t end = low.find('>', img);
    size_t src = low.find("src=", img);
    if (src == std::string::npos || (end != std::string::npos && src > end)) return L"";
    src += 4;
    char q = html[src];
    size_t a = q == '"' || q == '\'' ? src + 1 : src;
    size_t b = q == '"' || q == '\'' ? html.find(q, a) : html.find_first_of(" >", a);
    if (b == std::string::npos) return L"";
    std::string v = html.substr(a, b - a);
    int n = MultiByteToWideChar(CP_UTF8, 0, v.data(), (int)v.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, v.data(), (int)v.size(), w.data(), n);
    w = HtmlDecode(w);
    if (w.rfind(L"//", 0) == 0) w = L"https:" + w;
    return w;
}
static std::wstring DroppedUrl(IDataObject* d) {
    std::wstring u = ImgSrcFromHtml(d);
    if (CanFetch(u)) return u;
    u = GetTextFormat(d, g_cfUrl);
    if (CanFetch(u)) return u;
    u = GetTextFormat(d, CF_UNICODETEXT);
    while (!u.empty() && iswspace(u.back())) u.pop_back();
    while (!u.empty() && iswspace(u.front())) u.erase(0, 1);
    return CanFetch(u) && u.find_first_of(L" \r\n\t") == std::wstring::npos ? u : L"";
}
static bool CanTakeDrop(IDataObject* d) {
    if (!d || !PageEnabled(P_SHELF)) return false;
    InitDropFormats();
    return HasFormat(d, CF_HDROP) || HasFormat(d, g_cfDesc) || !DroppedUrl(d).empty();
}
// files a browser put in %TEMP% for the drag disappear when it exits: keep a copy instead
static std::wstring KeepDroppedFile(const std::wstring& path) {
    wchar_t tmp[MAX_PATH];
    DWORD n = GetTempPathW(MAX_PATH, tmp);
    std::wstring t(tmp, n);
    if (!t.empty() && t.back() == L'\\') t.pop_back();
    wchar_t longTmp[MAX_PATH];
    if (GetLongPathNameW(t.c_str(), longTmp, MAX_PATH)) t = longTmp;
    if (!InDir(path, t) || (GetFileAttributesW(path.c_str()) & FILE_ATTRIBUTE_DIRECTORY)) return path;
    std::wstring dir = ShelfDir();
    if (dir.empty()) return path;
    std::wstring dst = UniquePath(dir, path.substr(path.rfind(L'\\') + 1));
    return CopyFileW(path.c_str(), dst.c_str(), TRUE) ? dst : path;
}
static int TakeRealFiles(IDataObject* d) {
    FORMATETC fe{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM sm{};
    if (FAILED(d->GetData(&fe, &sm))) return 0;
    int added = 0;
    if (HDROP hd = (HDROP)GlobalLock(sm.hGlobal)) {
        UINT n = DragQueryFileW(hd, 0xFFFFFFFF, nullptr, 0);
        for (UINT i = n; i-- > 0;) {
            wchar_t buf[MAX_PATH * 2];
            if (DragQueryFileW(hd, i, buf, ARRAYSIZE(buf))) {
                AddShelf(KeepDroppedFile(buf));
                added++;
            }
        }
        GlobalUnlock(sm.hGlobal);
    }
    ReleaseStgMedium(&sm);
    return added;
}
static int TakeVirtualFiles(IDataObject* d) {
    FORMATETC fe{(CLIPFORMAT)g_cfDesc, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM sm{};
    if (FAILED(d->GetData(&fe, &sm))) return 0;
    std::wstring dir = ShelfDir();
    int added = 0;
    auto* g = (FILEGROUPDESCRIPTORW*)GlobalLock(sm.hGlobal);
    if (g && !dir.empty()) {
        for (UINT i = g->cItems; i-- > 0;) {
            const FILEDESCRIPTORW& f = g->fgd[i];
            if ((f.dwFlags & FD_ATTRIBUTES) && (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
            std::wstring name = f.cFileName;
            name = SafeFileName(name.substr(name.find_last_of(L"\\/") + 1));
            FORMATETC fc{(CLIPFORMAT)g_cfContents, nullptr, DVASPECT_CONTENT, (LONG)i, TYMED_HGLOBAL | TYMED_ISTREAM};
            STGMEDIUM cm{};
            if (FAILED(d->GetData(&fc, &cm))) continue;
            std::wstring path = UniquePath(dir, name);
            bool ok = false;
            if (cm.tymed == TYMED_ISTREAM && cm.pstm) {
                ok = WriteStream(path, cm.pstm);
            } else if (cm.tymed == TYMED_HGLOBAL && cm.hGlobal) {
                size_t sz = GlobalSize(cm.hGlobal);
                if (f.dwFlags & FD_FILESIZE)
                    sz = (size_t)std::min<uint64_t>(sz, ((uint64_t)f.nFileSizeHigh << 32) | f.nFileSizeLow);
                if (void* b = GlobalLock(cm.hGlobal)) {
                    ok = sz > 0 && WriteBytes(path, b, sz);
                    GlobalUnlock(cm.hGlobal);
                }
            }
            ReleaseStgMedium(&cm);
            if (ok) {
                MarkFromInternet(path);
                AddShelf(FixImageExt(path));
                added++;
            }
        }
    }
    if (g) GlobalUnlock(sm.hGlobal);
    ReleaseStgMedium(&sm);
    return added;
}
static bool TakeUrl(IDataObject* d) {
    std::wstring u = DroppedUrl(d);
    if (u.empty()) return false;
    if (u.rfind(L"data:", 0) == 0) {
        std::wstring p = SaveDataUrl(u);
        if (p.empty()) return false;
        AddShelf(p);
        return true;
    }
    // downloading can take a while: do it off the UI thread, the file joins the shelf when done
    auto* arg = new std::wstring(u);
    HANDLE t = CreateThread(nullptr, 0, DownloadThread, arg, 0, nullptr);
    if (!t) {
        delete arg;
        return false;
    }
    CloseHandle(t);
    return true;
}

struct DropTarget final : IDropTarget {
    LONG ref = 1;
    Com<IDropTargetHelper> helper;
    bool files = false;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** pv) override {
        if (riid == IID_IUnknown || riid == IID_IDropTarget) {
            *pv = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *pv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&ref); }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG r = InterlockedDecrement(&ref);
        if (!r) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* d, DWORD, POINTL pt, DWORD* eff) override {
        files = CanTakeDrop(d);
        *eff = files ? DROPEFFECT_COPY : DROPEFFECT_NONE;
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->DragEnter(A.hwnd, d, &p, *eff);
        }
        if (files) {
            A.page = P_SHELF;
            A.dragHot = true;
            if (EyesOn()) {  // a surprised look first, then the shelf opens
                EyeMood(MO_WOW, 0.7);
                A.dragOpenAt = Now() + 0.4;
            } else {
                OpenNow();
            }
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD, POINTL pt, DWORD* eff) override {
        *eff = files ? DROPEFFECT_COPY : DROPEFFECT_NONE;
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->DragOver(&p, *eff);
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragLeave() override {
        if (helper) helper->DragLeave();
        A.dragHot = false;
        A.dragOpenAt = 0;
        ScheduleClose(0.35);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* d, DWORD, POINTL pt, DWORD* eff) override {
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->Drop(d, &p, *eff);
        }
        A.dragHot = false;
        A.dragOpenAt = 0;
        bool ok = false;
        if (files) {
            // real files first; a browser's image comes as a virtual file, a link as a URL to fetch
            ok = TakeRealFiles(d) > 0 || TakeVirtualFiles(d) > 0 || TakeUrl(d);
            if (ok) SaveShelf();
        }
        *eff = ok ? DROPEFFECT_COPY : DROPEFFECT_NONE;
        A.dirty = true;
        return S_OK;
    }
};
static DropTarget* g_drop = nullptr;

static void StartDragOut(int i) {
    if (i >= (int)A.shelf.size()) return;
    std::wstring path = A.shelf[i];
    Com<IShellItem> it;
    Com<IDataObject> data;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(it.Put()))) ||
        FAILED(it->BindToHandler(nullptr, BHID_DataObject, IID_PPV_ARGS(data.Put()))))
        return;
    A.pressing = false;
    ReleaseCapture();
    SetTimer(A.hwnd, 2, 16, nullptr);  // keep animating during the modal drag loop
    DWORD eff = DROPEFFECT_NONE;  // never a move: the file may be the user's only copy
    HRESULT hr = SHDoDragDrop(A.hwnd, data.Get(), nullptr, DROPEFFECT_COPY | DROPEFFECT_LINK, &eff);
    KillTimer(A.hwnd, 2);
    if (hr == DRAGDROP_S_DROP && eff != DROPEFFECT_NONE) {
        auto p = std::find(A.shelf.begin(), A.shelf.end(), path);
        if (p != A.shelf.end()) A.shelf.erase(p);
        SaveShelf();
    }
    ScheduleClose(0.3);
}

static void Frame();
static void CapTake(double now);

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEMOVE: {
            A.mx = GET_X_LPARAM(lp) / g.s;
            A.my = GET_Y_LPARAM(lp) / g.s;
            if (!A.tracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                A.tracking = true;
            }
            A.mouseIn = true;
            A.closeAt = 0;
            // from the retracted edge strip, wait a little longer so a stray flick to the top
            // of a fullscreen video does not throw the notch open
            if (!A.open && !g_set.clickOpen && A.openAt == 0)
                A.openAt = Now() + (A.fullscreen && g_set.fsMode == FS_PEEK ? 0.22 : 0.09);
            if (A.pressing && A.downId == Z_FILE && (fabsf(A.mx - A.downX) > 5 || fabsf(A.my - A.downY) > 5)) {
                int arg = A.downArg;
                A.downId = -1;
                StartDragOut(arg);
            }
            A.dirty = true;
            return 0;
        }
        case WM_MOUSELEAVE:
            A.tracking = false;
            A.mouseIn = false;
            A.openAt = 0;
            ScheduleClose(0.26);
            A.dirty = true;
            return 0;
        case WM_SETCURSOR: {
            const App::Zone* z = A.mouseIn ? ZoneAt(A.mx, A.my) : nullptr;
            SetCursor(LoadCursorW(nullptr, z ? (z->id == Z_INPUT ? IDC_IBEAM : IDC_HAND) : IDC_ARROW));
            return TRUE;
        }
        case WM_LBUTTONDOWN: {
            A.mx = GET_X_LPARAM(lp) / g.s;
            A.my = GET_Y_LPARAM(lp) / g.s;
            if (!A.open && !A.alertOn) {
                OpenNow();
                return 0;
            }
            const App::Zone* z = ZoneAt(A.mx, A.my);
            A.downId = z ? z->id : -1;
            A.downArg = z ? z->arg : 0;
            A.downX = A.mx, A.downY = A.my;
            A.pressing = true;
            SetCapture(hwnd);
            if (A.editing && (!z || z->id != Z_INPUT)) A.editing = false;
            return 0;
        }
        case WM_LBUTTONUP: {
            A.mx = GET_X_LPARAM(lp) / g.s;
            A.my = GET_Y_LPARAM(lp) / g.s;
            bool was = A.pressing;
            A.pressing = false;
            ReleaseCapture();
            const App::Zone* z = ZoneAt(A.mx, A.my);
            if (was && z && z->id == A.downId && z->arg == A.downArg) Activate(*z);
            A.downId = -1;
            A.dirty = true;
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (A.open && A.page == P_BT) {
                // over a list that overflows: scroll the list instead of switching pages
                POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
                ScreenToClient(hwnd, &pt);
                float x = pt.x / g.s, y = pt.y / g.s;
                const D2D1_RECT_F& r = A.listR;
                if (x >= r.left && x < r.right && y >= r.top && y < r.bottom && A.contentH > A.viewH + 1) {
                    A.scrollT = std::clamp(A.scrollT - GET_WHEEL_DELTA_WPARAM(wp) / 120.f * 38.f, 0.f, A.contentH - A.viewH);
                    A.wheelAcc = 0;
                    A.dirty = true;
                    return 0;
                }
            }
            if (!A.open || A.page == P_SETTINGS || g_set.pages.size() < 2) return 0;
            A.wheelAcc += GET_WHEEL_DELTA_WPARAM(wp);
            auto& pg = g_set.pages;
            int i = (int)(std::find(pg.begin(), pg.end(), A.page) - pg.begin());
            while (abs(A.wheelAcc) >= 120) {
                int step = A.wheelAcc > 0 ? -1 : 1;
                A.wheelAcc -= A.wheelAcc > 0 ? 120 : -120;
                i = std::clamp(i + step, 0, (int)pg.size() - 1);
            }
            A.page = pg[i];
            A.dirty = true;
            return 0;
        }
        case WM_CHAR: {
            if (!A.editing) return 0;
            wchar_t c = (wchar_t)wp;
            A.caretT = Now();
            if (c == 13) {
                CommitTask();
            } else if (c == 27) {
                A.input.clear();
                A.editing = false;
                EndEditing();
            } else if (c == 8) {
                if (!A.input.empty()) {
                    A.input.pop_back();
                    if (!A.input.empty() && IS_HIGH_SURROGATE(A.input.back())) A.input.pop_back();
                }
            } else if (c == 127) {  // ctrl+backspace
                while (!A.input.empty() && A.input.back() == L' ') A.input.pop_back();
                while (!A.input.empty() && A.input.back() != L' ') A.input.pop_back();
            } else if (c == 22) {  // ctrl+v
                if (OpenClipboard(hwnd)) {
                    if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
                        if (auto* p = (const wchar_t*)GlobalLock(h)) {
                            std::wstring s(p, wcsnlen(p, 200));
                            GlobalUnlock(h);
                            size_t nl = s.find_first_of(L"\r\n");
                            if (nl != std::wstring::npos) s.resize(nl);
                            A.input += s;
                        }
                    }
                    CloseClipboard();
                }
            } else if (c >= 32) {
                A.input += c;
            }
            if (A.input.size() > 120) A.input.resize(120);
            A.dirty = true;
            return 0;
        }
        case WM_KILLFOCUS:
            if (A.editing) {
                A.editing = false;
                EndEditing();
            }
            return 0;
        case WM_MOUSEACTIVATE:
            return A.editing ? MA_ACTIVATE : MA_NOACTIVATE;
        case WM_CLIPBOARDUPDATE:
            ReadClipboard();
            return 0;
        case WM_TIMER:
            if (wp == 2) Frame();
            return 0;
        case WM_APP_MEDIA: {
            std::lock_guard<std::mutex> l(g_mediaM);
            A.media = g_mediaShared;
            A.dirty = true;
            return 0;
        }
        case WM_APP_SHELFADD: {
            std::unique_ptr<std::wstring> p((std::wstring*)lp);
            AddShelf(*p);
            SaveShelf();
            A.dirty = true;
            return 0;
        }
        case WM_APP_BTSETTINGS:
            ShellExecuteW(nullptr, nullptr, L"ms-settings:bluetooth", nullptr, nullptr, SW_SHOWNORMAL);
            return 0;
        case WM_APP_SYS: {
            std::vector<SysAlert> al;
            {
                std::lock_guard<std::mutex> l(g_sysM);
                A.sys = g_sysShared;
                al.swap(g_sysAlerts);
            }
            for (auto& a : al) {
                bool rich = a.kind == AK_BT_ON;
                PushAlert(a.kind, a.t1, a.t2, a.tm, rich ? 4.2 : 3.2, a.val, a.dev);
            }
            if (A.sys.hwGen != A.hwGen && A.sys.hw.valid) {
                A.hwGen = A.sys.hwGen;
                auto push = [](std::deque<float>& d, float v) {
                    d.push_back(v);
                    while (d.size() > 60) d.pop_front();
                };
                push(A.hCpu, A.sys.hw.cpu);
                push(A.hGpu, A.sys.hw.gpu);
                push(A.hNet, (float)(A.sys.hw.dn / 1048576.0));
            }
            if (A.open && (A.page == P_BT || A.page == P_HW)) A.dirty = true;
            if (!al.empty()) A.dirty = true;
            if (g_capAccess && CapWanted() && !g_cap.session) A.dirty = true;
            return 0;
        }
        case WM_APP_CAP:
            // only a change under the notch needs a new frame (avoids re-rendering on every
            // screen update elsewhere)
            // Before Windows 11 24H2 every screen update counts as a change, our own included.
            if (g_cap.noDirty && Now() < A.capNext) A.capWait = true;
            else CapTake(Now());
            return 0;
        case WM_APP_RELOAD: {
            Settings old;
            old = g_set;
            LoadSettings();
            CapRetry();
            UpdateAffinity();
            pray::Invalidate();
            A.phLast = -1;  // a new city is not a prayer time that was just reached
            if (!g_set.clipEnabled) {
                A.clips.clear();
                ForgetClips();
            }
            if (!g_set.pages.empty() && !PageEnabled(A.page)) A.page = g_set.pages[0];
            SaveClips();  // writes the file, or removes it when the history is no longer kept
            if (old.focus != g_set.focus || old.shortBreak != g_set.shortBreak || old.longBreak != g_set.longBreak ||
                old.rounds != g_set.rounds) {
                A.pRun = false;
                PomoReset();
            }
            Relayout();
            return 0;
        }
        case WM_APP_CAPEND:
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            CapRetry();
            Relayout();
            A.glassDirty = true;
            return 0;
        case WM_SETTINGCHANGE:
            if (wp == SPI_SETDESKWALLPAPER) {
                ResolveWallpaper();
                A.glassDirty = true;
                A.dirty = true;
            }
            return 0;
        case WM_CLOSE:
            // only the mod itself may close the notch, not Alt+F4
            if (g_stop) DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            RemoveClipboardFormatListener(hwnd);
            RevokeDragDrop(hwnd);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void CapTake(double now) {
    A.capWait = false;
    if (g_cap.noDirty) A.capNext = now + (A.open ? 1.0 / 15 : 0.25);
    if (CapPull()) A.capFrame = true;
}

static void Frame() {
    if (A.hiddenFull) return;
    double now = Now();
    float dt = A.last > 0 ? (float)std::min(0.05, now - A.last) : 1.f / 60;
    A.last = now;
    A.lastTick = now;
    Tick(now, dt);
    UpdateRegion();
    if (g.waitable) WaitForSingleObjectEx(g.waitable, 100, TRUE);
    bool ok = Render();
    if (ok) {
        HRESULT hr = g.sc->Present(1, 0);
        if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) ok = false;
    }
    if (!ok) {
        ReleaseDevice();
        if (CreateSwapchain(A.hwnd)) CapRetry();
        A.dirty = true;
        A.retryAt = Now() + 0.5;  // a persistent failure must not become a busy loop
        return;
    }
    if (!A.visible) {
        // (re)appear at the top of the topmost band, not wherever the hidden window was left
        SetWindowPos(A.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
        A.visible = true;
        A.topAt = 0;
    }
    A.lastRender = now;
    A.dirty = false;
    A.capFrame = false;
}

static void RunLoop() {
    MSG msg;
    while (true) {
        double now = Now();
        if (A.zCheck || now >= A.fullCheckAt) CheckScreen(now);
        if (!A.hiddenFull) EyePoll(now);
        double wait;
        if (A.hiddenFull) {
            // nothing is drawn; keep timers, prayer times and reminders ticking once a second
            if (now - A.lastTick >= 1.0) {
                float dt = (float)std::min(0.05, now - A.last);
                A.last = A.lastTick = now;
                Tick(now, dt);
                A.fullCheckAt = 0;  // an alert may have to bring the notch back
                continue;
            }
            wait = std::min(A.fullCheckAt, A.lastTick + 1.0) - now;
        } else {
            int mode = FrameMode();
            wait = 0;
            if (!A.dirty && mode != 2) {
                if (mode == 1 || A.capFrame) wait = std::max(0.0, 1.0 / 30 - (now - A.lastRender));
                else wait = std::max(0.0, 1.0 - (now - A.lastRender));
            }
            wait = std::min(wait, A.fullCheckAt - now);
            if (EyesOn()) wait = std::min(wait, A.eyePollAt - now);
            if (A.capWait) wait = std::min(wait, A.capNext - now);
            if (now < A.retryAt) wait = A.retryAt - now;
        }
        if (wait > 0.001)
            MsgWaitForMultipleObjectsEx(0, nullptr, (DWORD)(wait * 1000), QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_stop) return;
        if (A.hiddenFull) continue;
        now = Now();
        if (now < A.retryAt) continue;
        if (A.capWait && now >= A.capNext) CapTake(now);
        int mode = FrameMode();
        if (A.dirty || mode == 2 || ((mode == 1 || A.capFrame) && now - A.lastRender >= 1.0 / 30 - 0.002) ||
            now - A.lastRender >= 1.0 - 0.002)
            Frame();
    }
}

static bool InitFactories() {
    LARGE_INTEGER f;
    QueryPerformanceFrequency(&f);
    g_qpf = (double)f.QuadPart;
    D2D1_FACTORY_OPTIONS fo{};
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1), &fo,
                                 reinterpret_cast<void**>(g.d2f.Put()))) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(g.dw.Put()))) ||
        FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(g.wic.Put()))))
        return false;
    g.d2f->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                                         D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND),
                             nullptr, 0, g.round.Put());
    g.dw->CreateTypography(g.tnum.Put());
    if (g.tnum) g.tnum->AddFontFeature({DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
    Com<IDWriteFontCollection> fc;
    g.dw->GetSystemFontCollection(fc.Put());
    UINT32 idx;
    BOOL exists = FALSE;
    if (fc && SUCCEEDED(fc->FindFamilyName(L"Segoe UI Variable Text", &idx, &exists)) && exists)
        g.family = L"Segoe UI Variable Text";
    return true;
}

static void InitState() {
    LoadTasks();
    LoadShelf();
    CleanShelfDir();
    LoadClips();
    NewDayTasks();
    PomoReset();
    if (!g_set.pages.empty()) A.page = g_set.pages[0];
    g_cfExclude = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
    g_cfHistory = RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");
    g_cfIgnore = RegisterClipboardFormatW(L"Clipboard Viewer Ignore");
}

static HANDLE g_thread = nullptr;
static DWORD g_threadId = 0;

// When the user signed in, as FILETIME ticks (0 = unknown). Unlike the uptime, this also restarts
// after a shutdown with Fast Startup.
static ULONGLONG SignInTime() {
    LPWSTR p = nullptr;
    DWORD n = 0;
    ULONGLONG t = 0;
    if (WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION, WTSSessionInfo, &p, &n) && p) {
        if (n >= sizeof(WTSINFOW)) t = (ULONGLONG)((WTSINFOW*)p)->LogonTime.QuadPart;
        WTSFreeMemory(p);
    }
    return t;
}

// The greeting plays once per sign-in: within 20 minutes of it, and not again after the mod
// restarts in the same session.
static void BootHello() {
    if (g_set.hello == HELLO_OFF) return;
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULONGLONG now100 = ((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime, in = SignInTime();
    if (!in) in = now100 - GetTickCount64() * 10000;
    if (now100 > in + 20ull * 60 * 10000000) return;
    int key = (int)(in / 600000000 % 2000000000ull);
    if (abs(Wh_GetIntValue(UserKey(L"helloBoot").c_str(), 0) - key) <= 1) return;
    Wh_SetIntValue(UserKey(L"helloBoot").c_str(), key);
    A.helloBootAt = Now() + 1.2;
}

static DWORD WINAPI ThreadProc(void*) {
    // single instance is guaranteed by the tool-mod mutex in Wh_ModInit
    HRESULT ole = OleInitialize(nullptr);
    if (InitFactories()) {
        LoadSettings();
        InitState();
        ResolveWallpaper();

        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = WndProc;
        wc.hInstance = reinterpret_cast<HINSTANCE>(&__ImageBase);
        wc.lpszClassName = kClass;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        RegisterClassExW(&wc);

        A.mon = PickMonitor();
        A.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP,
                                 kClass, L"Haz-Notch", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
        if (A.hwnd) {
            Relayout();
            if (CreateSwapchain(A.hwnd)) {
                g_hwnd = A.hwnd;
                g_drop = new DropTarget();
                CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(g_drop->helper.Put()));
                RegisterDragDrop(A.hwnd, g_drop);
                AddClipboardFormatListener(A.hwnd);
                g_mediaWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
                g_mediaThread = CreateThread(nullptr, 0, MediaThreadProc, nullptr, 0, nullptr);
                g_fgHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, OnWinEvent, 0, 0,
                                           WINEVENT_OUTOFCONTEXT);
                UpdateAffinity();
                g_sysWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
                g_sysThread = CreateThread(nullptr, 0, SysThreadProc, nullptr, 0, nullptr);
                BootHello();
                RunLoop();
                if (g_fgHook) {
                    UnhookWinEvent(g_fgHook);
                    g_fgHook = nullptr;
                }
                g_hwnd = nullptr;
                g_stop = true;
                if (g_mediaWake) SetEvent(g_mediaWake);
                if (g_sysWake) SetEvent(g_sysWake);
                HANDLE workers[2];
                DWORD count = 0;
                for (HANDLE h : {g_mediaThread, g_sysThread})
                    if (h) workers[count++] = h;
                if (count && WaitForMultipleObjects(count, workers, TRUE, 3000) != WAIT_OBJECT_0) {
                    // a worker is stuck in another process (media app, Bluetooth). Everything is saved
                    // already, so end here instead of releasing objects that it still uses.
                    TerminateProcess(GetCurrentProcess(), 0);
                }
                for (HANDLE* h : {&g_mediaThread, &g_sysThread, &g_mediaWake, &g_sysWake}) {
                    if (*h) CloseHandle(*h);
                    *h = nullptr;
                }
            } else {
                Wh_Log(L"Graphics init failed");
            }
            if (IsWindow(A.hwnd)) DestroyWindow(A.hwnd);
            A.hwnd = nullptr;
        }
        if (g_drop) {
            g_drop->helper.Reset();
            g_drop->Release();
            g_drop = nullptr;
        }
        GlassRelease();
        ReleaseDevice();
        A.meter.Reset();
        g_fmt.clear();
        for (auto& i : g_ico) i.Reset();
        g.tnum.Reset();
        g.round.Reset();
        g.wic.Reset();
        g.dw.Reset();
        g.d2f.Reset();
        UnregisterClassW(kClass, reinterpret_cast<HINSTANCE>(&__ImageBase));
    }
    if (SUCCEEDED(ole)) OleUninitialize();
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L"Init");
    g_stop = false;
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    if (HWND h = g_hwnd) PostMessageW(h, WM_APP_RELOAD, 0, 0);
}

void WhTool_ModUninit() {
    g_stop = true;
    if (HWND h = g_hwnd) PostMessageW(h, WM_CLOSE, 0, 0);
    if (g_threadId) PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    if (g_thread) {
        // everything is saved as it changes, so a stuck thread (a drag in progress, for example) costs nothing
        if (WaitForSingleObject(g_thread, 5000) != WAIT_OBJECT_0) TerminateProcess(GetCurrentProcess(), 0);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    Wh_Log(L"Uninit");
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
