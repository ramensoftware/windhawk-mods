// ==WindhawkMod==
// @id              darter-fast-copy
// @name            Darter Fast Copy
// @description     Faster Explorer copies and moves to another drive: many files at once and a pipelined engine for big files, ported from the Darter copy tool
// @version         1.0.5
// @author          Cukkoo
// @github          https://github.com/Cukkoo12
// @donateUrl       https://buymeacoffee.com/Cukkoo
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -lshell32 -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Darter Fast Copy

Makes copy and paste in File Explorer faster, with the engine of
[Darter](https://github.com/Cukkoo12/Darter), a fast file copy tool for Windows,
ported to C++. Nothing else needs to be installed.

Explorer copies one file at a time. This mod works like Darter does:

- **Many files at once.** Up to 16 workers on SSDs (1 or 2 on hard disks, 4 when a
  disk does not tell which it is, like some USB adapters), and
  copying starts while the folders are still being scanned. Folders with
  thousands of small files gain the most.
  On SSDs the workers spread over the folders, as Windows makes the files of one
  folder one at a time.
- **Big files (256 MB and up)** go through Darter's own engine: reader threads
  fill large aligned blocks ahead of one writer, the target is written past the
  Windows cache and its space is reserved up front. The block size and the
  number of readers follow the disks (SSD or hard disk, one disk or two).
- **Moves to another drive** are copied the same way, and the source is removed
  at the end.
- **One after another, if you like.** With the "Queue" setting, copies and moves
  that use the same disk wait for each other instead of running all at once. Off
  by default.
- Explorer's normal copy window is used, with the speed graph, Pause and Cancel.
  On Windows 10 it is the simpler progress window, without the graph.
  Pause takes effect within a block (8 to 64 MB) on big files, and when the
  current file is done on smaller ones.

## Benchmarks

| From one SSD to another | Windows | With this mod | robocopy | Gain over Windows |
|---|---|---|---|---|
| Copy 10,000 small files in 100 folders | 16.7 s | 1.0 s | 2.3 s | 16x to 19x |
| Copy 10,000 small files in one folder | 15.4 s | 1.3 s | 2.5 s | 9x to 12x |
| Move 2,000 small files in 20 folders | 6.2 s | 0.44 s | 0.56 s | 11x to 15x |
| Move 2,000 small files in one folder | 6.3 s | 0.52 s | 0.64 s | 9x to 13x |
| Copy 4 GB (4 files of 1 GB) | 40 s | 16 s | 23 s | varies, see below |
| Copy 12 GB (6 files of 2 GB) | 204 s | 218 s | 208 s | none |

Two NVMe SSDs on Windows 11, lower is better. Medians of 5 rounds, the tools in
random order. Measured outside Explorer, with a test program that runs the mod's
code, Windows' own copy, and robocopy with 16 threads.

- Small files (1 to 16 KB): all files were read once before each run, so that
  the antivirus had already seen them for every tool. The gain is given as the
  range over the rounds.
- Big files: until the data was on the disk. Here the target SSD sets the pace.
  It was 96% full, and such a drive slows down a lot in long writes. The times
  overlap: for 4 GB, Windows took 27 to 53 s, robocopy 13 to 30 s, and the mod
  7 to 35 s. For 12 GB, they took 162 to 240 s, 200 to 228 s, and 192 to 233 s.

Results depend on the disks and on antivirus settings.

## When the mod steps in

For a **copy** (Ctrl+C / Ctrl+V, Copy here, a drag to another drive) and for a
**move to another drive** (Ctrl+X / Ctrl+V) of files and folders between local
NTFS, exFAT or FAT drives.

If a copy finds files of the same name at the destination, the mod copies the
new files, and Windows then asks about the others with its usual Replace or Skip
window. When most of the files are there already, Windows does the whole copy, unless
the mod is set to skip the ones that are the same.

Everything else is left to Windows exactly as before:

- moves within one drive (instant already), moves with a name conflict, moves of
  Documents, Downloads and the like, deletes, renames
- a copy into the same folder ("- Copy" names)
- a single file under 256 MB (nothing to gain), unless it is to be verified or to keep
  its permissions
- encrypted folders, and files whose extra data (named streams) or size the
  destination cannot hold, as on FAT drives
- one operation with several destinations, or with a folder and something inside it
- zip folders, phones unless turned on, libraries that are not folders, ReFS and Dev Drive
  (block cloning there is already instant), network shares unless turned on

## Queue

With the "Queue" setting on, a copy or move starts when the ones before it that
use one of the same disks are done. Those on other disks run at the same time.
While it waits, a small window says so, and Cancel there drops it.

- Only what the mod copies or moves waits. What is left to Windows starts at once,
  and so does the part of a copy that Windows asks about.
- A paused copy keeps its place, so the ones behind it wait too.
- A waiting copy is looked at again when its turn comes. If its files or its
  destination changed so that the mod would not take it, Windows does it.

## Options, all off by default

- **Verify:** each copy is read back from the disk and compared with its source, byte
  by byte. One that differs is made again, twice at most. If it still differs, it is
  removed and reported, and a move keeps the source. Files that Windows copies are not
  compared.
- **Skip files that are there already:** those with the same name, size and modified
  time are left out without asking. Handy for updating a copy of a folder. It does not
  look at the content, and deletes nothing.
- **Continue interrupted big files:** what was copied of a file of 256 MB or more stays
  at the destination after Cancel or an error, as two hidden files, `.name.darter-tmp`
  and `.name.darter-part`. Copying the same file there again goes on from there, if its
  size and time are still the same. If you don't copy it again, delete the two files
  yourself.
- **Phones:** pasting onto and from a phone connected by USB, see below.
- **Copy permissions:** copies keep the permissions of the source, and its owner where
  Windows allows it. On NTFS only.

Skipping, continuing and permissions are for copies, not moves.

## Phones

With the setting on, the mod also does pastes onto a phone and from a phone to a
folder on the PC. The phone has to be unlocked and connected as "File transfer".

- Copy and Paste only. Cut, and dragging with the mouse, are left to Windows.
- If one of the pasted names is taken already, Windows does the whole paste.
- A file from the phone has a temporary name until it is complete, and keeps its
  modified time. Most phones give the files they receive a new time.
- Many small files get onto the phone about 6 times as fast as with Windows (204 files,
  122 MB: 10 s instead of 64 s). From the phone it takes as long as with Windows.
- With "Verify", each file is read from the phone once more and compared.
- Characters that Windows does not allow in names become `_`.
- There is no Undo for these, and the queue does not count them.

## Safety

- The mod never overwrites a file. Only Windows does, after asking.
- Big files are written under a temporary name and renamed when complete, so a
  half copy never has the real name. Cancel removes the temporary file, unless
  interrupted files are to be continued.
- When there is not enough space for all of it, the copy stops as soon as the files
  are counted.
- A move removes nothing before everything has been copied, by Windows too if some of
  it was left to it. After Cancel, or when the destination is full, the source files
  the mod copied are all still there, and what was copied so far stays at the
  destination too. Cancel while the sources are being removed keeps the rest of them.
- Then each source file is removed only if it did not change meanwhile and its
  copy has the full size and the right time. Unless the destination is a hard disk, all copies are
  written out to the disk first. Folders are removed only when empty.
- A source file that turns out to be in use or protected is given to Windows,
  which moves it with its usual questions.
- Anything Darter's engine cannot copy (a locked or protected file, a link, a
  cloud placeholder that is not on the disk, an access-denied folder) is
  handed to Windows at the end, with its usual messages and administrator
  prompt.
- Turning the mod off or updating it waits for running file operations to
  finish. Copies that wait in the queue are then done by Windows at once.

## Differences from Windows' copy

- Undo (Ctrl+Z) and Redo work as usual, except that Redo cannot repeat the move
  of a folder that was undone. To get the entry into Explorer's
  history, each copied or moved file or folder at the top is briefly renamed at
  the end. The "Undo with Ctrl+Z" setting turns this off.
- A copy or move of more than 100 separately selected files and folders gets no
  Undo entry (a folder counts as one; when copying into a folder that is there
  already, each new thing in it counts). Ctrl+Z then undoes the operation before
  it.
- Files that Windows replaced get an Undo entry of their own.
- If Explorer ends while the entry is being recorded, items can be left with a
  `.~dfc-undo` name; the mod renames them back the next time it loads.
- Folder attributes and times are copied too, after the files, and so are named
  streams of folders. As with Windows, a copy gets a new creation date and a moved
  file or folder keeps its own.
- The PC does not go to sleep during a copy, unless it is paused.

## Source

