// ==WindhawkMod==
// @id              darter-fast-copy
// @name            Darter Fast Copy
// @description     Faster Explorer copies and moves to another drive: many files at once and a pipelined engine for big files, ported from the Darter copy tool
// @version         1.0.4
// @author          Cukkoo
// @github          https://github.com/Cukkoo12
// @donateUrl       https://buymeacoffee.com/Cukkoo
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Darter Fast Copy

Makes copy and paste in File Explorer faster, with the engine of
[Darter](https://github.com/Cukkoo12/Darter), a fast file copy tool for Windows,
ported to C++. Nothing else needs to be installed.

Explorer copies one file at a time. This mod works like Darter does:

- **Many files at once.** Up to 16 workers on SSDs (1 or 2 on hard disks), and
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
| Copy 10,000 small files in 100 folders | 78 s | 1.9 s | 3.7 s | 14x to 45x |
| Copy 10,000 small files in one folder | 70 s | 4.2 s | 3.9 s | 6x to 20x |
| Move 2,000 small files in 20 folders | 21 s | 0.6 s | 0.75 s | 15x to 39x |
| Move 2,000 small files in one folder | 20 s | 1.0 s | 0.8 s | 9x to 22x |
| Copy 18 GB (6 files of 3 GB) | 63 s | 55 s | 50 s | about 1.15x |

Two NVMe SSDs on Windows 11, lower is better. Medians of 5 rounds, the tools in
turns. Measured outside Explorer, with a test program that runs the mod's code,
Windows' own copy, and robocopy with 16 threads.

- Small files (1 to 16 KB): Windows' times differed a lot from one round to the
  next, 23 to 98 s for the copies and 8 to 27 s for the moves, so the gain is
  given as the range over the rounds.
- Big files: until the data was on the disk. The times differed a lot here too:
  Windows took 56 to 74 s, robocopy 38 to 67 s, and the mod 32 to 60 s, and
  173 s in one round. The target SSD was 95% full, and slowed down in long
  writes without any copy tool running too.

Results depend on the disks and on antivirus settings.

## When the mod steps in

For a **copy** (Ctrl+C / Ctrl+V, Copy here, a drag to another drive) and for a
**move to another drive** (Ctrl+X / Ctrl+V) of files and folders between local
NTFS, exFAT or FAT drives.

If a copy finds files of the same name at the destination, the mod copies the
new files, and Windows then asks about the others with its usual Replace or Skip
window. When most of the files are there already, Windows does the whole copy.

Everything else is left to Windows exactly as before:

- moves within one drive (instant already), moves with a name conflict, moves of
  Documents, Downloads and the like, deletes, renames
- a copy into the same folder ("- Copy" names)
- a single file under 256 MB (nothing to gain)
- zip folders, phones, libraries that are not folders, ReFS and Dev Drive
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

## Safety

- The mod never overwrites a file. Only Windows does, after asking.
- Big files are written under a temporary name and renamed when complete, so a
  half copy never has the real name. Cancel removes the temporary file.
- A move removes nothing before everything has been copied. After Cancel, or
  when the destination is full, the source is still complete, and what was
  copied so far stays at the destination too.
- Then each source file is removed only if it did not change meanwhile and its
  copy has the full size. Unless the destination is a hard disk, all copies are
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
- Folder attributes and times are copied too, after the files.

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
    16 on SSDs, 2 with a hard disk, 1 when both sides are on one hard disk.
  $description:tr-TR: >-
    Aynı anda kaç dosyanın kopyalanacağı. 0 sayıyı disklere göre seçer: SSD'de
    16, hard disk varsa 2, iki taraf da aynı hard diskteyse 1.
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

#include <algorithm>
#include <atomic>
#include <deque>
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

HANDLE OpenVolumeDevice(wchar_t letter) {
    wchar_t name[] = L"\\\\.\\X:";
    name[4] = letter;
    return CreateFileW(name, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                       OPEN_EXISTING, 0, nullptr);
}

DiskKind KindOf(const std::wstring& p) {
    wchar_t letter = DriveLetter(p);
    if (!letter) return DiskKind::Unknown;
    Handle h(OpenVolumeDevice(letter));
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

bool DiskNumber(wchar_t letter, DWORD* type, DWORD* number) {
    Handle h(OpenVolumeDevice(letter));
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
    wchar_t la = DriveLetter(a), lb = DriveLetter(b);
    if (!la || !lb) return false;
    if (la == lb) return true;
    DWORD ta, na, tb, nb;
    if (!DiskNumber(la, &ta, &na) || !DiskNumber(lb, &tb, &nb)) return false;
    return ta == tb && na == nb;
}

enum class VolumeClass { Plain, Network, Other };

// Plain: a local NTFS, exFAT or FAT volume. ReFS / Dev Drive (block cloning)
// and anything unusual are left to Windows, as in Darter.
VolumeClass ClassifyVolume(const std::wstring& path) {
    wchar_t root[MAX_PATH + 1] = {};
    std::wstring v = Verbatim(path);
    if (!GetVolumePathNameW(v.c_str(), root, MAX_PATH)) return VolumeClass::Other;
    UINT t = GetDriveTypeW(root);
    if (t == DRIVE_REMOTE || StartsWith(path, L"\\\\")) return VolumeClass::Network;
    if (t != DRIVE_FIXED && t != DRIVE_REMOVABLE) return VolumeClass::Other;
    wchar_t fs[64] = {};
    if (!GetVolumeInformationW(root, nullptr, 0, nullptr, nullptr, nullptr, fs, 64))
        return VolumeClass::Other;
    if (!_wcsicmp(fs, L"NTFS") || !_wcsicmp(fs, L"exFAT") ||
        !_wcsicmp(fs, L"FAT32") || !_wcsicmp(fs, L"FAT"))
        return VolumeClass::Plain;
    return VolumeClass::Other;
}

// `unknown`: the answer when the volume does not tell.
bool HoldsStreams(const std::wstring& path, bool unknown) {
    wchar_t root[MAX_PATH + 1] = {};
    DWORD flags = 0;
    if (!GetVolumePathNameW(Verbatim(path).c_str(), root, MAX_PATH) ||
        !GetVolumeInformationW(root, nullptr, 0, nullptr, nullptr, &flags, nullptr, 0))
        return unknown;
    return (flags & FILE_NAMED_STREAMS) != 0;
}

// True only when both are known and differ: a move between them has to copy.
bool OnDifferentVolumes(const std::wstring& a, const std::wstring& b) {
    wchar_t name[2][64] = {};
    const std::wstring* path[] = {&a, &b};
    for (int i = 0; i < 2; i++) {
        wchar_t root[MAX_PATH + 2] = {};
        if (!GetVolumePathNameW(Verbatim(*path[i]).c_str(), root, MAX_PATH)) return false;
        if (!GetVolumeNameForVolumeMountPointW(root, name[i], ARRAYSIZE(name[i]))) return false;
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
    size_t count_ = 0, last_ = 0;
    SRWLOCK lock_ = SRWLOCK_INIT;
    CONDITION_VARIABLE notEmpty_ = CONDITION_VARIABLE_INIT;
    CONDITION_VARIABLE notFull_ = CONDITION_VARIABLE_INIT;
};

struct DirTimes {
    std::wstring src, dst;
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
    void Note(std::wstring s) {
        SrwGuard g(&lock);
        notes.push_back(std::move(s));
    }
    void WaitWhilePaused() {
        while (paused && !stop) Sleep(50);
    }
};

// Attributes copied with the data (Darter's meta.rs).
constexpr DWORD kKeepAttrs = FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_HIDDEN |
                             FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_ARCHIVE |
                             FILE_ATTRIBUTE_NOT_CONTENT_INDEXED;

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
    uint64_t len;
    size_t block;
    uint64_t nblocks;
    std::atomic<uint64_t> next{0};
    std::atomic<bool> abort{false};
    std::atomic<int> liveReaders{0};
    Queue<BYTE*> freeBufs;
    Queue<Block> full;
    Pipeline(Shared* s, uint64_t l, size_t b, uint64_t nb, size_t nbuf)
        : sh(s), len(l), block(b), nblocks(nb), freeBufs(nbuf), full(nbuf) {}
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
        uint64_t off = i * p->block;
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

// Copies `len` bytes from the inputs to `out`. The last block is written
// padded to the sector size; the caller sets the real length afterwards.
DWORD RunPipeline(Shared* sh, const std::vector<HANDLE>& inputs, HANDLE out,
                  uint64_t len, const Plan& plan, uint64_t* added) {
    if (len == 0) return 0;
    size_t block = RoundUp(std::max(plan.block, kAlign));
    uint64_t nblocks = (len + block - 1) / block;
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

    Pipeline p(sh, len, block, nblocks, nbuf);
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
            if (!WriteAllAt(out, cur.buf, w, next * block)) {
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

// Named data streams, like ":Zone.Identifier" (the "downloaded from the
// internet" mark). Any failure lets the system engine do the whole file.
DWORD CopyStreams(const std::wstring& src, const std::wstring& dst) {
    WIN32_FIND_STREAM_DATA d;
    HANDLE f = FindFirstStreamW(Verbatim(src).c_str(), FindStreamInfoStandard, &d, 0);
    if (f == INVALID_HANDLE_VALUE) return 0;
    std::vector<std::wstring> names;
    do {
        std::wstring s = d.cStreamName;
        if (s == L"::$DATA") continue;
        if (s.size() > 6 && s.compare(s.size() - 6, 6, L":$DATA") == 0)
            s.resize(s.size() - 6);
        names.push_back(s);
    } while (FindNextStreamW(f, &d));
    FindClose(f);

    std::vector<BYTE> buf(64 << 10);
    for (const auto& n : names) {
        Handle r(CreateFileW(Verbatim(src + n).c_str(), GENERIC_READ, FILE_SHARE_READ,
                             nullptr, OPEN_EXISTING, 0, nullptr));
        if (!r.Ok()) return GetLastError();
        Handle w(CreateFileW(Verbatim(dst + n).c_str(), GENERIC_WRITE, 0, nullptr,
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

DWORD DarterEngine(Shared* sh, const Job& job, const std::wstring& tmp,
                   uint64_t* added, bool* made) {
    int readers = std::clamp(sh->plan.readers, 1, 8);
    DWORD flags = FILE_FLAG_SEQUENTIAL_SCAN |
                  (sh->plan.cachedRead ? 0 : FILE_FLAG_NO_BUFFERING);
    std::vector<HANDLE> inputs;
    DWORD err = 0;
    for (int i = 0; i < readers; i++) {
        HANDLE h = CreateFileW(Verbatim(job.src).c_str(), GENERIC_READ,
                               FILE_SHARE_READ, nullptr, OPEN_EXISTING, flags,
                               nullptr);
        if (h == INVALID_HANDLE_VALUE) {
            err = GetLastError();
            break;
        }
        inputs.push_back(h);
    }
    if (!err) {
        Handle out(CreateFileW(Verbatim(tmp).c_str(), GENERIC_READ | GENERIC_WRITE,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                               nullptr, CREATE_NEW, FILE_FLAG_NO_BUFFERING,
                               nullptr));
        if (!out.Ok()) {
            err = GetLastError();
        } else {
            *made = true;
            // Reserve the whole size up front (best effort).
            FILE_ALLOCATION_INFO alloc = {};
            alloc.AllocationSize.QuadPart = (LONGLONG)job.size;
            SetFileInformationByHandle(out.h, FileAllocationInfo, &alloc, sizeof(alloc));

            err = RunPipeline(sh, inputs, out.h, job.size, sh->plan, added);
            for (HANDLE h : inputs) CloseHandle(h);
            inputs.clear();
            if (!err) {
                FILE_END_OF_FILE_INFO eof = {};
                eof.EndOfFile.QuadPart = (LONGLONG)job.size;
                if (!SetFileInformationByHandle(out.h, FileEndOfFileInfo, &eof, sizeof(eof)))
                    err = GetLastError();
            }
            if (!err) err = CopyStreams(job.src, tmp);
            if (!err && !ApplyBasicInfo(out.h, job.created, job.accessed,
                                        job.written, job.attrs))
                err = GetLastError();
        }
    }
    for (HANDLE h : inputs) CloseHandle(h);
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

// Large file: copied to a temp name next to the target, then renamed, so a
// half copy never has the real name.
DWORD CopyLarge(Shared* sh, const Job& job) {
    WaitForSingleObject(sh->largeGate, INFINITE);
    Showing showing(sh, job);  // not while it waits for its turn
    std::wstring tmp = Join(ParentOf(job.dst), L"." + FileNameOf(job.dst) + L".darter-tmp");
    uint64_t added = 0;
    // A file that already has the temp name is someone's data, or what an
    // interrupted copy left: never written over. Windows' copy takes this one.
    // The same when the real name is taken: Windows asks what to do.
    DWORD err = Exists(tmp) || Exists(job.dst) ? ERROR_FILE_EXISTS : ERROR_NOT_SUPPORTED;
    if (err == ERROR_NOT_SUPPORTED && sh->plan.darter && DarterCanDo(job)) {
        bool made = false;
        err = DarterEngine(sh, job, tmp, &added, &made);
        if (!err) {
            if (MoveFileExW(Verbatim(tmp).c_str(), Verbatim(job.dst).c_str(), 0))
                sh->largeDarter++;
            else
                err = GetLastError();
        }
        if (err) {
            sh->bytesDone -= added;
            added = 0;
            if (made) {
                SetFileAttributesW(Verbatim(tmp).c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(Verbatim(tmp).c_str());
            }
        }
    }
    if (err && !sh->stop && err != ERROR_ALREADY_EXISTS && err != ERROR_FILE_EXISTS) {
        // Something Darter's engine cannot do here: the system engine.
        SysProgress p{sh, 0};
        DWORD flags = COPY_FILE_FAIL_IF_EXISTS |
                      (sh->plan.cachedRead ? 0 : COPY_FILE_NO_BUFFERING);
        if (CopyFileExW(Verbatim(job.src).c_str(), Verbatim(tmp).c_str(), OnSysProgress,
                        &p, (LPBOOL)&sh->cancelFlag, flags) &&
            MoveFileExW(Verbatim(tmp).c_str(), Verbatim(job.dst).c_str(), 0)) {
            err = 0;
            added = p.added;
            sh->largeSystem++;
        } else {
            err = GetLastError();
            sh->bytesDone -= p.added;
            if (err != ERROR_FILE_EXISTS) {  // otherwise it is not ours
                SetFileAttributesW(Verbatim(tmp).c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(Verbatim(tmp).c_str());
            }
        }
    }
    if (!err && added < job.size) sh->bytesDone += job.size - added;
    ReleaseSemaphore(sh->largeGate, 1, nullptr);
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

bool Fatal(DWORD e) {
    return e == ERROR_DISK_FULL || e == ERROR_HANDLE_DISK_FULL;
}

// Opens a file or folder to remove it later on. Nobody may be writing to it.
HANDLE OpenToRemove(const std::wstring& path) {
    return CreateFileW(Verbatim(path).c_str(), DELETE | FILE_READ_ATTRIBUTES,
                       FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                       FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
}

// Named streams, other than the "downloaded from the internet" mark.
bool HasStreams(const std::wstring& path) {
    WIN32_FIND_STREAM_DATA d;
    HANDLE f = FindFirstStreamW(Verbatim(path).c_str(), FindStreamInfoStandard, &d, 0);
    if (f == INVALID_HANDLE_VALUE) return GetLastError() != ERROR_HANDLE_EOF;
    bool found = false;
    do {
        if (wcscmp(d.cStreamName, L"::$DATA") && wcscmp(d.cStreamName, L":Zone.Identifier:$DATA"))
            found = true;
    } while (!found && FindNextStreamW(f, &d));
    FindClose(f);
    return found;
}

// False: Windows moves this file, with its own questions. That is one that
// could not be removed afterwards, or would lose data on the way.
bool CanMove(Shared* sh, const Job& job) {
    Handle h(OpenToRemove(job.src));
    return h.Ok() && !(sh->noStreams && HasStreams(job.src));
}

constexpr uint64_t kAskFirst = 1 << 20;
constexpr int kAskCount = 16;

void HandleJob(Shared* sh, const Job& job) {
    // Opening each small source once more while others are copied takes about as
    // long as copying it. So only the first ones and bigger files are asked about
    // here, all of them once one could not be removed. CheckSource finds the rest.
    if (sh->move &&
        (sh->noStreams || sh->askAll || job.size >= kAskFirst || sh->asked++ < kAskCount) &&
        !CanMove(sh, job)) {
        sh->askAll = true;
        sh->AddFallback(job.src, job.dst, job.fresh);
        sh->filesDone++;
        return;
    }
    for (int attempt = 0;; attempt++) {
        DWORD err = job.size >= kLargeLimit ? CopyLarge(sh, job) : CopyMid(sh, job);
        if (!err) {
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
            // Windows shows its own message.
            sh->AddFallback(job.src, job.dst, job.fresh);
            sh->Stop();
            return;
        }
        if (attempt < kRetries && Retryable(err)) {
            sh->retried++;
            for (DWORD w = 0; w < kRetryWaitMs && !sh->stop; w += 50) Sleep(50);
            continue;
        }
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
        // A folder that could not be removed afterwards: Windows moves it.
        if (sh->move && !Handle(OpenToRemove(e.src)).Ok()) {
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
        // Asked for again: a listing can show an outdated time for a folder.
        WIN32_FILE_ATTRIBUTE_DATA now;
        if (GetFileAttributesExW(Verbatim(e.src).c_str(), GetFileExInfoStandard, &now)) {
            e.times.created = now.ftCreationTime;
            e.times.accessed = now.ftLastAccessTime;
            e.times.written = now.ftLastWriteTime;
        }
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
        if (last != ERROR_NO_MORE_FILES && !sh->stop)
            sh->Note(L"Could not list all of " + e.src);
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
    auto add = [&](DWORD high, DWORD low) {
        sh->filesCounted++;
        sh->bytesCounted += ((uint64_t)high << 32) | low;
    };
    std::vector<std::wstring> stack;
    for (const TopItem& it : *a->items) {
        if (it.IsDir()) stack.push_back(it.src);
        else add(it.data.nFileSizeHigh, it.data.nFileSizeLow);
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
                add(fd.nFileSizeHigh, fd.nFileSizeLow);
            else if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT))
                stack.push_back(Join(dir, n));
        } while (!sh->stopCount && FindNextFileW(f, &fd));
        FindClose(f);
    }
    if (stack.empty() && !sh->stopCount) sh->counted = true;
    return 0;
}

// Folder times and attributes, as the last step (writing files changes them).
void ApplyDirTimes(Shared* sh) {
    for (auto it = sh->dirs.rbegin(); it != sh->dirs.rend(); ++it) {
        if (!it->made) continue;
        Handle h(CreateFileW(Verbatim(it->dst).c_str(), FILE_WRITE_ATTRIBUTES,
                             FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                             nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr));
        if (h.Ok()) ApplyBasicInfo(h.h, it->created, it->accessed, it->written, it->attrs);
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
    int workers = 0;
    DWORD ms = 0;
    std::vector<Fallback> fallback;
    std::vector<std::wstring> notes;
};

void PumpMessages() {
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

// Waits for one thread while keeping the UI and the message queue alive.
void WaitAlive(HANDLE t, Shared* sh, Ui* ui) {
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
    const std::wstring& src = items.front().src;
    const std::wstring dst = items.front().Dst();
    DiskKind ks = KindOf(src), kd = KindOf(dst);
    bool hdd = ks == DiskKind::Hdd || kd == DiskKind::Hdd;
    bool same = SameDisk(src, dst);
    int workers = s.workers > 0 ? s.workers : (hdd ? (same ? 1 : 2) : 16);
    workers = std::clamp(workers, 1, kMaxWorkers);

    // Enough waiting files to have several folders to choose from.
    const bool spread = !hdd && workers > 1;
    auto sh = std::make_unique<Shared>(spread ? 16384 : (size_t)workers * 64, spread);
    sh->settings = s;
    sh->workers = workers;
    sh->move = move;
    // Not asked about between FAT drives: a source there has no named streams, and
    // listing them fails, which would send every file to Windows.
    if (move && !HoldsStreams(dst, false)) {
        std::wstring folder;
        for (const TopItem& t : items) {
            if (sh->noStreams) break;
            if (ParentOf(t.src) == folder) continue;
            folder = ParentOf(t.src);
            sh->noStreams = HoldsStreams(t.src, true);
        }
    }
    sh->flush = kd != DiskKind::Hdd;  // far too slow there, one file at a time
    sh->plan = PlanFor(hdd, same);
    bool network = ClassifyVolume(src) == VolumeClass::Network ||
                   ClassifyVolume(dst) == VolumeClass::Network;
    sh->plan.darter = s.darterLarge && !network;
    // Darter runs several large files at once on SSDs; inside Explorer that
    // is capped at 4 to keep memory use modest (4 x 32 MB of buffers).
    LONG gate = sh->plan.oneAtATime ? 1 : 4;
    sh->largeGate = CreateSemaphoreW(nullptr, gate, gate, nullptr);

    std::vector<HANDLE> threads;
    for (int i = 0; i < workers; i++) {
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
    if (ui) ui->Update(*sh);
    CloseHandle(sh->largeGate);

    res.cancelled = sh->stop && !sh->fatalError;
    res.fatalError = sh->fatalError;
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
// removed only if it is still the one that was copied and its copy is complete,
// and a folder only when it is empty: whatever was added to it meanwhile, or was
// not copied, stays.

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
        SetLastError(ERROR_ACCESS_DENIED);  // see RemoveThread
        return false;
    }
    return SetFileInformationByHandle(h, FileDispositionInfo, &plain, sizeof(plain)) != 0;
}

struct Sources {
    Shared* sh;
    size_t from = 0, to = 0;  // the part of Shared::arrived being worked on
    std::atomic<size_t> next{0};
    std::vector<HANDLE> open;  // sources that can go, held so that nobody changes them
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

HANDLE OpenToWriteOut(const std::wstring& path) {
    auto open = [&] {
        return CreateFileW(path.c_str(), GENERIC_WRITE,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    };
    HANDLE h = open();
    if (h != INVALID_HANDLE_VALUE || GetLastError() != ERROR_ACCESS_DENIED) return h;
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

// The source as a handle to remove it by, if everything is right with it and its
// copy. Removes nothing yet.
HANDLE CheckSource(Sources* s, const Arrived& a, DWORD* attrs) {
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
        WIN32_FILE_ATTRIBUTE_DATA f;
        if (Exists(src) && GetFileAttributesExW(Verbatim(dst).c_str(), GetFileExInfoStandard, &f) &&
            !(f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            (((uint64_t)f.nFileSizeHigh << 32) | f.nFileSizeLow) == a.size &&
            SameTime(f.ftLastWriteTime, a.written)) {
            Handle c(OpenToRemove(dst));
            if (c.Ok() && RemoveOpen(c.h, f.dwFileAttributes)) {
                // Not "fresh": it is in that list already.
                s->sh->AddFallback(src, dst, false);
                return nullptr;
            }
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
    Handle c(s->sh->flush ? OpenToWriteOut(path) : INVALID_HANDLE_VALUE);
    // Others look into new files too, like an indexer.
    for (int i = 0; s->sh->flush && i < 10 && !c.Ok() && Retryable(GetLastError()); i++) {
        Sleep(50);
        c.h = OpenToWriteOut(path);
    }
    uint64_t size = ~0ull;
    LARGE_INTEGER n;
    WIN32_FILE_ATTRIBUTE_DATA f;
    if (c.Ok()) {
        if (GetFileSizeEx(c.h, &n)) size = (uint64_t)n.QuadPart;
    } else if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &f) &&
               !(f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        size = ((uint64_t)f.nFileSizeHigh << 32) | f.nFileSizeLow;
    }
    if (size != a.size) {
        s->Keep(src, L"The copy is not complete, so the source was kept: ");
        return nullptr;
    }
    if (s->sh->flush && !(c.Ok() && HandToDisk(c.h))) {
        s->Keep(src, L"The copy could not be written out, so the source was kept: ");
        return nullptr;
    }
    *attrs = now.dwFileAttributes;
    HANDLE out = h.h;
    h.h = INVALID_HANDLE_VALUE;  // the caller closes it
    return out;
}

DWORD WINAPI CheckThread(void* param) {
    auto* s = static_cast<Sources*>(param);
    for (size_t i; (i = s->next++) < s->to;)
        s->open[i - s->from] = CheckSource(s, s->sh->arrived[i], &s->attrs[i - s->from]);
    return 0;
}

DWORD WINAPI RemoveThread(void* param) {
    auto* s = static_cast<Sources*>(param);
    for (size_t i; (i = s->next++) < s->to;) {
        Handle h(s->open[i - s->from]);
        if (!h.h) continue;
        const DWORD attrs = s->attrs[i - s->from];
        bool gone = RemoveOpen(h.h, attrs);
        if (!gone && (attrs & FILE_ATTRIBUTE_READONLY)) {
            const std::wstring path = Verbatim(SrcOf(s->sh, s->sh->arrived[i]));
            SetFileAttributesW(path.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY);
            gone = RemoveOpen(h.h, 0);
            if (!gone) SetFileAttributesW(path.c_str(), attrs);
        }
        if (gone)
            s->removed++;
        else
            s->Keep(SrcOf(s->sh, s->sh->arrived[i]),
                    L"Copied, but could not be removed from the source: ");
    }
    return 0;
}

// Runs `thread` a few times at once, until this part's files are through.
void ForPart(Sources* s, LPTHREAD_START_ROUTINE thread) {
    s->next = s->from;
    std::vector<HANDLE> threads;
    const size_t want = std::min<size_t>({(size_t)s->sh->workers, 8, (s->to - s->from) / 64});
    for (size_t i = 0; i < want; i++)
        if (HANDLE t = CreateThread(nullptr, 0, thread, s, 0, nullptr)) threads.push_back(t);
    if (threads.empty()) thread(s);
    for (HANDLE t : threads) {
        WaitAlive(t, s->sh, nullptr);
        CloseHandle(t);
    }
}

// Returns how many files were removed. The caller has checked that the copy ran
// to its end. Files that Windows has to move after all are added to `fallback`.
uint64_t RemoveSources(Shared* sh, std::vector<Fallback>* fallback) {
    if (!sh || !sh->move || sh->stop || sh->fatalError) return 0;
    constexpr size_t kPart = 10000;  // files held open at the same time
    Sources s{sh};
    const size_t before = sh->fallback.size();
    for (; s.from < sh->arrived.size(); s.from = s.to) {
        s.to = std::min(s.from + kPart, sh->arrived.size());
        s.open.assign(s.to - s.from, nullptr);
        s.attrs.assign(s.to - s.from, 0);
        ForPart(&s, CheckThread);
        // The disk empties its own cache, with all that was handed to it before.
        // Asked for through a copy that is there.
        bool safe = !sh->flush, tried = false;
        for (size_t i = s.from; i < s.to && !safe && !tried; i++) {
            if (!s.open[i - s.from]) continue;
            Handle c(OpenToWriteOut(Verbatim(DstOf(sh, sh->arrived[i]))));
            if (!c.Ok()) continue;
            tried = true;
            safe = FlushFileBuffers(c.h) != FALSE;
        }
        for (size_t i = s.from; i < s.to && !safe; i++) {
            HANDLE& h = s.open[i - s.from];
            if (!h) continue;
            CloseHandle(h);
            h = nullptr;
            s.Keep(SrcOf(sh, sh->arrived[i]),
                   L"The copy could not be written out, so the source was kept: ");
        }
        ForPart(&s, RemoveThread);
    }
    fallback->insert(fallback->end(), sh->fallback.begin() + before, sh->fallback.end());
    return s.removed;
}

// After Windows has moved what was left to it.
void RemoveSourceFolders(Shared* sh) {
    if (!sh || !sh->move || sh->stop || sh->fatalError) return;
    // The folders, inner ones first.
    for (auto it = sh->dirs.rbegin(); it != sh->dirs.rend(); ++it) {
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

// Renames without replacing. Waits a little for a scanner to let go of a file.
bool RenameWait(const std::wstring& from, const std::wstring& to, ULONGLONG deadline) {
    for (;;) {
        if (MoveFileExW(Verbatim(from).c_str(), Verbatim(to).c_str(), 0)) return true;
        DWORD err = GetLastError();
        if ((err != ERROR_ACCESS_DENIED && err != ERROR_SHARING_VIOLATION) ||
            GetTickCount64() >= deadline)
            return false;
        Sleep(50);
    }
}

// Deletes a stand-in: an empty folder, or a file of 0 bytes. Anything else stays.
void RemoveStandIn(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA d;
    if (!GetFileAttributesExW(Verbatim(path).c_str(), GetFileExInfoStandard, &d)) return;
    if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        RemoveDirectoryW(Verbatim(path).c_str());
    else if (!d.nFileSizeHigh && !d.nFileSizeLow)
        DeleteFileW(Verbatim(path).c_str());
}

struct Swap {
    std::wstring real, aside;
};

// One "aside<TAB>real" line per item; without an aside name, `real` is only a
// stand-in to remove (where a moved item came from). The handle stays open without sharing
// while the renaming runs, so another Explorer process leaves the journal alone.
HANDLE WriteUndoJournal(const std::wstring& path, const std::vector<Swap>& swaps) {
    std::wstring text;
    for (const Swap& w : swaps) text += w.aside + L'\t' + w.real + L'\n';
    HANDLE h = CreateFileW(Verbatim(path).c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return h;
    DWORD size = (DWORD)(text.size() * sizeof(wchar_t)), put = 0;
    if (!WriteFile(h, text.data(), size, &put, nullptr) || put != size || !FlushFileBuffers(h)) {
        CloseHandle(h);
        DeleteFileW(Verbatim(path).c_str());
        return INVALID_HANDLE_VALUE;
    }
    return h;
}

// Gives one item its name back, if it still has the temporary one. Only a
// stand-in is removed to make room; anything else under the name stays.
bool RestoreSwap(const Swap& w) {
    if (w.aside.empty()) {
        RemoveStandIn(w.real);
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
    } else {
        LARGE_INTEGER size = {};
        std::wstring text;
        DWORD got = 0;
        if (GetFileSizeEx(h, &size) && size.QuadPart < (16 << 20)) {
            text.resize((size_t)size.QuadPart / sizeof(wchar_t));
            if (!ReadFile(h, text.data(), (DWORD)(text.size() * sizeof(wchar_t)), &got, nullptr))
                got = 0;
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

// What was queued on one IFileOperation object.
struct OpState {
    DWORD flags = FOF_ALLOWUNDO | FOF_NOCONFIRMMKDIR;  // documented default
    HWND owner = nullptr;
    bool unsupported = false;
    const wchar_t* why = nullptr;  // first reason, for the log
    bool move = false;             // of all items; a mix is left to Windows
    std::vector<TopItem> items;
    std::vector<std::pair<DWORD, IFileOperationProgressSink*>> sinks;  // AddRef'd
};

SRWLOCK g_lock = SRWLOCK_INIT;
std::unordered_map<IFileOperation*, OpState> g_ops;
std::atomic<size_t> g_opCount{0};
Settings g_settings;
std::atomic<bool> g_unloading{false};
// Calls of Perform_Hook that have not returned, the ones left to Windows too:
// the mod is not unloaded under them.
std::atomic<int> g_inHook{0};
struct InHook {
    InHook() { g_inHook++; }
    ~InHook() { g_inHook--; }
};
thread_local bool t_bypass = false;

OpState& StateLocked(IFileOperation* op) {
    auto [it, inserted] = g_ops.try_emplace(op);
    if (inserted) g_opCount++;
    return it->second;
}

void ReleaseSinks(OpState& s) {
    for (auto& p : s.sinks) p.second->Release();
    s.sinks.clear();
}

void EraseLocked(IFileOperation* op) {
    auto it = g_ops.find(op);
    if (it == g_ops.end()) return;
    ReleaseSinks(it->second);
    g_ops.erase(it);
    g_opCount--;
}

void MarkUnsupported(IFileOperation* op, const wchar_t* why) {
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
bool AddItem(OpState& s, IShellItem* item, const std::wstring& destFolder, LPCWSTR name,
             bool move) {
    std::wstring src = FsPath(item);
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

// The items behind CopyItems' IUnknown: IShellItemArray, IDataObject,
// IEnumShellItems, IPersistIDList or one IShellItem.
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
    IEnumShellItems* en = nullptr;
    if (SUCCEEDED(items->QueryInterface(IID_PPV_ARGS(&en)))) {
        for (;;) {
            IShellItem* it = nullptr;
            ULONG got = 0;
            HRESULT hr = en->Next(1, &it, &got);
            if (FAILED(hr)) {
                en->Release();
                return false;
            }
            if (hr != S_OK || !got) break;
            out.push_back(it);
        }
        en->Release();
        return true;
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
    ULONG refs = g_Release(op);
    if (refs == 0 && g_opCount.load(std::memory_order_relaxed)) {
        AcquireSRWLockShared(&g_lock);
        bool known = g_ops.find(op) != g_ops.end();
        ReleaseSRWLockShared(&g_lock);
        if (known) {
            SrwGuard g(&g_lock);
            EraseLocked(op);
        }
    }
    return refs;
}

HRESULT STDMETHODCALLTYPE Advise_Hook(IFileOperation* op, IFileOperationProgressSink* sink,
                                      DWORD* cookie) {
    HRESULT hr = g_Advise(op, sink, cookie);
    if (SUCCEEDED(hr) && sink && cookie) {
        sink->AddRef();
        SrwGuard g(&g_lock);
        StateLocked(op).sinks.push_back({*cookie, sink});
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE Unadvise_Hook(IFileOperation* op, DWORD cookie) {
    HRESULT hr = g_Unadvise(op, cookie);
    IFileOperationProgressSink* drop = nullptr;
    {
        SrwGuard g(&g_lock);
        auto it = g_ops.find(op);
        if (it != g_ops.end()) {
            auto& v = it->second.sinks;
            for (size_t i = 0; i < v.size(); i++) {
                if (v[i].first == cookie) {
                    drop = v[i].second;
                    v.erase(v.begin() + i);
                    break;
                }
            }
        }
    }
    if (drop) drop->Release();
    return hr;
}

HRESULT STDMETHODCALLTYPE SetFlags_Hook(IFileOperation* op, DWORD flags) {
    HRESULT hr = g_SetFlags(op, flags);
    if (SUCCEEDED(hr)) {
        SrwGuard g(&g_lock);
        StateLocked(op).flags = flags;
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE SetOwner_Hook(IFileOperation* op, HWND owner) {
    HRESULT hr = g_SetOwner(op, owner);
    if (SUCCEEDED(hr)) {
        SrwGuard g(&g_lock);
        StateLocked(op).owner = owner;
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE SetProgressDialog_Hook(IFileOperation* op, IOperationsProgressDialog* d) {
    MarkUnsupported(op, L"caller's own progress dialog");
    return g_SetProgressDialog(op, d);
}

HRESULT STDMETHODCALLTYPE ApplyPropertiesToItem_Hook(IFileOperation* op, IUnknown* i) {
    MarkUnsupported(op, L"property change");
    return g_ApplyPropertiesToItem(op, i);
}
HRESULT STDMETHODCALLTYPE ApplyPropertiesToItems_Hook(IFileOperation* op, IUnknown* i) {
    MarkUnsupported(op, L"property change");
    return g_ApplyPropertiesToItems(op, i);
}
HRESULT STDMETHODCALLTYPE RenameItem_Hook(IFileOperation* op, IShellItem* i, LPCWSTR n,
                                          IFileOperationProgressSink* s) {
    MarkUnsupported(op, L"rename");
    return g_RenameItem(op, i, n, s);
}
HRESULT STDMETHODCALLTYPE RenameItems_Hook(IFileOperation* op, IUnknown* i, LPCWSTR n) {
    MarkUnsupported(op, L"rename");
    return g_RenameItems(op, i, n);
}
HRESULT STDMETHODCALLTYPE DeleteItem_Hook(IFileOperation* op, IShellItem* i,
                                          IFileOperationProgressSink* s) {
    MarkUnsupported(op, L"delete");
    return g_DeleteItem(op, i, s);
}
HRESULT STDMETHODCALLTYPE DeleteItems_Hook(IFileOperation* op, IUnknown* i) {
    MarkUnsupported(op, L"delete");
    return g_DeleteItems(op, i);
}
HRESULT STDMETHODCALLTYPE NewItem_Hook(IFileOperation* op, IShellItem* d, DWORD a, LPCWSTR n,
                                       LPCWSTR t, IFileOperationProgressSink* s) {
    MarkUnsupported(op, L"new item");
    return g_NewItem(op, d, a, n, t, s);
}

void QueueItem(IFileOperation* op, IShellItem* item, IShellItem* dest, LPCWSTR name,
               IFileOperationProgressSink* sink, bool move) {
    if (sink) {
        MarkUnsupported(op, L"per-item progress sink");
        return;
    }
    std::wstring folder = FsPath(dest);
    SrwGuard g(&g_lock);
    OpState& s = StateLocked(op);
    if (!s.unsupported && !AddItem(s, item, folder, name, move)) {
        s.unsupported = true;
        s.why = L"not a file system item";
    }
}

void QueueItems(IFileOperation* op, IUnknown* items, IShellItem* dest, bool move) {
    std::vector<IShellItem*> list;
    bool ok = items && CollectItems(items, list);
    std::wstring folder = FsPath(dest);
    {
        SrwGuard g(&g_lock);
        OpState& s = StateLocked(op);
        for (IShellItem* it : list) {
            if (!ok || s.unsupported) break;
            if (!AddItem(s, it, folder, nullptr, move)) ok = false;
        }
        if (!ok && !s.unsupported) {
            s.unsupported = true;
            s.why = L"not a file system item";
        }
    }
    for (IShellItem* it : list) it->Release();
}

HRESULT STDMETHODCALLTYPE CopyItem_Hook(IFileOperation* op, IShellItem* item, IShellItem* dest,
                                        LPCWSTR name, IFileOperationProgressSink* sink) {
    HRESULT hr = g_CopyItem(op, item, dest, name, sink);
    if (SUCCEEDED(hr) && !t_bypass) QueueItem(op, item, dest, name, sink, false);
    return hr;
}
HRESULT STDMETHODCALLTYPE CopyItems_Hook(IFileOperation* op, IUnknown* items, IShellItem* dest) {
    HRESULT hr = g_CopyItems(op, items, dest);
    if (SUCCEEDED(hr) && !t_bypass) QueueItems(op, items, dest, false);
    return hr;
}
HRESULT STDMETHODCALLTYPE MoveItem_Hook(IFileOperation* op, IShellItem* item, IShellItem* dest,
                                        LPCWSTR name, IFileOperationProgressSink* sink) {
    HRESULT hr = g_MoveItem(op, item, dest, name, sink);
    if (SUCCEEDED(hr) && !t_bypass) QueueItem(op, item, dest, name, sink, true);
    return hr;
}
HRESULT STDMETHODCALLTYPE MoveItems_Hook(IFileOperation* op, IUnknown* items, IShellItem* dest) {
    HRESULT hr = g_MoveItems(op, items, dest);
    if (SUCCEEDED(hr) && !t_bypass) QueueItems(op, items, dest, true);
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

// A saved web page: Windows keeps "page.htm" and its "page_files" folder together.
bool HasConnectedFolder(const std::wstring& file) {
    const size_t dot = file.find_last_of(L'.');
    if (dot == std::wstring::npos || _wcsnicmp(file.c_str() + dot, L".htm", 4)) return false;
    WIN32_FIND_DATAW fd;
    HANDLE f = FindFirstFileW(Verbatim(file.substr(0, dot) + L"?*").c_str(), &fd);
    if (f == INVALID_HANDLE_VALUE) return false;
    const size_t stem = FileNameOf(file.substr(0, dot)).size();
    bool found = false;
    do {
        // "_files" is translated ("-Dateien", "_dosyalar"); any such folder counts.
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && wcslen(fd.cFileName) > stem &&
            wcschr(L"_-.", fd.cFileName[stem]))
            found = true;
    } while (!found && FindNextFileW(f, &fd));
    FindClose(f);
    return found;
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
    auto list = [](const std::wstring& dir, auto&& each) {
        WIN32_FIND_DATAW fd;
        HANDLE f = FindFirstFileExW(Join(Verbatim(dir), L"*").c_str(), FindExInfoBasic, &fd,
                                    FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
        if (f == INVALID_HANDLE_VALUE) return;
        do {
            if (wcscmp(fd.cFileName, L".") && wcscmp(fd.cFileName, L"..")) each(fd);
        } while (FindNextFileW(f, &fd));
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
    auto volumeOf = [&](const std::wstring& path, const std::wstring& folder) {
        auto it = volumes.find(folder);
        if (it == volumes.end()) it = volumes.emplace(folder, ClassifyVolume(path)).first;
        return it->second;
    };
    for (TopItem& t : items) {
        if (t.name.empty() || t.name.find_first_of(L"\\/:") != std::wstring::npos)
            return L"unusual name";
        if (!GetFileAttributesExW(Verbatim(t.src).c_str(), GetFileExInfoStandard, &t.data))
            return L"source not readable";
        DWORD fa = GetFileAttributesW(Verbatim(t.destFolder).c_str());
        if (fa == INVALID_FILE_ATTRIBUTES || !(fa & FILE_ATTRIBUTE_DIRECTORY))
            return L"destination is not a folder";
        const std::wstring dst = t.Dst();
        if (SameOrInside(dst, t.src)) return L"into itself";
        const DWORD there = GetFileAttributesW(Verbatim(dst).c_str());
        t.existed = there != INVALID_FILE_ATTRIBUTES;
        if (t.existed) {
            // The new files of a copy are copied; Windows then asks about the
            // ones that are there already. Anything less plain is all Windows'.
            if (move) return L"name conflict in a move";
            if (flags & FOF_RENAMEONCOLLISION) return L"copy under a new name";
            if (SameOrInside(t.src, dst)) return L"into a parent folder";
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
        } else {
            uint64_t size = ((uint64_t)t.data.nFileSizeHigh << 32) | t.data.nFileSizeLow;
            if (size >= kLargeLimit && s.darterLarge && !t.existed) worthIt = true;
            if (!(flags & FOF_NO_CONNECTED_ELEMENTS) && HasConnectedFolder(t.src))
                return L"web page with its folder";
        }
        if (move) {
            if (t.data.dwFileAttributes & FILE_ATTRIBUTE_SYSTEM) return L"move of a system item";
            if (HasKnownFolder(t.src, known)) return L"move of a known folder";
            const auto pair = std::make_pair(ParentOf(t.src), t.destFolder);
            auto it = differ.find(pair);
            if (it == differ.end())
                it = differ.emplace(pair, OnDifferentVolumes(t.src, t.destFolder)).first;
            if (!it->second) return L"move on one drive";
        }
        for (VolumeClass c : {volumeOf(t.src, ParentOf(t.src)),
                              volumeOf(t.destFolder, t.destFolder)}) {
            if (c == VolumeClass::Other) return L"not a plain local volume";
            if (c == VolumeClass::Network && !s.network) return L"network share";
        }
    }
    // Two items with the same target name: Windows decides.
    std::vector<std::wstring> targets;
    targets.reserve(items.size());
    for (const TopItem& t : items) targets.push_back(t.Dst());
    auto order = [](const std::wstring& a, const std::wstring& b) {
        return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE);
    };
    std::sort(targets.begin(), targets.end(),
              [&](const std::wstring& a, const std::wstring& b) {
                  return order(a, b) == CSTR_LESS_THAN;
              });
    for (size_t i = 1; i < targets.size(); i++)
        if (order(targets[i - 1], targets[i]) == CSTR_EQUAL) return L"two items with one name";
    if (!worthIt && fresh < 2) return L"nothing to gain";
    if (fresh < items.size() && MostlyThere(items)) return L"most files are there already";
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
        n.points = steady_.Step((n.bytes >> 10) + n.files * 64, n.pointsAll, step, !counted);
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

// The threads of the copy windows, which close a little after their copies.
// Wh_ModUninit waits for them: they run this module's code.
SRWLOCK g_windowThreadsLock = SRWLOCK_INIT;
std::vector<HANDLE> g_windowThreads;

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
        HANDLE t = CreateThread(nullptr, 0, Thread, arg.get(), CREATE_SUSPENDED, nullptr);
        if (!t) return false;
        arg.release();  // the thread's now
        // Ahead of the workers, or it opens late and stutters on a busy machine.
        SetThreadPriority(t, THREAD_PRIORITY_ABOVE_NORMAL);
        ResumeThread(t);
        SrwGuard g(&g_windowThreadsLock);
        std::erase_if(g_windowThreads, [](HANDLE h) {
            if (WaitForSingleObject(h, 0) != WAIT_OBJECT_0) return false;
            CloseHandle(h);  // ended
            return true;
        });
        g_windowThreads.push_back(t);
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
                SUCCEEDED(SHCreateItemFromParsingName(item.c_str(), nullptr, IID_PPV_ARGS(&it)))) {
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
// Returns the items that could not even be handed over.
std::vector<std::wstring> HandToWindows(const std::vector<Fallback>& list, HWND owner,
                                        DWORD flags, bool move) {
    std::vector<std::wstring> lost;
    if (list.empty()) return lost;
    IFileOperation* op = nullptr;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&op)))) {
        for (const auto& f : list) lost.push_back(f.src);
        return lost;
    }
    t_bypass = true;
    if (owner) op->SetOwnerWindow(owner);
    op->SetOperationFlags(flags);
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
        HRESULT hr = op->PerformOperations();
        Wh_Log(L"Handed %d items to Windows: 0x%08X", queued, (unsigned)hr);
    }
    op->Release();
    t_bypass = false;
    return lost;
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
    const std::wstring root = Join(storage, L"undo-" + std::to_wstring(GetCurrentProcessId()) +
                                                L"-" + std::to_wstring(GetTickCount64()));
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
    std::vector<Swap> written = plan;
    if (move)
        for (size_t i : which) written.push_back({items[i].src, std::wstring()});
    HANDLE journal = WriteUndoJournal(journalPath, written);

    IFileOperation* op = nullptr;
    bool allBack = true;
    if (journal != INVALID_HANDLE_VALUE &&
        SUCCEEDED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&op)))) {
        std::vector<Swap> swapped;
        std::vector<std::wstring> sources;  // stand-ins where moved items were
        t_bypass = true;
        if (owner) op->SetOwnerWindow(owner);
        op->SetOperationFlags(undo | FOF_SILENT | FOF_NOERRORUI | FOF_NOCONFIRMMKDIR);
        const ULONGLONG deadline = GetTickCount64() + 3000;
        auto back = [&](const Swap& w) {
            if (RenameWait(w.aside, w.real, GetTickCount64() + 10000)) return;
            Wh_Log(L"Could not rename %s back: %u", w.aside.c_str(), GetLastError());
            notes.push_back(L"Could not rename back: " + w.aside);
            allBack = false;  // the journal stays, for the next load
        };
        for (size_t k = 0; k < plan.size(); k++) {
            const TopItem& t = items[which[k]];
            const Swap& w = plan[k];
            const std::wstring sub = Join(root, std::to_wstring(which[k]));
            const std::wstring holder = move ? t.src : Join(sub, t.name);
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
            IShellItem* item = made ? ItemFor(holder) : nullptr;
            IShellItem* dest = made ? ItemFor(t.destFolder) : nullptr;
            if (item && dest && RenameWait(w.real, w.aside, deadline)) {
                if (SUCCEEDED(move ? op->MoveItem(item, dest, t.name.c_str(), nullptr)
                                   : op->CopyItem(item, dest, nullptr, nullptr)))
                    swapped.push_back(w);
                else
                    back(w);
            } else {
                Wh_Log(L"No undo entry for %s: %u", w.real.c_str(), GetLastError());
            }
            if (item) item->Release();
            if (dest) dest->Release();
            if (made && move) sources.push_back(holder);
        }
        if (!swapped.empty()) {
            HRESULT hr = op->PerformOperations();
            if (FAILED(hr)) Wh_Log(L"Undo entry: 0x%08X", (unsigned)hr);
        }
        for (const Swap& w : swapped) {
            RemoveStandIn(w.real);
            back(w);
            for (size_t k = 0; move && k < plan.size(); k++)
                if (plan[k].real == w.real && items[which[k]].IsDir())
                    g_moved.Add(items[which[k]].src, w.real);
        }
        for (const std::wstring& src : sources) RemoveStandIn(src);
        op->Release();
        t_bypass = false;
    }

    for (size_t i = 0; i < items.size(); i++) {
        const std::wstring sub = Join(root, std::to_wstring(i));
        RemoveStandIn(Join(sub, items[i].name));
        RemoveDirectoryW(Verbatim(sub).c_str());
    }
    if (journal != INVALID_HANDLE_VALUE) CloseHandle(journal);
    if (allBack) {
        DeleteFileW(Verbatim(journalPath).c_str());
        RemoveDirectoryW(Verbatim(root).c_str());
    }
}

// The moves back that Undo may be about to make: `from` is where this mod moved a
// folder, `to` is where it was, free now. Renames come here too, so a drive that
// cannot be reached is asked once and not for every folder, and `from` is left
// for FinishUndo to look at.
std::vector<MovedFolders::Pair> PossibleUndo() {
    std::vector<MovedFolders::Pair> out;
    std::vector<std::wstring> away;  // places that cannot be reached
    for (const auto& [a, b] : g_moved.All()) {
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
            CompareFileTime(&t.data.ftLastWriteTime, &made.ftLastWriteTime) != 0 ||
            Children(from).empty())
            continue;
        // Works on an empty folder only. The move makes it again.
        SetFileAttributesW(Verbatim(to).c_str(), FILE_ATTRIBUTE_NORMAL);
        if (!RemoveDirectoryW(Verbatim(to).c_str())) {
            SetFileAttributesW(Verbatim(to).c_str(), made.dwFileAttributes);
            continue;
        }
        items.push_back(std::move(t));
    }
    if (items.empty()) return;
    Settings s;
    {
        SrwGuard g(&g_lock);
        s = g_settings;
    }
    Wh_Log(L"Undo: moves the contents of %d folder(s)", (int)items.size());
    std::unique_ptr<Ui> ui;
    if (!(flags & FOF_SILENT)) ui = OpenCopyWindow(owner, items, true);
    std::unique_ptr<Shared> sh;
    Result r = Run(items, s, ui.get(), &sh, true);
    ui.reset();
    std::vector<std::wstring> lost;
    if (!r.cancelled && !r.fatalError) {
        const uint64_t gone = RemoveSources(sh.get(), &r.fallback);
        lost = HandToWindows(r.fallback, owner, flags & ~(FOF_ALLOWUNDO | FOFX_ADDUNDORECORD), true);
        FinishDirs(sh.get());
        RemoveSourceFolders(sh.get());
        Wh_Log(L"Undo: %llu files moved, %d to Windows", gone, (int)r.fallback.size());
        r.notes = sh->notes;
    } else {
        FinishDirs(sh.get());
        Wh_Log(L"Undo stopped: cancelled=%d, error %u", (int)r.cancelled, r.fatalError);
    }
    for (const TopItem& t : items) {
        const DWORD paths = SHCNF_PATHW | SHCNF_FLUSHNOWAIT;
        if (Exists(t.Dst())) SHChangeNotify(SHCNE_MKDIR, paths, t.Dst().c_str(), nullptr);
        if (!Exists(t.src)) SHChangeNotify(SHCNE_RMDIR, paths, t.src.c_str(), nullptr);
    }
    if (!(flags & FOF_NOERRORUI)) ShowProblems(owner, r, lost, true);
}

// --- Queue ---------------------------------------------------------------------
//
// Every copy and move the mod runs has a place here, in the order they came, with
// the disks it uses. Only with the "Queue" setting does it wait, until nobody
// before it and nobody running uses one of its disks.

// The physical disks of the items, or drive letters and servers where Windows does
// not tell.
std::set<std::wstring> DisksOf(const std::vector<TopItem>& items) {
    std::set<std::wstring> places, disks;
    auto add = [&](const std::wstring& path) {
        if (wchar_t letter = DriveLetter(path)) {
            places.insert(std::wstring(1, letter));
            return;
        }
        std::wstring p = StartsWith(path, L"\\\\?\\UNC\\") ? path.substr(8)
                         : StartsWith(path, L"\\\\")       ? path.substr(2)
                                                       : path;
        p = p.substr(0, p.find(L'\\'));
        CharLowerBuffW(p.data(), (DWORD)p.size());
        places.insert(L"\\\\" + p);
    };
    for (const TopItem& t : items) add(t.src), add(t.destFolder);
    for (const std::wstring& p : places) {
        DWORD type, number;
        if (p.size() == 1 && DiskNumber(p[0], &type, &number))
            disks.insert(std::to_wstring(type) + L":" + std::to_wstring(number));
        else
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
        DWORD count;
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
    // 0 when there is no place: then nobody waits for it, nor it for others.
    uint64_t Add(const std::set<std::wstring>& disks) {
        uint64_t id = 0;
        Use(2000, [&](Data& d) {
            for (Place& p : d.places) {
                if (p.id && !Gone(p)) continue;
                p = {};
                p.started = started_;
                p.pid = GetCurrentProcessId();
                for (const std::wstring& disk : disks)
                    if (p.count < kMaxDisks) p.disks[p.count++] = Hash(disk);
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
        for (DWORD i = 0; i < a.count && i < kMaxDisks; i++)
            for (DWORD k = 0; k < b.count && k < kMaxDisks; k++)
                if (a.disks[i] == b.disks[k]) return true;
        return false;
    }
    static bool Gone(const Place& p) {
        if (p.pid == GetCurrentProcessId()) return false;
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
    explicit Turn(const std::set<std::wstring>& disks) : id_(g_places.Add(disks)) { t_places++; }
    ~Turn() {
        End();
        t_places--;
    }
    Turn(const Turn&) = delete;
    Turn& operator=(const Turn&) = delete;
    bool Start(bool anyway) { return g_places.Start(id_, anyway); }
    void End() { g_places.Remove(std::exchange(id_, 0)); }

   private:
    uint64_t id_;
};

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
    while (!turn.Start(!wanted())) {
        // No window for a wait that is over in a moment.
        if (!window && GetTickCount64() - from >= 300)
            window = std::make_unique<WaitWindow>(owner, items, move);
        if (window && window->Cancelled()) return Waited::Cancelled;
        MsgWaitForMultipleObjects(0, nullptr, FALSE, 50, QS_ALLINPUT);
        PumpMessages();
    }
    Wh_Log(L"Waited %llu ms", GetTickCount64() - from);
    return Waited::Yes;
}

HRESULT STDMETHODCALLTYPE Perform_Hook(IFileOperation* op) {
    InHook inHook;  // the first local, so destroyed last
    OpState state;
    bool have = false;
    {
        SrwGuard g(&g_lock);
        auto it = g_ops.find(op);
        if (it != g_ops.end()) {
            state = std::move(it->second);
            it->second.sinks.clear();  // moved
            g_ops.erase(it);
            g_opCount--;
            have = true;
        }
    }
    struct SinkGuard {
        OpState* s;
        ~SinkGuard() { ReleaseSinks(*s); }
    } sinkGuard{&state};

    if (t_bypass || g_unloading) return g_Perform(op);
    if (!have || (state.items.empty() && !state.unsupported)) {
        // Something queued in another way than through the interface: Undo and
        // Redo are. Windows does it, as before.
        const std::vector<MovedFolders::Pair> possible = PossibleUndo();
        Wh_Log(L"Left to Windows: no queued copy seen");
        HRESULT hr = g_Perform(op);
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
        return g_Perform(op);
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
                return g_Perform(op);
            }
        }
    }

    Wh_Log(L"Darter %s %d item(s) to %s", move ? L"moves" : L"copies", (int)state.items.size(),
           state.items.front().destFolder.c_str());

    // Tell Explorer's listeners what happens, as the real operation would.
    std::vector<IShellItem*> srcItems(state.items.size(), nullptr);
    IShellItem* destItem = ItemFor(state.items.front().destFolder);
    for (auto& p : state.sinks) p.second->StartOperations();
    std::vector<TopItem> run;
    std::vector<bool> ran(state.items.size(), false);
    for (size_t i = 0; i < state.items.size(); i++) {
        const wchar_t* name = state.items[i].name.c_str();
        srcItems[i] = ItemFor(state.items[i].src);
        bool go = !r.cancelled;
        for (auto& p : state.sinks)
            if (go && srcItems[i] && destItem &&
                FAILED(move ? p.second->PreMoveItem(TSF_NORMAL, srcItems[i], destItem, name)
                            : p.second->PreCopyItem(TSF_NORMAL, srcItems[i], destItem, name)))
                go = false;
        if (go) {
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
    if (sh && move && !r.cancelled && !r.fatalError) {
        const ULONGLONG from = GetTickCount64();
        const uint64_t gone = RemoveSources(sh.get(), &r.fallback);
        Wh_Log(L"Removed %llu of %llu source files in %u ms", gone,
               (unsigned long long)sh->arrived.size(), (unsigned)(GetTickCount64() - from));
        r.notes = sh->notes;
    }

    // The next one need not wait for an answer to what Windows asks from here on.
    turn.End();

    // What Windows gets: names that are taken, which it asks about, and what
    // Darter could not copy.
    std::vector<Fallback> taken, failed;
    for (Fallback& f : r.fallback)
        (Exists(Join(f.destFolder, f.name)) ? taken : failed).push_back(std::move(f));
    // A move that did not get to its end removes nothing from the source.
    if (r.cancelled || (move && r.fatalError)) {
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
    // Windows' question about names, though. A move keeps it until its sources
    // are removed, which can take a while.
    if ((!record && !move) || !taken.empty()) ui.reset();
    std::vector<std::wstring> lost;
    if (!failed.empty()) {
        Wh_Log(L"%d item(s) go to Windows", (int)failed.size());
        // Without its own undo entry: the one below covers these items too.
        DWORD flags = state.flags;
        if (record) flags &= ~(FOF_ALLOWUNDO | FOFX_ADDUNDORECORD);
        lost = HandToWindows(failed, state.owner, flags, move);
    }
    if (!taken.empty()) {
        // These get Windows' own undo entry: a replaced file is not a new one.
        Wh_Log(L"%d name(s) are taken, Windows asks", (int)taken.size());
        for (std::wstring& p : HandToWindows(taken, state.owner, state.flags, move))
            lost.push_back(std::move(p));
    }
    FinishDirs(sh.get());
    if (move && !r.cancelled && !r.fatalError) RemoveSourceFolders(sh.get());
    if (!record) ui.reset();

    // Also after Cancel: what was copied so far can be undone, as with Windows.
    if (record) {
        std::vector<TopItem> done;
        for (const TopItem& t : added)
            if (Exists(t.Dst()) && !(move && Exists(t.src))) done.push_back(t);
        RecordUndo(done, move, state.owner, state.flags, r.notes);
        ui.reset();
    } else if (s.undo && !added.empty()) {
        Wh_Log(L"No undo entry: more than %d items", (int)kUndoMaxItems);
    }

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
        IShellItem* made = there ? ItemFor(t.Dst()) : nullptr;
        HRESULT hr = there ? S_OK : (r.cancelled ? HRESULT_FROM_WIN32(ERROR_CANCELLED) : E_FAIL);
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
                     : r.fatalError ? HRESULT_FROM_WIN32(r.fatalError)
                                    : S_OK;
    for (auto& p : state.sinks) p.second->FinishOperations(result);
    if (destItem) destItem->Release();

    double secs = r.ms / 1000.0;
    Wh_Log(L"Done in %u ms: %llu files, %llu MB (%.0f MB/s), %d workers, large %llu darter / "
           L"%llu system, %llu retried, %d to Windows, cancelled=%d",
           r.ms, r.files, r.bytes >> 20, secs > 0 ? (r.bytes / 1048576.0) / secs : 0.0,
           r.workers, r.largeDarter, r.largeSystem, r.retried, (int)r.fallback.size(),
           (int)r.cancelled);
    if (!(state.flags & FOF_NOERRORUI)) ShowProblems(state.owner, r, lost, move);
    return result;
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
    PCWSTR engine = Wh_GetStringSetting(L"largeEngine");
    s.darterLarge = wcscmp(engine, L"windows") != 0;
    Wh_FreeStringSetting(engine);
    s.network = Wh_GetIntSetting(L"networkDrives") != 0;
    s.undo = Wh_GetIntSetting(L"undo") != 0;
    s.moves = Wh_GetIntSetting(L"moves") != 0;
    s.queue = Wh_GetIntSetting(L"queue") != 0;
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
    g_moved.Open();  // last: nothing closes these when loading fails
    g_places.Open();
    // Only IFileOperation is hooked; copies made any other way stay with Windows.
    Wh_Log(L"Darter Fast Copy ready");
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModBeforeUninit() {
    g_unloading = true;  // new operations go to Windows
}

void Wh_ModUninit() {
    // A running file operation finishes first: it returns into this module.
    while (g_inHook > 0) Sleep(100);
    // Every copy has ended, so each copy window has been told to close.
    WaitForWindowThreads();
    g_moved.Close();
    g_places.Close();
    SrwGuard g(&g_lock);
    for (auto& p : g_ops) ReleaseSinks(p.second);
    g_ops.clear();
    g_opCount = 0;
}

#endif  // DARTER_HARNESS