Darter, the command-line and right-click tool:
[github.com/Cukkoo12/Darter](https://github.com/Cukkoo12/Darter)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- workers: 0
  $name: Parallel copies
  $name:tr-TR: Aynı anda kopyalanan dosya sayısı
  $description: >-
    How many files are copied at the same time. 0 picks it from the disks:
    16 on SSDs, 2 with a hard disk, 1 when both sides are on one hard disk, 4
    when a disk does not tell its kind.
  $description:tr-TR: >-
    Aynı anda kaç dosyanın kopyalanacağı. 0 sayıyı disklere göre seçer: SSD'de
    16, hard disk varsa 2, iki taraf da aynı hard diskteyse 1, türünü bildirmeyen
    bir disk varsa 4.
- largeEngine: darter
  $name: Engine for files of 256 MB and more
  $name:tr-TR: 256 MB ve üzeri dosyaların motoru
  $options:
  - darter: Darter's engine (pipelined, unbuffered)
  - windows: Windows' engine
  $options:tr-TR:
  - darter: Darter'ın motoru (okuma ve yazma aynı anda, önbelleksiz)
  - windows: Windows'un motoru
- moves: true
  $name: Also speed up moves to another drive
  $name:tr-TR: Başka sürücüye taşımayı da hızlandır
  $description: >-
    A move to another drive is a copy, after which the source is removed. The
    source is only removed once everything has been copied. Moves within one
    drive are instant already and stay with Windows.
  $description:tr-TR: >-
    Başka sürücüye taşıma, kopyalayıp sonra kaynağı silmektir. Kaynak ancak her
    şey kopyalandıktan sonra silinir. Aynı sürücü içindeki taşımalar zaten
    anında biter, onları Windows yapar.
- queue: false
  $name: Queue
  $name:tr-TR: Kuyruk
  $description: >-
    Copies and moves that use the same disk wait for each other and run one after
    another, instead of all at once. Those on other disks do not wait.
  $description:tr-TR: >-
    Aynı diski kullanan kopyalama ve taşımalar hep birden çalışmak yerine
    birbirini bekler, sırayla yapılır. Başka disklerdekiler beklemez.
- skipSame: false
  $name: Skip files that are there already
  $name:tr-TR: Zaten var olan dosyaları atla
  $description: >-
    When copying into a folder that has files of the same name, those with the
    same size and modified time are skipped without asking. Windows still asks
    about the others. Not for moves.
  $description:tr-TR: >-
    Aynı adlı dosyaların olduğu bir klasöre kopyalarken, boyutu ve değiştirilme
    zamanı aynı olanlar sorulmadan atlanır. Diğerlerini Windows yine sorar.
    Taşımalarda geçerli değildir.
- verify: false
  $name: Verify after copying
  $name:tr-TR: Kopyaladıktan sonra doğrula
  $description: >-
    Reads each copy back from the disk and compares it with its source. A copy
    that differs is made again, and reported when it still does. A move keeps the
    source then. Takes longer. Files that Windows copies are not compared.
  $description:tr-TR: >-
    Her kopyayı diskten geri okuyup kaynağıyla karşılaştırır. Farklı çıkan kopya
    yeniden yapılır, yine farklıysa bildirilir ve taşımada kaynak silinmez. Daha
    uzun sürer. Windows'un kopyaladığı dosyalar karşılaştırılmaz.
- resume: false
  $name: Continue interrupted big files
  $name:tr-TR: Yarım kalan büyük dosyalara devam et
  $description: >-
    When the copy of a file of 256 MB or more is cancelled or fails, what is there
    of it stays at the destination, in a hidden file. Copying the same file there
    again goes on from that point. Not for moves, and only with Darter's engine.
  $description:tr-TR: >-
    256 MB ve üzeri bir dosyanın kopyası iptal edilir ya da hata verirse,
    kopyalanan kısım hedefte gizli bir dosyada kalır. Aynı dosya oraya yeniden
    kopyalanınca kaldığı yerden devam eder. Taşımalarda geçerli değildir ve
    yalnızca Darter'ın motoruyla çalışır.
- permissions: false
  $name: Copy permissions too
  $name:tr-TR: İzinleri de kopyala
  $description: >-
    Copies keep the permissions of their source, and the owner where Windows
    allows it, instead of taking on those of the destination folder. Not for
    moves, nor for files that Windows copies.
  $description:tr-TR: >-
    Kopyalar hedef klasörün izinlerini almak yerine kaynağın izinlerini, Windows
    izin verirse sahibini de korur. Taşımalarda ve Windows'un kopyaladığı
    dosyalarda geçerli değildir.
- phones: false
  $name: Also speed up pasting onto and from phones
  $name:tr-TR: Telefona ve telefondan yapıştırmayı da hızlandır
  $description: >-
    For phones and other devices connected by USB as "File transfer". Works for
    Copy and Paste, not for Cut or for dragging with the mouse. When a name is
    taken already, Windows does the whole paste.
  $description:tr-TR: >-
    USB ile "Dosya aktarımı" olarak bağlanan telefonlar ve diğer aygıtlar için.
    Kopyala ve Yapıştır'da çalışır, Kes'te ve fareyle sürüklemede çalışmaz. Aynı
    adlı bir dosya zaten varsa yapıştırmanın tamamını Windows yapar.
- networkDrives: false
  $name: Also speed up copies to and from network shares
  $name:tr-TR: Ağ paylaşımlarıyla kopyalamayı da hızlandır
  $description: >-
    Off by default: network shares can copy on the server side, which Windows
    does better. Big files always use Windows' engine on a network share.
  $description:tr-TR: >-
    Varsayılan olarak kapalı: ağ paylaşımları sunucu tarafında kopyalayabilir,
    bunu Windows daha iyi yapar. Büyük dosyalar ağda hep Windows'un motorunu
    kullanır.
- undo: true
  $name: Undo with Ctrl+Z
  $name:tr-TR: Ctrl+Z ile geri alma
  $description: >-
    Adds the mod's copies and moves to Explorer's Undo history. For this, each
    file or folder at the top is briefly renamed at the end. Copies and moves of
    more than 100 separately selected items are not added. Off: no renaming, and
    Ctrl+Z does not undo what the mod did.
  $description:tr-TR: >-
    Eklentinin kopyalama ve taşımalarını Gezgin'in geri alma geçmişine ekler.
    Bunun için iş bitince en üstteki her dosya ya da klasör kısa süreliğine
    yeniden adlandırılır. Tek tek seçilmiş 100'den fazla öğe eklenmez. Kapalıyken
    ad değiştirilmez ve Ctrl+Z eklentinin yaptığını geri almaz.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <objbase.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <winioctl.h>

#include <windhawk_utils.h>

// These have constants that are defined where they are included.
#include <initguid.h>
#include <portabledeviceapi.h>
#include <portabledevice.h>

#include <algorithm>
#include <atomic>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <iterator>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace darter {

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

struct Settings {
    int workers = 0;          // 0 = from the disks
    bool darterLarge = true;  // Darter's engine for large files
    bool network = false;     // also handle network shares
    bool undo = true;         // add copies to Explorer's Undo history
    bool moves = true;        // also handle moves to another drive
    bool queue = false;       // one after another on the same disk
    bool skipSame = false;    // files that are there already, copies only
    bool verify = false;      // compare each copy with its source
    bool resume = false;      // go on with interrupted large files, copies only
    bool permissions = false; // copy these too, copies only
    bool phones = false;      // pastes onto and from phones
};

constexpr uint64_t kLargeLimit = 256ull << 20;  // Darter's --large-limit default
constexpr size_t kAlign = 4096;                 // covers 512 B and 4K sectors
constexpr int kRetries = 2;                     // Darter's --retries default
constexpr DWORD kRetryWaitMs = 1000;            // Darter's --wait default
constexpr int kMaxWorkers = 63;  // WaitForMultipleObjects limit, minus one

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

class SrwGuard {
   public:
    explicit SrwGuard(SRWLOCK* l) : l_(l) { AcquireSRWLockExclusive(l_); }
    ~SrwGuard() { ReleaseSRWLockExclusive(l_); }
    SrwGuard(const SrwGuard&) = delete;
    SrwGuard& operator=(const SrwGuard&) = delete;

   private:
    SRWLOCK* l_;
};

struct Handle {
    HANDLE h = INVALID_HANDLE_VALUE;
    Handle() = default;
    explicit Handle(HANDLE v) : h(v) {}
    ~Handle() { Close(); }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    bool Ok() const { return h != INVALID_HANDLE_VALUE && h != nullptr; }
    void Close() {
        if (Ok()) CloseHandle(h);
        h = INVALID_HANDLE_VALUE;
    }
};

bool StartsWith(const std::wstring& s, const wchar_t* p) {
    size_t n = wcslen(p);
    return s.size() >= n && s.compare(0, n, p) == 0;
}

// "\\?\" form, so paths over 260 characters work. Input: absolute path.
std::wstring Verbatim(const std::wstring& p) {
    if (StartsWith(p, L"\\\\?\\")) return p;
    if (StartsWith(p, L"\\\\")) return L"\\\\?\\UNC\\" + p.substr(2);
    return L"\\\\?\\" + p;
}

std::wstring Join(const std::wstring& dir, const std::wstring& name) {
    if (!dir.empty() && dir.back() == L'\\') return dir + name;
    return dir + L'\\' + name;
}

std::wstring FileNameOf(const std::wstring& p) {
    size_t i = p.find_last_of(L'\\');
    return i == std::wstring::npos ? p : p.substr(i + 1);
}

std::wstring ParentOf(const std::wstring& p) {
    size_t i = p.find_last_of(L'\\');
    if (i == std::wstring::npos) return std::wstring();
    if (i == 2 && p.size() > 1 && p[1] == L':') return p.substr(0, 3);  // "C:\"
    return p.substr(0, i);
}

bool SameOrInside(const std::wstring& inner, const std::wstring& outer) {
    std::wstring o = outer;
    while (!o.empty() && o.back() == L'\\') o.pop_back();
    if (inner.size() < o.size()) return false;
    if (CompareStringOrdinal(inner.c_str(), (int)o.size(), o.c_str(),
                             (int)o.size(), TRUE) != CSTR_EQUAL)
        return false;
    return inner.size() == o.size() || inner[o.size()] == L'\\';
}

bool Exists(const std::wstring& p) {
    return GetFileAttributesW(Verbatim(p).c_str()) != INVALID_FILE_ATTRIBUTES;
}

size_t RoundUp(size_t n) {
    return (n + kAlign - 1) / kAlign * kAlign;
}

// ---------------------------------------------------------------------------
// Disks (port of Darter's disk.rs)
// ---------------------------------------------------------------------------

enum class DiskKind { Ssd, Hdd, Unknown };

wchar_t DriveLetter(const std::wstring& p) {
    std::wstring s = StartsWith(p, L"\\\\?\\") ? p.substr(4) : p;
    if (s.size() >= 2 && iswalpha(s[0]) && s[1] == L':')
        return (wchar_t)towupper(s[0]);
    return 0;
}

// Where something that exists really is: behind junctions, subst drives and mapped
// network drives. The path itself when Windows does not tell.
std::wstring RealPath(const std::wstring& p) {
    Handle h(CreateFileW(Verbatim(p).c_str(), 0,
                         FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                         OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr));
    if (!h.Ok()) return p;
    std::wstring out(MAX_PATH, 0);
    for (int i = 0; i < 2; i++) {
        const DWORD n = GetFinalPathNameByHandleW(h.h, out.data(), (DWORD)out.size(),
                                                  FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
        if (!n) return p;
        const bool fits = n < out.size();
        out.resize(n);
        if (!fits) continue;  // now it does
        if (StartsWith(out, L"\\\\?\\UNC\\")) return L"\\\\" + out.substr(8);
        return StartsWith(out, L"\\\\?\\") ? out.substr(4) : out;
    }
    return p;
}

// The root of the volume that holds something, with a backslash at the end: a drive,
// a share, or the folder a volume is mounted in. Empty when Windows does not tell.
std::wstring VolumeRoot(const std::wstring& p) {
    const std::wstring v = Verbatim(RealPath(p));
    std::wstring root(v.size() + MAX_PATH, 0);
    if (!GetVolumePathNameW(v.c_str(), root.data(), (DWORD)root.size())) return std::wstring();
    root.resize(wcslen(root.c_str()));
    if (!root.empty() && root.back() != L'\\') root += L'\\';
    return root;
}

HANDLE OpenVolumeDevice(const std::wstring& path) {
    wchar_t name[64] = {};
    const std::wstring root = VolumeRoot(path);
    if (root.empty() || !GetVolumeNameForVolumeMountPointW(root.c_str(), name, ARRAYSIZE(name)))
        return INVALID_HANDLE_VALUE;
    name[wcslen(name) - 1] = 0;  // with the backslash it would be the root folder
    return CreateFileW(name, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0,
                       nullptr);
}

DiskKind KindOf(const std::wstring& p) {
    Handle h(OpenVolumeDevice(p));
    if (!h.Ok()) return DiskKind::Unknown;
    STORAGE_PROPERTY_QUERY q = {};
    q.PropertyId = StorageDeviceSeekPenaltyProperty;
    q.QueryType = PropertyStandardQuery;
    DEVICE_SEEK_PENALTY_DESCRIPTOR out = {};
    DWORD got = 0;
    if (!DeviceIoControl(h.h, IOCTL_STORAGE_QUERY_PROPERTY, &q, sizeof(q),
                         &out, sizeof(out), &got, nullptr))
        return DiskKind::Unknown;
    return out.IncursSeekPenalty ? DiskKind::Hdd : DiskKind::Ssd;
}

bool DiskNumber(const std::wstring& path, DWORD* type, DWORD* number) {
    Handle h(OpenVolumeDevice(path));
    if (!h.Ok()) return false;
    STORAGE_DEVICE_NUMBER n = {};
    DWORD got = 0;
    if (!DeviceIoControl(h.h, IOCTL_STORAGE_GET_DEVICE_NUMBER, nullptr, 0, &n,
                         sizeof(n), &got, nullptr))
        return false;
    *type = n.DeviceType;
    *number = n.DeviceNumber;
    return true;
}

// Both paths on one physical disk (also two partitions of one disk).
bool SameDisk(const std::wstring& a, const std::wstring& b) {
    DWORD ta, na, tb, nb;
    if (DiskNumber(a, &ta, &na) && DiskNumber(b, &tb, &nb)) return ta == tb && na == nb;
    const std::wstring ra = VolumeRoot(a), rb = VolumeRoot(b);
    return !ra.empty() && !_wcsicmp(ra.c_str(), rb.c_str());
}

enum class VolumeClass { Plain, Network, Other };

// The file system's name, empty when the volume does not tell.
std::wstring FileSystemOf(const std::wstring& root) {
    wchar_t fs[64] = {};
    if (root.empty() ||
        !GetVolumeInformationW(root.c_str(), nullptr, 0, nullptr, nullptr, nullptr, fs, 64))
        return std::wstring();
    return fs;
}
bool IsFat(const std::wstring& fs) {
    return !_wcsicmp(fs.c_str(), L"FAT32") || !_wcsicmp(fs.c_str(), L"FAT");
}

// Plain: a local NTFS, exFAT or FAT volume. ReFS / Dev Drive (block cloning)
// and anything unusual are left to Windows, as in Darter. `path` has to exist.
VolumeClass ClassifyVolume(const std::wstring& path) {
    const std::wstring root = VolumeRoot(path);
    if (StartsWith(root, L"\\\\?\\UNC\\") ||
        (StartsWith(path, L"\\\\") && !StartsWith(path, L"\\\\?\\")))
        return VolumeClass::Network;
    if (root.empty()) return VolumeClass::Other;
    const UINT t = GetDriveTypeW(root.c_str());
    if (t == DRIVE_REMOTE) return VolumeClass::Network;
    if (t != DRIVE_FIXED && t != DRIVE_REMOVABLE) return VolumeClass::Other;
    const std::wstring fs = FileSystemOf(root);
    if (!_wcsicmp(fs.c_str(), L"NTFS") || !_wcsicmp(fs.c_str(), L"exFAT") || IsFat(fs))
        return VolumeClass::Plain;
    return VolumeClass::Other;
}

// `unknown`: the answer when the volume does not tell.
bool HoldsStreams(const std::wstring& path, bool unknown) {
    const std::wstring root = VolumeRoot(path);
    DWORD flags = 0;
    if (root.empty() || !GetVolumeInformationW(root.c_str(), nullptr, 0, nullptr, nullptr, &flags,
                                               nullptr, 0))
        return unknown;
    return (flags & FILE_NAMED_STREAMS) != 0;
}

// FAT and exFAT have no permissions.
bool HoldsPermissions(const std::wstring& path) {
    const std::wstring root = VolumeRoot(path);
    DWORD flags = 0;
    return !root.empty() &&
           GetVolumeInformationW(root.c_str(), nullptr, 0, nullptr, nullptr, &flags, nullptr, 0) &&
           (flags & FILE_PERSISTENT_ACLS);
}

// True only when both are known and differ: a move between them has to copy.
bool OnDifferentVolumes(const std::wstring& a, const std::wstring& b) {
    wchar_t name[2][64] = {};
    const std::wstring* path[] = {&a, &b};
    for (int i = 0; i < 2; i++) {
        const std::wstring root = VolumeRoot(*path[i]);
        if (root.empty() ||
            !GetVolumeNameForVolumeMountPointW(root.c_str(), name[i], ARRAYSIZE(name[i])))
            return false;
    }
    return _wcsicmp(name[0], name[1]) != 0;
}

// How large files are copied in one run (Darter's bigcopy::Plan).
struct Plan {
    bool darter = true;
    size_t block = 8 << 20;
    int buffers = 4;
    int readers = 2;
    bool oneAtATime = false;
    bool cachedRead = false;
};

Plan PlanFor(bool hdd, bool sameDisk) {
    if (hdd && sameDisk) return {true, 64 << 20, 1, 1, true, true};
    if (hdd) return {true, 16 << 20, 4, 1, true, false};
    if (sameDisk) return {true, 8 << 20, 4, 1, false, true};
    return {true, 8 << 20, 4, 2, false, false};
}

// ---------------------------------------------------------------------------
// A bounded blocking queue
// ---------------------------------------------------------------------------

template <typename T>
class Queue {
   public:
    explicit Queue(size_t cap) : cap_(cap ? cap : 1) {}

    // False once the queue is closed.
    bool Push(T v) {
        SrwGuard g(&lock_);
        while (q_.size() >= cap_ && !closed_)
            SleepConditionVariableSRW(&notFull_, &lock_, INFINITE, 0);
        if (closed_) return false;
        q_.push_back(std::move(v));
        WakeConditionVariable(&notEmpty_);
        return true;
    }

    // False when closed and empty.
    bool Pop(T* out) {
        SrwGuard g(&lock_);
        while (q_.empty() && !closed_)
            SleepConditionVariableSRW(&notEmpty_, &lock_, INFINITE, 0);
        if (q_.empty()) return false;
        *out = std::move(q_.front());
        q_.pop_front();
        WakeConditionVariable(&notFull_);
        return true;
    }

    void Close() {
        SrwGuard g(&lock_);
        closed_ = true;
        WakeAllConditionVariable(&notEmpty_);
        WakeAllConditionVariable(&notFull_);
    }

   private:
    size_t cap_;
    bool closed_ = false;
    std::deque<T> q_;
    SRWLOCK lock_ = SRWLOCK_INIT;
    CONDITION_VARIABLE notEmpty_ = CONDITION_VARIABLE_INIT;
    CONDITION_VARIABLE notFull_ = CONDITION_VARIABLE_INIT;
};

// ---------------------------------------------------------------------------
// The copy run
// ---------------------------------------------------------------------------

// One top-level item of the operation: a file or folder to copy as `name`
// into `destFolder`.
struct TopItem {
    std::wstring src;
    std::wstring destFolder;
    std::wstring name;
    WIN32_FILE_ATTRIBUTE_DATA data = {};
    bool existed = false;  // something had this name at the destination already
    std::wstring Dst() const { return Join(destFolder, name); }
    bool IsDir() const {
        return (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
    }
};

// Something handed to Windows' own copy at the end.
struct Fallback {
    std::wstring src;
    std::wstring destFolder;
    std::wstring name;
    bool fresh = false;  // directly in a folder that was there before
};

constexpr size_t kNoFolder = ~(size_t)0;

struct Job {
    std::wstring src;
    std::wstring dst;
    size_t folder = kNoFolder;  // its place in Shared::dirs; none: a top item
    bool fresh = false;         // as in Fallback
    uint64_t size = 0;
    DWORD attrs = 0;
    FILETIME created = {}, accessed = {}, written = {};
};

// The files to copy. Making files in one folder is something Windows does one at
// a time, so workers that are all in the same folder mostly wait for each other,
// and are nearly twice as fast in folders of their own. With `spread`, files are
// handed out from all the waiting folders in turns. A hard disk is better off
// with the order they are in.
class JobQueue {
   public:
    JobQueue(size_t cap, bool spread) : cap_(cap), spread_(spread) {}

    // False once the queue is closed.
    bool Push(Job j) {
        SrwGuard g(&lock_);
        while (count_ >= cap_ && !closed_)
            SleepConditionVariableSRW(&notFull_, &lock_, INFINITE, 0);
        if (closed_) return false;
        const size_t folder = spread_ ? j.folder : 0;
        folders_[folder].push_back(std::move(j));
        count_++;
        WakeConditionVariable(&notEmpty_);
        return true;
    }

    // False when closed and empty.
    bool Pop(Job* out) {
        SrwGuard g(&lock_);
        while (!count_ && !closed_)
            SleepConditionVariableSRW(&notEmpty_, &lock_, INFINITE, 0);
        if (!count_) return false;
        auto it = folders_.upper_bound(last_);
        if (it == folders_.end()) it = folders_.begin();
        // Now and then from the fullest one, so that a folder much bigger than the
        // others is not left for the end, with all the workers in it.
        if (++pops_ % 4 == 0)
            for (auto f = folders_.begin(); f != folders_.end(); ++f)
                if (f->second.size() > it->second.size()) it = f;
        last_ = it->first;
        *out = std::move(it->second.front());
        it->second.pop_front();
        if (it->second.empty()) folders_.erase(it);
        count_--;
        WakeConditionVariable(&notFull_);
        return true;
    }

    void Close() {
        SrwGuard g(&lock_);
        closed_ = true;
        WakeAllConditionVariable(&notEmpty_);
        WakeAllConditionVariable(&notFull_);
    }

   private:
    const size_t cap_;
    const bool spread_;
    bool closed_ = false;
    std::map<size_t, std::deque<Job>> folders_;  // none of them empty
    size_t count_ = 0, last_ = 0, pops_ = 0;
    SRWLOCK lock_ = SRWLOCK_INIT;
    CONDITION_VARIABLE notEmpty_ = CONDITION_VARIABLE_INIT;
    CONDITION_VARIABLE notFull_ = CONDITION_VARIABLE_INIT;
};

struct DirTimes {
    std::wstring src, dst;
    bool keep = false;  // a move leaves the source folder: not all of it was copied
    bool made = false;  // by this copy; a folder that was there keeps its times
    DWORD attrs = 0;
    FILETIME created = {}, accessed = {}, written = {};
};

// A file of a move that has arrived. Its source is removed at the very end.
struct Arrived {
    size_t folder = kNoFolder;
    std::wstring name;     // in the folder; the whole source path without one
    std::wstring dst;      // only without a folder
    uint64_t size = 0;
    FILETIME written = {};
};

struct Shared {
    Settings settings;
    bool move = false;
    bool noStreams = false;  // named streams of the source would be lost
    bool srcStreams = true;  // the source may have some
    uint64_t maxFile = ~0ull;  // the biggest file the destination can hold
    uint64_t freeSpace = ~0ull;  // at the destination, at the start
    std::atomic<uint64_t> needed{0};  // set when that is less than what is to be copied
    std::atomic<bool> incomplete{false};  // a folder could not be listed to its end
    std::atomic<uint32_t> folderFailures{0};  // times or attributes not set
    bool flush = false;      // write copies out before their sources are removed
    // Moves: whether a file can be removed is asked before its copy only for some
    // files, until one cannot be. See HandleJob.
    std::atomic<int> asked{0};
    std::atomic<bool> askAll{false};
    Plan plan;
    int workers = 1;

    std::atomic<bool> stop{false};
    volatile BOOL cancelFlag = FALSE;  // CopyFileExW reads it while copying
    std::atomic<bool> paused{false};
    std::atomic<bool> scanDone{false};
    std::atomic<DWORD> fatalError{0};

    std::atomic<uint64_t> filesTotal{0}, bytesTotal{0};
    std::atomic<uint64_t> filesDone{0}, bytesDone{0};
    std::atomic<uint64_t> bytesVerified{0}, skipped{0}, resumed{0};
    std::atomic<uint32_t> problems{0};  // copies that differ, permissions not copied
    // The scan waits for the workers, so its totals are complete only shortly
    // before the end. These are counted ahead, for the copy window.
    std::atomic<uint64_t> filesCounted{0}, bytesCounted{0};
    std::atomic<bool> counted{false}, stopCount{false};
    std::atomic<uint64_t> largeDarter{0}, largeSystem{0}, retried{0};

    JobQueue jobs;
    HANDLE largeGate = nullptr;  // semaphore: large files at the same time

    SRWLOCK lock = SRWLOCK_INIT;
    std::vector<Fallback> fallback;
    std::vector<DirTimes> dirs;
    std::vector<std::wstring> notes;  // problems Windows cannot fix for us
    std::vector<Arrived> arrived;     // moves only
    // What this copy added to folders that were there before: the top items,
    // and with a merged folder the new things inside it. For Undo.
    static constexpr size_t kMaxFresh = 1000;  // more is never recorded
    std::vector<TopItem> fresh;
    void AddFresh(const std::wstring& src, const std::wstring& dst, DWORD attrs) {
        SrwGuard g(&lock);
        if (fresh.size() >= kMaxFresh) return;
        TopItem t;
        t.src = src;
        t.destFolder = ParentOf(dst);
        t.name = FileNameOf(dst);
        t.data.dwFileAttributes = attrs;
        fresh.push_back(std::move(t));
    }

    // Files being copied right now, for the progress window. Several run at
    // once; the window keeps one name while that file is being copied, so it
    // does not flicker, and takes the biggest of the others afterwards.
    static constexpr DWORD kNameHoldMs = 2000;  // small files: not every one
    SRWLOCK activeLock = SRWLOCK_INIT;
    std::vector<std::pair<std::wstring, uint64_t>> active;  // path, size
    std::wstring named;
    DWORD namedAt = 0;
    void AddActive(const std::wstring& p, uint64_t size) {
        SrwGuard g(&activeLock);
        active.push_back({p, size});
    }
    void RemoveActive(const std::wstring& p) {
        SrwGuard g(&activeLock);
        for (size_t i = 0; i < active.size(); i++)
            if (active[i].first == p) {
                active.erase(active.begin() + i);
                break;
            }
    }
    // The name to show at tick `now`, empty when there is none to show.
    std::wstring Current(DWORD now) {
        SrwGuard g(&activeLock);
        const std::pair<std::wstring, uint64_t>* biggest = nullptr;
        bool running = false;
        for (const auto& a : active) {
            if (a.first == named) running = true;
            if (!biggest || a.second > biggest->second) biggest = &a;
        }
        if (!named.empty() && (running || now - namedAt < kNameHoldMs)) return named;
        if (!biggest) return std::wstring();
        named = biggest->first;
        namedAt = now;
        return named;
    }

    explicit Shared(size_t cap, bool spread = false) : jobs(cap, spread) {}

    void Stop() {
        stop = true;
        cancelFlag = TRUE;
        jobs.Close();
    }
    void AddFallback(const std::wstring& src, const std::wstring& dst, bool isFresh) {
        SrwGuard g(&lock);
        fallback.push_back({src, ParentOf(dst), FileNameOf(dst), isFresh});
    }
    // Keeps the PC awake while copying, not while paused.
    void KeepAwake(bool on) {
        if (on == awake_) return;
        if (!power_.Ok()) {
            REASON_CONTEXT why = {};
            why.Version = POWER_REQUEST_CONTEXT_VERSION;
            why.Flags = POWER_REQUEST_CONTEXT_SIMPLE_STRING;
            why.Reason.SimpleReasonString = const_cast<wchar_t*>(L"Copying files");
            power_.h = PowerCreateRequest(&why);
            if (!power_.Ok()) return;
        }
        if (on) PowerSetRequest(power_.h, PowerRequestSystemRequired);
        else PowerClearRequest(power_.h, PowerRequestSystemRequired);
        awake_ = on;
    }
    void Note(std::wstring s) {
        SrwGuard g(&lock);
        notes.push_back(std::move(s));
    }
    // One of possibly very many: only the first ones are listed.
    void Problem(const wchar_t* what, const std::wstring& path) {
        if (problems++ < 20) Note(what + path);
    }
    void WaitWhilePaused() {
        while (paused && !stop) Sleep(50);
    }

   private:
    Handle power_;  // closing it ends the request
    bool awake_ = false;
};

// Attributes copied with the data (Darter's meta.rs).
constexpr DWORD kKeepAttrs = FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_HIDDEN |
                             FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_ARCHIVE |
                             FILE_ATTRIBUTE_NOT_CONTENT_INDEXED;

// A creation time of 0 leaves it as it is.
bool ApplyBasicInfo(HANDLE h, const FILETIME& c, const FILETIME& a,
                    const FILETIME& w, DWORD attrs) {
    FILE_BASIC_INFO info = {};
    info.CreationTime.LowPart = c.dwLowDateTime;
    info.CreationTime.HighPart = (LONG)c.dwHighDateTime;
    info.LastAccessTime.LowPart = a.dwLowDateTime;
    info.LastAccessTime.HighPart = (LONG)a.dwHighDateTime;
    info.LastWriteTime.LowPart = w.dwLowDateTime;
    info.LastWriteTime.HighPart = (LONG)w.dwHighDateTime;
    info.FileAttributes = attrs & kKeepAttrs;  // 0 = leave as is
    return SetFileInformationByHandle(h, FileBasicInfo, &info, sizeof(info)) != 0;
}

// --- Darter's large-file engine (bigcopy.rs) -------------------------------

struct Block {
    uint64_t index = 0;
    BYTE* buf = nullptr;
    size_t len = 0;
    DWORD error = 0;
};

bool ReadAt(HANDLE h, BYTE* buf, size_t ask, uint64_t off, DWORD* got) {
    OVERLAPPED o = {};
    o.Offset = (DWORD)off;
    o.OffsetHigh = (DWORD)(off >> 32);
    *got = 0;
    if (ReadFile(h, buf, (DWORD)ask, got, &o)) return true;
    if (GetLastError() == ERROR_HANDLE_EOF) {
        *got = 0;
        return true;
    }
    return false;
}

bool WriteAllAt(HANDLE h, const BYTE* buf, size_t len, uint64_t off) {
    while (len) {
        OVERLAPPED o = {};
        o.Offset = (DWORD)off;
        o.OffsetHigh = (DWORD)(off >> 32);
        DWORD n = 0;
        if (!WriteFile(h, buf, (DWORD)len, &n, &o)) return false;
        if (n == 0) {
            SetLastError(ERROR_WRITE_FAULT);
            return false;
        }
        buf += n;
        len -= n;
        off += n;
    }
    return true;
}

struct Pipeline {
    Shared* sh;
    uint64_t start, len;
    size_t block;
    uint64_t nblocks;
    std::atomic<uint64_t> next{0};
    std::atomic<bool> abort{false};
    std::atomic<int> liveReaders{0};
    Queue<BYTE*> freeBufs;
    Queue<Block> full;
    Pipeline(Shared* s, uint64_t from, uint64_t l, size_t b, uint64_t nb, size_t nbuf)
        : sh(s), start(from), len(l), block(b), nblocks(nb), freeBufs(nbuf), full(nbuf) {}
};

struct ReaderArg {
    Pipeline* p;
    HANDLE input;
};

DWORD WINAPI ReaderThread(void* param) {
    auto* a = static_cast<ReaderArg*>(param);
    Pipeline* p = a->p;
    BYTE* buf = nullptr;
    // Take a buffer before a block number: whoever holds the next block for
    // the writer always has a buffer, so there is no deadlock.
    while (p->freeBufs.Pop(&buf)) {
        if (p->abort || p->sh->stop) break;
        uint64_t i = p->next.fetch_add(1);
        if (i >= p->nblocks) break;
        uint64_t off = p->start + i * p->block;
        size_t want = (size_t)std::min<uint64_t>(p->len - off, p->block);
        size_t ask = RoundUp(want);
        size_t got = 0;
        DWORD err = 0;
        while (got < want) {
            DWORD n = 0;
            if (!ReadAt(a->input, buf + got, ask - got, off + got, &n)) {
                err = GetLastError();
                break;
            }
            if (n == 0) break;
            got += n;
        }
        if (!err && got < want) err = ERROR_HANDLE_EOF;  // source got shorter
        bool ok = p->full.Push(Block{i, buf, want, err});
        if (!ok || err) break;
    }
    if (--p->liveReaders == 0) p->full.Close();
    return 0;
}

// Copies the bytes from `start` (a multiple of kAlign) to `len` from the inputs to
// `out`. The last block is written padded to the sector size; the caller sets the
// real length afterwards. Blocks are written in order, so `added` also tells how far
// the target is complete.
DWORD RunPipeline(Shared* sh, const std::vector<HANDLE>& inputs, HANDLE out,
                  uint64_t len, const Plan& plan, uint64_t* added, uint64_t start = 0) {
    if (len <= start) return 0;
    size_t block = RoundUp(std::max(plan.block, kAlign));
    uint64_t nblocks = (len - start + block - 1) / block;
    size_t nbuf = (size_t)std::min<uint64_t>(std::max(plan.buffers, 1), nblocks);
    size_t readers = std::min(inputs.size(), nbuf);
    if (!readers) return ERROR_INVALID_PARAMETER;

    std::vector<BYTE*> bufs;
    for (size_t i = 0; i < nbuf; i++) {
        BYTE* b = (BYTE*)VirtualAlloc(nullptr, block, MEM_COMMIT | MEM_RESERVE,
                                      PAGE_READWRITE);
        if (!b) {
            for (BYTE* x : bufs) VirtualFree(x, 0, MEM_RELEASE);
            return ERROR_NOT_ENOUGH_MEMORY;
        }
        bufs.push_back(b);
    }

    Pipeline p(sh, start, len, block, nblocks, nbuf);
    for (BYTE* b : bufs) p.freeBufs.Push(b);
    p.liveReaders = (int)readers;
    std::vector<ReaderArg> args(readers);
    std::vector<HANDLE> threads;
    for (size_t i = 0; i < readers; i++) {
        args[i] = {&p, inputs[i]};
        HANDLE t = CreateThread(nullptr, 0, ReaderThread, &args[i], 0, nullptr);
        if (!t) {
            if (--p.liveReaders == 0) p.full.Close();
            continue;
        }
        threads.push_back(t);
    }

    DWORD err = threads.empty() ? GetLastError() : 0;
    std::map<uint64_t, Block> pending;
    uint64_t next = 0;
    while (!err && next < nblocks) {
        sh->WaitWhilePaused();  // readers stop too once the buffers are full
        if (sh->stop) {
            err = ERROR_CANCELLED;
            break;
        }
        Block b;
        if (!p.full.Pop(&b)) {
            err = sh->stop ? ERROR_CANCELLED : ERROR_READ_FAULT;
            break;
        }
        if (b.error) {
            err = b.error;
            break;
        }
        pending[b.index] = b;
        for (auto it = pending.find(next); it != pending.end();
             it = pending.find(next)) {
            Block cur = it->second;
            pending.erase(it);
            size_t w = RoundUp(cur.len);
            memset(cur.buf + cur.len, 0, w - cur.len);
            if (!WriteAllAt(out, cur.buf, w, start + next * block)) {
                err = GetLastError();
                break;
            }
            *added += cur.len;
            sh->bytesDone += cur.len;
            p.freeBufs.Push(cur.buf);
            next++;
        }
    }
    p.abort = true;
    p.freeBufs.Close();
    p.full.Close();
    if (!threads.empty()) {
        WaitForMultipleObjects((DWORD)threads.size(), threads.data(), TRUE, INFINITE);
        for (HANDLE t : threads) CloseHandle(t);
    }
    for (BYTE* b : bufs) VirtualFree(b, 0, MEM_RELEASE);
    return err;
}

// The named data streams of a file or folder, like ":Zone.Identifier" (the
// "downloaded from the internet" mark). An error when they are not all known.
DWORD ListStreams(const std::wstring& path, std::vector<std::wstring>* names) {
    WIN32_FIND_STREAM_DATA d;
    HANDLE f = FindFirstStreamW(Verbatim(path).c_str(), FindStreamInfoStandard, &d, 0);
    if (f == INVALID_HANDLE_VALUE) {
        const DWORD err = GetLastError();
        // A folder without any, or a file system that has none.
        return err == ERROR_HANDLE_EOF || !HoldsStreams(ParentOf(path), true) ? 0 : err;
    }
    do {
        std::wstring s = d.cStreamName;
        if (s == L"::$DATA") continue;
        if (s.size() > 6 && s.compare(s.size() - 6, 6, L":$DATA") == 0)
            s.resize(s.size() - 6);
        names->push_back(s);
    } while (FindNextStreamW(f, &d));
    const DWORD err = GetLastError();
    FindClose(f);
    return err == ERROR_HANDLE_EOF ? 0 : err;
}

// Copies all of them. Any failure lets the system engine do the whole file.
DWORD CopyStreams(const std::wstring& src, const std::wstring& dst) {
    std::vector<std::wstring> names;
    if (const DWORD err = ListStreams(src, &names)) return err;
    std::vector<BYTE> buf(64 << 10);
    for (const auto& n : names) {
        Handle r(CreateFileW(Verbatim(src + n).c_str(), GENERIC_READ, FILE_SHARE_READ,
                             nullptr, OPEN_EXISTING, 0, nullptr));
        if (!r.Ok()) return GetLastError();
        // Shared, as the file itself is held open by the caller, to be renamed.
        Handle w(CreateFileW(Verbatim(dst + n).c_str(), GENERIC_WRITE,
                             FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                             CREATE_ALWAYS, 0, nullptr));
        if (!w.Ok()) return GetLastError();
        for (;;) {
            DWORD got = 0, put = 0;
            if (!ReadFile(r.h, buf.data(), (DWORD)buf.size(), &got, nullptr))
                return GetLastError();
            if (!got) break;
            if (!WriteFile(w.h, buf.data(), got, &put, nullptr) || put != got)
                return GetLastError() ? GetLastError() : ERROR_WRITE_FAULT;
        }
    }
    return 0;
}

// Compressed, encrypted, sparse, offline and linked files (or a compressed or
// encrypted target folder) stay with the system engine.
bool DarterCanDo(const Job& job) {
    DWORD special = FILE_ATTRIBUTE_COMPRESSED | FILE_ATTRIBUTE_ENCRYPTED |
                    FILE_ATTRIBUTE_SPARSE_FILE | FILE_ATTRIBUTE_OFFLINE |
                    FILE_ATTRIBUTE_REPARSE_POINT;
    if (job.attrs & special) return false;
    DWORD folder = GetFileAttributesW(Verbatim(ParentOf(job.dst)).c_str());
    if (folder == INVALID_FILE_ATTRIBUTES) return true;
    return (folder & (FILE_ATTRIBUTE_COMPRESSED | FILE_ATTRIBUTE_ENCRYPTED)) == 0;
}

// Renames without replacing. Waits a little for a scanner to let go of a file, not
// after Cancel.
bool RenameWait(const std::wstring& from, const std::wstring& to, ULONGLONG deadline,
                const std::atomic<bool>* stop = nullptr) {
    for (;;) {
        if (MoveFileExW(Verbatim(from).c_str(), Verbatim(to).c_str(), 0)) return true;
        const DWORD err = GetLastError();
        if ((err != ERROR_ACCESS_DENIED && err != ERROR_SHARING_VIOLATION) ||
            GetTickCount64() >= deadline || (stop && *stop)) {
            SetLastError(err);
            return false;
        }
        Sleep(50);
    }
}

// The same for the file behind a handle, whatever its name is by now.
bool RenameOpen(HANDLE h, const std::wstring& to, ULONGLONG deadline,
                const std::atomic<bool>& stop) {
    const std::wstring p = Verbatim(to);
    const size_t bytes = p.size() * sizeof(wchar_t);
    std::vector<BYTE> buf(sizeof(FILE_RENAME_INFO) + bytes);
    auto* info = reinterpret_cast<FILE_RENAME_INFO*>(buf.data());
    info->FileNameLength = (DWORD)bytes;
    memcpy(info->FileName, p.data(), bytes);
    for (;;) {
        if (SetFileInformationByHandle(h, FileRenameInfo, info, (DWORD)buf.size())) return true;
        const DWORD err = GetLastError();
        if ((err != ERROR_ACCESS_DENIED && err != ERROR_SHARING_VIOLATION) ||
            GetTickCount64() >= deadline || stop) {
            SetLastError(err);
            return false;
        }
        Sleep(50);
    }
}

// Removes what the handle is open on. Fails on a folder that is not empty.
bool RemoveOpen(HANDLE h, DWORD attrs) {
    FILE_DISPOSITION_INFO_EX ex = {};
    ex.Flags = FILE_DISPOSITION_FLAG_DELETE | FILE_DISPOSITION_FLAG_POSIX_SEMANTICS |
               FILE_DISPOSITION_FLAG_IGNORE_READONLY_ATTRIBUTE;
    if (SetFileInformationByHandle(h, FileDispositionInfoEx, &ex, sizeof(ex))) return true;
    const DWORD err = GetLastError();
    // FAT and exFAT do not know the call above.
    if (err != ERROR_INVALID_PARAMETER && err != ERROR_INVALID_FUNCTION &&
        err != ERROR_NOT_SUPPORTED)
        return false;
    FILE_DISPOSITION_INFO plain = {TRUE};
    if (attrs & FILE_ATTRIBUTE_READONLY) {
        SetLastError(ERROR_ACCESS_DENIED);  // see RemoveFile
        return false;
    }
    return SetFileInformationByHandle(h, FileDispositionInfo, &plain, sizeof(plain)) != 0;
}

// The same with the read-only attribute out of the way, for FAT and exFAT.
bool RemoveFile(HANDLE h, const std::wstring& path, DWORD attrs) {
    if (RemoveOpen(h, attrs)) return true;
    if (!(attrs & FILE_ATTRIBUTE_READONLY)) return false;
    const std::wstring p = Verbatim(path);
    SetFileAttributesW(p.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY);
    if (RemoveOpen(h, 0)) return true;
    SetFileAttributesW(p.c_str(), attrs);
    return false;
}

bool Fatal(DWORD e) {
    return e == ERROR_DISK_FULL || e == ERROR_HANDLE_DISK_FULL;
}

bool Retryable(DWORD e) {
    switch (e) {
        case ERROR_SHARING_VIOLATION:
        case ERROR_LOCK_VIOLATION:
        case ERROR_NETNAME_DELETED:
        case ERROR_UNEXP_NET_ERR:
        case ERROR_SEM_TIMEOUT:
        case ERROR_NOT_READY:
        case ERROR_IO_DEVICE:
        case ERROR_GEN_FAILURE:
            return true;
    }
    return false;
}

constexpr ULONGLONG kRenameWaitMs = 5000;

// --- Interrupted large files (resume.rs) -----------------------------------
//
// With the setting on, a large file that was not finished stays under a name that the
// next copy finds, with a small note next to it: how far it is complete, and the size
// and time of the source. Both are named and written as Darter does it.

// Goes on this far before the noted point: a disk may not have kept the last writes.
constexpr uint64_t kStepBack = 8 << 20;

std::wstring PartName(const std::wstring& dst) {
    return Join(ParentOf(dst), L"." + FileNameOf(dst).substr(0, 200) + L".darter-tmp");
}
std::wstring NoteName(const std::wstring& part) {
    return part.substr(0, part.size() - 3) + L"part";  // ".darter-part"
}
// Nanoseconds since 1970, 0 for anything before.
std::string NoteTime(const FILETIME& w) {
    const uint64_t t = ((uint64_t)w.dwHighDateTime << 32) | w.dwLowDateTime;
    constexpr uint64_t k1970 = 116444736000000000ull;
    return t > k1970 ? std::to_string(t - k1970) + "00" : "0";
}
std::string NoteHead(const Job& job) {
    return "darter-part 1\nlen=" + std::to_string(job.size) + "\nmtime=" + NoteTime(job.written) +
           "\ndone=";
}
bool SaveNote(const std::wstring& part, const Job& job, uint64_t done) {
    const std::string text = NoteHead(job) + std::to_string(done) + "\n";
    const std::wstring p = Verbatim(NoteName(part));
    Handle h(CreateFileW(p.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_HIDDEN,
                         nullptr));
    DWORD n = 0;
    return h.Ok() && WriteFile(h.h, text.data(), (DWORD)text.size(), &n, nullptr) &&
           n == text.size();
}
// Where to go on, 0 when what is there is from another source. False without a note:
// the file is not one that was left for this.
bool ResumePoint(const std::wstring& part, const Job& job, uint64_t there, uint64_t* from) {
    *from = 0;
    Handle h(CreateFileW(Verbatim(NoteName(part)).c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                         OPEN_EXISTING, 0, nullptr));
    char buf[256];
    DWORD n = 0;
    if (!h.Ok() || !ReadFile(h.h, buf, sizeof(buf) - 1, &n, nullptr)) return false;
    buf[n] = 0;
    if (strncmp(buf, "darter-part 1\n", 14)) return false;
    const std::string head = NoteHead(job);
    if (strncmp(buf, head.c_str(), head.size())) return true;
    const uint64_t done = strtoull(buf + head.size(), nullptr, 10);
    if (done > job.size || done <= kStepBack) return true;
    const uint64_t at = (done - kStepBack) / kAlign * kAlign;
    if (at < job.size && at <= there) *from = at;
    return true;
}
void RemoveNote(const std::wstring& part) {
    DeleteFileW(Verbatim(NoteName(part)).c_str());
}
void RemovePart(const std::wstring& part) {
    uint64_t from;
    if (!ResumePoint(part, Job(), 0, &from)) return;
    // Not one that another copy is writing: that is open and does not let it go.
    if (DeleteFileW(Verbatim(part).c_str()) || GetLastError() == ERROR_FILE_NOT_FOUND)
        RemoveNote(part);
}

// Copies to `tmp`, a new file, and gives it its real name when it is complete. The
// file is held open until then, so no other one can take its place.
// The size and times are asked for again here: a file can have grown since the
// folder was listed, and a listing can be out of date. From then on nobody can write
// to it.
// With `part`, `tmp` may be there from an interrupted copy, and stays when this one is.
DWORD DarterEngine(Shared* sh, Job& job, const std::wstring& tmp, bool part, uint64_t* added) {
    int readers = std::clamp(sh->plan.readers, 1, 8);
    DWORD flags = FILE_FLAG_SEQUENTIAL_SCAN |
                  (sh->plan.cachedRead ? 0 : FILE_FLAG_NO_BUFFERING);
    std::vector<HANDLE> inputs;
    struct CloseAll {
        std::vector<HANDLE>& v;
        ~CloseAll() {
            for (HANDLE h : v) CloseHandle(h);
        }
    } closeAll{inputs};
    for (int i = 0; i < readers; i++) {
        HANDLE h = CreateFileW(Verbatim(job.src).c_str(), GENERIC_READ,
                               FILE_SHARE_READ, nullptr, OPEN_EXISTING, flags,
                               nullptr);
        if (h == INVALID_HANDLE_VALUE) return GetLastError();
        inputs.push_back(h);
    }
    BY_HANDLE_FILE_INFORMATION now;
    if (!GetFileInformationByHandle(inputs[0], &now)) return GetLastError();
    const uint64_t size = ((uint64_t)now.nFileSizeHigh << 32) | now.nFileSizeLow;
    sh->bytesTotal += size - job.size;
    job.size = size;
    job.attrs = now.dwFileAttributes;
    job.created = now.ftCreationTime;
    job.accessed = now.ftLastAccessTime;
    job.written = now.ftLastWriteTime;
    if (!DarterCanDo(job)) return ERROR_NOT_SUPPORTED;

    Handle out(CreateFileW(Verbatim(tmp).c_str(), FILE_READ_ATTRIBUTES | GENERIC_WRITE | DELETE,
                           FILE_SHARE_READ, nullptr, part ? OPEN_ALWAYS : CREATE_NEW,
                           FILE_FLAG_NO_BUFFERING | FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    const bool there = GetLastError() == ERROR_ALREADY_EXISTS;
    if (!out.Ok()) return GetLastError();
    uint64_t from = 0;
    if (part) {
        BY_HANDLE_FILE_INFORMATION old;
        if (!GetFileInformationByHandle(out.h, &old)) return GetLastError();
        if ((old.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) || old.nNumberOfLinks > 1)
            return ERROR_NOT_SUPPORTED;  // not a file this mod left
        const uint64_t size = ((uint64_t)old.nFileSizeHigh << 32) | old.nFileSizeLow;
        if (there && !ResumePoint(tmp, job, size, &from)) return ERROR_NOT_SUPPORTED;
        RemoveNote(tmp);  // written again when this copy does not finish either
        FILE_BASIC_INFO plain = {};
        plain.FileAttributes = FILE_ATTRIBUTE_NORMAL;  // no longer hidden
        SetFileInformationByHandle(out.h, FileBasicInfo, &plain, sizeof(plain));
        FILE_END_OF_FILE_INFO none = {};
        if (!from && !SetFileInformationByHandle(out.h, FileEndOfFileInfo, &none, sizeof(none)))
            return GetLastError();
        if (from) {
            sh->resumed++;
            sh->bytesDone += from;
            *added = from;
        }
    }
    const DWORD err = [&]() -> DWORD {
        // Reserve the whole size up front. Tells at once when it does not fit.
        FILE_ALLOCATION_INFO alloc = {};
        alloc.AllocationSize.QuadPart = (LONGLONG)job.size;
        if (!SetFileInformationByHandle(out.h, FileAllocationInfo, &alloc, sizeof(alloc))) {
            const DWORD e = GetLastError();
            if (Fatal(e) || e == ERROR_FILE_TOO_LARGE) return e;
        }
        // Before the data, so that a failure costs nothing. A destination that holds
        // no streams only loses the "downloaded" mark, see HandleJob.
        if (sh->srcStreams && !sh->noStreams)
            if (const DWORD e = CopyStreams(job.src, tmp)) return e;
        if (const DWORD e = RunPipeline(sh, inputs, out.h, job.size, sh->plan, added, from)) return e;
        FILE_END_OF_FILE_INFO eof = {};
        eof.EndOfFile.QuadPart = (LONGLONG)job.size;
        // Windows gives a copy a new creation time, and leaves a moved file its own.
        if (!SetFileInformationByHandle(out.h, FileEndOfFileInfo, &eof, sizeof(eof)) ||
            !ApplyBasicInfo(out.h, sh->move ? job.created : FILETIME{}, job.accessed,
                            job.written, job.attrs) ||
            !RenameOpen(out.h, job.dst, GetTickCount64() + kRenameWaitMs, sh->stop))
            return GetLastError();
        return 0;
    }();
    if (!err) return 0;
    // Kept after Cancel and after errors that may pass. Not on a full disk, which it
    // would keep full.
    if (part && *added > kStepBack && !sh->fatalError &&
        (sh->stop ? !Fatal(err) : Retryable(err)) && SaveNote(tmp, job, *added)) {
        FILE_BASIC_INFO hide = {};
        hide.FileAttributes = FILE_ATTRIBUTE_HIDDEN;
        SetFileInformationByHandle(out.h, FileBasicInfo, &hide, sizeof(hide));
    } else {
        RemoveOpen(out.h, 0);
    }
    return err;
}

struct SysProgress {
    Shared* sh;
    uint64_t added;
};

DWORD CALLBACK OnSysProgress(LARGE_INTEGER, LARGE_INTEGER done, LARGE_INTEGER,
                             LARGE_INTEGER, DWORD, DWORD, HANDLE, HANDLE,
                             LPVOID data) {
    auto* p = static_cast<SysProgress*>(data);
    uint64_t d = done.QuadPart > 0 ? (uint64_t)done.QuadPart : 0;
    if (d > p->added) {
        p->sh->bytesDone += d - p->added;
        p->added = d;
    }
    p->sh->WaitWhilePaused();  // holds Windows' engine while paused
    return p->sh->stop ? PROGRESS_CANCEL : PROGRESS_CONTINUE;
}

// Names a file in the progress window while it is being copied.
struct Showing {
    Shared* sh;
    const Job& job;
    Showing(Shared* s, const Job& j) : sh(s), job(j) { sh->AddActive(job.src, job.size); }
    ~Showing() { sh->RemoveActive(job.src); }
};

// The name a big file has until it is complete: next to the target, and of this copy
// only. Short enough for a target with the longest possible name.
std::wstring TempName(const std::wstring& dst) {
    static std::atomic<uint32_t> count{0};
    wchar_t own[48];
    swprintf(own, ARRAYSIZE(own), L".%lx-%llx-%x.darter-tmp", GetCurrentProcessId(),
             GetTickCount64(), ++count);
    return Join(ParentOf(dst), L"." + FileNameOf(dst).substr(0, 200) + own);
}

// Large file: copied to a temp name next to the target, then renamed, so a
// half copy never has the real name.
DWORD CopyLarge(Shared* sh, Job& job) {
    struct Gate {
        HANDLE h;
        explicit Gate(HANDLE g) : h(g) { WaitForSingleObject(h, INFINITE); }
        ~Gate() { ReleaseSemaphore(h, 1, nullptr); }
    } gate(sh->largeGate);
    if (sh->stop) return ERROR_CANCELLED;
    Showing showing(sh, job);  // not while it waits for its turn
    // The real name is taken: Windows asks what to do.
    if (Exists(job.dst)) return ERROR_FILE_EXISTS;
    const std::wstring tmp = TempName(job.dst);
    uint64_t added = 0;
    DWORD err = ERROR_NOT_SUPPORTED;
    if (sh->plan.darter && DarterCanDo(job)) {
        const bool resume = sh->settings.resume && !sh->move;
        const std::wstring part = resume ? PartName(job.dst) : std::wstring();
        if (resume) err = DarterEngine(sh, job, part, true, &added);
        // Kept for the next try.
        if (resume && err && added && Exists(NoteName(part))) {
            sh->bytesDone -= added;
            return err;
        }
        // Without the setting, or when that name could not be used.
        if (err && !sh->stop && !Fatal(err) && !added)
            err = DarterEngine(sh, job, tmp, false, &added);
        if (!err) {
            sh->largeDarter++;
        } else {
            sh->bytesDone -= added;
            added = 0;
        }
    }
    if (err && !sh->stop && !Fatal(err) && err != ERROR_FILE_TOO_LARGE &&
        err != ERROR_ALREADY_EXISTS && err != ERROR_FILE_EXISTS) {
        // Something Darter's engine cannot do here: the system engine.
        SysProgress p{sh, 0};
        DWORD flags = COPY_FILE_FAIL_IF_EXISTS |
                      (sh->plan.cachedRead ? 0 : COPY_FILE_NO_BUFFERING);
        const bool copied = CopyFileExW(Verbatim(job.src).c_str(), Verbatim(tmp).c_str(),
                                        OnSysProgress, &p, (LPBOOL)&sh->cancelFlag, flags) != 0;
        if (copied &&
            RenameWait(tmp, job.dst, GetTickCount64() + kRenameWaitMs, &sh->stop)) {
            err = 0;
            added = p.added;
            sh->largeSystem++;
        } else {
            err = GetLastError();
            sh->bytesDone -= p.added;
            if (copied) {  // a failed copy is removed by Windows
                SetFileAttributesW(Verbatim(tmp).c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(Verbatim(tmp).c_str());
            }
        }
    }
    if (!err && added < job.size) sh->bytesDone += job.size - added;
    return err;
}

// Small and mid files: the system copy engine, never over an existing file.
DWORD CopyMid(Shared* sh, const Job& job) {
    Showing showing(sh, job);
    if (!CopyFileExW(Verbatim(job.src).c_str(), Verbatim(job.dst).c_str(), nullptr,
                     nullptr, (LPBOOL)&sh->cancelFlag, COPY_FILE_FAIL_IF_EXISTS))
        return GetLastError();
    sh->bytesDone += job.size;
    return 0;
}

// Whether a copy has the write time of its source, as far as its file system can
// tell: FAT keeps times in steps of 2 s and exFAT of 10 ms. A time that is not on
// such a step has to be the same exactly.
bool SameTime(const FILETIME& copy, const FILETIME& source) {
    const uint64_t c = ((uint64_t)copy.dwHighDateTime << 32) | copy.dwLowDateTime;
    const uint64_t w = ((uint64_t)source.dwHighDateTime << 32) | source.dwLowDateTime;
    const uint64_t apart = c > w ? c - w : w - c;
    for (uint64_t step : {20000000ull, 100000ull})
        if (c % step == 0 && apart < step) return true;
    return apart == 0;
}

// Reads a file from the disk itself, not from what Windows still has in memory, and compares
// it with data that comes in pieces of any size.
class DiskReader {
   public:
    uint64_t size = 0;
    ~DiskReader() {
        if (buf_) VirtualFree(buf_, 0, MEM_RELEASE);
    }
    DWORD Open(const std::wstring& path) {
        file_.h = CreateFileW(Verbatim(path).c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                              OPEN_EXISTING, FILE_FLAG_NO_BUFFERING | FILE_FLAG_SEQUENTIAL_SCAN,
                              nullptr);
        LARGE_INTEGER n;
        if (!file_.Ok() || !GetFileSizeEx(file_.h, &n)) return GetLastError();
        size = (uint64_t)n.QuadPart;
        buf_ = (BYTE*)VirtualAlloc(nullptr, kBlock, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        return buf_ ? 0 : ERROR_NOT_ENOUGH_MEMORY;
    }
    // Compares the next `n` bytes. ERROR_CRC when they differ or the file ends before.
    DWORD Same(const BYTE* p, size_t n) {
        while (n) {
            if (at_ == have_) {
                if (have_ != kBlock) return ERROR_CRC;  // the last block was the end
                if (!ReadFile(file_.h, buf_, kBlock, &have_, nullptr)) return GetLastError();
                at_ = 0;
                if (!have_) return ERROR_CRC;
            }
            const size_t k = std::min<size_t>(n, have_ - at_);
            if (memcmp(p, buf_ + at_, k)) return ERROR_CRC;
            at_ += (DWORD)k, p += k, n -= k;
        }
        return 0;
    }

   private:
    static constexpr DWORD kBlock = 1 << 20;
    Handle file_;
    BYTE* buf_ = nullptr;
    DWORD at_ = kBlock, have_ = kBlock;  // as if a full block had been used up
};

// Reads two files at the same time and compares them. ERROR_CRC when they differ. The
// copy is read from the disk itself, not from what Windows still has in memory.
DWORD Compare(Shared* sh, const Job& job, uint64_t* compared) {
    const bool large = job.size >= kLargeLimit;
    struct Side {
        Handle file, event;
        BYTE* buf = nullptr;
        OVERLAPPED o = {};
        DWORD got = 0;
        ~Side() {
            if (buf) VirtualFree(buf, 0, MEM_RELEASE);
        }
    } side[2];
    const size_t block = large ? 8 << 20 : RoundUp((size_t)std::min<uint64_t>(job.size + 1, 1 << 20));
    uint64_t size[2];
    for (int i = 0; i < 2; i++) {
        Side& x = side[i];
        const bool direct = i == 1 || (large && !sh->plan.cachedRead);
        x.file.h = CreateFileW(Verbatim(i ? job.dst : job.src).c_str(), GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                               OPEN_EXISTING,
                               FILE_FLAG_OVERLAPPED | FILE_FLAG_SEQUENTIAL_SCAN |
                                   (direct ? FILE_FLAG_NO_BUFFERING : 0),
                               nullptr);
        if (!x.file.Ok()) return GetLastError();
        LARGE_INTEGER n;
        if (!GetFileSizeEx(x.file.h, &n)) return GetLastError();
        size[i] = (uint64_t)n.QuadPart;
        x.event.h = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        x.buf = (BYTE*)VirtualAlloc(nullptr, block, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        if (!x.event.Ok() || !x.buf) return ERROR_NOT_ENOUGH_MEMORY;
    }
    if (size[0] != size[1]) return ERROR_CRC;
    for (uint64_t off = 0; off < size[0]; off += block) {
        sh->WaitWhilePaused();
        if (sh->stop) return ERROR_CANCELLED;
        const DWORD want = (DWORD)std::min<uint64_t>(size[0] - off, block);
        DWORD err = 0;
        bool started[2] = {};
        for (int i = 0; i < 2; i++) {
            Side& x = side[i];
            x.o = {};
            x.o.Offset = (DWORD)off;
            x.o.OffsetHigh = (DWORD)(off >> 32);
            x.o.hEvent = x.event.h;
            started[i] = ReadFile(x.file.h, x.buf, (DWORD)RoundUp(want), nullptr, &x.o) ||
                         GetLastError() == ERROR_IO_PENDING;
            if (!started[i]) err = GetLastError();
        }
        // Both are waited for before anything is left: they write into the buffers.
        for (int i = 0; i < 2; i++)
            if (started[i] && !GetOverlappedResult(side[i].file.h, &side[i].o, &side[i].got, TRUE))
                err = GetLastError();
        if (err == ERROR_HANDLE_EOF) return ERROR_CRC;  // cut short meanwhile
        if (err) return err;
        if (side[0].got < want || side[1].got < want || memcmp(side[0].buf, side[1].buf, want))
            return ERROR_CRC;
        *compared += want;
        sh->bytesVerified += want;
    }
    return 0;
}

// Gives a copy the permissions of its source as they are, and the owner and group when
// this user may set them. Only this file or folder: nothing is passed on to what is in it.
DWORD CopyPermissions(const std::wstring& src, const std::wstring& dst) {
    constexpr SECURITY_INFORMATION kOwner = OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION;
    const std::wstring from = Verbatim(src), to = Verbatim(dst);
    std::vector<BYTE> sd(1024);
    DWORD need = 0;
    while (!GetFileSecurityW(from.c_str(), kOwner | DACL_SECURITY_INFORMATION, sd.data(),
                             (DWORD)sd.size(), &need)) {
        if (GetLastError() != ERROR_INSUFFICIENT_BUFFER || need <= sd.size()) return GetLastError();
        sd.resize(need);
    }
    // Protected: otherwise a later change to the destination folder replaces them.
    if (!SetSecurityDescriptorControl(sd.data(), SE_DACL_PROTECTED, SE_DACL_PROTECTED))
        return GetLastError();
    if (SetFileSecurityW(to.c_str(), kOwner | DACL_SECURITY_INFORMATION, sd.data()) ||
        SetFileSecurityW(to.c_str(), DACL_SECURITY_INFORMATION, sd.data()))
        return 0;
    return GetLastError();
}

// The file is at the destination already, with the size and time of the source.
bool SameThere(const Job& job) {
    WIN32_FILE_ATTRIBUTE_DATA d;
    return GetFileAttributesExW(Verbatim(job.dst).c_str(), GetFileExInfoStandard, &d) &&
           !(d.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) &&
           (((uint64_t)d.nFileSizeHigh << 32) | d.nFileSizeLow) == job.size &&
           SameTime(d.ftLastWriteTime, job.written);
}

// Opens a file or folder to remove it later on. Nobody may be writing to it.
HANDLE OpenToRemove(const std::wstring& path) {
    return CreateFileW(Verbatim(path).c_str(), DELETE | FILE_READ_ATTRIBUTES,
                       FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                       FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
}

// Named streams, other than the "downloaded from the internet" mark. Also true when
// they cannot be listed.
bool HasStreams(const std::wstring& path) {
    std::vector<std::wstring> names;
    if (ListStreams(path, &names)) return true;
    return std::any_of(names.begin(), names.end(),
                       [](const std::wstring& n) { return n != L":Zone.Identifier"; });
}

// False: Windows moves this file, with its own questions, as it could not be
// removed afterwards.
bool CanMove(const Job& job) {
    return Handle(OpenToRemove(job.src)).Ok();
}

constexpr uint64_t kAskFirst = 1 << 20;
constexpr int kAskCount = 16;

void HandleJob(Shared* sh, Job& job) {
    // Only a folder that was there before can have it.
    if (sh->settings.skipSame && !sh->move && job.fresh && SameThere(job)) {
        sh->skipped++;
        sh->bytesDone += job.size;
        sh->bytesVerified += job.size;
        sh->filesDone++;
        return;
    }
    // Opening each small source once more while others are copied takes about as
    // long as copying it. So only the first ones and bigger files are asked about
    // here, all of them once one could not be removed. CheckSource finds the rest.
    const bool stays =
        sh->move && (sh->askAll || job.size >= kAskFirst || sh->asked++ < kAskCount) && !CanMove(job);
    if (stays) sh->askAll = true;
    // Windows also asks before it leaves out named streams, and tells that a file is
    // too big for FAT.
    if (stays || job.size > sh->maxFile || (sh->noStreams && HasStreams(job.src))) {
        sh->AddFallback(job.src, job.dst, job.fresh);
        sh->filesDone++;
        return;
    }
    for (int attempt = 0;; attempt++) {
        DWORD err = job.size >= kLargeLimit ? CopyLarge(sh, job) : CopyMid(sh, job);
        if (!err && sh->settings.verify) {
            Showing showing(sh, job);
            uint64_t compared = 0;
            const DWORD bad = Compare(sh, job, &compared);
            if (bad) sh->bytesVerified -= compared;
            if (bad == ERROR_CRC) {
                // Not a copy: it goes, and is made again.
                Handle h(OpenToRemove(job.dst));
                if (h.Ok()) RemoveFile(h.h, job.dst, job.attrs);
                h.Close();
                sh->bytesDone -= job.size;
                if (attempt < kRetries && !Exists(job.dst)) {
                    sh->retried++;
                    continue;
                }
                sh->Problem(L"The copy was not the same as the source: ", job.src);
                sh->filesDone++;
                return;
            }
            if (bad && !sh->stop) {
                sh->Problem(L"Could not compare the copy with the source: ", job.src);
                if (sh->move) {  // the source stays
                    sh->filesDone++;
                    return;
                }
            }
        }
        if (!err) {
            if (sh->settings.permissions && CopyPermissions(job.src, job.dst))
                sh->Problem(L"Could not copy the permissions of ", job.src);
            if (job.fresh) sh->AddFresh(job.src, job.dst, job.attrs);
            if (sh->move) {
                Arrived a;
                a.folder = job.folder;
                a.name = job.folder == kNoFolder ? job.src : FileNameOf(job.src);
                if (job.folder == kNoFolder) a.dst = job.dst;
                a.size = job.size;
                a.written = job.written;
                SrwGuard g(&sh->lock);
                sh->arrived.push_back(std::move(a));
            }
            sh->filesDone++;
            return;
        }
        if (sh->stop) return;
        if (Fatal(err)) {
            sh->fatalError = err;
            sh->Stop();
            return;
        }
        if (attempt < kRetries && Retryable(err)) {
            sh->retried++;
            for (DWORD w = 0; w < kRetryWaitMs && !sh->stop; w += 50) Sleep(50);
            continue;
        }
        // Windows starts from the beginning.
        if (sh->settings.resume && !sh->move && job.size >= kLargeLimit) RemovePart(PartName(job.dst));
        // Locked, protected, already there, ...: Windows asks the user.
        sh->AddFallback(job.src, job.dst, job.fresh);
        sh->filesDone++;
        return;
    }
}

DWORD WINAPI WorkerThread(void* param) {
    auto* sh = static_cast<Shared*>(param);
    Job job;
    while (sh->jobs.Pop(&job)) {
        sh->WaitWhilePaused();
        if (sh->stop) break;
        HandleJob(sh, job);
    }
    return 0;
}

// --- Scanner (walk.rs): creates folders ahead and feeds the workers ---------

constexpr DWORD kNotOnDisk = FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_OFFLINE |
                             FILE_ATTRIBUTE_RECALL_ON_OPEN |
                             FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS;

struct ScanArg {
    Shared* sh;
    const std::vector<TopItem>* items;
};

bool QueueFile(Shared* sh, const std::wstring& src, const std::wstring& dst,
               uint64_t size, DWORD attrs, const FILETIME& c, const FILETIME& a,
               const FILETIME& w, size_t folder, bool fresh) {
    sh->filesTotal++;
    sh->bytesTotal += size;
    if (attrs & kNotOnDisk) {
        // Links and cloud placeholders: Windows knows how to handle them.
        sh->AddFallback(src, dst, fresh);
        sh->filesDone++;
        sh->bytesDone += size;
        return true;
    }
    Job j;
    j.src = src;
    j.dst = dst;
    j.size = size;
    j.attrs = attrs;
    j.created = c;
    j.accessed = a;
    j.written = w;
    j.folder = folder;
    j.fresh = fresh;
    return sh->jobs.Push(std::move(j));
}

void ScanFolder(Shared* sh, const std::wstring& srcRoot, const std::wstring& dstRoot,
                const DirTimes& rootTimes) {
    struct Entry {
        std::wstring src, dst;
        DirTimes times;
        bool fresh;  // directly in a folder that was there before
    };
    std::vector<Entry> stack;
    stack.push_back({srcRoot, dstRoot, rootTimes, true});
    while (!stack.empty() && !sh->stop) {
        Entry e = std::move(stack.back());
        stack.pop_back();
        sh->WaitWhilePaused();

        WIN32_FIND_DATAW fd;
        HANDLE f = FindFirstFileExW(Join(Verbatim(e.src), L"*").c_str(), FindExInfoBasic,
                                    &fd, FindExSearchNameMatch, nullptr,
                                    FIND_FIRST_EX_LARGE_FETCH);
        if (f == INVALID_HANDLE_VALUE) {
            // Access denied and the like: Windows asks (and can elevate).
            sh->AddFallback(e.src, e.dst, e.fresh);
            continue;
        }
        // Looked at again: it may have become a link since its parent was listed, and a
        // listing can show an outdated time for a folder.
        Handle dir(CreateFileW(Verbatim(e.src).c_str(), FILE_READ_ATTRIBUTES,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                               OPEN_EXISTING,
                               FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
        BY_HANDLE_FILE_INFORMATION now;
        const bool known = dir.Ok() && GetFileInformationByHandle(dir.h, &now);
        dir.Close();
        // To Windows: a link, an encrypted folder (new files in it are encrypted too), one
        // whose streams would be lost, and one that could not be removed afterwards.
        std::vector<std::wstring> streams;
        if (!known ||
            (now.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_ENCRYPTED)) ||
            (sh->srcStreams && ListStreams(e.src, &streams)) ||
            (sh->noStreams && !streams.empty()) ||
            (sh->move && !Handle(OpenToRemove(e.src)).Ok())) {
            FindClose(f);
            sh->AddFallback(e.src, e.dst, e.fresh);
            continue;
        }
        const bool made = CreateDirectoryW(Verbatim(e.dst).c_str(), nullptr) != FALSE;
        if (!made) {
            // Files go into a folder of that name too, the ones it already has
            // are left for Windows to ask about. Not into a link, and a move
            // only makes new folders.
            const DWORD there = GetLastError() == ERROR_ALREADY_EXISTS
                                    ? GetFileAttributesW(Verbatim(e.dst).c_str())
                                    : INVALID_FILE_ATTRIBUTES;
            if (sh->move || there == INVALID_FILE_ATTRIBUTES ||
                !(there & FILE_ATTRIBUTE_DIRECTORY) || (there & FILE_ATTRIBUTE_REPARSE_POINT)) {
                FindClose(f);
                sh->AddFallback(e.src, e.dst, e.fresh);
                continue;
            }
        } else if (e.fresh) {
            sh->AddFresh(e.src, e.dst, FILE_ATTRIBUTE_DIRECTORY);
        }
        // Windows' own copy leaves these behind.
        if (made && !streams.empty() && CopyStreams(e.src, e.dst)) {
            sh->Note(L"Could not copy the named streams of " + e.src);
            e.times.keep = true;
        }
        e.times.created = now.ftCreationTime;
        e.times.accessed = now.ftLastAccessTime;
        e.times.written = now.ftLastWriteTime;
        e.times.src = e.src;
        e.times.dst = e.dst;
        e.times.made = made;
        size_t folder;
        {
            SrwGuard g(&sh->lock);
            folder = sh->dirs.size();
            sh->dirs.push_back(e.times);
        }
        bool ok = true;
        do {
            const wchar_t* n = fd.cFileName;
            if (n[0] == L'.' && (!n[1] || (n[1] == L'.' && !n[2]))) continue;
            std::wstring cs = Join(e.src, n), cd = Join(e.dst, n);
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) {
                    sh->AddFallback(cs, cd, !made);  // junction or folder link
                    continue;
                }
                DirTimes t;
                t.attrs = fd.dwFileAttributes;
                t.created = fd.ftCreationTime;
                t.accessed = fd.ftLastAccessTime;
                t.written = fd.ftLastWriteTime;
                stack.push_back({cs, cd, t, !made});
            } else {
                uint64_t size = ((uint64_t)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
                if (!QueueFile(sh, cs, cd, size, fd.dwFileAttributes, fd.ftCreationTime,
                               fd.ftLastAccessTime, fd.ftLastWriteTime, folder, !made)) {
                    ok = false;  // stopped
                    break;
                }
            }
        } while (FindNextFileW(f, &fd));
        DWORD last = ok ? GetLastError() : ERROR_NO_MORE_FILES;
        FindClose(f);
        if (last != ERROR_NO_MORE_FILES && !sh->stop) {
            sh->incomplete = true;
            sh->Note(L"Could not list all of " + e.src);
        }
    }
}

DWORD WINAPI ScanThread(void* param) {
    auto* a = static_cast<ScanArg*>(param);
    Shared* sh = a->sh;
    for (const TopItem& it : *a->items) {
        if (sh->stop) break;
        const auto& d = it.data;
        if (it.IsDir()) {
            DirTimes t;
            t.attrs = d.dwFileAttributes;
            t.created = d.ftCreationTime;
            t.accessed = d.ftLastAccessTime;
            t.written = d.ftLastWriteTime;
            ScanFolder(sh, it.src, it.Dst(), t);
        } else {
            uint64_t size = ((uint64_t)d.nFileSizeHigh << 32) | d.nFileSizeLow;
            if (!QueueFile(sh, it.src, it.Dst(), size, d.dwFileAttributes,
                           d.ftCreationTime, d.ftLastAccessTime, d.ftLastWriteTime,
                           kNoFolder, true))
                break;
        }
    }
    sh->scanDone = true;
    sh->jobs.Close();
    return 0;
}

// Counts what will be copied, by the same rules as ScanFolder. Listing a folder
// is quick next to copying its files, and the scan then finds it in the cache.
DWORD WINAPI CountThread(void* param) {
    auto* a = static_cast<ScanArg*>(param);
    Shared* sh = a->sh;
    // Some take less space than their size, or are partly there.
    bool smaller = sh->settings.resume || sh->settings.skipSame;
    auto add = [&](DWORD high, DWORD low, DWORD attrs) {
        if (attrs & (FILE_ATTRIBUTE_COMPRESSED | FILE_ATTRIBUTE_SPARSE_FILE | kNotOnDisk))
            smaller = true;
        sh->filesCounted++;
        sh->bytesCounted += ((uint64_t)high << 32) | low;
    };
    std::vector<std::wstring> stack;
    for (const TopItem& it : *a->items) {
        if (it.IsDir()) stack.push_back(it.src);
        else add(it.data.nFileSizeHigh, it.data.nFileSizeLow, it.data.dwFileAttributes);
        if (it.existed) smaller = true;
    }
    while (!stack.empty() && !sh->stopCount && !sh->stop) {
        std::wstring dir = std::move(stack.back());
        stack.pop_back();
        WIN32_FIND_DATAW fd;
        HANDLE f = FindFirstFileExW(Join(Verbatim(dir), L"*").c_str(), FindExInfoBasic, &fd,
                                    FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
        if (f == INVALID_HANDLE_VALUE) continue;
        do {
            const wchar_t* n = fd.cFileName;
            if (n[0] == L'.' && (!n[1] || (n[1] == L'.' && !n[2]))) continue;
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                add(fd.nFileSizeHigh, fd.nFileSizeLow, fd.dwFileAttributes);
            else if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT))
                stack.push_back(Join(dir, n));
        } while (!sh->stopCount && FindNextFileW(f, &fd));
        FindClose(f);
    }
    if (!stack.empty() || sh->stopCount) return 0;
    sh->counted = true;
    // Told at once, as Windows does, and not after the disk has been filled.
    if (!smaller && sh->bytesCounted > sh->freeSpace) {
        sh->needed = sh->bytesCounted.load();
        sh->fatalError = ERROR_DISK_FULL;
        sh->Stop();
    }
    return 0;
}

// Folder times and attributes, as the last step (writing files changes them).
void ApplyDirTimes(Shared* sh) {
    for (auto it = sh->dirs.rbegin(); it != sh->dirs.rend(); ++it) {
        if (!it->made) continue;
        Handle h(CreateFileW(Verbatim(it->dst).c_str(), FILE_WRITE_ATTRIBUTES,
                             FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                             nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr));
        if (!h.Ok() || !ApplyBasicInfo(h.h, sh->move ? it->created : FILETIME{}, it->accessed,
                                       it->written, it->attrs))
            sh->folderFailures++;
        // Last, as they may not let anything be added.
        if (sh->settings.permissions && CopyPermissions(it->src, it->dst)) sh->folderFailures++;
    }
}

// The progress the copy window is given. The window has no way to be told the
// time left: it works it out from how fast the progress grew lately, and keeps
// that number for a long time, so a disk that stalled for a while made it read
// "18 minutes" on a three-minute copy. Progress that grows at the pace of the
// average speed gives it a steady estimate. The average leaves out the first
// seconds, when a disk often writes into its cache far faster than it can keep
// up. The bar is drawn from the same number, so it can run ahead of the bytes
// while the disk is slow.
struct SteadyProgress {
    static constexpr uint64_t kWarmUpMs = 3000;
    static constexpr uint64_t kBurstMs = 10000;  // most left out of the average
    double shown = 0;
    uint64_t activeMs = 0;  // copy time so far, pauses left out
    std::vector<std::pair<uint64_t, uint64_t>> early;  // (time, done), first 10 s

    // `done` and `total` are what is really copied; `stepMs` is the copy time
    // since the last call. While `scanning`, the total is still growing.
    uint64_t Step(uint64_t done, uint64_t total, uint64_t stepMs, bool scanning) {
        activeMs += stepMs;
        if (activeMs <= kBurstMs) early.push_back({activeMs, done});
        if (scanning || activeMs < kWarmUpMs || !done || done >= total) {
            shown = std::max(shown, (double)done);
        } else if (shown < (double)total && stepMs) {
            // Since half-way to now, at most since the 10 s mark.
            uint64_t from = std::min(kBurstMs, activeMs / 2), atMs = 0, atDone = 0;
            for (const auto& e : early) {
                if (e.first > from) break;
                atMs = e.first;
                atDone = e.second;
            }
            double rate = done > atDone ? (double)(done - atDone) / (double)(activeMs - atMs) : 0.0;
            // Nothing much since then: not slower than a quarter of the average.
            rate = std::max(rate, (double)done / (double)activeMs / 4);
            double leftMs = (double)(total - done) / rate;
            // This part of what is left, so the window sees leftMs remaining.
            shown += ((double)total - shown) * (double)stepMs / (leftMs + (double)stepMs);
        }
        return (uint64_t)std::min(shown, (double)total);
    }
};

// What the caller shows while the copy runs. All calls come from the thread
// that called Run.
class Ui {
   public:
    virtual ~Ui() = default;
    virtual void Update(Shared& sh) = 0;
    virtual bool Cancelled() = 0;
    virtual bool Paused() = 0;
};

struct Result {
    bool cancelled = false;
    DWORD fatalError = 0;
    uint64_t files = 0, bytes = 0, largeDarter = 0, largeSystem = 0, retried = 0;
    uint64_t needed = 0, freeSpace = 0;  // when it was clear that it would not fit
    int workers = 0;
    DWORD ms = 0;
    std::vector<Fallback> fallback;
    std::vector<std::wstring> notes;
};

// A request to end this thread's message loop that came while the mod handled the
// messages. It is for the loop below, see QuitGuard.
thread_local bool t_quit = false;
thread_local int t_quitCode = 0;

void PumpMessages() {
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            t_quit = true;
            t_quitCode = (int)msg.wParam;
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

// Waits for one thread while keeping the UI and the message queue alive.
// `stuck` is called once when the thread goes on for 2 s after a Cancel.
void WaitAlive(HANDLE t, Shared* sh, Ui* ui, const std::function<void()>& stuck = {}) {
    ULONGLONG stopped = 0;
    bool told = false;
    for (;;) {
        // Every 50 ms: Cancel and Pause take effect at once, even on a fast
        // SSD where a big file is done in a few hundred milliseconds.
        DWORD r = MsgWaitForMultipleObjects(1, &t, FALSE, 50, QS_ALLINPUT);
        if (r == WAIT_OBJECT_0) return;
        PumpMessages();
        if (ui) {
            ui->Update(*sh);
            if (ui->Cancelled() && !sh->stop) sh->Stop();
            sh->paused = ui->Paused();
            sh->KeepAwake(!sh->paused);
        }
        if (stuck && sh->stop && !told) {
            if (!stopped) stopped = GetTickCount64();
            told = GetTickCount64() - stopped > 2000;
            if (told) stuck();
        }
    }
}

// Copies the items. Folder times are applied by FinishDirs, after any
// fallback copy has run.
// A move is only copied here; RemoveSources does the rest.
Result Run(const std::vector<TopItem>& items, const Settings& s, Ui* ui,
           std::unique_ptr<Shared>* keep, bool move = false) {
    DWORD start = GetTickCount();
    Result res;
    // The items have one destination folder (see Check), but can come from several disks.
    // The most careful answer counts for all of them.
    const std::wstring& dst = items.front().destFolder;
    const DiskKind kd = KindOf(dst);
    const std::wstring dstRoot = VolumeRoot(dst);
    bool network = ClassifyVolume(dst) == VolumeClass::Network;
    bool hdd = kd == DiskKind::Hdd, same = false, srcStreams = false;
    bool permissions = s.permissions && !move && HoldsPermissions(dst);
    bool unknown = kd == DiskKind::Unknown && !network;
    std::set<std::wstring> folders, roots;
    for (const TopItem& t : items) {
        const std::wstring folder = ParentOf(t.src);
        if (!folders.insert(folder).second || !roots.insert(VolumeRoot(folder)).second) continue;
        const bool remote = ClassifyVolume(folder) == VolumeClass::Network;
        const DiskKind k = KindOf(folder);
        network = network || remote;
        hdd = hdd || k == DiskKind::Hdd;
        unknown = unknown || (k == DiskKind::Unknown && !remote);
        same = same || SameDisk(folder, dst);
        srcStreams = srcStreams || HoldsStreams(folder, true);
        permissions = permissions && HoldsPermissions(folder);
    }
    // A USB adapter may not tell what is behind it: not as many as for an SSD then.
    int workers = s.workers > 0 ? s.workers : hdd ? (same ? 1 : 2) : unknown ? 4 : 16;
    workers = std::clamp(workers, 1, kMaxWorkers);

    // Enough waiting files to have several folders to choose from.
    const bool spread = !hdd && workers > 1;
    auto sh = std::make_unique<Shared>(spread ? 16384 : (size_t)workers * 64, spread);
    sh->settings = s;
    sh->settings.permissions = permissions;
    sh->workers = workers;
    sh->move = move;
    sh->srcStreams = srcStreams;
    sh->noStreams = srcStreams && !HoldsStreams(dst, false);
    if (IsFat(FileSystemOf(dstRoot))) sh->maxFile = 0xFFFFFFFF;
    ULARGE_INTEGER space;
    const DWORD into = GetFileAttributesW(Verbatim(dst).c_str());
    if (!(into & FILE_ATTRIBUTE_COMPRESSED) &&
        GetDiskFreeSpaceExW(Verbatim(Join(dst, L"")).c_str(), &space, nullptr, nullptr))
        sh->freeSpace = space.QuadPart;
    sh->flush = kd != DiskKind::Hdd;  // far too slow there, one file at a time
    sh->plan = PlanFor(hdd, same);
    if (unknown) sh->plan.oneAtATime = true;
    sh->plan.darter = s.darterLarge && !network;
    // Darter runs several large files at once on SSDs; inside Explorer that
    // is capped at 4 to keep memory use modest (4 x 32 MB of buffers).
    LONG gate = sh->plan.oneAtATime ? 1 : 4;
    sh->largeGate = CreateSemaphoreW(nullptr, gate, gate, nullptr);

    sh->KeepAwake(true);
    std::vector<HANDLE> threads;
    for (int i = 0; sh->largeGate && i < workers; i++) {
        HANDLE t = CreateThread(nullptr, 0, WorkerThread, sh.get(), 0, nullptr);
        if (t) threads.push_back(t);
    }
    ScanArg arg{sh.get(), &items};
    HANDLE counter = ui && !threads.empty()
                         ? CreateThread(nullptr, 0, CountThread, &arg, 0, nullptr)
                         : nullptr;
    HANDLE scanner = threads.empty()
                         ? nullptr
                         : CreateThread(nullptr, 0, ScanThread, &arg, 0, nullptr);
    if (!scanner) {
        // Could not start: hand everything to Windows.
        sh->Stop();
        for (const auto& it : items)
            res.fallback.push_back({it.src, it.destFolder, it.name, true});
        sh->stop = false;
    } else {
        WaitAlive(scanner, sh.get(), ui);
        CloseHandle(scanner);
    }
    for (HANDLE t : threads) {
        WaitAlive(t, sh.get(), ui);
        CloseHandle(t);
    }
    if (counter) {
        sh->stopCount = true;
        WaitForSingleObject(counter, INFINITE);
        CloseHandle(counter);
    }
    if (ui) {
        ui->Update(*sh);
        // Pressed while the last file was finished.
        if (ui->Cancelled() && !sh->stop) sh->Stop();
    }
    if (sh->largeGate) CloseHandle(sh->largeGate);
    sh->KeepAwake(false);

    res.cancelled = sh->stop && !sh->fatalError;
    res.fatalError = sh->fatalError;
    res.needed = sh->needed;
    res.freeSpace = sh->freeSpace;
    res.files = sh->filesDone;
    res.bytes = sh->bytesDone;
    res.largeDarter = sh->largeDarter;
    res.largeSystem = sh->largeSystem;
    res.retried = sh->retried;
    res.workers = workers;
    res.ms = GetTickCount() - start;
    if (!scanner) {
        sh->fallback.clear();
    }
    res.fallback.insert(res.fallback.end(), sh->fallback.begin(), sh->fallback.end());
    res.notes = sh->notes;
    *keep = std::move(sh);
    return res;
}

void FinishDirs(Shared* sh) {
    if (sh) ApplyDirTimes(sh);
}

// --- Moves: removing the sources ---------------------------------------------
//
// Runs only after everything has been copied, and never after Cancel or a full
// disk, so an interrupted move leaves every source file where it was. A file is
// removed only if it is still the one that was copied and its copy is complete (and
// held open, so that it stays that way),
// and a folder only when it is empty: whatever was added to it meanwhile, or was
// not copied, stays.

struct Sources {
    Shared* sh;
    size_t from = 0, to = 0;  // the part of Shared::arrived being worked on
    std::atomic<size_t> next{0};
    std::vector<HANDLE> open;    // sources that can go, held so that nobody changes them
    std::vector<HANDLE> copies;  // and their copies
    std::vector<DWORD> attrs;
    std::atomic<uint64_t> removed{0}, kept{0};
    void Keep(const std::wstring& src, const wchar_t* why) {
        if (kept++ < 20) sh->Note(why + src);
    }
};

std::wstring SrcOf(const Shared* sh, const Arrived& a) {
    return a.folder == kNoFolder ? a.name : Join(sh->dirs[a.folder].src, a.name);
}
std::wstring DstOf(const Shared* sh, const Arrived& a) {
    return a.folder == kNoFolder ? a.dst : Join(sh->dirs[a.folder].dst, a.name);
}

// Opens a finished copy so that nobody can change or remove it, and with `write` so that
// it can be written out. Not for reading: an antivirus program then looks through each
// file first, which took ten times as long as the rest.
HANDLE OpenCopy(const std::wstring& path, bool write) {
    auto open = [&] {
        return CreateFileW(path.c_str(), write ? GENERIC_WRITE : DELETE | FILE_WRITE_ATTRIBUTES,
                           FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT,
                           nullptr);
    };
    HANDLE h = open();
    if (h != INVALID_HANDLE_VALUE || GetLastError() != ERROR_ACCESS_DENIED || !write) return h;
    // A read-only file does not open for writing.
    const DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES || !(attrs & FILE_ATTRIBUTE_READONLY)) return h;
    SetFileAttributesW(path.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY);
    h = open();
    const DWORD err = GetLastError();
    SetFileAttributesW(path.c_str(), attrs);
    SetLastError(err);
    return h;
}

// Windows writes small files to the disk a while after they were copied. Not
// here: a power cut must not find the source gone and the copy still empty.
// Waiting for the disk after each file takes longer than writing them, so a file
// is only handed to it here. RemoveSources then waits once, for all of them.
bool HandToDisk(HANDLE h) {
    using Flush_t = LONG(NTAPI*)(HANDLE, ULONG, void*, ULONG, void*);
    static const auto flush = reinterpret_cast<Flush_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtFlushBuffersFileEx"));
    constexpr ULONG kNoSync = 2;  // FLUSH_FLAGS_NO_SYNC
    ULONG_PTR status[2] = {};     // IO_STATUS_BLOCK
    if (flush && flush(h, kNoSync, nullptr, 0, status) >= 0) return true;
    // Also for file systems that do not know the call above.
    return FlushFileBuffers(h) != FALSE;
}

// Whether a file is still the copy made here.
bool IsCopy(HANDLE h, const Arrived& a, BY_HANDLE_FILE_INFORMATION* f) {
    return GetFileInformationByHandle(h, f) &&
           !(f->dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) &&
           (((uint64_t)f->nFileSizeHigh << 32) | f->nFileSizeLow) == a.size &&
           SameTime(f->ftLastWriteTime, a.written);
}

// The source as a handle to remove it by, if everything is right with it and its
// copy. Removes nothing yet. `copy` gets the copy's.
HANDLE CheckSource(Sources* s, const Arrived& a, DWORD* attrs, HANDLE* copy) {
    const std::wstring src = SrcOf(s->sh, a), dst = DstOf(s->sh, a);
    Handle h(OpenToRemove(src));
    for (int i = 0; i < 10 && !h.Ok() && Retryable(GetLastError()); i++) {
        Sleep(50);
        h.h = OpenToRemove(src);
    }
    if (!h.Ok()) {
        const DWORD err = GetLastError();
        if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) return nullptr;
        // In use, protected, ...: Windows moves it, with its own questions. For
        // that the copy goes again, if it is still the one made here.
        BY_HANDLE_FILE_INFORMATION f;
        Handle c(OpenToRemove(dst));
        if (Exists(src) && c.Ok() && IsCopy(c.h, a, &f) &&
            RemoveFile(c.h, dst, f.dwFileAttributes)) {
            // Not "fresh": it is in that list already.
            s->sh->AddFallback(src, dst, false);
            return nullptr;
        }
        s->Keep(src, L"Copied, but could not be removed from the source: ");
        return nullptr;
    }
    BY_HANDLE_FILE_INFORMATION now;
    if (!GetFileInformationByHandle(h.h, &now) ||
        (((uint64_t)now.nFileSizeHigh << 32) | now.nFileSizeLow) != a.size ||
        CompareFileTime(&now.ftLastWriteTime, &a.written) != 0) {
        s->Keep(src, L"Changed during the move, so the source was kept: ");
        return nullptr;
    }
    const std::wstring path = Verbatim(dst);
    Handle c(OpenCopy(path, s->sh->flush));
    // Others look into new files too, like an indexer.
    for (int i = 0; i < 10 && !c.Ok() && Retryable(GetLastError()); i++) {
        Sleep(50);
        c.h = OpenCopy(path, s->sh->flush);
    }
    BY_HANDLE_FILE_INFORMATION f;
    if (!c.Ok()) {
        const DWORD err = GetLastError();
        s->Keep(src, err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND
                         ? L"The copy is gone, so the source was kept: "
                         : L"The copy could not be checked, so the source was kept: ");
        return nullptr;
    }
    if (!IsCopy(c.h, a, &f)) {
        s->Keep(src, L"The copy was changed or is not complete, so the source was kept: ");
        return nullptr;
    }
    // A moved file keeps its creation time; Windows' engine gives copies a new one.
    if (CompareFileTime(&f.ftCreationTime, &now.ftCreationTime) &&
        !SetFileTime(c.h, &now.ftCreationTime, nullptr, nullptr))
        s->sh->folderFailures++;  // only worth a line in the log
    if (s->sh->flush && !HandToDisk(c.h)) {
        s->Keep(src, L"The copy could not be written out, so the source was kept: ");
        return nullptr;
    }
    *copy = std::exchange(c.h, INVALID_HANDLE_VALUE);
    *attrs = now.dwFileAttributes;
    HANDLE out = h.h;
    h.h = INVALID_HANDLE_VALUE;  // the caller closes it
    return out;
}

DWORD WINAPI CheckThread(void* param) {
    auto* s = static_cast<Sources*>(param);
    for (size_t i; (i = s->next++) < s->to;) {
        s->sh->WaitWhilePaused();
        if (s->sh->stop) break;
        const size_t k = i - s->from;
        s->open[k] = CheckSource(s, s->sh->arrived[i], &s->attrs[k], &s->copies[k]);
    }
    return 0;
}

// Also closes the handles, after Cancel too.
DWORD WINAPI RemoveThread(void* param) {
    auto* s = static_cast<Sources*>(param);
    for (size_t i; (i = s->next++) < s->to;) {
        Handle copy(s->copies[i - s->from]), h(s->open[i - s->from]);
        s->sh->WaitWhilePaused();
        if (!h.Ok() || s->sh->stop) continue;
        const std::wstring path = SrcOf(s->sh, s->sh->arrived[i]);
        if (RemoveFile(h.h, path, s->attrs[i - s->from]))
            s->removed++;
        else
            s->Keep(path, L"Copied, but could not be removed from the source: ");
    }
    return 0;
}

// Runs `thread` a few times at once, until this part's files are through.
void ForPart(Sources* s, LPTHREAD_START_ROUTINE thread, Ui* ui) {
    s->next = s->from;
    std::vector<HANDLE> threads;
    // Also for a few files, which can be big: this thread is Explorer's window.
    const size_t files = s->to - s->from;
    const size_t want = std::min<size_t>(
        {(size_t)s->sh->workers, 8, std::max(files / 64, std::min<size_t>(files, 4))});
    for (size_t i = 0; i < want; i++)
        if (HANDLE t = CreateThread(nullptr, 0, thread, s, 0, nullptr)) threads.push_back(t);
    if (threads.empty()) thread(s);
    for (HANDLE t : threads) {
        WaitAlive(t, s->sh, ui);
        CloseHandle(t);
    }
}

// Returns how many files were removed. The caller has checked that the copy ran
// to its end. Files that Windows has to move after all are added to `fallback`.
// Cancel still works: the sources that are there then stay.
uint64_t RemoveSources(Shared* sh, std::vector<Fallback>* fallback, Ui* ui = nullptr) {
    if (!sh || !sh->move || sh->stop || sh->fatalError) return 0;
    if (sh->incomplete) {
        sh->Note(L"So nothing was removed from the source.");
        return 0;
    }
    sh->KeepAwake(true);
    constexpr size_t kPart = 10000;  // files held open at the same time
    Sources s{sh};
    const size_t before = sh->fallback.size();
    for (; s.from < sh->arrived.size() && !sh->stop; s.from = s.to) {
        s.to = std::min(s.from + kPart, sh->arrived.size());
        s.open.assign(s.to - s.from, nullptr);
        s.copies.assign(s.to - s.from, nullptr);
        s.attrs.assign(s.to - s.from, 0);
        ForPart(&s, CheckThread, ui);
        // The disk empties its own cache, with all that was handed to it before.
        // Asked for through one of the copies, as they are all on one volume.
        bool safe = !sh->flush || sh->stop;
        for (size_t i = 0; i < s.copies.size() && !safe; i++) {
            if (!s.copies[i]) continue;
            safe = FlushFileBuffers(s.copies[i]) != FALSE;
            break;
        }
        for (size_t i = s.from; i < s.to && !safe; i++) {
            HANDLE& h = s.open[i - s.from];
            if (!h) continue;
            CloseHandle(h);
            h = nullptr;
            s.Keep(SrcOf(sh, sh->arrived[i]),
                   L"The copy could not be written out, so the source was kept: ");
        }
        ForPart(&s, RemoveThread, ui);
    }
    sh->KeepAwake(false);
    fallback->insert(fallback->end(), sh->fallback.begin() + before, sh->fallback.end());
    return s.removed;
}

// After Windows has moved what was left to it.
void RemoveSourceFolders(Shared* sh) {
    if (!sh || !sh->move || sh->stop || sh->fatalError || sh->incomplete) return;
    // The folders, inner ones first.
    for (auto it = sh->dirs.rbegin(); it != sh->dirs.rend(); ++it) {
        if (it->keep) continue;
        const std::wstring path = Verbatim(it->src);
        const DWORD attrs = GetFileAttributesW(path.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
        if (RemoveDirectoryW(path.c_str())) continue;
        if (!(attrs & FILE_ATTRIBUTE_READONLY) || GetLastError() == ERROR_DIR_NOT_EMPTY) continue;
        SetFileAttributesW(path.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY);
        if (!RemoveDirectoryW(path.c_str())) SetFileAttributesW(path.c_str(), attrs);
    }
}

// --- Undo journal ------------------------------------------------------------
//
// While an Undo entry is recorded (RecordUndo below) copied items carry a
// temporary name. The pairs are written to a journal first, so that a recording
// that was cut short (Explorer ended, a rename back failed) is put right the
// next time the mod loads.

// Deletes a stand-in: an empty folder, or a file of 0 bytes, neither with named
// streams. Anything else stays.
void RemoveStandIn(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA d;
    std::vector<std::wstring> streams;
    if (!GetFileAttributesExW(Verbatim(path).c_str(), GetFileExInfoStandard, &d) ||
        ListStreams(path, &streams) || !streams.empty())
        return;
    if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        RemoveDirectoryW(Verbatim(path).c_str());
    else if (!d.nFileSizeHigh && !d.nFileSizeLow)
        DeleteFileW(Verbatim(path).c_str());
}

// Tells this very file or folder from another one that has its name later. Starts with
// a character no path has; empty when Windows does not tell.
std::wstring IdOf(const std::wstring& path) {
    Handle h(CreateFileW(Verbatim(path).c_str(), 0,
                         FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                         OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT,
                         nullptr));
    BY_HANDLE_FILE_INFORMATION f;
    if (!h.Ok() || !GetFileInformationByHandle(h.h, &f)) return std::wstring();
    wchar_t id[80];
    swprintf(id, ARRAYSIZE(id), L"|%lx-%lx-%lx-%lx-%lx", f.dwVolumeSerialNumber, f.nFileIndexHigh,
             f.nFileIndexLow, f.ftCreationTime.dwHighDateTime, f.ftCreationTime.dwLowDateTime);
    return id;
}

struct Swap {
    std::wstring real, aside;
};

// One "aside<TAB>real" line per item. A line with the ID of a stand-in instead of an
// aside name says that it is to be removed (where a moved item came from); it is added
// once the stand-in is there. The handle stays open without sharing while the renaming
// runs, so another Explorer process leaves the journal alone.
bool AddToJournal(HANDLE h, const std::vector<Swap>& swaps) {
    std::wstring text;
    for (const Swap& w : swaps) text += w.aside + L'\t' + w.real + L'\n';
    DWORD size = (DWORD)(text.size() * sizeof(wchar_t)), put = 0;
    return WriteFile(h, text.data(), size, &put, nullptr) && put == size && FlushFileBuffers(h);
}
HANDLE WriteUndoJournal(const std::wstring& path, const std::vector<Swap>& swaps) {
    HANDLE h = CreateFileW(Verbatim(path).c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return h;
    if (!AddToJournal(h, swaps)) {
        CloseHandle(h);
        DeleteFileW(Verbatim(path).c_str());
        return INVALID_HANDLE_VALUE;
    }
    return h;
}

// Gives one item its name back, if it still has the temporary one. Only a
// stand-in is removed to make room; anything else under the name stays.
bool RestoreSwap(const Swap& w) {
    if (w.aside.empty()) return true;  // from 1.0.4 and before: no telling whose it is
    if (w.aside[0] == L'|') {
        if (IdOf(w.real) == w.aside) RemoveStandIn(w.real);
        return true;
    }
    if (GetFileAttributesW(Verbatim(w.aside).c_str()) == INVALID_FILE_ATTRIBUTES) {
        const DWORD err = GetLastError();
        if (err == ERROR_FILE_NOT_FOUND) return true;  // gone: nothing to do
        // Its folder is gone too. A drive that is not there now gives the same
        // error: then try again later.
        return err == ERROR_PATH_NOT_FOUND && DriveLetter(w.aside) && Exists(w.aside.substr(0, 3));
    }
    RemoveStandIn(w.real);
    return RenameWait(w.aside, w.real, GetTickCount64() + 500);
}

std::vector<std::wstring> Children(const std::wstring& dir) {
    std::vector<std::wstring> out;
    WIN32_FIND_DATAW f;
    HANDLE find = FindFirstFileW(Verbatim(Join(dir, L"*")).c_str(), &f);
    if (find == INVALID_HANDLE_VALUE) return out;
    do {
        if (wcscmp(f.cFileName, L".") && wcscmp(f.cFileName, L".."))
            out.push_back(Join(dir, f.cFileName));
    } while (FindNextFileW(find, &f));
    FindClose(find);
    return out;
}

// Finishes one scratch folder left by a recording: <root>\journal and the
// stand-ins in <root>\<i>\.
void RecoverScratch(const std::wstring& root) {
    const std::wstring journal = Join(root, L"journal");
    bool restored = true;
    HANDLE h = CreateFileW(Verbatim(journal).c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0,
                           nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        // In use: the recording is running in another Explorer process.
        if (GetLastError() != ERROR_FILE_NOT_FOUND) return;
        // One that is starting there now has not written it yet.
        WIN32_FILE_ATTRIBUTE_DATA d;
        FILETIME now;
        GetSystemTimeAsFileTime(&now);
        auto number = [](const FILETIME& t) {
            return ((uint64_t)t.dwHighDateTime << 32) | t.dwLowDateTime;
        };
        if (!GetFileAttributesExW(Verbatim(root).c_str(), GetFileExInfoStandard, &d) ||
            number(now) - number(d.ftCreationTime) < 60 * 10000000ull)
            return;
    } else {
        LARGE_INTEGER size = {};
        std::wstring text;
        DWORD got = 0;
        // One that cannot be read stays, for the next time.
        restored = GetFileSizeEx(h, &size) && size.QuadPart < (16 << 20);
        if (restored) {
            text.resize((size_t)size.QuadPart / sizeof(wchar_t));
            const DWORD want = (DWORD)(text.size() * sizeof(wchar_t));
            if (!ReadFile(h, text.data(), want, &got, nullptr)) got = 0;
            restored = got == want;
            text.resize(got / sizeof(wchar_t));
        }
        // A line cut off by a crash has no end: no rename had happened then.
        for (size_t at = 0, end; (end = text.find(L'\n', at)) != std::wstring::npos;
             at = end + 1) {
            size_t tab = text.find(L'\t', at);
            if (tab == std::wstring::npos || tab >= end) continue;
            Swap w{text.substr(tab + 1, end - tab - 1), text.substr(at, tab - at)};
            if (!RestoreSwap(w)) restored = false;
        }
        CloseHandle(h);
    }
    for (const std::wstring& sub : Children(root)) {
        if (sub == journal) continue;
        for (const std::wstring& item : Children(sub)) RemoveStandIn(item);
        RemoveDirectoryW(Verbatim(sub).c_str());
    }
    if (restored) {
        DeleteFileW(Verbatim(journal).c_str());
        RemoveDirectoryW(Verbatim(root).c_str());
    }
}

// `storage` is the mod's storage folder.
void RecoverUndo(const std::wstring& storage) {
    for (const std::wstring& root : Children(storage))
        if (FileNameOf(root).compare(0, 5, L"undo-") == 0) RecoverScratch(root);
}

}  // namespace darter

#ifndef DARTER_HARNESS

// ===========================================================================
// Explorer side: IFileOperation hooks
// ===========================================================================

namespace {

using namespace darter;

// IFileOperation vtable slots (IUnknown's three included).
enum : size_t {
    kRelease = 2,
    kAdvise = 3,
    kUnadvise = 4,
    kSetOperationFlags = 5,
    kSetProgressDialog = 7,
    kSetOwnerWindow = 9,
    kApplyPropertiesToItem = 10,
    kApplyPropertiesToItems = 11,
    kRenameItem = 12,
    kRenameItems = 13,
    kMoveItem = 14,
    kMoveItems = 15,
    kCopyItem = 16,
    kCopyItems = 17,
    kDeleteItem = 18,
    kDeleteItems = 19,
    kNewItem = 20,
    kPerformOperations = 21,
    kGetAnyOperationsAborted = 22,
};

using Release_t = ULONG(STDMETHODCALLTYPE*)(IFileOperation*);
using Advise_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IFileOperationProgressSink*, DWORD*);
using Unadvise_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, DWORD);
using SetFlags_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, DWORD);
using SetProgressDialog_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IOperationsProgressDialog*);
using SetOwner_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, HWND);
using ApplyItem_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IUnknown*);
using RenameItem_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IShellItem*, LPCWSTR, IFileOperationProgressSink*);
using RenameItems_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IUnknown*, LPCWSTR);
using ItemOp_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IShellItem*, IShellItem*, LPCWSTR, IFileOperationProgressSink*);
using ItemsOp_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IUnknown*, IShellItem*);
using DeleteItem_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IShellItem*, IFileOperationProgressSink*);
using DeleteItems_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IUnknown*);
using NewItem_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IShellItem*, DWORD, LPCWSTR, LPCWSTR, IFileOperationProgressSink*);
using Perform_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*);
using GetAborted_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, BOOL*);

Release_t g_Release;
Advise_t g_Advise;
Unadvise_t g_Unadvise;
SetFlags_t g_SetFlags;
SetProgressDialog_t g_SetProgressDialog;
SetOwner_t g_SetOwner;
ApplyItem_t g_ApplyPropertiesToItem;
ApplyItem_t g_ApplyPropertiesToItems;
RenameItem_t g_RenameItem;
RenameItems_t g_RenameItems;
ItemOp_t g_MoveItem;
ItemsOp_t g_MoveItems;
ItemOp_t g_CopyItem;
ItemsOp_t g_CopyItems;
DeleteItem_t g_DeleteItem;
DeleteItems_t g_DeleteItems;
NewItem_t g_NewItem;
Perform_t g_Perform;
GetAborted_t g_GetAborted;

// What was queued on one IFileOperation object.
struct OpState {
    DWORD flags = FOF_ALLOWUNDO | FOF_NOCONFIRMMKDIR;  // documented default
    HWND owner = nullptr;
    bool unsupported = false;
    const wchar_t* why = nullptr;  // first reason, for the log
    bool move = false;             // of all items; a mix is left to Windows
    std::vector<TopItem> items;
    // The operation holds them itself until Unadvise or its end, so there is no AddRef
    // here: the mod could be unloaded on another thread than theirs.
    std::vector<std::pair<DWORD, IFileOperationProgressSink*>> sinks;
    // Windows' object still has the items of an earlier run the mod did: it empties its
    // list only when it runs itself, and must not do them again.
    bool stale = false;
    bool ours = false;     // the last run was the mod's, and
    bool aborted = false;  // whether something was cancelled in it
};

SRWLOCK g_lock = SRWLOCK_INIT;
std::unordered_map<IFileOperation*, OpState> g_ops;
std::atomic<size_t> g_opCount{0};
Settings g_settings;
std::atomic<bool> g_unloading{false};

// For hooks that are found after Wh_ModInit, on any thread. None is set any more once the
// mod is being turned off.
SRWLOCK g_hookLock = SRWLOCK_INIT;
bool HookLate(void* target, void* hook, void** orig) {
    SrwGuard g(&g_hookLock);
    return !g_unloading && Wh_SetFunctionHook(target, hook, orig) && Wh_ApplyHookOperations();
}
// Calls of the hooks that have not returned, the ones left to Windows too: the mod is
// not unloaded under them.
std::atomic<int> g_inHook{0};
struct InHook {
    InHook() { g_inHook++; }
    ~InHook() { g_inHook--; }
};
thread_local bool t_bypass = false;
// The operation this thread makes for the mod itself. Nothing is recorded for it.
thread_local IFileOperation* t_own = nullptr;
struct OwnOperation {
    const bool bypass = t_bypass;
    IFileOperation* const own = t_own;
    explicit OwnOperation(IFileOperation* op) { t_bypass = true, t_own = op; }
    ~OwnOperation() { t_bypass = bypass, t_own = own; }
};
// Passes on a request to end the thread that came during an operation, see
// PumpMessages.
struct QuitGuard {
    ~QuitGuard() {
        if (std::exchange(t_quit, false)) PostQuitMessage(t_quitCode);
    }
};

OpState& StateLocked(IFileOperation* op) {
    auto [it, inserted] = g_ops.try_emplace(op);
    if (inserted) g_opCount++;
    return it->second;
}

void MarkUnsupported(IFileOperation* op, const wchar_t* why) {
    if (op == t_own) return;
    SrwGuard g(&g_lock);
    OpState& s = StateLocked(op);
    if (!s.unsupported) s.why = why;
    s.unsupported = true;
}

std::wstring FsPath(IShellItem* item) {
    if (!item) return std::wstring();
    PWSTR p = nullptr;
    if (FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &p)) || !p) return std::wstring();
    std::wstring s = p;
    CoTaskMemFree(p);
    return s;
}

// Records one queued copy or move. False: not a plain one in the file system.
bool AddItem(OpState& s, const std::wstring& src, const std::wstring& destFolder, LPCWSTR name,
             bool move) {
    if (src.empty() || destFolder.empty()) return false;
    if (!s.items.empty() && s.move != move) return false;
    s.move = move;
    TopItem t;
    t.src = src;
    t.destFolder = destFolder;
    t.name = (name && *name) ? name : FileNameOf(src);
    s.items.push_back(std::move(t));
    return true;
}

// The items behind CopyItems' IUnknown: IShellItemArray, IDataObject, IPersistIDList or
// one IShellItem. Not IEnumShellItems: it can be gone through only once, by Windows.
bool CollectItems(IUnknown* items, std::vector<IShellItem*>& out) {
    IShellItemArray* arr = nullptr;
    if (FAILED(items->QueryInterface(IID_PPV_ARGS(&arr)))) {
        IDataObject* data = nullptr;
        if (SUCCEEDED(items->QueryInterface(IID_PPV_ARGS(&data)))) {
            HRESULT hr = SHCreateShellItemArrayFromDataObject(data, IID_PPV_ARGS(&arr));
            data->Release();
            if (FAILED(hr)) return false;
        }
    }
    if (arr) {
        DWORD n = 0;
        bool ok = SUCCEEDED(arr->GetCount(&n));
        for (DWORD i = 0; ok && i < n; i++) {
            IShellItem* it = nullptr;
            if (FAILED(arr->GetItemAt(i, &it))) ok = false;
            else out.push_back(it);
        }
        arr->Release();
        return ok;
    }
    IPersistIDList* pid = nullptr;
    if (SUCCEEDED(items->QueryInterface(IID_PPV_ARGS(&pid)))) {
        PIDLIST_ABSOLUTE idl = nullptr;
        HRESULT hr = pid->GetIDList(&idl);
        pid->Release();
        if (FAILED(hr)) return false;
        IShellItem* it = nullptr;
        hr = SHCreateItemFromIDList(idl, IID_PPV_ARGS(&it));
        CoTaskMemFree(idl);
        if (FAILED(hr)) return false;
        out.push_back(it);
        return true;
    }
    IShellItem* one = nullptr;
    if (SUCCEEDED(items->QueryInterface(IID_PPV_ARGS(&one)))) {
        out.push_back(one);
        return true;
    }
    return false;
}

// --- Hooks: recording -------------------------------------------------------

ULONG STDMETHODCALLTYPE Release_Hook(IFileOperation* op) {
    InHook inHook;
    if (g_opCount.load(std::memory_order_relaxed)) {
        // Forgotten before the last release and not after it: another operation can
        // have the address by then.
        AcquireSRWLockShared(&g_lock);
        const bool known = g_ops.find(op) != g_ops.end();
        ReleaseSRWLockShared(&g_lock);
        if (known) {
            op->AddRef();
            if (g_Release(op) == 1) {
                SrwGuard g(&g_lock);
                if (g_ops.erase(op)) g_opCount--;
            }
        }
    }
    return g_Release(op);
}

HRESULT STDMETHODCALLTYPE Advise_Hook(IFileOperation* op, IFileOperationProgressSink* sink,
                                      DWORD* cookie) {
    InHook inHook;
    HRESULT hr = g_Advise(op, sink, cookie);
    if (SUCCEEDED(hr) && sink && cookie && op != t_own) {
        SrwGuard g(&g_lock);
        StateLocked(op).sinks.push_back({*cookie, sink});
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE Unadvise_Hook(IFileOperation* op, DWORD cookie) {
    InHook inHook;
    {
        SrwGuard g(&g_lock);
        auto it = g_ops.find(op);
        if (it != g_ops.end())
            std::erase_if(it->second.sinks, [&](const auto& s) { return s.first == cookie; });
    }
    return g_Unadvise(op, cookie);
}

HRESULT STDMETHODCALLTYPE SetFlags_Hook(IFileOperation* op, DWORD flags) {
    InHook inHook;
    HRESULT hr = g_SetFlags(op, flags);
    if (SUCCEEDED(hr) && op != t_own) {
        SrwGuard g(&g_lock);
        StateLocked(op).flags = flags;
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE SetOwner_Hook(IFileOperation* op, HWND owner) {
    InHook inHook;
    HRESULT hr = g_SetOwner(op, owner);
    if (SUCCEEDED(hr) && op != t_own) {
        SrwGuard g(&g_lock);
        StateLocked(op).owner = owner;
    }
    return hr;
}

// Windows' object knows nothing of what the mod did.
HRESULT STDMETHODCALLTYPE GetAborted_Hook(IFileOperation* op, BOOL* aborted) {
    InHook inHook;
    if (aborted) {
        SrwGuard g(&g_lock);
        auto it = g_ops.find(op);
        if (it != g_ops.end() && it->second.ours) {
            *aborted = it->second.aborted;
            return S_OK;
        }
    }
    return g_GetAborted(op, aborted);
}

HRESULT STDMETHODCALLTYPE SetProgressDialog_Hook(IFileOperation* op, IOperationsProgressDialog* d) {
    InHook inHook;
    MarkUnsupported(op, L"caller's own progress dialog");
    return g_SetProgressDialog(op, d);
}

HRESULT STDMETHODCALLTYPE ApplyPropertiesToItem_Hook(IFileOperation* op, IUnknown* i) {
    InHook inHook;
    MarkUnsupported(op, L"property change");
    return g_ApplyPropertiesToItem(op, i);
}
HRESULT STDMETHODCALLTYPE ApplyPropertiesToItems_Hook(IFileOperation* op, IUnknown* i) {
    InHook inHook;
    MarkUnsupported(op, L"property change");
    return g_ApplyPropertiesToItems(op, i);
}
HRESULT STDMETHODCALLTYPE RenameItem_Hook(IFileOperation* op, IShellItem* i, LPCWSTR n,
                                          IFileOperationProgressSink* s) {
    InHook inHook;
    MarkUnsupported(op, L"rename");
    return g_RenameItem(op, i, n, s);
}
HRESULT STDMETHODCALLTYPE RenameItems_Hook(IFileOperation* op, IUnknown* i, LPCWSTR n) {
    InHook inHook;
    MarkUnsupported(op, L"rename");
    return g_RenameItems(op, i, n);
}
HRESULT STDMETHODCALLTYPE DeleteItem_Hook(IFileOperation* op, IShellItem* i,
                                          IFileOperationProgressSink* s) {
    InHook inHook;
    MarkUnsupported(op, L"delete");
    return g_DeleteItem(op, i, s);
}
HRESULT STDMETHODCALLTYPE DeleteItems_Hook(IFileOperation* op, IUnknown* i) {
    InHook inHook;
    MarkUnsupported(op, L"delete");
    return g_DeleteItems(op, i);
}
HRESULT STDMETHODCALLTYPE NewItem_Hook(IFileOperation* op, IShellItem* d, DWORD a, LPCWSTR n,
                                       LPCWSTR t, IFileOperationProgressSink* s) {
    InHook inHook;
    MarkUnsupported(op, L"new item");
    return g_NewItem(op, d, a, n, t, s);
}

void QueueItem(IFileOperation* op, IShellItem* item, IShellItem* dest, LPCWSTR name,
               IFileOperationProgressSink* sink, bool move) {
    if (sink) {
        MarkUnsupported(op, L"per-item progress sink");
        return;
    }
    // Not under the lock: these are other people's objects.
    const std::wstring src = FsPath(item), folder = FsPath(dest);
    SrwGuard g(&g_lock);
    OpState& s = StateLocked(op);
    if (!s.unsupported && !AddItem(s, src, folder, name, move)) {
        s.unsupported = true;
        s.why = L"not a file system item";
    }
}

void QueueItems(IFileOperation* op, IUnknown* items, IShellItem* dest, bool move) {
    std::vector<IShellItem*> list;
    bool ok = items && CollectItems(items, list);
    const std::wstring folder = FsPath(dest);
    std::vector<std::wstring> paths;
    for (IShellItem* it : list) {
        paths.push_back(FsPath(it));
        it->Release();
    }
    SrwGuard g(&g_lock);
    OpState& s = StateLocked(op);
    for (const std::wstring& p : paths) {
        if (!ok || s.unsupported) break;
        if (!AddItem(s, p, folder, nullptr, move)) ok = false;
    }
    if (!ok && !s.unsupported) {
        s.unsupported = true;
        s.why = L"not a file system item";
    }
}

HRESULT STDMETHODCALLTYPE CopyItem_Hook(IFileOperation* op, IShellItem* item, IShellItem* dest,
                                        LPCWSTR name, IFileOperationProgressSink* sink) {
    InHook inHook;
    HRESULT hr = g_CopyItem(op, item, dest, name, sink);
    if (SUCCEEDED(hr) && op != t_own) QueueItem(op, item, dest, name, sink, false);
    return hr;
}
HRESULT STDMETHODCALLTYPE CopyItems_Hook(IFileOperation* op, IUnknown* items, IShellItem* dest) {
    InHook inHook;
    HRESULT hr = g_CopyItems(op, items, dest);
    if (SUCCEEDED(hr) && op != t_own) QueueItems(op, items, dest, false);
    return hr;
}
HRESULT STDMETHODCALLTYPE MoveItem_Hook(IFileOperation* op, IShellItem* item, IShellItem* dest,
                                        LPCWSTR name, IFileOperationProgressSink* sink) {
    InHook inHook;
    HRESULT hr = g_MoveItem(op, item, dest, name, sink);
    if (SUCCEEDED(hr) && op != t_own) QueueItem(op, item, dest, name, sink, true);
    return hr;
}
HRESULT STDMETHODCALLTYPE MoveItems_Hook(IFileOperation* op, IUnknown* items, IShellItem* dest) {
    InHook inHook;
    HRESULT hr = g_MoveItems(op, items, dest);
    if (SUCCEEDED(hr) && op != t_own) QueueItems(op, items, dest, true);
    return hr;
}

// --- Deciding -----------------------------------------------------------------

// Moving one of these (Documents, Downloads, ...) also changes a setting, which
// Windows takes care of. True when one is at `path` or somewhere inside it.
bool HasKnownFolder(const std::wstring& path, const std::vector<std::wstring>& known) {
    for (const std::wstring& k : known)
        if (SameOrInside(k, path)) return true;
    return false;
}

std::vector<std::wstring> KnownFolders() {
    std::vector<std::wstring> out;
    IKnownFolderManager* m = nullptr;
    if (FAILED(CoCreateInstance(CLSID_KnownFolderManager, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&m))))
        return out;
    KNOWNFOLDERID* ids = nullptr;
    UINT n = 0;
    if (SUCCEEDED(m->GetFolderIds(&ids, &n))) {
        for (UINT i = 0; i < n; i++) {
            PWSTR p = nullptr;
            if (SUCCEEDED(SHGetKnownFolderPath(ids[i], KF_FLAG_DONT_VERIFY, nullptr, &p)) && p)
                out.push_back(p);
            CoTaskMemFree(p);
        }
        CoTaskMemFree(ids);
    }
    m->Release();
    return out;
}

// A saved web page: Windows keeps "page.htm" and its "page_files" folder together,
// whichever of the two is selected. "_files" is translated ("-Dateien", "_dosyalar"), so
// any such folder counts.
constexpr wchar_t kPageSeparators[] = L"_-. ";
bool HasConnectedFolder(const std::wstring& file) {
    const std::wstring name = FileNameOf(file);
    const size_t dot = name.find_last_of(L'.');
    if (dot == std::wstring::npos || _wcsnicmp(name.c_str() + dot, L".htm", 4)) return false;
    WIN32_FIND_DATAW fd;
    const std::wstring stem = name.substr(0, dot);
    HANDLE f = FindFirstFileW(Verbatim(Join(ParentOf(file), stem + L"?*")).c_str(), &fd);
    if (f == INVALID_HANDLE_VALUE) return false;
    bool found = false;
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            wcslen(fd.cFileName) > stem.size() && wcschr(kPageSeparators, fd.cFileName[stem.size()]))
            found = true;
    } while (!found && FindNextFileW(f, &fd));
    FindClose(f);
    return found;
}
bool HasConnectedPage(const std::wstring& folder) {
    const std::wstring name = FileNameOf(folder);
    const size_t at = name.find_last_of(kPageSeparators);
    if (at == std::wstring::npos || !at) return false;
    const std::wstring page = Join(ParentOf(folder), name.substr(0, at));
    return Exists(page + L".htm") || Exists(page + L".html");
}

// Explorer's option to ask before two folders are merged.
bool AsksBeforeMerging() {
    DWORD hide = 1, size = sizeof(hide);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
                 L"HideMergeConflicts", RRF_RT_REG_DWORD, nullptr, &hide, &size);
    return hide == 0;
}

// Copying over an older copy: true when more files are there already than are
// new. Windows has to replace the first kind either way, and is a little faster
// when it does the whole copy then. Looks around for half a second at most.
bool MostlyThere(const std::vector<TopItem>& items) {
    const ULONGLONG limit = GetTickCount64() + 500;
    uint64_t taken = 0, fresh = 0;
    struct Pair {
        std::wstring src, dst;  // dst is empty for a new folder
    };
    std::vector<Pair> stack;
    auto large = [](DWORD high, DWORD low) {
        return (((uint64_t)high << 32) | low) >= kLargeLimit;
    };
    for (const TopItem& t : items) {
        if (t.IsDir()) stack.push_back({t.src, t.existed ? t.Dst() : std::wstring()});
        else if (t.existed) taken++;
        else if (large(t.data.nFileSizeHigh, t.data.nFileSizeLow)) return false;
        else fresh++;
    }
    auto less = [](const std::wstring& a, const std::wstring& b) {
        return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) == CSTR_LESS_THAN;
    };
    auto list = [&](const std::wstring& dir, auto&& each) {
        WIN32_FIND_DATAW fd;
        HANDLE f = FindFirstFileExW(Join(Verbatim(dir), L"*").c_str(), FindExInfoBasic, &fd,
                                    FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
        if (f == INVALID_HANDLE_VALUE) return;
        do {
            if (wcscmp(fd.cFileName, L".") && wcscmp(fd.cFileName, L"..")) each(fd);
        } while (GetTickCount64() < limit && FindNextFileW(f, &fd));
        FindClose(f);
    };
    while (!stack.empty() && GetTickCount64() < limit) {
        const Pair p = std::move(stack.back());
        stack.pop_back();
        std::set<std::wstring, decltype(less)> there(less);
        if (!p.dst.empty())
            list(p.dst, [&](const WIN32_FIND_DATAW& fd) { there.insert(fd.cFileName); });
        bool found = false;
        list(p.src, [&](const WIN32_FIND_DATAW& fd) {
            const bool has = there.count(fd.cFileName) != 0;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT))
                    stack.push_back({Join(p.src, fd.cFileName),
                                     has ? Join(p.dst, fd.cFileName) : std::wstring()});
            } else if (has) {
                taken++;
            } else {
                fresh++;
                if (large(fd.nFileSizeHigh, fd.nFileSizeLow)) found = true;
            }
        });
        if (found) return false;  // a new big file: worth it in any case
    }
    return taken > fresh;
}

// Null when Darter can take the whole operation, else the reason it cannot.
const wchar_t* Check(std::vector<TopItem>& items, const Settings& s, bool move, DWORD flags) {
    if (items.empty()) return L"nothing queued";
    if (move && !s.moves) return L"move";
    if (flags & (FOF_FILESONLY | FOF_NORECURSION | FOFX_PREFERHARDLINK)) return L"unusual flags";
    // Like Windows' by default, the mod's moves take on the permissions of the
    // destination folder.
    if (move && (flags & FOFX_MOVEACLSACROSSVOLUMES)) return L"move with its permissions";
    size_t fresh = 0;
    bool worthIt = false;
    std::vector<std::wstring> known;
    if (move) known = KnownFolders();
    if (move && known.empty()) return L"known folders not readable";
    // The volume is asked about once per folder: with thousands of selected
    // files these queries took seconds before the copy window could show.
    std::map<std::wstring, VolumeClass> volumes;
    std::map<std::pair<std::wstring, std::wstring>, bool> differ;
    auto volumeOf = [&](const std::wstring& folder) {
        auto it = volumes.find(folder);
        if (it == volumes.end()) it = volumes.emplace(folder, ClassifyVolume(folder)).first;
        return it->second;
    };
    // Compared by where they really are: a junction or a subst drive can lead from the
    // destination back into the source.
    std::map<std::wstring, std::wstring> reals;
    auto realOf = [&](const std::wstring& folder) {
        auto it = reals.find(folder);
        if (it == reals.end()) it = reals.emplace(folder, RealPath(folder)).first;
        return it->second;
    };
    auto less = [](const std::wstring& a, const std::wstring& b) {
        return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) == CSTR_LESS_THAN;
    };
    std::set<std::wstring, decltype(less)> dirs(less);
    for (TopItem& t : items) {
        if (t.name.empty() || t.name.find_first_of(L"\\/:") != std::wstring::npos)
            return L"unusual name";
        if (!GetFileAttributesExW(Verbatim(t.src).c_str(), GetFileExInfoStandard, &t.data))
            return L"source not readable";
        DWORD fa = GetFileAttributesW(Verbatim(t.destFolder).c_str());
        if (fa == INVALID_FILE_ATTRIBUTES || !(fa & FILE_ATTRIBUTE_DIRECTORY))
            return L"destination is not a folder";
        // Many things are decided for the destination as a whole.
        if (_wcsicmp(t.destFolder.c_str(), items.front().destFolder.c_str()))
            return L"several destinations";
        const std::wstring dst = t.Dst();
        const std::wstring realDst = Join(realOf(t.destFolder), t.name);
        const std::wstring realSrc = Join(realOf(ParentOf(t.src)), FileNameOf(t.src));
        if (SameOrInside(dst, t.src) || SameOrInside(realDst, realSrc)) return L"into itself";
        const DWORD there = GetFileAttributesW(Verbatim(dst).c_str());
        t.existed = there != INVALID_FILE_ATTRIBUTES;
        if (t.existed) {
            // The new files of a copy are copied; Windows then asks about the
            // ones that are there already. Anything less plain is all Windows'.
            if (move) return L"name conflict in a move";
            if (flags & FOF_RENAMEONCOLLISION) return L"copy under a new name";
            if (SameOrInside(t.src, dst) || SameOrInside(realSrc, realDst)) return L"into a parent folder";
            if (((there & FILE_ATTRIBUTE_DIRECTORY) != 0) != t.IsDir())
                return L"a file and a folder with one name";
            if (there & FILE_ATTRIBUTE_REPARSE_POINT) return L"destination is a link";
            if (t.IsDir() && AsksBeforeMerging()) return L"asks before merging folders";
        } else {
            fresh++;
        }
        if (t.IsDir()) {
            if (t.data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) return L"folder link";
            worthIt = true;
            dirs.insert(realSrc);
            if (!(flags & FOF_NO_CONNECTED_ELEMENTS) && HasConnectedPage(t.src))
                return L"folder of a web page";
        } else {
            uint64_t size = ((uint64_t)t.data.nFileSizeHigh << 32) | t.data.nFileSizeLow;
            if (size >= kLargeLimit && s.darterLarge && !t.existed) worthIt = true;
            // Windows does not do any of this.
            if (s.verify || (s.permissions && !move) || (s.skipSame && t.existed)) worthIt = true;
            if (!(flags & FOF_NO_CONNECTED_ELEMENTS) && HasConnectedFolder(t.src))
                return L"web page with its folder";
        }
        if (move) {
            if (t.data.dwFileAttributes & FILE_ATTRIBUTE_SYSTEM) return L"move of a system item";
            if (HasKnownFolder(t.src, known)) return L"move of a known folder";
            const auto pair = std::make_pair(ParentOf(t.src), t.destFolder);
            auto it = differ.find(pair);
            if (it == differ.end())
                it = differ.emplace(pair, OnDifferentVolumes(pair.first, pair.second)).first;
            if (!it->second) return L"move on one drive";
        }
        for (VolumeClass c : {volumeOf(ParentOf(t.src)), volumeOf(t.destFolder)}) {
            if (c == VolumeClass::Other) return L"not a plain local volume";
            if (c == VolumeClass::Network && !s.network) return L"network share";
        }
    }
    // A folder and something inside it, as search results can have.
    for (const TopItem& t : items)
        for (std::wstring up = realOf(ParentOf(t.src)); up.size() > 3 && !dirs.empty();) {
            if (dirs.count(up)) return L"an item inside another one";
            std::wstring next = ParentOf(up);
            if (next.size() >= up.size()) break;
            up = std::move(next);
        }
    // Two items with the same target name: Windows decides.
    std::vector<std::wstring> targets;
    targets.reserve(items.size());
    for (const TopItem& t : items) targets.push_back(t.Dst());
    std::sort(targets.begin(), targets.end(), less);
    for (size_t i = 1; i < targets.size(); i++)
        if (!less(targets[i - 1], targets[i])) return L"two items with one name";
    if (!worthIt && fresh < 2) return L"nothing to gain";
    if (fresh < items.size() && !s.skipSame && MostlyThere(items)) return L"most files are there already";
    return nullptr;
}

// --- The Windows copy window -------------------------------------------------

// Works out what a copy window shows; the two windows below only display it.
class CopyWindow : public Ui {
   public:
    void Update(Shared& sh) override {
        DWORD now = GetTickCount();
        // Name the file being copied, as Explorer's own engine does: the
        // window's text and its time estimate move on with these calls.
        if (now - lastItem_ >= 500) {
            lastItem_ = now;
            // Every 0.5 s with a new file, at least once a second with the
            // same one (big files keep one name for a long time).
            std::wstring cur = sh.Current(now);
            if (!cur.empty() && (cur != shown_ || now - lastSame_ >= 1000)) {
                shown_ = cur;
                lastSame_ = now;
                ShowItem(cur);
            }
        }
        // Progress a few times a second, like Explorer; always the last one.
        bool done = sh.scanDone && sh.filesDone >= sh.filesTotal;
        if (now - lastProgress_ < 200 && !done) return;
        uint64_t step = lastProgress_ && !sh.paused ? now - lastProgress_ : 0;
        lastProgress_ = now;
        // Points are kilobytes plus 64 per file: every file moves the bar a
        // little, and the numbers stay small (a time estimate inside the
        // window may not cope with 64-bit byte counts).
        Numbers n;
        const bool counted = sh.counted || sh.scanDone;
        n.files = sh.filesDone, n.filesAll = sh.filesTotal;
        n.bytes = sh.bytesDone, n.bytesAll = sh.bytesTotal;
        if (!sh.scanDone) {
            n.filesAll = std::max(n.filesAll, sh.filesCounted.load());
            n.bytesAll = std::max(n.bytesAll, sh.bytesCounted.load());
        }
        n.bytes = std::min(n.bytes, n.bytesAll);
        n.files = std::min(n.files, n.filesAll);
        n.pointsAll = (n.bytesAll >> 10) + n.filesAll * 64;
        uint64_t work = (n.bytes >> 10) + n.files * 64;
        if (sh.settings.verify) {
            // Reading it all again is the other half of the work.
            n.pointsAll += n.bytesAll >> 10;
            work += std::min(sh.bytesVerified.load(), n.bytesAll) >> 10;
        }
        n.points = steady_.Step(work, n.pointsAll, step, !counted);
        // The bar never goes back: without the real total it stays at the start.
        if (!counted) n.points = 0;
        if (done) n.points = n.pointsAll;
        ShowProgress(n);
    }

   protected:
    struct Numbers {
        uint64_t points = 0, pointsAll = 0, files = 0, filesAll = 0, bytes = 0, bytesAll = 0;
    };
    virtual void ShowItem(const std::wstring& path) = 0;
    virtual void ShowProgress(const Numbers& n) = 0;

   private:
    std::wstring shown_;
    DWORD lastItem_ = 0, lastSame_ = 0, lastProgress_ = 0;
    SteadyProgress steady_;
};

// The plain progress dialog that Windows has a documented interface for. Used
// where the modern copy window is not available.
class ClassicWindow : public CopyWindow {
   public:
    ClassicWindow(HWND owner, const std::vector<TopItem>& items, bool move) {
        if (FAILED(CoCreateInstance(CLSID_ProgressDialog, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(&d_))))
            return;
        // Without OPPROGDLG_ENABLEPAUSE the window has no Pause button.
        if (FAILED(d_->StartProgressDialog(owner, OPPROGDLG_ENABLEPAUSE))) {
            d_->Release();
            d_ = nullptr;
            return;
        }
        d_->SetOperation(move ? SPACTION_MOVING : SPACTION_COPYING);
        // Run mode from the start: copying begins while the scan is still
        // going, and the "items found" text of the preflight mode stayed on
        // screen. The totals simply grow until the scan ends.
        d_->SetMode(PDM_RUN);
        SHCreateItemFromParsingName(ParentOf(items.front().src).c_str(), nullptr,
                                    IID_PPV_ARGS(&from_));
        SHCreateItemFromParsingName(items.front().destFolder.c_str(), nullptr,
                                    IID_PPV_ARGS(&to_));
        if (from_ && to_) d_->UpdateLocations(from_, to_, nullptr);
        d_->ResetTimer();
    }
    ~ClassicWindow() override {
        if (d_) {
            d_->StopProgressDialog();
            d_->Release();
        }
        if (from_) from_->Release();
        if (to_) to_->Release();
    }
    bool Cancelled() override { return Status() == PDOPS_CANCELLED; }
    bool Paused() override {
        bool p = Status() == PDOPS_PAUSED;
        if (d_ && p != paused_) {
            paused_ = p;
            if (p) d_->PauseTimer();
            else d_->ResumeTimer();
        }
        return p;
    }

   private:
    void ShowItem(const std::wstring& path) override {
        if (!d_ || !from_ || !to_) return;
        IShellItem* item = nullptr;
        SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item));
        d_->UpdateLocations(from_, to_, item);
        if (item) item->Release();
    }
    void ShowProgress(const Numbers& n) override {
        if (d_)
            d_->UpdateProgress(n.points, n.pointsAll, n.bytes, n.bytesAll, n.files, n.filesAll);
    }
    PDOPSTATUS Status() {
        PDOPSTATUS st = PDOPS_RUNNING;
        if (d_) d_->GetOperationStatus(&st);
        return st;
    }
    IOperationsProgressDialog* d_ = nullptr;
    IShellItem* from_ = nullptr;
    IShellItem* to_ = nullptr;
    bool paused_ = false;
};

// Explorer's own copy window (since Windows 8), with the speed graph. Windows'
// copy engine does not draw it either: it registers a "tile" with a service in
// shell32 and writes its numbers into a data object that the tile reads. This
// does the same. The interfaces are not documented, so each one is asked for by
// its exact ID, and the classic window is used if any of them is missing.

constexpr CLSID kStatusService = {
    0x515980C3, 0x57FE, 0x4C1E, {0xA5, 0x61, 0x73, 0x0D, 0xD2, 0x56, 0xAB, 0x98}};
constexpr IID kIOperationStatusService = {
    0x6D5174EC, 0xF425, 0x4CD9, {0x86, 0x43, 0xCF, 0x36, 0x04, 0x29, 0x87, 0xF1}};
constexpr IID kIOperationStatusTile = {
    0x4AE7498C, 0xE1C0, 0x475F, {0x85, 0x73, 0x41, 0xC2, 0x61, 0x27, 0xC5, 0xD8}};
constexpr IID kIOperationStatusSink = {
    0x3187A9FF, 0x04FB, 0x490A, {0x89, 0x3C, 0xF1, 0xCD, 0x10, 0x60, 0x42, 0x5A}};
constexpr IID kIOperationDataReader = {
    0xF2A2FD13, 0x5792, 0x4143, {0x9F, 0x56, 0x38, 0xF5, 0x1E, 0x29, 0x06, 0xFF}};
constexpr IID kIOperationDataWriter = {
    0xA0291063, 0x614A, 0x413E, {0xBA, 0xC9, 0xD9, 0xE6, 0x2D, 0xEB, 0x4B, 0x92}};

struct IOperationDataWriter : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE WriteLocations(IShellItem* from, IShellItem* to) = 0;
    virtual HRESULT STDMETHODCALLTYPE WriteCurrentItem(IShellItem* item) = 0;
    virtual HRESULT STDMETHODCALLTYPE WriteProgressValues(ULONGLONG points, ULONGLONG pointsAll,
                                                          ULONGLONG items, ULONGLONG itemsAll,
                                                          ULONGLONG bytes, ULONGLONG bytesAll) = 0;
};
struct IOperationStatusTile : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Advise(IUnknown* sink, DWORD* cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE Unadvise(DWORD cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetOperationType(int type) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMode(int mode) = 0;
    virtual HRESULT STDMETHODCALLTYPE DisplayInterrupt(IUnknown* interrupt) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveOperationTile() = 0;
    virtual HRESULT STDMETHODCALLTYPE Slot9() = 0;  // not used here
    virtual HRESULT STDMETHODCALLTYPE OnPausedCallback() = 0;
    virtual HRESULT STDMETHODCALLTYPE OnResumedCallback() = 0;
};
struct IOperationStatusService : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE RegisterOperationTile(HWND owner, DWORD flags,
                                                            DWORD extendedFlags, ULONGLONG,
                                                            IUnknown* reader, REFIID riid,
                                                            void** tile) = 0;
};
constexpr int kOperationCopy = 1, kOperationMove = 2;
constexpr int kModePrepare = 1, kModeRun = 2;

// The window's buttons.
class StatusSink : public IUnknown {
   public:
    std::atomic<bool> cancelled{false}, paused{false};

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (riid == IID_IUnknown || riid == kIOperationStatusSink) {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG n = --refs_;
        if (!n) delete this;
        return n;
    }
    // In the order of the interface.
    virtual HRESULT STDMETHODCALLTYPE OnCancel() {
        cancelled = true;
        return S_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE OnPause() {
        paused = true;
        return S_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE OnResume() {
        paused = false;
        return S_OK;
    }
    // Not seen in use; here so that a call would not run off the table.
    virtual HRESULT STDMETHODCALLTYPE Spare6() { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE Spare7() { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE Spare8() { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE Spare9() { return E_NOTIMPL; }

   private:
    virtual ~StatusSink() = default;
    std::atomic<ULONG> refs_{1};
};

using CreateDataProvider_t = HRESULT(STDMETHODCALLTYPE*)(REFIID, void**);

// The threads of the copy windows, which close a little after their copies, and those
// of the pastes onto and from phones.
// Wh_ModUninit waits for them: they run this module's code.
SRWLOCK g_windowThreadsLock = SRWLOCK_INIT;
std::vector<HANDLE> g_windowThreads;

void KeepThread(HANDLE t) {
    SrwGuard g(&g_windowThreadsLock);
    std::erase_if(g_windowThreads, [](HANDLE h) {
        if (WaitForSingleObject(h, 0) != WAIT_OBJECT_0) return false;
        CloseHandle(h);  // ended
        return true;
    });
    g_windowThreads.push_back(t);
}

void WaitForWindowThreads() {
    std::vector<HANDLE> threads;
    {
        SrwGuard g(&g_windowThreadsLock);
        threads.swap(g_windowThreads);
    }
    for (HANDLE t : threads) {
        WaitForSingleObject(t, INFINITE);
        CloseHandle(t);
    }
}

bool IsWindows11() {
    static const bool is = [] {
        auto get = (LONG(WINAPI*)(OSVERSIONINFOW*))GetProcAddress(
            GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
        OSVERSIONINFOW v = {};
        v.dwOSVersionInfoSize = sizeof(v);
        return get && get(&v) == 0 &&
               (v.dwMajorVersion > 10 || (v.dwMajorVersion == 10 && v.dwBuildNumber >= 22000));
    }();
    return is;
}

class ModernWindow : public CopyWindow {
   public:
    // Only on Windows 11: the interfaces are undocumented and were not tried
    // on Windows 10. Also false where this Windows has no such window, or where
    // another mod asks for the old one (that is the function such mods hook).
    static bool Available() {
        if (!IsWindows11()) return false;
        HMODULE shell = GetModuleHandleW(L"shell32.dll");
        if (!shell || !GetProcAddress(shell, "SHELL32_CreateDefaultOperationDataProvider"))
            return false;
        auto wanted = (BOOL(STDMETHODCALLTYPE*)())GetProcAddress(
            shell, "SHELL32_CanDisplayWin8CopyDialog");
        return wanted && wanted();
    }

    ModernWindow(HWND owner, const std::vector<TopItem>& items, bool move)
        : owner_(owner), items_(items), link_(std::make_shared<Link>()) {
        link_->owner = owner;
        link_->move = move;
        link_->from = ParentOf(items.front().src);
        link_->to = items.front().destFolder;
        link_->quit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        // Only ever set: the thread may have set it by now.
        if (!link_->quit || !StartWindow(link_)) link_->failed = true;
    }
    // The window fades out by itself; the copy does not wait for that.
    ~ModernWindow() override {
        if (link_->quit) SetEvent(link_->quit);
    }
    void Update(Shared& sh) override {
        if (link_->failed) {
            if (!classic_) classic_ = std::make_unique<ClassicWindow>(owner_, items_, link_->move);
            classic_->Update(sh);
            return;
        }
        CopyWindow::Update(sh);
    }
    bool Cancelled() override {
        return classic_ ? classic_->Cancelled() : link_->sink->cancelled.load();
    }
    bool Paused() override { return classic_ ? classic_->Paused() : link_->sink->paused.load(); }

   private:
    // What the copying thread and the window's thread share.
    struct Link {
        HWND owner = nullptr;
        bool move = false;
        std::wstring from, to;
        HANDLE quit = nullptr;
        StatusSink* const sink = new StatusSink;
        std::atomic<bool> failed{false};

        SRWLOCK lock = SRWLOCK_INIT;  // for the next three
        std::wstring item;
        Numbers numbers;
        bool fresh = false;

        ~Link() {
            if (quit) CloseHandle(quit);
            sink->Release();
        }
    };

    void ShowItem(const std::wstring& path) override {
        SrwGuard g(&link_->lock);
        link_->item = path;
    }
    void ShowProgress(const Numbers& n) override {
        SrwGuard g(&link_->lock);
        link_->numbers = n;
        link_->fresh = true;
    }

    // The window has its own thread, like Explorer's: it stays responsive
    // whatever the copying thread is busy with.
    static bool StartWindow(const std::shared_ptr<Link>& link) {
        auto arg = std::make_unique<std::shared_ptr<Link>>(link);
        HANDLE t = CreateThread(nullptr, 0, Thread, arg.get(), 0, nullptr);
        if (!t) return false;
        arg.release();  // the thread's now
        // Ahead of the workers, or it opens late and stutters on a busy machine.
        SetThreadPriority(t, THREAD_PRIORITY_ABOVE_NORMAL);
        KeepThread(t);
        return true;
    }
    static DWORD WINAPI Thread(void* p) {
        std::unique_ptr<std::shared_ptr<Link>> link(static_cast<std::shared_ptr<Link>*>(p));
        if (SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) {
            Tile(**link).Main();
            CoUninitialize();
        } else {
            (*link)->failed = true;
        }
        return 0;
    }

    // The window's side. Only used on its thread.
    class Tile {
       public:
        explicit Tile(Link& link) : link_(link) {}
        ~Tile() {
            Drop(tile_);
            Drop(service_);
            Drop(writer_);
            Drop(reader_);
        }
        void Main() {
            // No window for a copy that is over in a moment.
            if (WaitForSingleObject(link_.quit, 150) == WAIT_OBJECT_0) return;
            HRESULT hr = Open();
            if (FAILED(hr)) {
                Wh_Log(L"No modern copy window (0x%08X), using the classic one", (unsigned)hr);
                link_.failed = true;
            }
            bool paused = false;
            while (SUCCEEDED(hr) && MsgWaitForMultipleObjects(1, &link_.quit, FALSE, 100,
                                                              QS_ALLINPUT) != WAIT_OBJECT_0) {
                PumpMessages();
                if (link_.sink->paused != paused) {
                    paused = !paused;
                    if (paused) tile_->OnPausedCallback();
                    else tile_->OnResumedCallback();
                }
                Show();
            }
            if (!tile_) return;
            if (SUCCEEDED(hr)) Show();
            tile_->RemoveOperationTile();
            if (cookie_) tile_->Unadvise(cookie_);
            // First it fades out. Then the service, once released, destroys it;
            // it needs its messages for that, or it leaks its fonts and images.
            PumpWhile([](HWND w) { return IsWindowVisible(w) != FALSE; }, 1500);
            Drop(tile_);
            Drop(service_);
            HWND left = PumpWhile([](HWND) { return true; }, 1500);
            if (left) Wh_Log(L"The copy window did not close");
        }

       private:
        HRESULT Open() {
            auto create = (CreateDataProvider_t)GetProcAddress(
                GetModuleHandleW(L"shell32.dll"), "SHELL32_CreateDefaultOperationDataProvider");
            if (!create) return E_NOTIMPL;
            HRESULT hr = create(kIOperationDataReader, (void**)&reader_);
            if (SUCCEEDED(hr))
                hr = reader_->QueryInterface(kIOperationDataWriter, (void**)&writer_);
            if (SUCCEEDED(hr))
                hr = CoCreateInstance(kStatusService, nullptr, CLSCTX_INPROC_SERVER,
                                      kIOperationStatusService, (void**)&service_);
            if (SUCCEEDED(hr))
                // The second argument is the operation's FOF_ flags, which
                // Windows' own copy passes on from SetOperationFlags.
                hr = service_->RegisterOperationTile(link_.owner, FOF_NOCONFIRMMKDIR, 0, 0,
                                                     reader_, kIOperationStatusTile,
                                                     (void**)&tile_);
            if (SUCCEEDED(hr)) hr = tile_->Advise(link_.sink, &cookie_);
            if (FAILED(hr)) return hr;
            IShellItem* from = nullptr;
            IShellItem* to = nullptr;
            SHCreateItemFromParsingName(link_.from.c_str(), nullptr, IID_PPV_ARGS(&from));
            SHCreateItemFromParsingName(link_.to.c_str(), nullptr, IID_PPV_ARGS(&to));
            if (from && to) writer_->WriteLocations(from, to);
            if (from) from->Release();
            if (to) to->Release();
            tile_->SetMode(kModePrepare);
            tile_->SetOperationType(link_.move ? kOperationMove : kOperationCopy);
            Show();
            // Run mode at once, though files may still be counted: copying has
            // begun already.
            tile_->SetMode(kModeRun);
            return S_OK;
        }
        // Passes on what the copying thread left for the window.
        void Show() {
            std::wstring item;
            Numbers n;
            bool fresh;
            {
                SrwGuard g(&link_.lock);
                item.swap(link_.item);
                n = link_.numbers;
                fresh = std::exchange(link_.fresh, false);
            }
            IShellItem* it = nullptr;
            if (!item.empty() &&
                FAILED(SHCreateItemFromParsingName(item.c_str(), nullptr, IID_PPV_ARGS(&it)))) {
                // Not there yet, as with a file from a phone: just by its name.
                it = nullptr;
                if (PIDLIST_ABSOLUTE id = SHSimpleIDListFromPath(item.c_str())) {
                    SHCreateItemFromIDList(id, IID_PPV_ARGS(&it));
                    CoTaskMemFree(id);
                }
            }
            if (it) {
                writer_->WriteCurrentItem(it);
                it->Release();
            }
            if (fresh)
                writer_->WriteProgressValues(n.points, n.pointsAll, n.files, n.filesAll, n.bytes,
                                             n.bytesAll);
        }
        template <class T>
        static void Drop(T*& p) {
            if (p) p->Release();
            p = nullptr;
        }
        static HWND Window() {
            HWND found = nullptr;
            EnumThreadWindows(
                GetCurrentThreadId(),
                [](HWND w, LPARAM out) -> BOOL {
                    wchar_t name[64] = L"";
                    GetClassNameW(w, name, ARRAYSIZE(name));
                    if (wcscmp(name, L"OperationStatusWindow")) return TRUE;
                    *reinterpret_cast<HWND*>(out) = w;
                    return FALSE;
                },
                reinterpret_cast<LPARAM>(&found));
            return found;
        }
        // Handles messages while there is such a window; returns what is left.
        static HWND PumpWhile(bool (*is)(HWND), DWORD ms) {
            const ULONGLONG limit = GetTickCount64() + ms;
            for (;;) {
                PumpMessages();
                HWND w = Window();
                if (!w || !is(w)) return nullptr;
                if (GetTickCount64() >= limit) return w;
                MsgWaitForMultipleObjects(0, nullptr, FALSE, 15, QS_ALLINPUT);
            }
        }

        Link& link_;
        IUnknown* reader_ = nullptr;
        IOperationDataWriter* writer_ = nullptr;
        IOperationStatusService* service_ = nullptr;
        IOperationStatusTile* tile_ = nullptr;
        DWORD cookie_ = 0;
    };

    const HWND owner_;
    const std::vector<TopItem> items_;
    const std::shared_ptr<Link> link_;
    std::unique_ptr<ClassicWindow> classic_;
};

std::unique_ptr<Ui> OpenCopyWindow(HWND owner, const std::vector<TopItem>& items, bool move) {
    if (ModernWindow::Available()) return std::make_unique<ModernWindow>(owner, items, move);
    return std::make_unique<ClassicWindow>(owner, items, move);
}

IShellItem* ItemFor(const std::wstring& path) {
    IShellItem* it = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&it)))) return nullptr;
    return it;
}

// Hands items to Windows' own copy or move, with its usual messages and prompts.
struct Handed {
    std::vector<std::wstring> lost;  // could not even be handed over
    HRESULT hr = S_OK;
    bool aborted = false;    // something was cancelled or skipped
    bool cancelled = false;  // all of it was
};
using Sinks = std::vector<std::pair<DWORD, IFileOperationProgressSink*>>;
Handed HandToWindows(const std::vector<Fallback>& list, HWND owner, DWORD flags, bool move,
                     const Sinks& sinks = {}) {
    Handed out;
    std::vector<std::wstring>& lost = out.lost;
    if (list.empty()) return out;
    IFileOperation* op = nullptr;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&op)))) {
        for (const auto& f : list) lost.push_back(f.src);
        return out;
    }
    auto own = std::make_unique<OwnOperation>(op);
    if (owner) op->SetOwnerWindow(owner);
    op->SetOperationFlags(flags);
    std::vector<DWORD> cookies;
    for (const auto& s : sinks) {
        DWORD cookie = 0;
        if (SUCCEEDED(op->Advise(s.second, &cookie))) cookies.push_back(cookie);
    }
    int queued = 0;
    // The files of one folder one after another, so that its item is made once.
    std::vector<const Fallback*> sorted;
    for (const auto& f : list) sorted.push_back(&f);
    std::stable_sort(sorted.begin(), sorted.end(), [](const Fallback* a, const Fallback* b) {
        return a->destFolder < b->destFolder;
    });
    std::wstring folder;
    IShellItem* dest = nullptr;
    for (const Fallback* one : sorted) {
        const Fallback& f = *one;
        if (!dest || f.destFolder != folder) {
            if (dest) dest->Release();
            dest = ItemFor(f.destFolder);
            folder = f.destFolder;
        }
        IShellItem* item = dest ? ItemFor(f.src) : nullptr;
        const bool ok = item && SUCCEEDED(move ? op->MoveItem(item, dest, f.name.c_str(), nullptr)
                                               : op->CopyItem(item, dest, f.name.c_str(), nullptr));
        if (ok) queued++;
        else lost.push_back(f.src);
        if (item) item->Release();
    }
    if (dest) dest->Release();
    if (queued) {
        BOOL aborted = FALSE;
        out.hr = op->PerformOperations();
        out.aborted = SUCCEEDED(op->GetAnyOperationsAborted(&aborted)) && aborted;
        constexpr HRESULT kUserCancelled = (HRESULT)0x80270000;  // COPYENGINE_E_USER_CANCELLED
        out.cancelled = out.hr == kUserCancelled || out.hr == E_ABORT ||
                        out.hr == HRESULT_FROM_WIN32(ERROR_CANCELLED);
        Wh_Log(L"Handed %d items to Windows: 0x%08X, aborted=%d", queued, (unsigned)out.hr,
               (int)out.aborted);
    }
    for (DWORD cookie : cookies) op->Unadvise(cookie);
    op->Release();
    return out;
}

void ShowProblems(HWND owner, const Result& r, const std::vector<std::wstring>& lost,
                  bool move) {
    if (lost.empty() && r.notes.empty() && !r.fatalError) return;
    std::wstring text;
    if (r.fatalError)
        text += move ? L"The move stopped because the destination is full. Nothing was removed "
                       L"from the source.\n\n"
                     : L"The copy stopped because the destination is full. Some files were not "
                       L"copied.\n\n";
    if (r.needed)
        text += L"Needed: " + std::to_wstring((r.needed >> 20) + 1) + L" MB, free: " +
                std::to_wstring(r.freeSpace >> 20) + L" MB\n\n";
    if (!lost.empty()) {
        text += move ? L"These items were not moved:\n" : L"These items were not copied:\n";
        for (size_t i = 0; i < lost.size() && i < 10; i++) text += L"  " + lost[i] + L"\n";
        if (lost.size() > 10) text += L"  ...and " + std::to_wstring(lost.size() - 10) + L" more\n";
    }
    for (size_t i = 0; i < r.notes.size() && i < 5; i++) text += r.notes[i] + L"\n";
    if (r.notes.size() > 5) text += L"...and " + std::to_wstring(r.notes.size() - 5) + L" more\n";
    MessageBoxW(owner, text.c_str(), L"Darter Fast Copy", MB_OK | MB_ICONWARNING);
}

// --- Undo ----------------------------------------------------------------------
//
// Explorer's Undo (Ctrl+Z) only knows what IFileOperation did itself, and there
// is no documented way to add an entry for a copy made by other code. So each
// copied top item is renamed aside for a moment, Windows "copies" an empty file
// or folder of the same name into its place, which records the normal "Undo
// Copy" entry, and the real item is renamed back over that name. Undo and Redo
// work on the path, so they then act on the real item.
//
// For a move the empty file or folder is made where the item came from, and moved,
// which records "Undo Move".
//
// Nothing is overwritten: the renames stay in the same folder and never replace,
// and only an empty stand-in is ever removed.

// One thing is missing from the entry of a moved folder: Windows notes every file
// it moves, and it only saw an empty folder. Its Undo then makes that folder at
// the source, finds the other one not empty and stops. So the mod remembers the
// folders it moved, notices when Undo did just that, and moves the contents
// (FinishUndo). The Undo history is shared by all Explorer processes of
// a session and gone after it, and so is this list.
class MovedFolders {
   public:
    using Pair = std::pair<std::wstring, std::wstring>;
    void Add(const std::wstring& a, const std::wstring& b) {
        const std::wstring line = a + L'\t' + b + L'\n';
        Use([&](std::wstring& text) {
            text += line;
            while (text.size() > kMax) text.erase(0, text.find(L'\n') + 1);  // the oldest
        });
    }
    void Remove(const std::wstring& a, const std::wstring& b) {
        const std::wstring line = a + L'\t' + b + L'\n';
        Use([&](std::wstring& text) {
            const size_t at = (L'\n' + text).rfind(L'\n' + line);
            if (at != std::wstring::npos) text.erase(at, line.size());
        });
    }
    std::vector<Pair> All() {
        std::vector<Pair> out;
        Use([&](std::wstring& text) {
            for (size_t at = 0, end; (end = text.find(L'\n', at)) != std::wstring::npos;
                 at = end + 1) {
                const size_t tab = text.find(L'\t', at);
                if (tab < end)
                    out.push_back({text.substr(at, tab - at), text.substr(tab + 1, end - tab - 1)});
            }
        });
        return out;
    }
    // Kept open while the mod is loaded, so the list lives as long as Explorer.
    // Another layout of Data needs another name: an older version may hold it open.
    void Open() {
        map_ = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(Data),
                                  L"Local\\darter-fast-copy-moved-v1");
        mutex_ = CreateMutexW(nullptr, FALSE, L"Local\\darter-fast-copy-moved-lock-v1");
        if (map_) data_ = (Data*)MapViewOfFile(map_, FILE_MAP_WRITE, 0, 0, sizeof(Data));
    }
    void Close() {
        if (data_) UnmapViewOfFile(data_);
        if (map_) CloseHandle(map_);
        if (mutex_) CloseHandle(mutex_);
        data_ = nullptr;
        map_ = mutex_ = nullptr;
    }

   private:
    static constexpr size_t kMax = 60000;
    struct Data {
        DWORD size;
        wchar_t text[kMax];
    };
    template <class F>
    void Use(F f) {
        if (!data_ || !mutex_) return;
        const DWORD got = WaitForSingleObject(mutex_, 2000);
        if (got != WAIT_OBJECT_0 && got != WAIT_ABANDONED) return;
        const std::wstring before(data_->text, std::min<size_t>(data_->size, kMax));
        std::wstring text = before;
        f(text);
        if (text != before) {
            wmemcpy(data_->text, text.data(), text.size());
            data_->size = (DWORD)text.size();
        }
        ReleaseMutex(mutex_);
    }
    HANDLE map_ = nullptr, mutex_ = nullptr;
    Data* data_ = nullptr;
};
MovedFolders g_moved;

constexpr wchar_t kAsideSuffix[] = L".~dfc-undo";

// Copies of more items than this get no entry: recording one renames every item
// and takes roughly 15 to 50 ms for each.
constexpr size_t kUndoMaxItems = 100;

// Puts one "Undo Copy" or "Undo Move" entry for `items` into Explorer's history.
void RecordUndo(const std::vector<TopItem>& items, bool move, HWND owner, DWORD flags,
                std::vector<std::wstring>& notes) {
    const DWORD undo = flags & (FOF_ALLOWUNDO | FOFX_ADDUNDORECORD);
    if (!undo || items.empty()) return;

    wchar_t storage[MAX_PATH] = {};
    if (!Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) {
        Wh_Log(L"No undo entry: no storage folder");
        return;
    }
    SHCreateDirectoryExW(nullptr, storage, nullptr);
    static std::atomic<unsigned> count{0};  // two can end in the same tick
    const std::wstring root = Join(storage, L"undo-" + std::to_wstring(GetCurrentProcessId()) +
                                                L"-" + std::to_wstring(GetTickCount64()) + L"-" +
                                                std::to_wstring(++count));
    if (!CreateDirectoryW(Verbatim(root).c_str(), nullptr)) {
        Wh_Log(L"No undo entry: cannot create %s: %u", root.c_str(), GetLastError());
        return;
    }

    // What gets renamed, decided and written down before anything is.
    std::vector<size_t> which;
    std::vector<Swap> plan;
    for (size_t i = 0; i < items.size(); i++) {
        const TopItem& t = items[i];
        Swap w{t.Dst(), Join(t.destFolder, t.name.substr(0, 200) + kAsideSuffix)};
        // A name already in use is somebody else's: that item is left alone.
        bool taken = Exists(w.aside) || (move && Exists(t.src));
        for (const Swap& other : plan)
            if (CompareStringOrdinal(other.aside.c_str(), -1, w.aside.c_str(), -1, TRUE) ==
                CSTR_EQUAL)
                taken = true;
        if (taken) continue;
        which.push_back(i);
        plan.push_back(w);
    }
    const std::wstring journalPath = Join(root, L"journal");
    HANDLE journal = WriteUndoJournal(journalPath, plan);

    IFileOperation* op = nullptr;
    std::vector<Swap> notBack;  // for the next load
    if (journal != INVALID_HANDLE_VALUE &&
        SUCCEEDED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&op)))) {
        std::vector<Swap> swapped;
        std::vector<Swap> sources;  // stand-ins where moved items were
        auto own = std::make_unique<OwnOperation>(op);
        if (owner) op->SetOwnerWindow(owner);
        op->SetOperationFlags(undo | FOF_SILENT | FOF_NOERRORUI | FOF_NOCONFIRMMKDIR);
        const ULONGLONG deadline = GetTickCount64() + 3000;
        auto back = [&](const Swap& w) {
            if (RenameWait(w.aside, w.real, GetTickCount64() + 10000)) return;
            Wh_Log(L"Could not rename %s back: %u", w.aside.c_str(), GetLastError());
            notes.push_back(L"Could not rename back: " + w.aside);
            notBack.push_back(w);
        };
        for (size_t k = 0; k < plan.size(); k++) {
            const TopItem& t = items[which[k]];
            const Swap& w = plan[k];
            const std::wstring sub = Join(root, std::to_wstring(which[k]));
            // The shell takes no longer paths; the copy then gets its name from the call.
            const bool shorter = !move && Join(sub, t.name).size() >= MAX_PATH;
            const std::wstring holder = move ? t.src : Join(sub, shorter ? L"x" : t.name);
            if (!move && !CreateDirectoryW(Verbatim(sub).c_str(), nullptr)) continue;
            bool made = false;
            if (t.IsDir()) {
                made = CreateDirectoryW(Verbatim(holder).c_str(), nullptr) != FALSE;
            } else {
                HANDLE h = CreateFileW(Verbatim(holder).c_str(), GENERIC_WRITE, 0, nullptr,
                                       CREATE_NEW, 0, nullptr);
                made = h != INVALID_HANDLE_VALUE;
                if (made) CloseHandle(h);
            }
            if (made && move) {
                sources.push_back({holder, IdOf(holder)});
                AddToJournal(journal, {sources.back()});
            }
            IShellItem* item = made ? ItemFor(holder) : nullptr;
            IShellItem* dest = made ? ItemFor(t.destFolder) : nullptr;
            if (item && dest && RenameWait(w.real, w.aside, deadline)) {
                if (SUCCEEDED(move ? op->MoveItem(item, dest, t.name.c_str(), nullptr)
                                   : op->CopyItem(item, dest, shorter ? t.name.c_str() : nullptr, nullptr)))
                    swapped.push_back(w);
                else
                    back(w);
            } else {
                Wh_Log(L"No undo entry for %s: %u", w.real.c_str(), GetLastError());
            }
            if (item) item->Release();
            if (dest) dest->Release();
        }
        bool recorded = false;
        if (!swapped.empty()) {
            BOOL aborted = FALSE;
            HRESULT hr = op->PerformOperations();
            recorded = SUCCEEDED(hr) && !(SUCCEEDED(op->GetAnyOperationsAborted(&aborted)) && aborted);
            if (!recorded) Wh_Log(L"Undo entry: 0x%08X, aborted=%d", (unsigned)hr, (int)aborted);
        }
        for (const Swap& w : swapped) {
            RemoveStandIn(w.real);
            back(w);
            for (size_t k = 0; move && recorded && k < plan.size(); k++)
                if (plan[k].real == w.real && items[which[k]].IsDir())
                    g_moved.Add(items[which[k]].src, w.real);
        }
        for (const Swap& w : sources) RestoreSwap(w);  // removes it, if it is still that one
        op->Release();
    }

    for (size_t i = 0; i < items.size(); i++) {
        const std::wstring sub = Join(root, std::to_wstring(i));
        RemoveStandIn(Join(sub, items[i].name));
        RemoveStandIn(Join(sub, L"x"));
        RemoveDirectoryW(Verbatim(sub).c_str());
    }
    if (journal != INVALID_HANDLE_VALUE) {
        // Only what is still to be done: the other names can be someone else's by then.
        if (!notBack.empty() && SetFilePointer(journal, 0, nullptr, FILE_BEGIN) == 0) {
            AddToJournal(journal, notBack);
            SetEndOfFile(journal);
        }
        CloseHandle(journal);
    }
    if (notBack.empty()) {
        DeleteFileW(Verbatim(journalPath).c_str());
        RemoveDirectoryW(Verbatim(root).c_str());
    }
}

// The moves back that Undo may be about to make: `from` is where this mod moved a
// folder, `to` is where it was, free now. Renames come here too, so a drive that
// cannot be reached is asked once and not for every folder, and `from` is left
// for FinishUndo to look at. The latest first, as Undo goes back in that order.
std::vector<MovedFolders::Pair> PossibleUndo() {
    std::vector<MovedFolders::Pair> out;
    std::vector<std::wstring> away;  // places that cannot be reached
    const auto all = g_moved.All();
    for (auto it = all.rbegin(); it != all.rend(); ++it) {
        const auto& [a, b] = *it;
        MovedFolders::Pair p{b, a};
        if (std::find(out.begin(), out.end(), p) != out.end()) continue;
        // "C:" or "\\server\share"
        size_t end = 2;
        if (StartsWith(a, L"\\\\")) end = a.find(L'\\', a.find(L'\\', 2) + 1);
        const std::wstring root = a.substr(0, end);
        if (std::find(away.begin(), away.end(), root) != away.end()) continue;
        if (Exists(a)) continue;
        const DWORD e = GetLastError();
        if (e == ERROR_FILE_NOT_FOUND)
            out.push_back(std::move(p));
        else if (e != ERROR_PATH_NOT_FOUND || !Exists(root + L'\\'))
            away.push_back(root);
    }
    return out;
}

// --- Queue ---------------------------------------------------------------------
//
// Every copy and move the mod runs has a place here, in the order they came, with
// the disks it uses. Only with the "Queue" setting does it wait, until nobody
// before it and nobody running uses one of its disks.

// The physical disks of the items, or volumes and servers where Windows does not tell.
std::set<std::wstring> DisksOf(const std::vector<TopItem>& items) {
    std::set<std::wstring> folders, disks;
    for (const TopItem& t : items) folders.insert(ParentOf(t.src)), folders.insert(t.destFolder);
    for (const std::wstring& folder : folders) {
        // A mapped drive and the share behind it are one place.
        std::wstring p = StartsWith(folder, L"\\\\?\\UNC\\") ? L"\\\\" + folder.substr(8) : folder;
        if (!StartsWith(p, L"\\\\")) p = RealPath(p);
        DWORD type, number;
        if (StartsWith(p, L"\\\\") && !StartsWith(p, L"\\\\?\\")) {
            p = p.substr(0, p.find(L'\\', 2));
        } else if (DiskNumber(p, &type, &number)) {
            disks.insert(std::to_wstring(type) + L":" + std::to_wstring(number));
            continue;
        } else {
            const std::wstring root = VolumeRoot(p);
            if (!root.empty()) p = root;
        }
        CharLowerBuffW(p.data(), (DWORD)p.size());
        disks.insert(p);
    }
    return disks;
}

// The places, shared by the Explorer processes of the session: folder windows can
// run in processes of their own. Another layout needs another name.
class Places {
   public:
    static constexpr size_t kMax = 64, kMaxDisks = 16;
    struct Place {
        uint64_t id;  // in the order they came; 0: free
        uint64_t started;  // of the process, as its ID can be used again
        DWORD pid;
        BOOL running;
        DWORD count;  // more than kMaxDisks: any disk
        uint64_t disks[kMaxDisks];  // hashes of the names
    };
    struct Data {
        uint64_t last;
        Place places[kMax];
    };
    void Open() {
        map_ = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(Data),
                                  L"Local\\darter-fast-copy-queue-v1");
        mutex_ = CreateMutexW(nullptr, FALSE, L"Local\\darter-fast-copy-queue-lock-v1");
        if (map_) data_ = (Data*)MapViewOfFile(map_, FILE_MAP_WRITE, 0, 0, sizeof(Data));
        FILETIME made, x;
        if (GetProcessTimes(GetCurrentProcess(), &made, &x, &x, &x)) started_ = Number(made);
    }
    void Close() {
        if (data_) UnmapViewOfFile(data_);
        if (map_) CloseHandle(map_);
        if (mutex_) CloseHandle(mutex_);
        data_ = nullptr;
        map_ = mutex_ = nullptr;
    }
    bool Works() const { return data_ && mutex_; }
    // 0 when there is no place free.
    uint64_t Add(const std::set<std::wstring>& disks) {
        uint64_t id = 0;
        Use(2000, [&](Data& d) {
            for (Place& p : d.places) {
                if (p.id && !Gone(p)) continue;
                p = {};
                p.started = started_;
                p.pid = GetCurrentProcessId();
                for (const std::wstring& disk : disks)
                    if (p.count++ < kMaxDisks) p.disks[p.count - 1] = Hash(disk);
                p.id = id = ++d.last;
                return;
            }
        });
        return id;
    }
    // True once it runs: when nothing is in the way, or in any case with `anyway`.
    bool Start(uint64_t id, bool anyway) {
        if (!id) return true;
        bool started = false;
        const bool asked = Use(2000, [&](Data& d) {
            Place* own = nullptr;
            for (Place& p : d.places)
                if (p.id == id) own = &p;
            if (own && !anyway)
                for (Place& p : d.places) {
                    if (!p.id || p.id == id || (p.id > id && !p.running) || !Meet(p, *own))
                        continue;
                    if (!Gone(p)) return;
                    p = {};  // left behind by a process that ended
                }
            if (own) own->running = TRUE;
            started = true;
        });
        return started || (!asked && anyway);
    }
    void Remove(uint64_t id) {
        if (!id) return;
        // However long it takes: a place that stays would hold up the others.
        Use(INFINITE, [&](Data& d) {
            for (Place& p : d.places)
                if (p.id == id) p = {};
        });
    }
    template <class F>
    bool Use(DWORD ms, F f) {
        if (!data_ || !mutex_) return false;
        const DWORD got = WaitForSingleObject(mutex_, ms);
        if (got != WAIT_OBJECT_0 && got != WAIT_ABANDONED) return false;
        f(*data_);
        ReleaseMutex(mutex_);
        return true;
    }

   private:
    static uint64_t Number(const FILETIME& t) {
        return ((uint64_t)t.dwHighDateTime << 32) | t.dwLowDateTime;
    }
    static uint64_t Hash(const std::wstring& name) {
        uint64_t h = 14695981039346656037ull;
        for (wchar_t c : name) h = (h ^ c) * 1099511628211ull;
        return h;
    }
    static bool Meet(const Place& a, const Place& b) {
        if (a.count > kMaxDisks || b.count > kMaxDisks) return true;
        for (DWORD i = 0; i < a.count && i < kMaxDisks; i++)
            for (DWORD k = 0; k < b.count && k < kMaxDisks; k++)
                if (a.disks[i] == b.disks[k]) return true;
        return false;
    }
    bool Gone(const Place& p) const {
        // This process, unless its ID was that of one that ended.
        if (p.pid == GetCurrentProcessId()) return started_ && p.started && p.started != started_;
        Handle h(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, p.pid));
        // Anything but "no such process": it may well be there.
        if (!h.Ok()) return GetLastError() == ERROR_INVALID_PARAMETER;
        FILETIME made, x;
        return WaitForSingleObject(h.h, 0) == WAIT_OBJECT_0 ||
               (GetProcessTimes(h.h, &made, &x, &x, &x) && Number(made) != p.started);
    }
    HANDLE map_ = nullptr, mutex_ = nullptr;
    Data* data_ = nullptr;
    uint64_t started_ = 0;
};
Places g_places;

// Places held by operations on this thread. While one waits or runs it handles
// messages, and those can start another operation on top of it. That one must not
// wait: the one below could not go on before it returns.
thread_local int t_places = 0;

// An operation's place, given up at the latest when this goes.
class Turn {
   public:
    explicit Turn(const std::set<std::wstring>& disks) : disks_(disks), id_(g_places.Add(disks)) {
        t_places++;
    }
    ~Turn() {
        End();
        t_places--;
    }
    Turn(const Turn&) = delete;
    Turn& operator=(const Turn&) = delete;
    bool Start(bool anyway) {
        // All places were taken: it waits for one of those too.
        if (!id_) id_ = g_places.Add(disks_);
        if (!id_) return anyway || !g_places.Works();
        return g_places.Start(id_, anyway);
    }
    void End() { g_places.Remove(std::exchange(id_, 0)); }

   private:
    const std::set<std::wstring> disks_;
    uint64_t id_;
};

void Merge(Handed& all, Handed one) {
    for (std::wstring& p : one.lost) all.lost.push_back(std::move(p));
    if (SUCCEEDED(all.hr)) all.hr = one.hr;
    all.aborted = all.aborted || one.aborted;
    all.cancelled = all.cancelled || one.cancelled;
}

// After the mod's part of a move has been copied: first Windows moves what was left to
// it, then the sources are removed. When that is cancelled they stay, all of them.
// Returns how many files were removed.
uint64_t FinishMove(Shared* sh, Result& r, const std::vector<Fallback>& toWindows, HWND owner,
                    DWORD flags, std::unique_ptr<Ui>& ui, Handed& handed) {
    Merge(handed, HandToWindows(toWindows, owner, flags, true));
    uint64_t gone = 0;
    if (!handed.cancelled) {
        std::vector<Fallback> late;  // turned out to be in use
        gone = RemoveSources(sh, &late, ui.get());
        if (!late.empty() && !sh->stop) {
            ui.reset();
            Merge(handed, HandToWindows(late, owner, flags, true));
        }
        r.fallback.insert(r.fallback.end(), late.begin(), late.end());
    }
    r.cancelled = r.cancelled || handed.cancelled || sh->stop;
    FinishDirs(sh);
    if (!r.cancelled) RemoveSourceFolders(sh);
    r.notes = sh->notes;
    return gone;
}

// Moves the contents where Windows' Undo only made the folder. That is one that
// was not there before, is empty, and got the time of the folder it stands for,
// while that one still exists.
void FinishUndo(const std::vector<MovedFolders::Pair>& possible, HWND owner, DWORD flags) {
    std::vector<TopItem> items;
    for (const auto& [from, to] : possible) {
        TopItem t;
        WIN32_FILE_ATTRIBUTE_DATA made;
        t.src = from;
        t.destFolder = ParentOf(to);
        t.name = FileNameOf(to);
        // `to` first: it is seldom there, and `from` may be on a slow network.
        if (!GetFileAttributesExW(Verbatim(to).c_str(), GetFileExInfoStandard, &made) ||
            !GetFileAttributesExW(Verbatim(from).c_str(), GetFileExInfoStandard, &t.data))
            continue;
        const DWORD kind = FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT;
        if ((t.data.dwFileAttributes & kind) != FILE_ATTRIBUTE_DIRECTORY ||
            (made.dwFileAttributes & kind) != FILE_ATTRIBUTE_DIRECTORY ||
            !SameTime(made.ftLastWriteTime, t.data.ftLastWriteTime) ||
            Children(from).empty())
            continue;
        // Works on an empty folder only. The move makes it again.
        SetFileAttributesW(Verbatim(to).c_str(), FILE_ATTRIBUTE_NORMAL);
        if (!RemoveDirectoryW(Verbatim(to).c_str())) {
            SetFileAttributesW(Verbatim(to).c_str(), made.dwFileAttributes);
            continue;
        }
        g_moved.Remove(to, from);
        items.push_back(std::move(t));
    }
    if (items.empty()) return;
    Settings s;
    {
        SrwGuard g(&g_lock);
        s = g_settings;
    }
    Wh_Log(L"Undo: moves the contents of %d folder(s)", (int)items.size());
    // The others in the queue wait for this one. It does not wait itself: what Windows'
    // Undo did would stay half done.
    Turn turn(DisksOf(items));
    turn.Start(true);
    // Run takes one destination at a time.
    std::map<std::wstring, std::vector<TopItem>> byFolder;
    for (TopItem& t : items) byFolder[t.destFolder].push_back(t);
    for (const auto& [folder, part] : byFolder) {
        std::unique_ptr<Ui> ui;
        if (!(flags & FOF_SILENT)) ui = OpenCopyWindow(owner, part, true);
        std::unique_ptr<Shared> sh;
        Result r = Run(part, s, ui.get(), &sh, true);
        Handed handed;
        if (!r.cancelled && !r.fatalError) {
            if (!r.fallback.empty()) ui.reset();
            const uint64_t gone =
                FinishMove(sh.get(), r, r.fallback, owner,
                           flags & ~(FOF_ALLOWUNDO | FOFX_ADDUNDORECORD), ui, handed);
            Wh_Log(L"Undo: %llu files moved, %d to Windows", gone, (int)r.fallback.size());
        } else {
            FinishDirs(sh.get());
            Wh_Log(L"Undo stopped: cancelled=%d, error %u", (int)r.cancelled, r.fatalError);
        }
        ui.reset();
        for (const TopItem& t : part) {
            const DWORD paths = SHCNF_PATHW | SHCNF_FLUSHNOWAIT;
            if (Exists(t.Dst())) SHChangeNotify(SHCNE_MKDIR, paths, t.Dst().c_str(), nullptr);
            if (!Exists(t.src)) SHChangeNotify(SHCNE_RMDIR, paths, t.src.c_str(), nullptr);
        }
        if (!(flags & FOF_NOERRORUI)) ShowProblems(owner, r, handed.lost, true);
        if (r.cancelled || r.fatalError) break;
    }
}

// Says that a copy waits, with a Cancel button.
class WaitWindow {
   public:
    WaitWindow(HWND owner, const std::vector<TopItem>& items, bool move) {
        if (FAILED(CoCreateInstance(CLSID_ProgressDialog, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_IProgressDialog, (void**)&d_)))
            return;
        const bool tr = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_TURKISH;
        d_->SetTitle(move ? (tr ? L"Taşıma sırada" : L"Move in the queue")
                          : (tr ? L"Kopyalama sırada" : L"Copy in the queue"));
        d_->SetLine(1, tr ? L"Aynı diski kullanan başka bir işlem bekleniyor"
                          : L"Waiting for another operation on the same disk", FALSE, nullptr);
        std::wstring what = items.front().name;
        if (items.size() > 1)
            what += (tr ? L" ve " : L" and ") + std::to_wstring(items.size() - 1) +
                    (tr ? L" öğe daha" : L" more");
        d_->SetLine(2, what.c_str(), TRUE, nullptr);
        d_->SetLine(3, ((tr ? L"Hedef: " : L"To: ") + items.front().destFolder).c_str(), TRUE,
                    nullptr);
        if (FAILED(d_->StartProgressDialog(owner, nullptr, PROGDLG_MARQUEEPROGRESS | PROGDLG_NOTIME,
                                           nullptr))) {
            d_->Release();
            d_ = nullptr;
        }
    }
    ~WaitWindow() {
        if (!d_) return;
        d_->StopProgressDialog();
        d_->Release();
    }
    bool Cancelled() { return d_ && d_->HasUserCancelled(); }

   private:
    IProgressDialog* d_ = nullptr;
};

enum class Waited { No, Yes, Cancelled };

// Waits for the operation's turn. Ends at once when the setting is turned off or
// the mod is unloaded.
Waited WaitForTurn(Turn& turn, HWND owner, const std::vector<TopItem>& items, bool move) {
    auto wanted = [] {
        SrwGuard g(&g_lock);
        return g_settings.queue && !g_unloading;
    };
    if (turn.Start(t_places > 1 || !wanted())) return Waited::No;
    Wh_Log(L"Waits for its turn");
    const ULONGLONG from = GetTickCount64();
    std::unique_ptr<WaitWindow> window;
    for (ULONGLONG asked = from;;) {
        // Not for every message: each time all processes have to share the list.
        if (const ULONGLONG now = GetTickCount64(); now - asked >= 50) {
            asked = now;
            if (turn.Start(!wanted())) break;
        }
        // No window for a wait that is over in a moment.
        if (!window && GetTickCount64() - from >= 300)
            window = std::make_unique<WaitWindow>(owner, items, move);
        if (window && window->Cancelled()) return Waited::Cancelled;
        MsgWaitForMultipleObjects(0, nullptr, FALSE, 50, QS_ALLINPUT);
        PumpMessages();
    }
    if (window && window->Cancelled()) return Waited::Cancelled;  // pressed just now
    Wh_Log(L"Waited %llu ms", GetTickCount64() - from);
    return Waited::Yes;
}

HRESULT STDMETHODCALLTYPE Perform_Hook(IFileOperation* op) {
    InHook inHook;  // the first local, so destroyed last
    QuitGuard quitGuard;
    OpState state;
    bool have = false;
    {
        // The flags, the owner and the listeners stay for a next run of the same object.
        SrwGuard g(&g_lock);
        auto it = g_ops.find(op);
        if (it != g_ops.end()) {
            OpState& kept = it->second;
            state = kept;
            kept.items.clear();
            kept.unsupported = kept.ours = kept.aborted = false;
            kept.why = nullptr;
            have = true;
        }
    }
    struct Listeners {
        OpState& s;
        explicit Listeners(OpState& st) : s(st) {
            for (auto& p : s.sinks) p.second->AddRef();
        }
        ~Listeners() {
            for (auto& p : s.sinks) p.second->Release();
        }
    } listeners{state};

    if (t_bypass) return g_Perform(op);
    // Everything that is left to Windows as a whole goes through here.
    const auto windows = [&]() -> HRESULT {
        if (!state.stale) return g_Perform(op);
        Wh_Log(L"Used again after a run of the mod: a new operation for Windows");
        if (state.unsupported) return E_FAIL;  // not all of it is known here
        if (state.items.empty()) return E_UNEXPECTED;  // as Windows says without items
        std::vector<Fallback> all;
        for (const TopItem& t : state.items) {
            Fallback f;
            f.src = t.src;
            f.destFolder = t.destFolder;
            f.name = t.name;
            all.push_back(std::move(f));
        }
        const Handed h = HandToWindows(all, state.owner, state.flags, state.move, state.sinks);
        SrwGuard g(&g_lock);
        auto it = g_ops.find(op);
        if (it != g_ops.end()) it->second.ours = true, it->second.aborted = h.aborted;
        return !h.lost.empty() && SUCCEEDED(h.hr) ? E_FAIL : h.hr;
    };
    if (g_unloading) return windows();
    if (!have || (state.items.empty() && !state.unsupported)) {
        // Something queued in another way than through the interface: Undo and
        // Redo are. Windows does it, as before.
        const std::vector<MovedFolders::Pair> possible = PossibleUndo();
        Wh_Log(L"Left to Windows: no queued copy seen");
        HRESULT hr = windows();
        if (SUCCEEDED(hr) && !possible.empty()) FinishUndo(possible, state.owner, state.flags);
        return hr;
    }

    Settings s;
    {
        SrwGuard g(&g_lock);
        s = g_settings;
    }
    const bool move = state.move;
    const wchar_t* why =
        state.unsupported ? state.why : Check(state.items, s, move, state.flags);
    if (why) {
        Wh_Log(L"Left to Windows: %s", why);
        return windows();
    }

    Result r;
    Turn turn(DisksOf(state.items));
    // Without a window nobody could see why nothing happens, so that never waits.
    if (state.flags & FOF_SILENT) {
        turn.Start(true);
    } else {
        const Waited waited = WaitForTurn(turn, state.owner, state.items, move);
        if (waited == Waited::Cancelled) {
            Wh_Log(L"Cancelled in the queue");
            turn.End();
            r.cancelled = true;
        } else if (waited == Waited::Yes) {
            // The files and the settings may be others by now.
            {
                SrwGuard g(&g_lock);
                s = g_settings;
            }
            why = g_unloading ? L"the mod is being turned off"
                              : Check(state.items, s, move, state.flags);
            if (why) {
                Wh_Log(L"Left to Windows after waiting: %s", why);
                turn.End();
                return windows();
            }
        }
    }

    Wh_Log(L"Darter %s %d item(s) to %s", move ? L"moves" : L"copies", (int)state.items.size(),
           state.items.front().destFolder.c_str());

    // Tell Explorer's listeners what happens, as the real operation would. An error from
    // one of them ends the operation: the items before that one are still done.
    std::vector<IShellItem*> srcItems(state.items.size(), nullptr);
    IShellItem* destItem =
        state.sinks.empty() ? nullptr : ItemFor(state.items.front().destFolder);
    HRESULT refused = S_OK;
    for (auto& p : state.sinks)
        if (SUCCEEDED(refused)) refused = p.second->StartOperations();
    std::vector<TopItem> run;
    std::vector<bool> ran(state.items.size(), false);
    for (size_t i = 0; i < state.items.size() && !r.cancelled && SUCCEEDED(refused); i++) {
        const wchar_t* name = state.items[i].name.c_str();
        if (!state.sinks.empty()) srcItems[i] = ItemFor(state.items[i].src);
        for (auto& p : state.sinks)
            if (SUCCEEDED(refused) && srcItems[i] && destItem)
                refused = move ? p.second->PreMoveItem(TSF_NORMAL, srcItems[i], destItem, name)
                               : p.second->PreCopyItem(TSF_NORMAL, srcItems[i], destItem, name);
        if (SUCCEEDED(refused)) {
            run.push_back(state.items[i]);
            ran[i] = true;
        }
    }

    std::unique_ptr<Shared> sh;
    std::unique_ptr<Ui> ui;
    if (!run.empty()) {
        if (!(state.flags & FOF_SILENT)) ui = OpenCopyWindow(state.owner, run, move);
        r = Run(run, s, ui.get(), &sh, move);
    }
    // What Windows gets: names that are taken, which it asks about, and what
    // Darter could not copy.
    std::vector<Fallback> taken, failed;
    for (Fallback& f : r.fallback)
        (Exists(Join(f.destFolder, f.name)) ? taken : failed).push_back(std::move(f));
    // Nothing more after Cancel or on a full disk.
    if (r.cancelled || r.fatalError) {
        taken.clear();
        failed.clear();
    }

    // An undo entry covers what this copy added to folders that were there.
    std::vector<TopItem> added;
    if (sh) added = sh->fresh;
    for (const Fallback& f : failed) {
        if (!f.fresh) continue;
        TopItem t;
        t.src = f.src;
        t.destFolder = f.destFolder;
        t.name = f.name;
        if (GetFileAttributesExW(Verbatim(f.src).c_str(), GetFileExInfoStandard, &t.data))
            added.push_back(std::move(t));
    }
    const bool record = s.undo && !added.empty() && added.size() <= kUndoMaxItems;
    // With an undo entry to record, the copy window stays until that is done, so
    // no item still has its temporary name when the window closes. Not behind
    // Windows' own window, though. A move keeps it until its sources are removed,
    // which can take a while.
    const bool windowsToo = !failed.empty() || !taken.empty();
    if ((!record && !move) || windowsToo) ui.reset();
    // The next one need not wait for an answer to what Windows asks.
    if (windowsToo) turn.End();
    Handed handed;
    // Without its own undo entry: the one below covers these items too.
    const DWORD quietly =
        record ? state.flags & ~(FOF_ALLOWUNDO | FOFX_ADDUNDORECORD) : state.flags;
    if (windowsToo)
        Wh_Log(L"To Windows: %d item(s), and %d whose name is taken", (int)failed.size(),
               (int)taken.size());
    if (move) {
        // A name taken meanwhile: Windows asks, before anything is removed.
        Merge(handed, HandToWindows(taken, state.owner, state.flags, true));
        if (handed.cancelled) r.cancelled = true;
        if (sh && !r.cancelled && !r.fatalError) {
            const ULONGLONG from = GetTickCount64();
            const uint64_t gone =
                FinishMove(sh.get(), r, failed, state.owner, quietly, ui, handed);
            Wh_Log(L"Removed %llu of %llu source files in %u ms", gone,
                   (unsigned long long)sh->arrived.size(), (unsigned)(GetTickCount64() - from));
        } else {
            FinishDirs(sh.get());
        }
    } else {
        Merge(handed, HandToWindows(failed, state.owner, quietly, false));
        // These get Windows' own undo entry: a replaced file is not a new one.
        if (!handed.cancelled)
            Merge(handed, HandToWindows(taken, state.owner, state.flags, false));
        FinishDirs(sh.get());
    }
    if (sh && sh->folderFailures)
        Wh_Log(L"Times or attributes of %u item(s) not set", sh->folderFailures.load());
    if (!record) ui.reset();

    // Also after Cancel: what was copied so far can be undone, as with Windows.
    if (record) {
        std::vector<TopItem> done;
        for (const TopItem& t : added)
            if (Exists(t.Dst()) && !(move && Exists(t.src))) done.push_back(t);
        Turn again(DisksOf(windowsToo ? done : std::vector<TopItem>()));
        if (windowsToo) again.Start(true);  // so that none starts under the renaming
        RecordUndo(done, move, state.owner, state.flags, r.notes);
        ui.reset();
    } else if (s.undo && !added.empty()) {
        Wh_Log(L"No undo entry: more than %d items", (int)kUndoMaxItems);
    }
    turn.End();

    for (size_t i = 0; i < state.items.size(); i++) {
        const TopItem& t = state.items[i];
        if (!ran[i]) {
            if (srcItems[i]) srcItems[i]->Release();
            continue;
        }
        bool there = Exists(t.Dst());
        const DWORD paths = SHCNF_PATHW | SHCNF_FLUSHNOWAIT;
        if (there && t.existed)
            SHChangeNotify(t.IsDir() ? SHCNE_UPDATEDIR : SHCNE_UPDATEITEM, paths, t.Dst().c_str(),
                           nullptr);
        else if (there)
            SHChangeNotify(t.IsDir() ? SHCNE_MKDIR : SHCNE_CREATE, paths, t.Dst().c_str(), nullptr);
        if (move && !Exists(t.src))
            SHChangeNotify(t.IsDir() ? SHCNE_RMDIR : SHCNE_DELETE, paths, t.src.c_str(), nullptr);
        if (state.sinks.empty()) continue;
        IShellItem* made = there ? ItemFor(t.Dst()) : nullptr;
        // Not done: nothing there, a source that is still there after a move, or a folder
        // that may be cut short.
        const bool cut = r.cancelled || r.fatalError;
        const bool done = there && !(move && Exists(t.src)) && !(cut && t.IsDir());
        HRESULT hr = done           ? S_OK
                     : r.cancelled  ? HRESULT_FROM_WIN32(ERROR_CANCELLED)
                     : r.fatalError ? HRESULT_FROM_WIN32(r.fatalError)
                                    : E_FAIL;
        for (auto& p : state.sinks) {
            if (!srcItems[i] || !destItem) continue;
            if (move)
                p.second->PostMoveItem(TSF_NORMAL, srcItems[i], destItem, t.name.c_str(), hr, made);
            else
                p.second->PostCopyItem(TSF_NORMAL, srcItems[i], destItem, t.name.c_str(), hr, made);
        }
        if (made) made->Release();
        if (srcItems[i]) srcItems[i]->Release();
    }
    HRESULT result = r.cancelled    ? HRESULT_FROM_WIN32(ERROR_CANCELLED)
                     : r.fatalError    ? HRESULT_FROM_WIN32(r.fatalError)
                     : FAILED(refused) ? refused
                                       : handed.hr;
    {
        SrwGuard g(&g_lock);
        auto it = g_ops.find(op);
        if (it != g_ops.end()) {
            it->second.ours = it->second.stale = true;
            it->second.aborted = r.cancelled || r.fatalError || handed.aborted;
        }
    }
    for (auto& p : state.sinks) p.second->FinishOperations(result);
    if (destItem) destItem->Release();

    double secs = r.ms / 1000.0;
    Wh_Log(L"Done in %u ms: %llu files, %llu MB (%.0f MB/s), %d workers, large %llu darter / "
           L"%llu system, %llu retried, %d to Windows, cancelled=%d",
           r.ms, r.files, r.bytes >> 20, secs > 0 ? (r.bytes / 1048576.0) / secs : 0.0,
           r.workers, r.largeDarter, r.largeSystem, r.retried, (int)r.fallback.size(),
           (int)r.cancelled);
    if (sh && (sh->skipped || sh->resumed || sh->problems || s.verify))
        Wh_Log(L"%llu skipped, %llu resumed, %llu MB verified, %u problem(s)",
               sh->skipped.load(), sh->resumed.load(), sh->bytesVerified.load() >> 20,
               sh->problems.load());
    if (!(state.flags & FOF_NOERRORUI)) ShowProblems(state.owner, r, handed.lost, move);
    return result;
}

// --- Phones ----------------------------------------------------------------------
//
// A phone's folders are not in the file system, and what is pasted there or comes from
// there does not go through IFileOperation: the drop target of the folder that is pasted
// into takes it. So these are looked at too: wpdshext's for a phone folder, and that of
// windows.storage for a normal one. The copy itself goes over WPD, the interface Explorer
// uses, one file after another as MTP wants it, but without what Explorer does around each
// file.
//
// Only a paste of a copy (not a cut), and only when none of the names is taken yet.
// Everything else goes to Windows, before anything has been copied.

constexpr wchar_t kWpdGuid[] = L"{6ac27878-a6fa-4155-ba85-f98f491d4f33}";
constexpr CLSID kPhoneFolder = {
    0x35786D3C, 0xB075, 0x49B9, {0x88, 0xDD, 0x02, 0x98, 0x76, 0xE1, 0x1C, 0x01}};
constexpr DWORD kPhoneDecideMs = 3000;  // Explorer waits this long for the decision

template <class T>
struct Com {
    T* p = nullptr;
    Com() = default;
    ~Com() { Reset(); }
    Com(const Com&) = delete;
    Com& operator=(const Com&) = delete;
    T* operator->() const { return p; }
    operator T*() const { return p; }
    T** Out() {
        Reset();
        return &p;
    }
    void Reset() {
        if (p) p->Release();
        p = nullptr;
    }
};

struct PhoneEntry {
    std::wstring id, name;
    bool folder = false;
    uint64_t size = 0;
    FILETIME written = {};  // 0 when the phone does not tell
};

// "...\\?\usb#...{6ac27878-...}\SID-{...}\{...}": the device, and the last part, which
// is the lasting ID of the item.
bool ParsePhonePath(const std::wstring& parsing, std::wstring* device, std::wstring* puid) {
    std::wstring low = parsing;
    CharLowerBuffW(low.data(), (DWORD)low.size());
    const size_t from = low.find(L"\\\\?\\"), guid = low.find(kWpdGuid);
    if (from == std::wstring::npos || guid == std::wstring::npos || guid < from) return false;
    const size_t end = guid + ARRAYSIZE(kWpdGuid) - 1, last = parsing.rfind(L'\\');
    if (last < end || last + 1 >= parsing.size()) return false;  // the device itself
    *device = parsing.substr(from, end - from);
    *puid = parsing.substr(last + 1);
    return true;
}

// Android's shared storage takes "a.jpg" and "A.JPG" for the same name.
bool SameName(const std::wstring& a, const std::wstring& b) {
    return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) == CSTR_EQUAL;
}

// A name from the phone as Windows can have it. It never leads out of the folder.
std::wstring SafeName(std::wstring n) {
    for (wchar_t& c : n)
        if (c < 32 || wcschr(L"<>:\"/\\|?*", c)) c = L'_';
    while (!n.empty() && (n.back() == L'.' || n.back() == L' ')) n.pop_back();
    if (n.empty()) return L"_";
    const std::wstring stem = n.substr(0, n.find(L'.'));
    bool device = false;
    for (const wchar_t* d : {L"CON", L"PRN", L"AUX", L"NUL"}) device = device || SameName(stem, d);
    if (stem.size() == 4 && stem[3] >= L'1' && stem[3] <= L'9' &&
        (!_wcsnicmp(stem.c_str(), L"COM", 3) || !_wcsnicmp(stem.c_str(), L"LPT", 3)))
        device = true;
    return device ? L"_" + n : n;
}

// Automation dates are days since 1899-12-30, here in local time.
FILETIME FromDate(double d) {
    FILETIME ft = {};
    if (!(d > 0) || d > 2958465) return ft;
    SYSTEMTIME base = {1899, 12, 0, 30, 0, 0, 0, 0}, local, utc;
    FILETIME b;
    SystemTimeToFileTime(&base, &b);
    uint64_t t = (((uint64_t)b.dwHighDateTime << 32) | b.dwLowDateTime) +
                 (uint64_t)(d * 86400.0 + 0.5) * 10000000ull;
    b = {(DWORD)t, (DWORD)(t >> 32)};
    if (!FileTimeToSystemTime(&b, &local) ||
        !TzSpecificLocalTimeToSystemTime(nullptr, &local, &utc) || !SystemTimeToFileTime(&utc, &ft))
        return FILETIME{};
    return ft;
}
double ToDate(const FILETIME& ft) {
    SYSTEMTIME base = {1899, 12, 0, 30, 0, 0, 0, 0}, utc, local;
    FILETIME b, l;
    if (!SystemTimeToFileTime(&base, &b) || !FileTimeToSystemTime(&ft, &utc) ||
        !SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local) || !SystemTimeToFileTime(&local, &l))
        return 0;
    auto n = [](const FILETIME& f) { return ((uint64_t)f.dwHighDateTime << 32) | f.dwLowDateTime; };
    return n(l) > n(b) ? (double)((n(l) - n(b)) / 10000000) / 86400.0 : 0;
}

// The answers to one question about many objects.
class BulkAnswer : public IPortableDevicePropertiesBulkCallback {
   public:
    std::vector<Com<IPortableDeviceValues>*> values;
    HRESULT status = E_PENDING;
    HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (riid == IID_IUnknown || riid == __uuidof(IPortableDevicePropertiesBulkCallback)) {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG n = --refs_;
        if (!n) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE OnStart(REFGUID) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnProgress(REFGUID, IPortableDeviceValuesCollection* c) override {
        DWORD n = 0;
        if (!c || FAILED(c->GetCount(&n))) return S_OK;
        for (DWORD i = 0; i < n; i++) {
            auto* v = new Com<IPortableDeviceValues>;
            if (SUCCEEDED(c->GetAt(i, v->Out()))) values.push_back(v);
            else delete v;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnEnd(REFGUID, HRESULT hr) override {
        status = hr;
        SetEvent(done);
        return S_OK;
    }

   private:
    virtual ~BulkAnswer() {
        for (auto* v : values) delete v;
        if (done) CloseHandle(done);
    }
    std::atomic<ULONG> refs_{1};
};

class Phone {
   public:
    HRESULT Open(const std::wstring& device) {
        Com<IPortableDeviceValues> client;
        HRESULT hr = CoCreateInstance(CLSID_PortableDeviceValues, nullptr, CLSCTX_INPROC_SERVER,
                                      IID_PPV_ARGS(client.Out()));
        if (FAILED(hr)) return hr;
        client->SetStringValue(WPD_CLIENT_NAME, L"Darter Fast Copy");
        client->SetUnsignedIntegerValue(WPD_CLIENT_MAJOR_VERSION, 1);
        client->SetUnsignedIntegerValue(WPD_CLIENT_MINOR_VERSION, 0);
        client->SetUnsignedIntegerValue(WPD_CLIENT_REVISION, 5);
        client->SetUnsignedIntegerValue(WPD_CLIENT_SECURITY_QUALITY_OF_SERVICE,
                                        SECURITY_IMPERSONATION);
        // The free-threaded one: it is opened on one thread and used on another.
        hr = CoCreateInstance(CLSID_PortableDeviceFTM, nullptr, CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(dev_.Out()));
        if (SUCCEEDED(hr)) hr = dev_->Open(device.c_str(), client);
        if (SUCCEEDED(hr)) hr = dev_->Content(content_.Out());
        if (SUCCEEDED(hr)) hr = content_->Properties(props_.Out());
        if (SUCCEEDED(hr)) hr = content_->Transfer(res_.Out());
        if (SUCCEEDED(hr))
            hr = CoCreateInstance(CLSID_PortableDeviceKeyCollection, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(keys_.Out()));
        if (SUCCEEDED(hr))
            hr = CoCreateInstance(CLSID_PortableDeviceKeyCollection, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(nameKeys_.Out()));
        if (FAILED(hr)) return hr;
        for (const PROPERTYKEY& k :
             {WPD_OBJECT_ID, WPD_OBJECT_NAME, WPD_OBJECT_ORIGINAL_FILE_NAME,
              WPD_OBJECT_CONTENT_TYPE, WPD_OBJECT_SIZE, WPD_OBJECT_DATE_MODIFIED})
            keys_->Add(k);
        for (const PROPERTYKEY& k : {WPD_OBJECT_ID, WPD_OBJECT_NAME, WPD_OBJECT_ORIGINAL_FILE_NAME})
            nameKeys_->Add(k);
        return S_OK;
    }
    ~Phone() {
        content_.Reset(), props_.Reset(), res_.Reset(), keys_.Reset(), nameKeys_.Reset();
        if (dev_) dev_->Close();
    }

    // Ends the calls that are running, from another thread.
    void Abort() {
        if (dev_) dev_->Cancel();
        if (content_) content_->Cancel();
        if (props_) props_->Cancel();
        if (res_) res_->Cancel();
    }

    // From the lasting IDs that Explorer's names have to the ones used here.
    HRESULT Find(const std::vector<std::wstring>& puids, std::vector<std::wstring>* ids) {
        Com<IPortableDevicePropVariantCollection> in, out;
        HRESULT hr = Collection(puids, in.Out());
        if (SUCCEEDED(hr)) hr = content_->GetObjectIDsFromPersistentUniqueIDs(in, out.Out());
        if (hr != S_OK) return FAILED(hr) ? hr : HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
        DWORD n = 0;
        out->GetCount(&n);
        if (n != puids.size()) return HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
        for (DWORD i = 0; i < n; i++) {
            PROPVARIANT v;
            PropVariantInit(&v);
            if (SUCCEEDED(out->GetAt(i, &v)) && v.vt == VT_LPWSTR && v.pwszVal && *v.pwszVal)
                ids->push_back(v.pwszVal);
            PropVariantClear(&v);
        }
        return ids->size() == n ? S_OK : HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
    }

    HRESULT Get(const std::wstring& id, PhoneEntry* e, bool namesOnly = false) {
        Com<IPortableDeviceValues> v;
        const HRESULT hr = props_->GetValues(id.c_str(), namesOnly ? nameKeys_ : keys_, v.Out());
        if (FAILED(hr)) return hr;
        e->id = id;
        Fill(v, e);
        return e->name.empty() ? E_FAIL : S_OK;
    }

    // `namesOnly`: the phone has less to tell, for a folder with thousands of files.
    HRESULT List(const std::wstring& folder, std::vector<PhoneEntry>* out,
                 const std::atomic<bool>& stop, bool namesOnly = false) {
        std::vector<std::wstring> ids;
        {
            Com<IEnumPortableDeviceObjectIDs> e;
            HRESULT hr = content_->EnumObjects(0, folder.c_str(), nullptr, e.Out());
            if (FAILED(hr)) return hr;
            for (;;) {
                PWSTR some[128] = {};
                DWORD n = 0;
                hr = e->Next(ARRAYSIZE(some), some, &n);
                for (DWORD i = 0; i < n; i++) {
                    if (some[i]) ids.push_back(some[i]);
                    CoTaskMemFree(some[i]);
                }
                if (FAILED(hr)) return hr;
                if (stop) return HRESULT_FROM_WIN32(ERROR_CANCELLED);
                if (hr != S_OK || !n) break;
            }
        }
        std::map<std::wstring, PhoneEntry> known;
        if (ids.size() > 4) Bulk(ids, &known, stop, namesOnly);
        for (const std::wstring& id : ids) {
            if (stop) return HRESULT_FROM_WIN32(ERROR_CANCELLED);
            auto it = known.find(id);
            PhoneEntry one;
            if (it != known.end()) one = it->second;
            else if (const HRESULT hr = Get(id, &one, namesOnly); FAILED(hr)) return hr;
            out->push_back(std::move(one));
        }
        return S_OK;
    }

    HRESULT MakeFolder(const std::wstring& parent, const std::wstring& name, std::wstring* id) {
        Com<IPortableDeviceValues> v;
        HRESULT hr = NewValues(parent, name, v.Out());
        if (FAILED(hr)) return hr;
        v->SetGuidValue(WPD_OBJECT_CONTENT_TYPE, WPD_CONTENT_TYPE_FOLDER);
        PWSTR made = nullptr;
        hr = content_->CreateObjectWithPropertiesOnly(v, &made);
        if (SUCCEEDED(hr) && made) *id = made;
        CoTaskMemFree(made);
        return SUCCEEDED(hr) && id->empty() ? E_FAIL : hr;
    }

    // Sends a file under a name that is not there yet. Nothing stays of one that failed.
    HRESULT Send(Shared* sh, const std::wstring& parent, const std::wstring& name,
                 const std::wstring& src, uint64_t* added, std::wstring* id) {
        Handle f(CreateFileW(Verbatim(src).c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                             OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
        LARGE_INTEGER size;
        FILETIME written;
        if (!f.Ok() || !GetFileSizeEx(f.h, &size) || !GetFileTime(f.h, nullptr, nullptr, &written))
            return HRESULT_FROM_WIN32(GetLastError());
        Com<IPortableDeviceValues> v;
        HRESULT hr = NewValues(parent, name, v.Out());
        if (FAILED(hr)) return hr;
        v->SetGuidValue(WPD_OBJECT_CONTENT_TYPE, WPD_CONTENT_TYPE_GENERIC_FILE);
        v->SetGuidValue(WPD_OBJECT_FORMAT, WPD_OBJECT_FORMAT_UNSPECIFIED);
        v->SetUnsignedLargeIntegerValue(WPD_OBJECT_SIZE, (ULONGLONG)size.QuadPart);
        PROPVARIANT date;
        PropVariantInit(&date);
        date.vt = VT_DATE;
        date.date = ToDate(written);
        if (date.date > 0) v->SetValue(WPD_OBJECT_DATE_MODIFIED, &date);
        Com<IStream> s;
        DWORD best = 0;
        hr = content_->CreateObjectWithPropertiesAndData(v, s.Out(), &best, nullptr);
        if (FAILED(hr)) return hr;
        Com<IPortableDeviceDataStream> data;
        s->QueryInterface(IID_PPV_ARGS(data.Out()));
        std::vector<BYTE> buf(Chunk(best));
        uint64_t left = (uint64_t)size.QuadPart;
        while (SUCCEEDED(hr) && left) {
            sh->WaitWhilePaused();
            if (sh->stop) {
                hr = HRESULT_FROM_WIN32(ERROR_CANCELLED);
                break;
            }
            const DWORD want = (DWORD)std::min<uint64_t>(left, buf.size());
            DWORD got = 0, at = 0;
            if (!ReadFile(f.h, buf.data(), want, &got, nullptr)) hr = HRESULT_FROM_WIN32(GetLastError());
            else if (!got) hr = HRESULT_FROM_WIN32(ERROR_HANDLE_EOF);  // cut short meanwhile
            while (SUCCEEDED(hr) && at < got) {
                ULONG put = 0;
                hr = s->Write(buf.data() + at, got - at, &put);
                if (SUCCEEDED(hr) && !put) hr = STG_E_WRITEFAULT;
                at += put;
            }
            if (FAILED(hr)) break;
            left -= got;
            *added += got;
            sh->bytesDone += got;
        }
        if (SUCCEEDED(hr)) hr = s->Commit(STGC_DEFAULT);
        PWSTR made = nullptr;
        if (SUCCEEDED(hr) && data && SUCCEEDED(data->GetObjectID(&made)) && made) *id = made;
        CoTaskMemFree(made);
        if (SUCCEEDED(hr)) return S_OK;
        // The phone drops the half file on this. Not deleted here as well: Windows' driver
        // for phones can hang for minutes when asked about something that is gone.
        if (data) data->Cancel();
        return hr;
    }

    // Reads a file of the phone, handing on its data.
    template <class F>
    HRESULT Read(Shared* sh, const std::wstring& id, F&& take) {
        Com<IStream> s;
        DWORD best = 0;
        HRESULT hr = res_->GetStream(id.c_str(), WPD_RESOURCE_DEFAULT, STGM_READ, &best, s.Out());
        if (FAILED(hr)) return hr;
        std::vector<BYTE> buf(Chunk(best));
        for (;;) {
            sh->WaitWhilePaused();
            if (sh->stop) {
                Com<IPortableDeviceDataStream> data;
                if (SUCCEEDED(s->QueryInterface(IID_PPV_ARGS(data.Out())))) data->Cancel();
                return HRESULT_FROM_WIN32(ERROR_CANCELLED);
            }
            ULONG got = 0;
            hr = s->Read(buf.data(), (ULONG)buf.size(), &got);
            if (FAILED(hr)) return hr;
            if (!got) return S_OK;
            if (const DWORD err = take(buf.data(), got)) return HRESULT_FROM_WIN32(err);
        }
    }

    void Remove(const std::wstring& id) {
        Com<IPortableDevicePropVariantCollection> ids;
        if (SUCCEEDED(Collection({id}, ids.Out())))
            content_->Delete(PORTABLE_DEVICE_DELETE_NO_RECURSION, ids, nullptr);
    }

   private:
    static size_t Chunk(DWORD best) {
        // Whole pieces of what the driver likes, not so big that Cancel has to wait.
        best = std::clamp<DWORD>(best, 4096, 1 << 20);
        return (size_t)best * std::max<DWORD>(1, (1 << 20) / best);
    }
    static HRESULT Collection(const std::vector<std::wstring>& list,
                              IPortableDevicePropVariantCollection** out) {
        HRESULT hr = CoCreateInstance(CLSID_PortableDevicePropVariantCollection, nullptr,
                                      CLSCTX_INPROC_SERVER, IID_PPV_ARGS(out));
        for (size_t i = 0; SUCCEEDED(hr) && i < list.size(); i++) {
            PROPVARIANT v;
            PropVariantInit(&v);
            v.vt = VT_LPWSTR;
            v.pwszVal = const_cast<PWSTR>(list[i].c_str());
            hr = (*out)->Add(&v);  // makes its own copy
        }
        return hr;
    }
    static HRESULT NewValues(const std::wstring& parent, const std::wstring& name,
                             IPortableDeviceValues** out) {
        const HRESULT hr = CoCreateInstance(CLSID_PortableDeviceValues, nullptr,
                                            CLSCTX_INPROC_SERVER, IID_PPV_ARGS(out));
        if (FAILED(hr)) return hr;
        (*out)->SetStringValue(WPD_OBJECT_PARENT_ID, parent.c_str());
        (*out)->SetStringValue(WPD_OBJECT_NAME, name.c_str());
        (*out)->SetStringValue(WPD_OBJECT_ORIGINAL_FILE_NAME, name.c_str());
        return S_OK;
    }
    static void Fill(IPortableDeviceValues* v, PhoneEntry* e) {
        PWSTR s = nullptr;
        if (FAILED(v->GetStringValue(WPD_OBJECT_ORIGINAL_FILE_NAME, &s)) || !s || !*s) {
            CoTaskMemFree(s);
            s = nullptr;
            v->GetStringValue(WPD_OBJECT_NAME, &s);
        }
        if (s) e->name = s;
        CoTaskMemFree(s);
        GUID type = {};
        v->GetGuidValue(WPD_OBJECT_CONTENT_TYPE, &type);
        e->folder = type == WPD_CONTENT_TYPE_FOLDER || type == WPD_CONTENT_TYPE_FUNCTIONAL_OBJECT;
        ULONGLONG n = 0;
        if (SUCCEEDED(v->GetUnsignedLargeIntegerValue(WPD_OBJECT_SIZE, &n))) e->size = n;
        PROPVARIANT d;
        PropVariantInit(&d);
        if (SUCCEEDED(v->GetValue(WPD_OBJECT_DATE_MODIFIED, &d)) && d.vt == VT_DATE)
            e->written = FromDate(d.date);
        PropVariantClear(&d);
    }
    // Many at once, where the driver can. What is missing is asked for one by one.
    void Bulk(const std::vector<std::wstring>& ids, std::map<std::wstring, PhoneEntry>* out,
              const std::atomic<bool>& stop, bool namesOnly) {
        Com<IPortableDevicePropertiesBulk> bulk;
        Com<IPortableDevicePropVariantCollection> list;
        if (FAILED(props_->QueryInterface(IID_PPV_ARGS(bulk.Out()))) ||
            FAILED(Collection(ids, list.Out())))
            return;
        Com<BulkAnswer> answer;
        answer.p = new BulkAnswer;
        GUID context = {};
        if (!answer->done ||
            FAILED(bulk->QueueGetValuesByObjectList(list, namesOnly ? nameKeys_ : keys_, answer,
                                                    &context)))
            return;
        if (FAILED(bulk->Start(context))) return;
        // The answer can come as a call to this thread, so calls are let through meanwhile.
        auto wait = [&](DWORD ms) {
            DWORD which;
            return CoWaitForMultipleHandles(0, ms, 1, &answer->done, &which) == S_OK;
        };
        const ULONGLONG limit = GetTickCount64() + 60000;
        while (!wait(100))
            if (stop || GetTickCount64() > limit) {
                bulk->Cancel(context);
                if (!wait(5000)) return;
                break;
            }
        for (auto* v : answer->values) {
            PWSTR id = nullptr;
            PhoneEntry e;
            if (SUCCEEDED((*v)->GetStringValue(WPD_OBJECT_ID, &id)) && id) e.id = id;
            CoTaskMemFree(id);
            Fill(*v, &e);
            if (!e.id.empty() && !e.name.empty()) (*out)[e.id] = std::move(e);
        }
    }

    Com<IPortableDevice> dev_;
    Com<IPortableDeviceContent> content_;
    Com<IPortableDeviceProperties> props_;
    Com<IPortableDeviceResources> res_;
    Com<IPortableDeviceKeyCollection> keys_, nameKeys_;
};

// One paste. Made by the hook, then its own thread's.
struct PhonePaste {
    bool toPhone = false;
    std::wstring device, puid;           // the phone, and the folder on it that is pasted into
    std::wstring from, to;               // folders, as the copy window takes them
    std::vector<std::wstring> sources;   // paths on the PC, or lasting IDs on the phone
    Settings settings;

    // Who goes on: decided once, by the thread or by a hook that waited too long.
    enum { kOpen, kTaken, kLeft };
    std::atomic<int> state{kOpen};
    HANDLE decided = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    std::wstring why;

    Phone phone;
    std::wstring folderId;
    std::vector<PhoneEntry> items;
    std::unique_ptr<Shared> sh = std::make_unique<Shared>(1);
    std::vector<std::wstring> lost;
    HRESULT gone = S_OK;  // the phone does not answer any more
    ~PhonePaste() {
        if (decided) CloseHandle(decided);
    }

    // Something to copy, in the order in which it is made.
    struct Step {
        std::wstring src;   // path or ID
        std::wstring name;
        std::wstring show;  // for the user
        size_t parent;      // index of its folder's step
        bool folder;
        uint64_t size;
        FILETIME written;
        std::wstring made;  // where it is now: ID or path
    };
    std::vector<Step> steps;
    static constexpr size_t kTop = ~(size_t)0;

    // Null when this can be done here.
    const wchar_t* Look() {
        if (FAILED(phone.Open(device))) return L"the phone does not open";
        if (toPhone) {
            std::vector<std::wstring> ids;
            if (FAILED(phone.Find({puid}, &ids))) return L"phone folder not found";
            folderId = ids[0];
            std::vector<PhoneEntry> there;
            if (FAILED(phone.List(folderId, &there, sh->stop, true)))
                return L"phone folder not readable";
            for (size_t i = 0; i < sources.size(); i++) {
                const std::wstring name = FileNameOf(sources[i]);
                for (const PhoneEntry& e : there)
                    if (SameName(e.name, name)) return L"name conflict on the phone";
                for (size_t k = 0; k < i; k++)
                    if (SameName(FileNameOf(sources[k]), name)) return L"two items with one name";
            }
            return nullptr;
        }
        std::vector<std::wstring> ids;
        if (FAILED(phone.Find(sources, &ids))) return L"phone items not found";
        for (const std::wstring& id : ids) {
            PhoneEntry e;
            if (FAILED(phone.Get(id, &e))) return L"phone items not readable";
            const std::wstring name = SafeName(e.name);
            if (Exists(Join(to, name))) return L"name conflict";
            for (const PhoneEntry& o : items)
                if (SameName(SafeName(o.name), name)) return L"two items with one name";
            items.push_back(std::move(e));
        }
        return nullptr;
    }

    void Lose(const std::wstring& what) {
        lost.push_back(what);
        sh->filesDone++;
    }

    void PlanLocal(const std::wstring& path, size_t parent) {
        WIN32_FILE_ATTRIBUTE_DATA d;
        if (!GetFileAttributesExW(Verbatim(path).c_str(), GetFileExInfoStandard, &d)) {
            lost.push_back(path);
            return;
        }
        const bool dir = d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
        if (d.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) {
            // A link would lead somewhere else, maybe in a circle. A cloud file is no link.
            WIN32_FIND_DATAW fd;
            HANDLE f = FindFirstFileW(Verbatim(path).c_str(), &fd);
            if (f != INVALID_HANDLE_VALUE) FindClose(f);
            if (f == INVALID_HANDLE_VALUE || IsReparseTagNameSurrogate(fd.dwReserved0)) {
                lost.push_back(path);
                return;
            }
        }
        const uint64_t size = dir ? 0 : ((uint64_t)d.nFileSizeHigh << 32) | d.nFileSizeLow;
        Add({path, FileNameOf(path), path, parent, dir, size, d.ftLastWriteTime, L""});
        if (!dir) return;
        const size_t me = steps.size() - 1;
        WIN32_FIND_DATAW fd;
        HANDLE f = FindFirstFileExW(Join(Verbatim(path), L"*").c_str(), FindExInfoBasic, &fd,
                                    FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
        if (f == INVALID_HANDLE_VALUE) {
            lost.push_back(path);
            return;
        }
        do {
            if (wcscmp(fd.cFileName, L".") && wcscmp(fd.cFileName, L".."))
                PlanLocal(Join(path, fd.cFileName), me);
        } while (!sh->stop && FindNextFileW(f, &fd));
        const DWORD last = sh->stop ? ERROR_NO_MORE_FILES : GetLastError();
        FindClose(f);
        if (last != ERROR_NO_MORE_FILES) sh->Note(L"Could not list all of " + path);
    }
    void PlanPhone(const PhoneEntry& e, const std::wstring& name, const std::wstring& folder,
                   size_t parent) {
        const std::wstring show = Join(folder, name);
        Add({e.id, name, show, parent, e.folder, e.folder ? 0 : e.size, e.written, L""});
        if (!e.folder) return;
        const size_t me = steps.size() - 1;
        std::vector<PhoneEntry> in;
        if (FAILED(phone.List(e.id, &in, sh->stop))) {
            if (!sh->stop) lost.push_back(show);
            return;
        }
        auto less = [](const std::wstring& a, const std::wstring& b) {
            return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) == CSTR_LESS_THAN;
        };
        std::set<std::wstring, decltype(less)> used(less);
        for (const PhoneEntry& c : in) {
            if (sh->stop) return;
            // Two names of the phone can be one name here.
            const std::wstring safe = SafeName(c.name);
            std::wstring n = safe;
            const size_t dot = safe.rfind(L'.');
            for (int k = 2; !used.insert(n).second; k++) {
                const std::wstring no = L" (" + std::to_wstring(k) + L")";
                n = dot == std::wstring::npos || !dot ? safe + no
                                                      : safe.substr(0, dot) + no + safe.substr(dot);
            }
            PlanPhone(c, n, show, me);
        }
    }
    void Add(Step s) {
        if (!s.folder) {
            sh->filesTotal++;
            sh->bytesTotal += s.size;
        }
        steps.push_back(std::move(s));
    }

    // The two directions of one file.
    HRESULT ToPhone(Step& s, const std::wstring& parent, uint64_t* added) {
        HRESULT hr = phone.Send(sh.get(), parent, s.name, s.src, added, &s.made);
        if (FAILED(hr) || !settings.verify) return hr;
        if (s.made.empty()) return HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
        hr = Verify(s.made, s.src);
        if (FAILED(hr) && !sh->stop) phone.Remove(s.made);
        return hr;
    }
    HRESULT ToPc(Step& s, const std::wstring& parent, uint64_t* added) {
        const std::wstring dst = Join(parent, s.name);
        Handle out(CreateFileW(Verbatim(TempName(dst)).c_str(),
                               FILE_READ_ATTRIBUTES | GENERIC_WRITE | DELETE, FILE_SHARE_READ,
                               nullptr, CREATE_NEW, FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
        if (!out.Ok()) return HRESULT_FROM_WIN32(GetLastError());
        FILE_ALLOCATION_INFO alloc = {};
        alloc.AllocationSize.QuadPart = (LONGLONG)s.size;
        HRESULT hr = S_OK;
        if (!SetFileInformationByHandle(out.h, FileAllocationInfo, &alloc, sizeof(alloc)) &&
            Fatal(GetLastError()))
            hr = HRESULT_FROM_WIN32(GetLastError());
        uint64_t got = 0;
        if (SUCCEEDED(hr) && s.size)
            hr = phone.Read(sh.get(), s.src, [&](const BYTE* p, DWORD n) -> DWORD {
                DWORD put = 0;
                if (!WriteFile(out.h, p, n, &put, nullptr)) return GetLastError();
                if (put != n) return ERROR_WRITE_FAULT;
                got += n;
                *added += n;
                sh->bytesDone += n;
                return 0;
            });
        // MTP tells sizes in 32 bits: from 4 GB on it only says "at least that".
        if (SUCCEEDED(hr) && (s.size >= 0xFFFFFFFF ? got < 0xFFFFFFFF : got != s.size))
            hr = HRESULT_FROM_WIN32(ERROR_HANDLE_EOF);
        if (SUCCEEDED(hr) && (s.written.dwLowDateTime || s.written.dwHighDateTime))
            SetFileTime(out.h, nullptr, nullptr, &s.written);
        if (SUCCEEDED(hr) &&
            !RenameOpen(out.h, dst, GetTickCount64() + kRenameWaitMs, sh->stop))
            hr = HRESULT_FROM_WIN32(GetLastError());
        if (FAILED(hr)) {
            RemoveOpen(out.h, 0);
            return hr;
        }
        s.made = dst;
        if (settings.verify) {
            out.Close();
            hr = Verify(s.src, dst);
            if (FAILED(hr) && !sh->stop) DeleteFileW(Verbatim(dst).c_str());
        }
        return hr;
    }
    // Reads the file of the phone once more and compares it with the one here.
    HRESULT Verify(const std::wstring& id, const std::wstring& path) {
        DiskReader copy;
        if (const DWORD err = copy.Open(path)) return HRESULT_FROM_WIN32(err);
        if (!copy.size) return S_OK;
        uint64_t seen = 0;
        HRESULT hr = phone.Read(sh.get(), id, [&](const BYTE* p, DWORD n) -> DWORD {
            if (const DWORD err = copy.Same(p, n)) return err;
            seen += n;
            sh->bytesVerified += n;
            return 0;
        });
        if (SUCCEEDED(hr) && seen != copy.size) hr = HRESULT_FROM_WIN32(ERROR_CRC);
        if (FAILED(hr)) sh->bytesVerified -= seen;
        return hr;
    }

    bool Answers() {
        PhoneEntry e;
        return SUCCEEDED(phone.Get(toPhone ? folderId : items.front().id, &e));
    }

    // The copy, on a thread of its own.
    void Work() {
        for (const std::wstring& s : sources)
            if (toPhone) PlanLocal(s, kTop);
        for (const PhoneEntry& e : items) PlanPhone(e, SafeName(e.name), to, kTop);
        sh->counted = true;
        sh->scanDone = true;
        if (!toPhone) {
            ULARGE_INTEGER space;
            if (GetDiskFreeSpaceExW(Verbatim(Join(to, L"")).c_str(), &space, nullptr, nullptr) &&
                sh->bytesTotal > space.QuadPart) {
                sh->freeSpace = space.QuadPart;
                sh->needed = sh->bytesTotal.load();
                sh->fatalError = ERROR_DISK_FULL;
                return;
            }
        }
        for (Step& s : steps) {
            sh->WaitWhilePaused();
            if (sh->stop) return;
            const std::wstring parent = s.parent != kTop ? steps[s.parent].made
                                        : toPhone        ? folderId
                                                         : to;
            if (parent.empty()) {  // its folder could not be made
                if (!s.folder) sh->filesDone++;
                continue;
            }
            if (s.folder) {
                HRESULT hr = S_OK;
                if (toPhone) {
                    hr = phone.MakeFolder(parent, s.name, &s.made);
                } else if (CreateDirectoryW(Verbatim(Join(parent, s.name)).c_str(), nullptr)) {
                    s.made = Join(parent, s.name);
                } else {
                    hr = HRESULT_FROM_WIN32(GetLastError());
                }
                if (FAILED(hr)) {
                    Wh_Log(L"Phone: folder not made, 0x%08X", (unsigned)hr);
                    lost.push_back(s.show);
                    if (!Answers()) return Gone(hr);
                }
                continue;
            }
            sh->AddActive(s.show, s.size);
            for (int attempt = 0;; attempt++) {
                uint64_t added = 0;
                const HRESULT hr = toPhone ? ToPhone(s, parent, &added) : ToPc(s, parent, &added);
                if (SUCCEEDED(hr)) {
                    copied++;
                    sh->filesDone++;
                    break;
                }
                sh->bytesDone -= added;
                if (sh->stop) break;
                Wh_Log(L"Phone: file not copied, 0x%08X, attempt %d", (unsigned)hr, attempt + 1);
                if (HRESULT_CODE(hr) == ERROR_DISK_FULL || HRESULT_CODE(hr) == ERROR_HANDLE_DISK_FULL ||
                    hr == STG_E_MEDIUMFULL) {
                    sh->fatalError = ERROR_DISK_FULL;
                    sh->RemoveActive(s.show);
                    return;
                }
                if (!Answers()) {
                    sh->RemoveActive(s.show);
                    return Gone(hr);
                }
                if (attempt >= kRetries) {
                    Lose(s.show);
                    break;
                }
                sh->retried++;
                for (DWORD w = 0; w < kRetryWaitMs && !sh->stop; w += 50) Sleep(50);
            }
            sh->RemoveActive(s.show);
        }
    }
    void Gone(HRESULT hr) { gone = FAILED(hr) ? hr : E_FAIL; }
    uint64_t copied = 0;

    void Main() {
        const wchar_t* no = Look();
        if (no) why = no;
        int open = kOpen;
        const bool mine = state.compare_exchange_strong(open, no ? kLeft : kTaken);
        SetEvent(decided);
        if (no || !mine) return;

        const ULONGLONG start = GetTickCount64();
        Wh_Log(L"Darter copies %d item(s) %s a phone", (int)sources.size(), toPhone ? L"to" : L"from");
        std::vector<TopItem> shown(1);
        shown[0].src = Join(from, L"x");
        shown[0].destFolder = to;
        std::unique_ptr<Ui> ui = OpenCopyWindow(nullptr, shown, false);
        sh->settings = settings;
        sh->KeepAwake(true);
        HANDLE t = CreateThread(nullptr, 0, [](void* p) -> DWORD {
            const HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            static_cast<PhonePaste*>(p)->Work();
            if (SUCCEEDED(hr)) CoUninitialize();
            return 0;
        }, this, 0, nullptr);
        if (!t) {
            lost = sources;
        } else {
            // A phone that does not answer can hold a call for minutes.
            WaitAlive(t, sh.get(), ui.get(), [this] { phone.Abort(); });
            CloseHandle(t);
            ui->Update(*sh);
        }
        sh->KeepAwake(false);
        ui.reset();
        if (!toPhone)
            for (const Step& s : steps)
                if (s.parent == kTop && !s.made.empty())
                    SHChangeNotify(s.folder ? SHCNE_MKDIR : SHCNE_CREATE, SHCNF_PATHW | SHCNF_FLUSHNOWAIT,
                                   s.made.c_str(), nullptr);
        Result r;
        r.cancelled = sh->stop;
        r.fatalError = sh->fatalError;
        r.needed = sh->needed;
        r.freeSpace = sh->freeSpace;
        r.notes = sh->notes;
        if (FAILED(gone)) r.notes.insert(r.notes.begin(), L"The phone was disconnected or does not answer. Not everything was copied.");
        Wh_Log(L"Phone: done in %u ms: %llu of %llu files, %llu MB, %llu retried, %d not copied, "
               L"%llu MB verified, cancelled=%d",
               (unsigned)(GetTickCount64() - start), copied, sh->filesTotal.load(),
               sh->bytesDone.load() >> 20, sh->retried.load(), (int)lost.size(),
               sh->bytesVerified.load() >> 20, (int)r.cancelled);
        if (!r.cancelled) ShowProblems(nullptr, r, lost, false);
    }
};

DWORD WINAPI PhoneThread(void* p) {
    InHook inHook;  // the mod is not unloaded before it ends
    std::shared_ptr<PhonePaste> paste = std::move(*static_cast<std::shared_ptr<PhonePaste>*>(p));
    delete static_cast<std::shared_ptr<PhonePaste>*>(p);
    if (SUCCEEDED(OleInitialize(nullptr))) {
        paste->Main();
        paste.reset();
        OleUninitialize();
    }
    return 0;
}

// Phone folders whose names took too long to read: Explorer does not wait for them again on
// each paste. Not for good, as the phone may just have been busy.
class SlowFolders {
   public:
    void Add(const std::wstring& folder) {
        SrwGuard g(&lock_);
        until_[folder] = GetTickCount64() + 10 * 60000;
    }
    bool Has(const std::wstring& folder) {
        SrwGuard g(&lock_);
        auto it = until_.find(folder);
        if (it == until_.end()) return false;
        if (GetTickCount64() < it->second) return true;
        until_.erase(it);
        return false;
    }

   private:
    SRWLOCK lock_ = SRWLOCK_INIT;
    std::map<std::wstring, ULONGLONG> until_;
};

// True when the mod does this paste.
bool TakePaste(PCIDLIST_ABSOLUTE folder, IDataObject* data, bool toPhone) {
    auto paste = std::make_shared<PhonePaste>();
    {
        SrwGuard g(&g_lock);
        paste->settings = g_settings;
    }
    if (!paste->settings.phones || g_unloading || !paste->decided) return false;
    auto nameOf = [](PCIDLIST_ABSOLUTE id, SIGDN kind) {
        PWSTR s = nullptr;
        std::wstring out;
        if (SUCCEEDED(SHGetNameFromIDList(id, kind, &s)) && s) out = s;
        CoTaskMemFree(s);
        return out;
    };
    paste->toPhone = toPhone;
    paste->to = nameOf(folder, toPhone ? SIGDN_DESKTOPABSOLUTEPARSING : SIGDN_FILESYSPATH);
    if (paste->to.empty() ||
        (toPhone && !ParsePhonePath(paste->to, &paste->device, &paste->puid)))
        return false;
    Com<IShellItemArray> array;
    DWORD n = 0;
    if (FAILED(SHCreateShellItemArrayFromDataObject(data, IID_PPV_ARGS(array.Out()))) ||
        FAILED(array->GetCount(&n)) || !n)
        return false;
    for (DWORD i = 0; i < n; i++) {
        Com<IShellItem> item;
        if (FAILED(array->GetItemAt(i, item.Out()))) return false;
        if (toPhone) {
            const std::wstring p = FsPath(item);
            if (p.empty() || FileNameOf(p).empty()) return false;
            paste->sources.push_back(p);
        } else {
            PWSTR s = nullptr;
            if (FAILED(item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &s)) || !s) return false;
            const std::wstring p = s;
            CoTaskMemFree(s);
            std::wstring device, puid;
            if (!ParsePhonePath(p, &device, &puid)) return false;
            if (i && device != paste->device) return false;
            // A whole storage is not something to copy.
            if (!wcsncmp(puid.c_str(), L"SID-", 4)) return false;
            paste->device = device;
            paste->from = ParentOf(p);
            paste->sources.push_back(puid);
        }
    }
    if (toPhone) paste->from = ParentOf(paste->sources.front());
    static SlowFolders slow;
    if (slow.Has(paste->device + paste->puid)) {
        Wh_Log(L"Left to Windows: the phone took too long a moment ago");
        return false;
    }

    auto arg = std::make_unique<std::shared_ptr<PhonePaste>>(paste);
    HANDLE t = CreateThread(nullptr, 0, PhoneThread, arg.get(), 0, nullptr);
    if (!t) return false;
    arg.release();
    KeepThread(t);
    // Without messages: what they start could need the drop to be over.
    WaitForSingleObject(paste->decided, kPhoneDecideMs);
    int open = PhonePaste::kOpen;
    if (paste->state.compare_exchange_strong(open, PhonePaste::kLeft)) {
        paste->sh->stop = true;
        slow.Add(paste->device + paste->puid);
        Wh_Log(L"Left to Windows: the phone takes too long to answer");
        return false;
    }
    if (open == PhonePaste::kTaken) return true;
    Wh_Log(L"Left to Windows: %s", paste->why.c_str());
    return false;
}

using CreateViewObject_t = HRESULT(STDMETHODCALLTYPE*)(IShellFolder*, HWND, REFIID, void**);
using Drop_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*, IDataObject*, DWORD, POINTL, DWORD*);
// 0: of a normal folder (windows.storage), 1: of one on a phone (wpdshext).
CreateViewObject_t g_CreateView[2];
Drop_t g_Drop[2];
std::atomic<bool> g_dropHooked[2];

// A paste makes the drop target of the folder and drops on it at once, on the same thread.
struct LastTarget {
    IDropTarget* target = nullptr;  // only compared
    ULONGLONG at = 0;
    PIDLIST_ABSOLUTE folder = nullptr;
    void Set(IDropTarget* t, PIDLIST_ABSOLUTE f) {
        CoTaskMemFree(folder);
        target = t;
        folder = f;
        at = GetTickCount64();
    }
};
// Not a thread_local with a destructor: those of a module that is unloaded are trouble.
SRWLOCK g_targetsLock = SRWLOCK_INIT;
std::map<DWORD, LastTarget> g_targets;  // by thread

void ForgetTargets() {
    SrwGuard g(&g_targetsLock);
    for (auto& t : g_targets) CoTaskMemFree(t.second.folder);
    g_targets.clear();
}

template <int kPhone>
HRESULT STDMETHODCALLTYPE Drop_Hook(IDropTarget* t, IDataObject* data, DWORD keys, POINTL at,
                                    DWORD* effect) {
    InHook inHook;
    PIDLIST_ABSOLUTE folder = nullptr;
    {
        SrwGuard g(&g_targetsLock);
        auto it = g_targets.find(GetCurrentThreadId());
        if (it != g_targets.end()) {
            if (it->second.target == t && GetTickCount64() - it->second.at < 2000)
                folder = std::exchange(it->second.folder, nullptr);
            CoTaskMemFree(it->second.folder);
            g_targets.erase(it);
        }
    }
    // With the mouse the button is up by now. A paste says it is down.
    bool mine = folder && data && effect && *effect == DROPEFFECT_COPY && (keys & MK_LBUTTON);
    if (mine && !kPhone) {
        static const CLIPFORMAT wpd = (CLIPFORMAT)RegisterClipboardFormatW(L"WPD NSE");
        FORMATETC f = {wpd, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL | TYMED_ISTREAM};
        // Asked in the way that works with any medium.
        Com<IEnumFORMATETC> e;
        mine = false;
        if (SUCCEEDED(data->EnumFormatEtc(DATADIR_GET, e.Out())) && e)
            while (!mine && e->Next(1, &f, nullptr) == S_OK) {
                mine = f.cfFormat == wpd;
                CoTaskMemFree(f.ptd);
            }
    }
    if (mine) mine = TakePaste(folder, data, kPhone);
    CoTaskMemFree(folder);
    if (mine) return S_OK;  // the effect stays "copy"
    return g_Drop[kPhone](t, data, keys, at, effect);
}

template <int kPhone>
HRESULT STDMETHODCALLTYPE CreateView_Hook(IShellFolder* f, HWND w, REFIID riid, void** out) {
    InHook inHook;
    const HRESULT hr = g_CreateView[kPhone](f, w, riid, out);
    if (FAILED(hr) || riid != IID_IDropTarget || !out || !*out) return hr;
    {
        SrwGuard g(&g_lock);
        if (!g_settings.phones) return hr;
    }
    auto* target = static_cast<IDropTarget*>(*out);
    if (!g_unloading && !g_dropHooked[kPhone].exchange(true)) {
        // Known only now for a phone.
        if (!HookLate((*reinterpret_cast<void***>(target))[6], (void*)Drop_Hook<kPhone>,
                      (void**)&g_Drop[kPhone]))
            Wh_Log(L"Pasting is not seen (%d)", kPhone);
    }
    Com<IPersistFolder2> folder;
    PIDLIST_ABSOLUTE id = nullptr;
    if (SUCCEEDED(f->QueryInterface(IID_PPV_ARGS(folder.Out()))))
        folder->GetCurFolder(&id);
    SrwGuard g(&g_targetsLock);
    g_targets[GetCurrentThreadId()].Set(target, id);
    return hr;
}

// The class of a phone's folders cannot be made directly. The root of wpdshext gives the
// folder of a device, and that one the folders on it: followed on the first use of each.
using BindToObject_t = HRESULT(STDMETHODCALLTYPE*)(IShellFolder*, PCUIDLIST_RELATIVE, IBindCtx*,
                                                   REFIID, void**);
BindToObject_t g_Bind[2];  // 0: the root's, 1: a device's
std::atomic<bool> g_nextHooked[2];
HMODULE g_phoneModule = nullptr;

template <int kLevel>
HRESULT STDMETHODCALLTYPE Bind_Hook(IShellFolder* f, PCUIDLIST_RELATIVE id, IBindCtx* ctx,
                                    REFIID riid, void** out) {
    InHook inHook;
    const HRESULT hr = g_Bind[kLevel](f, id, ctx, riid, out);
    if (FAILED(hr) || !out || !*out || g_unloading || g_nextHooked[kLevel]) return hr;
    Com<IShellFolder> next;
    if (FAILED(static_cast<IUnknown*>(*out)->QueryInterface(IID_PPV_ARGS(next.Out())))) return hr;
    void** table = *reinterpret_cast<void***>(next.p);
    HMODULE its = nullptr;
    constexpr DWORD kHow = GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT;
    GetModuleHandleExW(kHow, (LPCWSTR)table, &its);
    // Not a proxy or another module's folder.
    if (!its || its != g_phoneModule || g_nextHooked[kLevel].exchange(true)) return hr;
    bool ok;
    if constexpr (kLevel == 0)
        ok = HookLate(table[5], (void*)Bind_Hook<1>, (void**)&g_Bind[1]);
    else
        ok = HookLate(table[8], (void*)CreateView_Hook<1>, (void**)&g_CreateView[1]);
    if (!ok) Wh_Log(L"Folders for phones not hooked (%d)", kLevel);
    return hr;
}

// Finds the functions of both kinds of folders. Their modules are there for as long as
// Explorer runs: the one for phones is kept loaded.
DWORD WINAPI FindFolders(void* param) {
    void** fn = static_cast<void**>(param);
    if (FAILED(OleInitialize(nullptr))) return 0;
    {
        wchar_t windows[MAX_PATH];
        Com<IShellItem> item;
        Com<IShellFolder> normal, phone;
        if (GetWindowsDirectoryW(windows, ARRAYSIZE(windows)) &&
            SUCCEEDED(SHCreateItemFromParsingName(windows, nullptr, IID_PPV_ARGS(item.Out()))) &&
            SUCCEEDED(item->BindToHandler(nullptr, BHID_SFObject, IID_PPV_ARGS(normal.Out()))))
            fn[0] = (*reinterpret_cast<void***>(normal.p))[8];
        if (SUCCEEDED(CoCreateInstance(kPhoneFolder, nullptr, CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(phone.Out())))) {
            fn[1] = (*reinterpret_cast<void***>(phone.p))[5];
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                               (LPCWSTR)fn[1], &g_phoneModule);
        }
    }
    OleUninitialize();
    return 0;
}

// Once, when the setting is on: no process gets the phone module for nothing.
bool HookPhones(bool late) {
    static std::atomic<bool> done{false};
    if (done.exchange(true)) return false;
    void* fn[2] = {};
    HANDLE t = CreateThread(nullptr, 0, FindFolders, fn, 0, nullptr);
    if (!t) return false;
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);
    if (!fn[0] || !fn[1]) {
        Wh_Log(L"Folders for phones not found");
        return false;
    }
    // In Wh_ModInit, Windhawk puts them in place itself.
    auto hook = [&](void* target, void* mine, void** orig) {
        return late ? HookLate(target, mine, orig) : !!Wh_SetFunctionHook(target, mine, orig);
    };
    return hook(fn[0], (void*)CreateView_Hook<0>, (void**)&g_CreateView[0]) &&
           hook(fn[1], (void*)Bind_Hook<0>, (void**)&g_Bind[0]);
}

// Explorer keeps the folders of a phone that is connected already, and does not ask for
// them again. So these are opened here once, which leads through the hooks.
DWORD WINAPI OpenPhones(void*) {
    InHook inHook;
    if (FAILED(OleInitialize(nullptr))) return 0;
    {
        Com<IPortableDeviceManager> all;
        DWORD n = 0;
        std::vector<PWSTR> ids;
        if (SUCCEEDED(CoCreateInstance(CLSID_PortableDeviceManager, nullptr, CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(all.Out()))) &&
            SUCCEEDED(all->GetDevices(nullptr, &n)) && n) {
            ids.resize(n);
            if (FAILED(all->GetDevices(ids.data(), &n))) n = 0;
        }
        for (DWORD i = 0; i < n && !g_nextHooked[1] && !g_unloading; i++) {
            const std::wstring name = L"::{20D04FE0-3AEA-1069-A2D8-08002B30309D}\\" +
                                      std::wstring(ids[i] ? ids[i] : L"");
            Com<IShellItem> device, first;
            Com<IEnumShellItems> in;
            Com<IShellFolder> folder;
            HRESULT hr = SHCreateItemFromParsingName(name.c_str(), nullptr,
                                                     IID_PPV_ARGS(device.Out()));
            if (SUCCEEDED(hr))
                hr = device->BindToHandler(nullptr, BHID_EnumItems, IID_PPV_ARGS(in.Out()));
            if (SUCCEEDED(hr)) hr = in->Next(1, first.Out(), nullptr);
            if (hr == S_OK) first->BindToHandler(nullptr, BHID_SFObject, IID_PPV_ARGS(folder.Out()));
        }
        for (PWSTR id : ids) CoTaskMemFree(id);
        Wh_Log(L"Phones connected: %u, folders %s", (unsigned)n,
               g_nextHooked[1] ? L"found" : L"not seen yet");
    }
    OleUninitialize();
    return 0;
}

// After the hooks of HookPhones are in place.
void FindOpenPhones() {
    if (HANDLE t = CreateThread(nullptr, 0, OpenPhones, nullptr, 0, nullptr)) KeepThread(t);
}

// --- Setup ---------------------------------------------------------------------

struct Targets {
    HRESULT hr = E_FAIL;
    void* fn[23] = {};
};

DWORD WINAPI ResolveThread(void* param) {
    auto* t = static_cast<Targets*>(param);
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hr)) {
        t->hr = hr;
        return 0;
    }
    IFileOperation* op = nullptr;
    t->hr = CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_INPROC_SERVER,
                             IID_PPV_ARGS(&op));
    if (SUCCEEDED(t->hr) && op) {
        void** vt = *reinterpret_cast<void***>(op);
        for (size_t i = 0; i < 23; i++) t->fn[i] = vt[i];
        op->Release();
    }
    CoUninitialize();
    return 0;
}

void LoadSettings() {
    Settings s;
    s.workers = std::clamp(Wh_GetIntSetting(L"workers"), 0, kMaxWorkers);
    s.darterLarge =
        wcscmp(WindhawkUtils::StringSetting::make(L"largeEngine"), L"windows") != 0;
    s.network = Wh_GetIntSetting(L"networkDrives") != 0;
    s.undo = Wh_GetIntSetting(L"undo") != 0;
    s.moves = Wh_GetIntSetting(L"moves") != 0;
    s.queue = Wh_GetIntSetting(L"queue") != 0;
    s.skipSame = Wh_GetIntSetting(L"skipSame") != 0;
    s.verify = Wh_GetIntSetting(L"verify") != 0;
    s.resume = Wh_GetIntSetting(L"resume") != 0;
    s.permissions = Wh_GetIntSetting(L"permissions") != 0;
    s.phones = Wh_GetIntSetting(L"phones") != 0;
    SrwGuard g(&g_lock);
    g_settings = s;
}

}  // namespace

BOOL Wh_ModInit() {
    // First: what an interrupted undo recording left behind.
    wchar_t storage[MAX_PATH] = {};
    if (Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) darter::RecoverUndo(storage);

    LoadSettings();

    Targets t;
    HANDLE th = CreateThread(nullptr, 0, ResolveThread, &t, 0, nullptr);
    if (!th) return FALSE;
    WaitForSingleObject(th, INFINITE);
    CloseHandle(th);
    if (FAILED(t.hr)) {
        Wh_Log(L"CoCreateInstance(CLSID_FileOperation) failed: 0x%08X", (unsigned)t.hr);
        return FALSE;
    }

    struct H {
        size_t slot;
        void* hook;
        void** orig;
    } hooks[] = {
        {kRelease, (void*)Release_Hook, (void**)&g_Release},
        {kAdvise, (void*)Advise_Hook, (void**)&g_Advise},
        {kUnadvise, (void*)Unadvise_Hook, (void**)&g_Unadvise},
        {kSetOperationFlags, (void*)SetFlags_Hook, (void**)&g_SetFlags},
        {kSetProgressDialog, (void*)SetProgressDialog_Hook, (void**)&g_SetProgressDialog},
        {kSetOwnerWindow, (void*)SetOwner_Hook, (void**)&g_SetOwner},
        {kApplyPropertiesToItem, (void*)ApplyPropertiesToItem_Hook, (void**)&g_ApplyPropertiesToItem},
        {kApplyPropertiesToItems, (void*)ApplyPropertiesToItems_Hook, (void**)&g_ApplyPropertiesToItems},
        {kRenameItem, (void*)RenameItem_Hook, (void**)&g_RenameItem},
        {kRenameItems, (void*)RenameItems_Hook, (void**)&g_RenameItems},
        {kMoveItem, (void*)MoveItem_Hook, (void**)&g_MoveItem},
        {kMoveItems, (void*)MoveItems_Hook, (void**)&g_MoveItems},
        {kCopyItem, (void*)CopyItem_Hook, (void**)&g_CopyItem},
        {kCopyItems, (void*)CopyItems_Hook, (void**)&g_CopyItems},
        {kDeleteItem, (void*)DeleteItem_Hook, (void**)&g_DeleteItem},
        {kDeleteItems, (void*)DeleteItems_Hook, (void**)&g_DeleteItems},
        {kNewItem, (void*)NewItem_Hook, (void**)&g_NewItem},
        {kPerformOperations, (void*)Perform_Hook, (void**)&g_Perform},
        {kGetAnyOperationsAborted, (void*)GetAborted_Hook, (void**)&g_GetAborted},
    };
    // Identical code folding could make two slots one function; hooking it
    // twice would send calls to the wrong hook. Refuse to load then.
    for (size_t i = 0; i < std::size(hooks); i++) {
        if (!t.fn[hooks[i].slot]) return FALSE;
        for (size_t j = 0; j < i; j++)
            if (t.fn[hooks[i].slot] == t.fn[hooks[j].slot]) {
                Wh_Log(L"Slots %zu and %zu share code", hooks[i].slot, hooks[j].slot);
                return FALSE;
            }
    }
    for (const H& h : hooks) {
        if (!Wh_SetFunctionHook(t.fn[h.slot], h.hook, h.orig)) {
            Wh_Log(L"Hook failed for slot %zu", h.slot);
            return FALSE;
        }
    }
    if (g_settings.phones) HookPhones(false);
    g_moved.Open();  // last: nothing closes these when loading fails
    g_places.Open();
    Wh_Log(L"Darter Fast Copy ready");
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_settings.phones && HookPhones(true)) FindOpenPhones();
}

void Wh_ModAfterInit() {
    if (g_settings.phones) FindOpenPhones();
}

void Wh_ModBeforeUninit() {
    SrwGuard g(&g_hookLock);
    g_unloading = true;  // new operations go to Windows
}

void Wh_ModUninit() {
    // A running file operation finishes first: it returns into this module.
    while (g_inHook > 0) Sleep(100);
    // Every copy has ended, so each copy window has been told to close.
    WaitForWindowThreads();
    ForgetTargets();
    g_moved.Close();
    g_places.Close();
    SrwGuard g(&g_lock);
    g_ops.clear();
    g_opCount = 0;
}

#endif  // DARTER_HARNESS
