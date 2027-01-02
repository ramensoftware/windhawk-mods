// ==WindhawkMod==
// @id              app-groups
// @name            AppGroups
// @description     Groups windows snapped side by side into one taskbar button, with previews, Alt+Tab and saved groups
// @description:pt-BR Agrupa as janelas encaixadas lado a lado em um só botão da barra de tarefas, com prévia, Alt+Tab e grupos salvos
// @version         1.1.3
// @author          Luis Carvalho
// @github          https://github.com/luisdocla
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -luser32 -lole32 -loleaut32 -lruntimeobject -lshell32 -luuid -lgdi32 -ldwmapi -ladvapi32 -lversion -lpropsys -lmsimg32
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# AppGroups

**Your Snap Groups become a single taskbar button.**

Snap two or more windows side by side and AppGroups treats them as one thing:
one button with the apps' icons, one name, one preview, and one click to
minimize or bring everything back.

## Demonstrations

**Apps sharing one group button**

![Two snapped apps sharing a taskbar button](https://raw.githubusercontent.com/luisdocla/windhawk/main/mods/app-groups/assets/apps-em-grupo.gif)

**Reopening a saved setup**

![Opening a saved setup from the AppGroups tray menu](https://raw.githubusercontent.com/luisdocla/windhawk/main/mods/app-groups/assets/restaurar-grupo-salvo.gif)

## What it does

- **One button per group.** The separate app buttons are replaced by a single
  button with the icons stacked.
- **One click for the whole group.** Minimizes or restores every window
  together. Minimizing one of them minimizes the rest right away.
- **Close one, close all (off by default).** Turn it on in the mod settings
  to close the rest of the group when one app closes. A crash, restart, or
  an app hiding its window (for example, to the tray) can also count as a close.
- **Automatic name.** "Notion & Todoist" or "App1, App2 & App3", in the order
  the windows appear on screen.
- **Composite preview.** The thumbnail shows the group with its real layout,
  without the yellow capture border.
- **Clean Alt+Tab.** The group appears as a single entry (can be turned off).
- **Saved groups.** Save a group and reopen its apps, already snapped, with
  one click. Nothing opens on its own when the PC starts.

## How to use

1. Snap the windows the way you already do (dragging, **Win + arrow keys** or
   **Win + Z**).
2. The group button appears on the taskbar by itself.
3. To save a group, click the AppGroups icon near the clock (it may be under
   the **^** arrow) and pick an open group. The check mark means it is saved.
4. To reopen it, pick the group from the saved list.

Closing the group button (the **X** on its preview, or **Close window** on
its taskbar menu) closes every app in the group, the same way closing a
normal app button closes that app. Closing one app (its own X or Alt+F4)
closes the rest only if **Close one, close all** is enabled. Each app still
shows its own save dialog if it has unsaved work.

## Good to know

- Made for **Windows 11**. Runtime behavior on ARM64 has not been verified.
  It uses internal Windows interfaces, so a system update may require a mod
  update.
- To reopen groups already snapped, turn on **Settings > System >
  Multitasking > When I snap a window, show what I can snap next to it**.
- Automatic re-snapping covers **halves and quarters** of the screen, and two
  full-height columns in any proportion. In thirds, 2/3 or a portrait screen,
  the windows are positioned and you group them with **Win + Z**.
- While a group is reopening, the mod moves the mouse and uses the keyboard
  for a few seconds. Don't touch either until it finishes.
- Each saved group holds up to 6 windows, and you can save up to 32 groups.
- Minimized windows show the last captured image. Protected video and games
  may show only the icon.

## How this differs from "Snap Groups: Alt+Tab and taskbar"

[hide-snapped](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/hide-snapped.wh.cpp)
by coldfeudal also gives each native Snap Group one taskbar button and one
Alt+Tab entry, and AppGroups builds on that idea (credited below). The
difference is what happens after the group is gone: AppGroups is made for
coming back to a task later. It saves groups, relaunches their apps and
re-snaps them into a real Snap Group at the saved sizes, names each group
after its apps ("Notion & Todoist") instead of using the native group title,
and shows a composite preview of the group's layout instead of the native
group visual.

**Don't enable both mods at the same time.** Each group would get two group
buttons, and both mods would try to hide the same member buttons.

## Privacy

Nothing leaves your computer. The mod does not access the network. Saved
groups and the temporary group icons live in the mod's storage directory,
managed by Windhawk and removed together with the mod.

---

## Português

**Seus Grupos Snap viram um botão só na barra de tarefas.**

Você encaixa duas ou mais janelas lado a lado e o AppGroups passa a tratá-las
como uma coisa só: um botão com os ícones dos apps, um nome, uma prévia e um
clique para minimizar ou trazer tudo de volta.

## O que ele faz

- **Um botão por grupo.** Os botões separados dos apps dão lugar a um único
  botão com os ícones sobrepostos.
- **Um clique no grupo todo.** Minimiza ou restaura todas as janelas juntas.
  Minimizar uma delas minimiza as demais na hora.
- **Fechou um, fechou todos (desligado por padrão).** Ative nas configurações
  do mod para fechar o resto do grupo quando um app for fechado. Se um app
  travar, reiniciar ou ocultar a janela (por exemplo, na bandeja), isso também
  pode contar como fechamento.
- **Nome automático.** "Notion & Todoist" ou "App1, App2 & App3", na ordem em
  que as janelas aparecem na tela.
- **Prévia composta.** A miniatura mostra o grupo com o layout real, sem borda
  amarela de captura.
- **Alt+Tab limpo.** O grupo aparece como um item só (pode ser desligado).
- **Grupos salvos.** Salve um grupo e reabra os apps já encaixados com um
  clique. Nada abre sozinho quando o PC liga.

## Como usar

1. Encaixe as janelas como você já faz (arrastando, **Win + setas** ou
   **Win + Z**).
2. O botão do grupo aparece sozinho na barra de tarefas.
3. Para salvar, clique no ícone do AppGroups perto do relógio (pode estar na
   seta **^**) e escolha um grupo aberto. A marca indica que ele está salvo.
4. Para reabrir, escolha o grupo na lista de salvos.

Fechar o botão do grupo (o **X** da prévia, ou **Fechar janela** no menu da
barra de tarefas) fecha todos os apps do grupo, do mesmo jeito que fechar o
botão de um app fecha aquele app. Fechar um app (pelo X dele ou Alt+F4)
só fecha os demais se **Fechou um, fechou todos** estiver ativado. Cada app
ainda mostra seu próprio diálogo de salvar se tiver trabalho não salvo.

## Bom saber

- Feito para o **Windows 11**. O comportamento em execução no ARM64 ainda
  não foi verificado. Ele usa interfaces internas do Windows, então uma
  atualização do sistema pode exigir uma atualização do mod.
- Para reabrir grupos já encaixados, ligue **Configurações > Sistema >
  Multitarefa > Quando encaixar uma janela, mostrar o que posso encaixar ao
  lado**.
- O reencaixe automático cobre **metades e quartos** da tela, e duas colunas
  de altura cheia em qualquer proporção. Em terços, 2/3 ou tela em pé, as
  janelas são posicionadas e você agrupa com **Win + Z**.
- Durante a reabertura o mod move o mouse e usa o teclado por alguns
  segundos. Não mexa até terminar.
- Cada grupo salvo guarda até 6 janelas, e você pode salvar até 32 grupos.
- Janelas minimizadas mostram a última imagem capturada. Vídeo protegido e
  jogos podem mostrar apenas o ícone.

## Diferença para o "Snap Groups: Alt+Tab and taskbar"

O [hide-snapped](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/hide-snapped.wh.cpp),
de coldfeudal, também dá a cada Grupo Snap um botão na barra de tarefas e um
item no Alt+Tab, e o AppGroups parte dessa ideia (crédito abaixo). A
diferença é o que acontece depois que o grupo some: o AppGroups foi feito
para voltar a uma tarefa depois. Ele salva grupos, reabre os apps e os
reencaixa como um Grupo Snap de verdade, nos tamanhos salvos, nomeia cada
grupo pelos apps ("Notion & Todoist") em vez de usar o título nativo do
grupo, e mostra uma prévia composta do layout em vez do visual nativo.

**Não ative os dois mods ao mesmo tempo.** Cada grupo ganharia dois botões, e
os dois mods tentariam ocultar os mesmos botões dos apps.

## Privacidade

Nada sai do seu computador. O mod não acessa a internet. Os grupos salvos e
os ícones temporários dos grupos ficam na pasta de armazenamento do mod,
gerenciada pelo Windhawk e removida junto com o mod.

## Credits / Créditos

Created by **Luis Carvalho**. Contains portions adapted from
[hide-snapped](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/hide-snapped.wh.cpp)
by coldfeudal (MIT), and the taskbar discovery is based on the
Mac Island & Dock mod by caliberda (GPL-3.0).

Criado por **Luis Carvalho**. Contém trechos adaptados do
[hide-snapped](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/hide-snapped.wh.cpp),
de coldfeudal (MIT), e a localização da barra de tarefas se baseia no mod
Mac Island & Dock, de caliberda (GPL-3.0).
*/
// ==/WindhawkModReadme==

/*
AppGroups - Copyright (C) 2026 Luis Carvalho. Licensed under GPL-3.0.

Portions adapted from coldfeudal, hide-snapped (MIT).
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

// ==WindhawkModSettings==
/*
- altTabEnabled: true
  $name: Show each group as a single Alt+Tab entry
  $name:pt-BR: Mostrar cada grupo como um único item no Alt+Tab
  $description: Replaces the separate windows of the group with one entry.
  $description:pt-BR: Substitui as janelas separadas do grupo por um item só.
- hideWithOtherWindows: false
  $name: Hide the app button even if it has another window outside the group
  $name:pt-BR: Ocultar o botão do app mesmo que ele tenha outra janela fora do grupo
  $description: The outside window remains reachable with Alt+Tab.
  $description:pt-BR: A janela de fora continua acessível pelo Alt+Tab.
- closeGroupWithMember: false
  $name: Close one, close all
  $name:pt-BR: Fechou um, fechou todos
  $description: Closes the rest of the group when one app closes. A crash, restart, or an app hiding its window can also trigger this.
  $description:pt-BR: Fecha os demais apps do grupo quando um é fechado. Se um app travar, reiniciar ou ocultar a janela, isso também pode fechar o grupo.
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windhawk_utils.h>
#include <windows.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <knownfolders.h>
#include <propkey.h>
#include <propsys.h>
#include <shlguid.h>
#include <dwmapi.h>
#include <UIAutomation.h>
#include <roapi.h>
#undef GetCurrentTime
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.Foundation.h>
#include <appmodel.h>
#include <winstring.h>
#include <wrl/client.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <vector>
using Microsoft::WRL::ComPtr;

namespace {
constexpr wchar_t kClass[] = L"Windhawk.AppGroups.PublicProxy.101";
constexpr wchar_t kTrayClass[] = L"Windhawk.AppGroups.Tray.101";
constexpr UINT kInvoke = WM_APP + 61;
constexpr GUID kModelStatics = {
    0xb9215acb,
    0x5441,
    0x5728,
    {0x93, 0x03, 0xed, 0xa3, 0xf4, 0x96, 0x83, 0xe6}};
constexpr GUID kModel = {0x908699e6,
                         0x4f5e,
                         0x5734,
                         {0x84, 0x8b, 0x26, 0x97, 0x4b, 0x1c, 0x7d, 0x1d}};
constexpr GUID kGroup = {0xd1faa115,
                         0x2bea,
                         0x5bd6,
                         {0xa8, 0xee, 0x15, 0x8c, 0xee, 0x48, 0xdd, 0x8b}};

std::atomic<bool> g_altTab{true}, g_hideAll{false};
std::atomic<bool> g_closeGroupWithMember{false};
std::atomic<bool> g_wake{false};
constexpr DWORD kInterval = 750, kIdleInterval = 1500;
// A reopened group is arranged once the same windows have been found for this
// long (a splash screen replaced by the main window resets it). It was 900 ms
// checked every 300 ms; checked every 100 ms it is reached sooner.
constexpr ULONGLONG kStableMs = 700;
constexpr int kOverlap = 6;
HANDLE g_stop = nullptr, g_worker = nullptr;
std::wstring g_dataDir;

// Tray menu, notifications and default names follow the Windows display language.
const wchar_t* Tr(const wchar_t* pt, const wchar_t* en) {
    static const bool portuguese =
        PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
    return portuguese ? pt : en;
}
bool LightTaskbar() {
    DWORD value = 0, n = sizeof(value);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &n);
    return value != 0;
}
void SetupPaths() {
    // Mod data belongs in the mod's storage directory, which Windhawk
    // removes together with the mod.
    wchar_t path[MAX_PATH]{};
    size_t len = Wh_GetModStoragePath(path, ARRAYSIZE(path));
    if (len && len < ARRAYSIZE(path) &&
        (CreateDirectoryW(path, nullptr) ||
         GetLastError() == ERROR_ALREADY_EXISTS))
        g_dataDir = path;
}
// Versions before the official collection kept saved groups in
// %LOCALAPPDATA%\AppGroups. Move them into mod storage once, then remove the
// temporary icons and the folder, so nothing is left behind either way.
void MigrateLegacyData() {
    if (g_dataDir.empty())
        return;
    wchar_t local[2048]{};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", local, ARRAYSIZE(local));
    if (!n || n >= ARRAYSIZE(local))
        return;
    const std::wstring legacy = std::wstring(local) + L"\\AppGroups";
    const std::wstring legacyStore = legacy + L"\\grupos.dat";
    const std::wstring store = g_dataDir + L"\\grupos.dat";
    if (GetFileAttributesW(store.c_str()) == INVALID_FILE_ATTRIBUTES &&
        GetFileAttributesW(legacyStore.c_str()) != INVALID_FILE_ATTRIBUTES) {
        if (!MoveFileExW(legacyStore.c_str(), store.c_str(), 0))
            return;  // leave legacy untouched
        Wh_Log(L"phase=storage migrated-saved-groups");
    }
    if (GetFileAttributesW(legacyStore.c_str()) != INVALID_FILE_ATTRIBUTES)
        return;
    WIN32_FIND_DATAW data{};
    HANDLE find = FindFirstFileW((legacy + L"\\{*}.ico").c_str(), &data);
    if (find != INVALID_HANDLE_VALUE) {
        do
            DeleteFileW((legacy + L"\\" + data.cFileName).c_str());
        while (FindNextFileW(find, &data));
        FindClose(find);
    }
    DeleteFileW((legacyStore + L".tmp").c_str());
    RemoveDirectoryW(
        legacy.c_str());  // only succeeds when nothing else is there
}
// Group icons are temporary files; remove the ones a crashed session left behind.
void RemoveStaleIcons() {
    if (g_dataDir.empty())
        return;
    WIN32_FIND_DATAW data{};
    HANDLE find = FindFirstFileW((g_dataDir + L"\\{*}.ico").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return;
    do
        DeleteFileW((g_dataDir + L"\\" + data.cFileName).c_str());
    while (FindNextFileW(find, &data));
    FindClose(find);
}

struct Identity {
    HWND hwnd{};
    DWORD pid{}, tid{};
    bool operator<(const Identity& b) const {
        if (hwnd != b.hwnd)
            return uintptr_t(hwnd) < uintptr_t(b.hwnd);
        if (pid != b.pid)
            return pid < b.pid;
        return tid < b.tid;
    }
    bool operator==(const Identity&) const = default;
};
Identity Id(HWND h) {
    Identity i{h};
    i.tid = GetWindowThreadProcessId(h, &i.pid);
    return i;
}
bool Alive(const Identity& i) {
    return i.tid && IsWindow(i.hwnd) && Id(i.hwnd) == i;
}
using Key = std::vector<Identity>;
// Member sets of the groups that currently have a taskbar proxy. The worker
// publishes them; the Alt+Tab hooks (another thread) only read them.
std::mutex g_groupsMutex;
std::vector<Key> g_proxyGroups;
ULONGLONG g_publishedAt = 0;
void Publish(std::vector<Key> groups) {
    std::lock_guard lock(g_groupsMutex);
    g_proxyGroups = std::move(groups);
    g_publishedAt = GetTickCount64();
}
// Last native group command issued by this mod, on any group. Windows often
// auto-activates another group's proxy right after a minimize/restore; that
// activation is not a user click and must not toggle that other group.
std::atomic<ULONGLONG> g_lastNativeAction{0};
std::atomic<ULONGLONG> g_lastExternalMinimize{0};
std::atomic<bool> g_macDock{
    false};  // Mac Island & Dock shelf seen in the taskbar
// Used only while Alt+Tab is being built. With the option on, the proxy itself
// is the Alt+Tab entry (same title, icon and composite preview as the taskbar
// button) and the member windows are hidden. With it off, the proxy is hidden
// and Windows shows the members / its native group entry as usual.
bool FilterWindow(HWND h) {
    wchar_t cls[64]{};
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, kClass))
        return !g_altTab.load(std::memory_order_relaxed);
    if (!g_altTab.load(std::memory_order_relaxed))
        return false;
    auto i = Id(h);
    if (!i.tid)
        return false;
    std::lock_guard lock(g_groupsMutex);
    if (GetTickCount64() - g_publishedAt >= 6500)
        return false;
    for (const auto& key : g_proxyGroups)
        if (std::binary_search(key.begin(), key.end(), i))
            return true;
    return false;
}

// The only private interface retained is native Snap membership.
// QueryInterface precedes each ABI use.
template <class F>
F Abi(IUnknown* p, size_t slot) {
    return reinterpret_cast<F>((*reinterpret_cast<void***>(p))[slot]);
}
// Worker thread only, released by ClearModelCache() on a normal stop.
// no_destroy: if Explorer exits first, the destructor must not release
// the object from the shutdown thread.
[[clang::no_destroy]] ComPtr<IUnknown> g_modelCache;
// Same for UI Automation: owned by the worker, Reset() before RoUninitialize.
[[clang::no_destroy]] ComPtr<IUIAutomation> g_uia;
HRESULT GetModelUncached(ComPtr<IUnknown>& model) {
    constexpr wchar_t name[] =
        L"Windows.Internal.Shell.TaskGroups.TaskGroupDataModel";
    HSTRING s = nullptr;
    HRESULT hr = WindowsCreateString(name, ARRAYSIZE(name) - 1, &s);
    if (FAILED(hr))
        return hr;
    ComPtr<IUnknown> factory, current;
    hr = RoGetActivationFactory(
        s, kModelStatics, reinterpret_cast<void**>(factory.GetAddressOf()));
    WindowsDeleteString(s);
    if (FAILED(hr) || !factory)
        return FAILED(hr) ? hr : E_NOINTERFACE;
    using Fn = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, IUnknown**);
    hr = Abi<Fn>(factory.Get(), 6)(factory.Get(), current.GetAddressOf());
    if (FAILED(hr) || !current)
        return FAILED(hr) ? hr : E_NOINTERFACE;
    return current->QueryInterface(
        kModel, reinterpret_cast<void**>(model.GetAddressOf()));
}
HRESULT GetModel(ComPtr<IUnknown>& model) {
    if (g_modelCache) {
        model = g_modelCache;
        return S_OK;
    }
    HRESULT hr = GetModelUncached(model);
    if (SUCCEEDED(hr) && model)
        g_modelCache = model;
    return hr;
}
void ClearModelCache() {
    g_modelCache.Reset();
}
// Windows of a native task group (empty unless it has 2 to 64 of them).
HRESULT GroupWindows(IUnknown* group, Key& out) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, uint32_t*, uint32_t**);
    uint32_t n = 0, *raw = nullptr;
    out.clear();
    HRESULT hr = Abi<Fn>(group, 7)(group, &n, &raw);
    if (SUCCEEDED(hr) && raw && n >= 2 && n <= 64)
        for (uint32_t j = 0; j < n; j++)
            out.push_back(Id(reinterpret_cast<HWND>(
                static_cast<intptr_t>(static_cast<int32_t>(raw[j])))));
    CoTaskMemFree(raw);
    return hr;
}
bool NativeGroupsEnabled() {
    DWORD value = 1, n = sizeof(value);
    LSTATUS result = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
        L"EnableTaskGroups", RRF_RT_REG_DWORD, nullptr, &value, &n);
    return result == ERROR_FILE_NOT_FOUND ||
           (result == ERROR_SUCCESS && value != 0);
}
bool SnapAssistEnabled() {
    DWORD value = 1, n = sizeof(value);
    LSTATUS result = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
        L"SnapAssist", RRF_RT_REG_DWORD, nullptr, &value, &n);
    return result == ERROR_FILE_NOT_FOUND ||
           (result == ERROR_SUCCESS && value != 0);
}
struct Snapshot {
    Key key;
    Key members;
    HMONITOR monitor{};
};
struct Scan {
    std::vector<Snapshot> groups;
    HRESULT hr = S_OK;
};
Scan ScanGroups(IVirtualDesktopManager* desktops) {
    Scan out;
    if (!NativeGroupsEnabled())
        return out;
    ComPtr<IUnknown> model;
    out.hr = GetModel(model);
    if (FAILED(out.hr))
        return out;
    using GroupsFn =
        HRESULT(STDMETHODCALLTYPE*)(IUnknown*, uint32_t*, IUnknown***);
    uint32_t count = 0;
    IUnknown** entries = nullptr;
    out.hr = Abi<GroupsFn>(model.Get(), 6)(model.Get(), &count, &entries);
    if (count && !entries) {
        out.hr = E_UNEXPECTED;
        return out;
    }
    if (count > 4096) {
        out.hr = E_UNEXPECTED;
    }  // never dereference an unbounded array
    uint32_t bounded = std::min(count, 4096u);
    std::set<Identity> assigned;
    for (uint32_t k = 0; k < bounded; k++) {
        ComPtr<IUnknown> item, group;
        item.Attach(entries[k]);
        if (FAILED(out.hr) || !item)
            continue;
        if (FAILED(item->QueryInterface(
                kGroup, reinterpret_cast<void**>(group.GetAddressOf()))) ||
            !group)
            continue;
        Snapshot snap;
        HRESULT hr = GroupWindows(group.Get(), snap.members);
        if (FAILED(hr)) {
            out.hr = hr;
            continue;
        }
        // A proxy needs every member alive, visible, on this desktop and monitor.
        bool valid = !snap.members.empty();
        for (const auto& i : snap.members) {
            HWND h = i.hwnd;
            if (!Alive(i) || GetAncestor(h, GA_ROOT) != h ||
                !IsWindowVisible(h)) {
                valid = false;
                break;
            }
            LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
            BOOL current = FALSE;
            HMONITOR monitor = MonitorFromWindow(h, MONITOR_DEFAULTTONULL);
            if (!snap.monitor)
                snap.monitor = monitor;
            if ((ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) ||
                (GetWindow(h, GW_OWNER) && !(ex & WS_EX_APPWINDOW)) ||
                !monitor || monitor != snap.monitor || !desktops ||
                FAILED(
                    desktops->IsWindowOnCurrentVirtualDesktop(h, &current)) ||
                !current) {
                valid = false;
                break;
            }
        }
        if (!valid)
            continue;
        snap.key = snap.members;
        std::sort(snap.key.begin(), snap.key.end());
        if (std::adjacent_find(snap.key.begin(), snap.key.end()) !=
            snap.key.end())
            continue;
        if (std::any_of(snap.key.begin(), snap.key.end(),
                        [&](auto& i) { return assigned.contains(i); }))
            continue;
        assigned.insert(snap.key.begin(), snap.key.end());
        out.groups.push_back(std::move(snap));
    }
    CoTaskMemFree(entries);
    if (FAILED(out.hr)) {
        out.groups.clear();
        ClearModelCache();
    }
    return out;
}

// Alt+Tab hooks only; no hook on Taskbar.dll or its view/thumbnail DLLs.
using ViewWindow = HWND(WINAPI*)(void*);
using Visible = HRESULT(WINAPI*)(void*, void*, BOOL*);
using GroupVisible = bool(WINAPI*)(void*, const void*, void*);
using Show = HRESULT(WINAPI*)(void*, void*, int, void*);
using Create = HRESULT(WINAPI*)(const void*, REFIID, void**);
using Evaluate = void(WINAPI*)(void*, const void*, const void*);
ViewWindow pViewWindow = nullptr;
Visible pVisible = nullptr;
GroupVisible pGroupVisible = nullptr;
Show pShow = nullptr;
Create pCreate = nullptr;
Evaluate pEvaluate = nullptr;
thread_local unsigned g_switchDepth = 0, g_groupDepth = 0;
struct Scope {
    unsigned& value;
    Scope(unsigned& v) : value(v) { ++value; }
    ~Scope() { --value; }
};
HRESULT WINAPI VisibleHook(void* desktop, void* view, BOOL* visible) {
    HRESULT hr = pVisible(desktop, view, visible);
    if (SUCCEEDED(hr) && visible && *visible && view && g_switchDepth &&
        !g_groupDepth && FilterWindow(pViewWindow(view)))
        *visible = FALSE;
    return hr;
}
// The native group entry ("Group | <window title> and N other window(s)") cannot be
// renamed, so for a group that has our proxy it is suppressed and the proxy
// (same name/icon/preview as the taskbar button) represents the group instead.
// Groups without a proxy keep the native entry and their member windows.
bool IsProxiedGroup(const void* rawGroup) {
    if (!rawGroup || !g_altTab.load(std::memory_order_relaxed))
        return false;
    // A WinRT projected type is a struct whose first member is the ABI pointer.
    void* abi = *reinterpret_cast<void* const*>(rawGroup);
    if (!abi)
        return false;
    auto* unknown = reinterpret_cast<IUnknown*>(abi);
    ComPtr<IUnknown> group;
    if (FAILED(unknown->QueryInterface(
            kGroup, reinterpret_cast<void**>(group.GetAddressOf()))) ||
        !group)
        return false;
    Key members;
    if (FAILED(GroupWindows(group.Get(), members)) || members.empty())
        return false;
    std::sort(members.begin(), members.end());
    std::lock_guard lock(g_groupsMutex);
    return std::find(g_proxyGroups.begin(), g_proxyGroups.end(), members) !=
           g_proxyGroups.end();
}
bool WINAPI GroupVisibleHook(void* self, const void* group, void* desktop) {
    if (IsProxiedGroup(group))
        return false;
    // While Windows decides whether to list a group, its members must look visible.
    Scope scope(g_groupDepth);
    return pGroupVisible(self, group, desktop);
}
HRESULT WINAPI ShowHook(void* self, void* monitor, int flags, void* view) {
    Scope scope(g_switchDepth);
    return pShow(self, monitor, flags, view);
}
HRESULT WINAPI CreateHook(const void* args, REFIID iid, void** output) {
    Scope scope(g_switchDepth);
    return pCreate(args, iid, output);
}
void WINAPI EvaluateHook(void* self, const void* sender, const void* args) {
    Scope scope(g_switchDepth);
    pEvaluate(self, sender, args);
}
bool HookAltTab() {
    HMODULE mod = LoadLibraryExW(L"twinui.pcshell.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!mod)
        return false;
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"struct HWND__ * __cdecl ApplicationViewHelpers::GetWindowForView(struct IApplicationView *)"},
         &pViewWindow},
        {{L"public: virtual long __cdecl CVirtualDesktop::IsViewVisible(struct IApplicationView *,int *)"},
         &pVisible,
         VisibleHook},
        {{L"private: bool __cdecl winrt::Windows::Internal::Shell::DesktopTaskGroups::implementation::DesktopTaskGroupsSwitchItemController::IsGroupVisibleOnDesktop(struct winrt::Windows::Internal::Shell::TaskGroups::TaskGroup const &,struct IVirtualDesktop *)"},
         &pGroupVisible,
         GroupVisibleHook},
        {{L"public: virtual long __cdecl XamlAltTabViewHost::Show(struct IImmersiveMonitor *,enum ALT_TAB_VIEW_FLAGS,struct IApplicationView *)"},
         &pShow,
         ShowHook},
        {{L"long __cdecl XamlAltTabViewHost_CreateInstance(struct XamlViewHostInitializeArgs const &,struct _GUID const &,void * *)"},
         &pCreate,
         CreateHook},
        {{L"static  <lambda_d61b288df26b99e0330e99e4b6525b65>::operator()()"},
         &pEvaluate,
         EvaluateHook,
         true},
    };
    bool ok = WindhawkUtils::HookSymbols(mod, hooks, ARRAYSIZE(hooks));
    Wh_Log(L"phase=alt-tab symbols=%d evaluation=%d", ok, !!pEvaluate);
    return ok;
}

struct Slot {
    wchar_t app[512]{}, exe[1024]{};
    RECT box{};
};
// app = AppUserModelID (window property first, then package), exe = full path.
bool Identify(HWND window, Slot& slot) {
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    ComPtr<IPropertyStore> props;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(window, IID_PPV_ARGS(&props))) &&
        props) {
        PROPVARIANT v{};
        if (SUCCEEDED(props->GetValue(PKEY_AppUserModel_ID, &v)) &&
            v.vt == VT_LPWSTR && v.pwszVal)
            lstrcpynW(slot.app, v.pwszVal, 512);
        PropVariantClear(&v);
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
        DWORD n = ARRAYSIZE(slot.exe);
        if (!QueryFullProcessImageNameW(process, 0, slot.exe, &n))
            slot.exe[0] = 0;
        UINT32 len = ARRAYSIZE(slot.app);
        if (!slot.app[0] &&
            GetApplicationUserModelId(process, &len, slot.app) != ERROR_SUCCESS)
            slot.app[0] = 0;
        CloseHandle(process);
    }
    return slot.app[0] || slot.exe[0];
}
HICON AppIcon(HWND h) {
    DWORD_PTR value = 0;
    for (WPARAM kind :
         {WPARAM(ICON_BIG), WPARAM(ICON_SMALL2), WPARAM(ICON_SMALL)}) {
        value = 0;
        SendMessageTimeoutW(h, WM_GETICON, kind, 192,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 30, &value);
        if (value)
            return CopyIcon(reinterpret_cast<HICON>(value));
    }
    auto icon = reinterpret_cast<HICON>(GetClassLongPtrW(h, GCLP_HICON));
    if (!icon)
        icon = reinterpret_cast<HICON>(GetClassLongPtrW(h, GCLP_HICONSM));
    if (!icon)
        icon = LoadIconW(nullptr, IDI_APPLICATION);
    return icon ? CopyIcon(icon) : nullptr;
}
HBITMAP AppBitmap(HWND h, int size) {
    Slot slot{};
    if (!Identify(h, slot))
        return nullptr;
    ComPtr<IShellItem> item;
    if (slot.app[0])
        SHCreateItemInKnownFolder(FOLDERID_AppsFolder, KF_FLAG_DONT_VERIFY,
                                  slot.app, IID_PPV_ARGS(&item));
    if (!item && slot.exe[0])
        SHCreateItemFromParsingName(slot.exe, nullptr, IID_PPV_ARGS(&item));
    if (!item)
        return nullptr;
    ComPtr<IShellItemImageFactory> factory;
    if (FAILED(item.As(&factory)) || !factory)
        return nullptr;
    HBITMAP bitmap = nullptr;
    if (FAILED(factory->GetImage(
            {size, size}, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &bitmap)))
        return nullptr;
    return bitmap;
}
HICON Composite(const Key& members) {
    constexpr int side = 256;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), side, -side, 1, 32, BI_RGB};
    void *output = nullptr, *layer = nullptr, *coverage = nullptr;
    HBITMAP out =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &output, nullptr, 0);
    HBITMAP lay =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &layer, nullptr, 0);
    HBITMAP cov =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &coverage, nullptr, 0);
    HDC dc = CreateCompatibleDC(nullptr);
    HICON result = nullptr;
    if (out && lay && cov && dc) {
        memset(output, 0, side * side * 4);
        HGDIOBJ old = SelectObject(dc, lay);
        int n = std::min<int>(4, int(members.size())), overlap = kOverlap * 8;
        int size = std::min(152, (side + overlap) / 2), step = size - overlap;
        int width = size + (std::min(n, 2) - 1) * step,
            height = size + ((n + 1) / 2 - 1) * step;
        int stagger = n == 2 ? 32 : 0;
        int left = (side - width) / 2, top = (side - height - stagger) / 2;
        auto* dst = static_cast<uint32_t*>(output);
        auto* src = static_cast<uint32_t*>(layer);
        auto* mask = static_cast<uint32_t*>(coverage);
        bool any = false;
        auto over = [&](int x0, int y0) {  // premultiplied "layer over output"
            for (int y = y0; y < y0 + size; y++)
                for (int x = x0; x < x0 + size; x++) {
                    size_t p = size_t(y) * side + x;
                    uint32_t a = src[p], b = dst[p];
                    unsigned opacity = a >> 24;
                    if (!opacity)
                        continue;
                    unsigned inv = 255 - opacity;
                    uint32_t v =
                        std::min(255u, opacity + ((b >> 24) * inv + 127) / 255)
                        << 24;
                    for (unsigned shift = 0; shift < 24; shift += 8)
                        v |= std::min(
                                 255u,
                                 ((a >> shift) & 255u) +
                                     (((b >> shift) & 255u) * inv + 127) / 255)
                             << shift;
                    dst[p] = v;
                    any = true;
                }
        };
        for (int i = 0; i < n; i++) {
            int x0 = left + (i % 2) * step,
                y0 = top + (i / 2) * step + (i == 1 ? stagger : 0);
            if (n == 3 && i == 2)
                x0 = (side - size) / 2;
            memset(layer, 0, side * side * 4);
            BOOL drawn = FALSE;
            if (HBITMAP bitmap = AppBitmap(members[i].hwnd, 192)) {
                BITMAP bm{};
                GetObjectW(bitmap, sizeof(bm), &bm);
                HDC srcDc = CreateCompatibleDC(nullptr);
                if (srcDc && bm.bmWidth > 0 && bm.bmHeight > 0) {
                    HGDIOBJ oldBmp = SelectObject(srcDc, bitmap);
                    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
                    drawn = AlphaBlend(dc, x0, y0, size, size, srcDc, 0, 0,
                                       bm.bmWidth, bm.bmHeight, blend);
                    SelectObject(srcDc, oldBmp);
                }
                if (srcDc)
                    DeleteDC(srcDc);
                DeleteObject(bitmap);
                GdiFlush();
                if (drawn) {
                    over(x0, y0);
                    continue;
                }
            }
            HICON icon = AppIcon(members[i].hwnd);
            if (!icon)
                continue;
            drawn =
                DrawIconEx(dc, x0, y0, icon, size, size, 0, nullptr, DI_NORMAL);
            GdiFlush();
            if (!drawn) {
                DestroyIcon(icon);
                continue;
            }
            bool alpha = false;
            for (int y = y0; y < y0 + size; y++)
                for (int x = x0; x < x0 + size; x++)
                    alpha |= (src[y * side + x] >> 24) != 0;
            if (!alpha) {
                SelectObject(dc, cov);
                memset(coverage, 0xff, side * side * 4);
                BOOL maskDrawn = DrawIconEx(dc, x0, y0, icon, size, size, 0,
                                            nullptr, DI_MASK);
                GdiFlush();
                SelectObject(dc, lay);
                if (maskDrawn)
                    for (int y = y0; y < y0 + size; y++)
                        for (int x = x0; x < x0 + size; x++)
                            if (!(mask[y * side + x] & 0xffffffu))
                                src[y * side + x] |= 0xff000000u;
            }
            over(x0, y0);
            DestroyIcon(icon);
        }
        SelectObject(dc, old);
        BYTE bits[side * side / 8]{};
        for (int y = 0; y < side; y++)
            for (int x = 0; x < side; x++)
                if (!(dst[y * side + x] >> 24))
                    bits[(side - 1 - y) * (side / 8) + x / 8] |=
                        BYTE(0x80 >> (x % 8));
        HBITMAP andMask = CreateBitmap(side, side, 1, 1, bits);
        if (any && andMask) {
            ICONINFO ii{TRUE, 0, 0, andMask, out};
            result = CreateIconIndirect(&ii);
        }
        if (andMask)
            DeleteObject(andMask);
    }
    if (dc)
        DeleteDC(dc);
    if (out)
        DeleteObject(out);
    if (lay)
        DeleteObject(lay);
    if (cov)
        DeleteObject(cov);
    return result;
}

// ---- Application windows, ids and names --------------------------------------
bool IsCloaked(HWND h) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked;
}
// A window the user can actually see and reach. Electron apps and others keep
// "visible" helper windows (cloaked, tiny, fully transparent) that must not count.
bool IsAppWindow(HWND h) {
    if (!IsWindowVisible(h) || IsCloaked(h))
        return false;
    const LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW)
        return false;
    if (!(ex & WS_EX_APPWINDOW) &&
        ((ex & WS_EX_NOACTIVATE) || GetWindow(h, GW_OWNER)))
        return false;
    if ((ex & WS_EX_LAYERED) && (ex & WS_EX_TRANSPARENT))
        return false;
    BYTE alpha = 255;
    DWORD flags = 0;
    if ((ex & WS_EX_LAYERED) &&
        GetLayeredWindowAttributes(h, nullptr, &alpha, &flags) &&
        (flags & LWA_ALPHA) && !alpha)
        return false;
    wchar_t cls[96]{};
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, kClass) || !wcscmp(cls, L"Progman") ||
        !wcscmp(cls, L"WorkerW"))
        return false;
    if (!GetWindowTextLengthW(h))
        return false;
    if (IsIconic(h))
        return true;
    RECT r{};
    return GetWindowRect(h, &r) && r.right - r.left >= 80 &&
           r.bottom - r.top >= 60;
}
std::wstring Lower(std::wstring s) {
    if (!s.empty())
        CharLowerBuffW(s.data(), DWORD(s.size()));
    return s;
}
std::wstring FileName(const std::wstring& path) {
    return path.substr(path.find_last_of(L"\\/") + 1);
}
// Stable key to recognise the same app after a reboot or an update.
std::wstring AppKey(const Slot& s) {
    return Lower(s.app[0] ? std::wstring(s.app) : FileName(s.exe));
}
// Name shown by the Start menu for this AppUserModelID, if it is registered.
std::wstring StartMenuName(const wchar_t* appId) {
    std::wstring result;
    if (!appId || !*appId)
        return result;
    ComPtr<IShellItem> item;
    if (SUCCEEDED(SHCreateItemInKnownFolder(FOLDERID_AppsFolder,
                                            KF_FLAG_DONT_VERIFY, appId,
                                            IID_PPV_ARGS(&item))) &&
        item) {
        PWSTR name = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) && name)
            result = name;
        CoTaskMemFree(name);
    }
    return result;
}
std::wstring FileDescription(const wchar_t* path) {
    DWORD ignored = 0, size = GetFileVersionInfoSizeW(path, &ignored);
    if (!size)
        return {};
    std::vector<BYTE> data(size);
    if (!GetFileVersionInfoW(path, 0, size, data.data()))
        return {};
    struct Lang {
        WORD language, page;
    };
    Lang* lang = nullptr;
    UINT bytes = 0;
    if (!VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation",
                        reinterpret_cast<void**>(&lang), &bytes) ||
        bytes < sizeof(Lang))
        return {};
    wchar_t query[80]{};
    std::swprintf(query, ARRAYSIZE(query),
                  L"\\StringFileInfo\\%04x%04x\\FileDescription",
                  unsigned(lang->language), unsigned(lang->page));
    wchar_t* text = nullptr;
    UINT chars = 0;
    if (!VerQueryValueW(data.data(), query, reinterpret_cast<void**>(&text),
                        &chars) ||
        !chars || !text)
        return {};
    return text;
}
std::wstring AppName(HWND h, const Slot& slot) {
    static std::map<std::wstring, std::wstring> cache;  // worker thread only
    const std::wstring key = Lower(std::wstring(slot.app) + L"|" + slot.exe);
    if (auto it = cache.find(key); it != cache.end())
        return it->second;
    std::wstring name = StartMenuName(slot.app);
    if (name.empty() &&
        Lower(FileName(slot.exe)) == L"applicationframehost.exe") {
        wchar_t text[128]{};
        GetWindowTextW(h, text, ARRAYSIZE(text));
        name = text;
    }
    if (name.empty() && slot.exe[0])
        name = FileDescription(slot.exe);
    if (name.empty()) {
        name = FileName(slot.exe);
        name = name.substr(0, name.find_last_of(L'.'));
    }
    if (name.empty())
        name = L"App";
    cache[key] = name;
    return name;
}
std::wstring AppName(HWND h) {
    Slot slot{};
    return Identify(h, slot) ? AppName(h, slot) : L"App";
}
// "A", "A & B", "A, B & C" - in screen order (left to right, top to bottom).
std::wstring GroupName(const Key& members) {
    // Read each position once so the sort stays consistent while windows move.
    std::vector<std::pair<std::pair<LONG, LONG>, Identity>> ordered;
    for (const auto& i : members) {
        RECT r{};
        GetWindowRect(i.hwnd, &r);
        ordered.push_back({{r.left, r.top}, i});
    }
    std::sort(ordered.begin(), ordered.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });
    std::vector<std::wstring> names;
    for (const auto& [position, i] : ordered) {
        if (!Alive(i))
            continue;
        auto name = AppName(i.hwnd);
        if (std::find(names.begin(), names.end(), name) == names.end())
            names.push_back(std::move(name));
    }
    std::wstring out;
    for (size_t k = 0; k < names.size(); k++) {
        if (k)
            out += k + 1 == names.size() ? L" & " : L", ";
        out += names[k];
    }
    return out.empty() ? Tr(L"Grupo", L"Group") : out;
}

struct Frame {
    int w = 0, h = 0;
    std::vector<uint32_t> pixels;
    ULONGLONG at{};
};

struct Button {
    HWND window{};
    HICON icon{};
    Key members;
    HMONITOR monitor{};
    bool added = false, queued = false, active = false, verified = false,
         commandFailed = false, shellMinimize = false, overTray = false;
    bool queuedOverTaskbar = false, closeQueued = false;
    HWND pokeWindow{};
    bool dockPoked = false;
    std::wstring appId, iconPath, title = Tr(L"Grupo", L"Group");
    ULONGLONG lastAction{}, refreshedAt{}, namedAt{}, queuedAt{},
        partialSince{};
    ULONGLONG createdAt{}, pokeAt{};
    // Whole-group close: members seen on screen at least once, when a member
    // was first seen hidden (apps that close to the tray), until when this
    // button is already being closed, and the last time a member minimized.
    ULONGLONG closedSince{}, closingUntil{}, lastMinimizeAt{};
    std::set<Identity> seenVisible;
    std::set<Identity> iconic;
    RECT bounds{};
    std::map<Identity, Frame> frames;
    std::map<Identity, RECT> positions;
    // The member buttons may be hidden as soon as the native group was resolved
    // (read-only check at creation). A failing native command withdraws that
    // trust until a later command succeeds, so the user is never left without
    // a way to reach the windows.
    bool confirmed() const { return verified && !commandFailed; }
};
using ButtonMap = std::map<Key, std::unique_ptr<Button>>;

// ---- Internal diagnostics ----------------------------------------------------
// Counters and timings for the whole-group minimize/close and the restore
// animation. Everything goes to the Windhawk log (phase=... lines, same style
// as the rest of the mod) and a summary is written when the worker stops.
// Worker thread only: the WinEvent hooks run on it too.
struct Diag {
    unsigned hooks = 0;
    unsigned minimizeEvents = 0, minimizeCascades = 0, minimizeIgnored = 0,
             minimizeFailed = 0;
    unsigned closeEvents = 0, closeCascades = 0, closePosted = 0,
             closeSkipped = 0, closeIgnored = 0;
    ULONGLONG minimizeTotalMs = 0, minimizeMaxMs = 0;
    ULONGLONG closeTotalMs = 0, closeMaxMs = 0;
    unsigned restoreGroups = 0, restoreGrouped = 0;
    ULONGLONG restoreTotalMs = 0, restoreMaxMs = 0;
} g_diag;

// Windows that belong to a live group, and what happened to them. The WinEvent
// callback only records; the worker loop acts. Both run on the worker thread,
// so no locking is needed, but the callback can run inside any message pump:
// the worker therefore swaps the list out before it walks it.
enum class MemberEventKind { Minimize, Destroy, Hide };
struct MemberEvent {
    HWND hwnd{};
    MemberEventKind kind{};
    ULONGLONG at{};
};
std::vector<HWND> g_watched;               // worker thread only
std::vector<MemberEvent> g_memberEvents;   // worker thread only
// HWNDs this mod already asked to close (group close or cascade), so a window
// showing a "save changes?" dialog is never asked twice.
std::map<HWND, ULONGLONG> g_closeSent;     // worker thread only
void PruneCloseSent(ULONGLONG now, ULONGLONG keepMs) {
    std::erase_if(g_closeSent, [&](const auto& entry) {
        return now - entry.second >= keepMs;
    });
}
bool IsWatched(HWND h) {
    return h && std::find(g_watched.begin(), g_watched.end(), h) !=
                    g_watched.end();
}
void UpdateWatched(const ButtonMap& buttons) {
    g_watched.clear();
    for (const auto& [key, b] : buttons)
        for (const auto& i : b->members)
            g_watched.push_back(i.hwnd);
}

// Reacquire the exact current native group on the owning STA. Never move or
// minimize member HWNDs individually: that can dissolve a native Snap Group.
HRESULT ResolveGroup(const Key& members, ComPtr<IUnknown>& group) {
    if (members.size() < 2 || !NativeGroupsEnabled())
        return E_INVALIDARG;
    for (const auto& i : members)
        if (!Alive(i))
            return E_HANDLE;
    ComPtr<IUnknown> model, candidate;
    HRESULT hr = GetModel(model);
    if (FAILED(hr))
        return hr;
    using Find = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, uint32_t, IUnknown**);
    hr = Abi<Find>(model.Get(), 9)(
        model.Get(),
        static_cast<uint32_t>(
            reinterpret_cast<uintptr_t>(members.front().hwnd)),
        candidate.GetAddressOf());
    if (FAILED(hr) || !candidate)
        return FAILED(hr) ? hr : E_NOINTERFACE;
    hr = candidate->QueryInterface(
        kGroup, reinterpret_cast<void**>(group.ReleaseAndGetAddressOf()));
    if (FAILED(hr) || !group)
        return FAILED(hr) ? hr : E_NOINTERFACE;
    Key actual, expected = members;
    hr = GroupWindows(group.Get(), actual);
    std::sort(actual.begin(), actual.end());
    std::sort(expected.begin(), expected.end());
    if (FAILED(hr) || actual != expected) {
        group.Reset();
        return FAILED(hr) ? hr : E_ABORT;
    }
    return S_OK;
}
HRESULT InvokeNativeGroup(const Key& members, bool minimize) {
    ComPtr<IUnknown> group;
    HRESULT hr = ResolveGroup(members, group);
    if (FAILED(hr))
        return hr;
    // Native group activation/minimize ABI from coldfeudal's hide-snapped.
    using Command = HRESULT(STDMETHODCALLTYPE*)(IUnknown*);
    return Abi<Command>(group.Get(), minimize ? 18 : 16)(group.Get());
}
bool IsMember(const Button& b, HWND h) {
    if (!h)
        return false;
    for (const auto& i : b.members)
        if (i.hwnd == h)
            return true;
    return false;
}
bool OverTaskbar(bool includePopup) {
    POINT point{};
    if (!GetCursorPos(&point))
        return false;
    HWND root = GetAncestor(WindowFromPoint(point), GA_ROOT);
    if (!root)
        return false;
    wchar_t cls[96]{};
    GetClassNameW(root, cls, ARRAYSIZE(cls));
    return !wcscmp(cls, L"Shell_TrayWnd") ||
           !wcscmp(cls, L"Shell_SecondaryTrayWnd") ||
           (includePopup && !wcscmp(cls, L"TaskListThumbnailWnd"));
}
// The transparent proxy must never sit above real windows: Windows would pick it
// as "next window to activate" after a close/minimize and pop the group back up.
std::vector<HWND> g_proxies;  // worker thread only
void SinkProxy(Button& b) {
    if (b.window)
        SetWindowPos(b.window, HWND_BOTTOM, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}
void SinkAllProxies() {
    for (HWND h : g_proxies)
        if (IsWindow(h))
            SetWindowPos(h, HWND_BOTTOM, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}
// ---- Taskbar preview ---------------------------------------------------------
// PrintWindow(PW_RENDERFULLCONTENT) renders GPU/Chromium windows without the
// yellow capture border. The last good frame of each member is kept in memory so
// a minimized group still has a preview.
RECT VisibleRect(HWND h) {
    RECT r{};
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                     sizeof(r))))
        GetWindowRect(h, &r);
    return r;
}
bool Capture(HWND h, Frame& frame) {
    if (IsIconic(h) || IsHungAppWindow(h))
        return false;
    RECT outer{};
    if (!GetWindowRect(h, &outer))
        return false;
    const RECT inner = VisibleRect(h);
    const int sw = outer.right - outer.left, sh = outer.bottom - outer.top,
              iw = inner.right - inner.left, ih = inner.bottom - inner.top;
    if (sw <= 0 || sh <= 0 || iw <= 0 || ih <= 0 || int64_t(sw) * sh > 40000000)
        return false;
    const double scale = std::min(1.0, 640.0 / iw);
    const int w = std::max(1, int(iw * scale)),
              ht = std::max(1, int(ih * scale));
    BITMAPINFO full{};
    full.bmiHeader = {sizeof(BITMAPINFOHEADER), sw, -sh, 1, 32, BI_RGB};
    BITMAPINFO small{};
    small.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -ht, 1, 32, BI_RGB};
    void *a = nullptr, *b = nullptr;
    HBITMAP source =
        CreateDIBSection(nullptr, &full, DIB_RGB_COLORS, &a, nullptr, 0);
    HBITMAP target =
        CreateDIBSection(nullptr, &small, DIB_RGB_COLORS, &b, nullptr, 0);
    HDC from = CreateCompatibleDC(nullptr), to = CreateCompatibleDC(nullptr);
    bool ok = false;
    if (source && target && from && to) {
        HGDIOBJ oldFrom = SelectObject(from, source),
                oldTo = SelectObject(to, target);
        if (PrintWindow(h, from, 2 /*PW_RENDERFULLCONTENT*/)) {
            SetStretchBltMode(to, HALFTONE);
            SetBrushOrgEx(to, 0, 0, nullptr);
            ok = !!StretchBlt(to, 0, 0, w, ht, from, inner.left - outer.left,
                              inner.top - outer.top, iw, ih, SRCCOPY);
            GdiFlush();
        }
        if (ok) {
            auto* px = static_cast<uint32_t*>(b);
            // PrintWindow during a minimize animation (or for protected
            // content) returns a near-black picture. Keeping it poisons the
            // preview until the next capture, so reject it and keep the last
            // good frame (or the icon fallback) instead.
            size_t dark = 0;
            const size_t total = size_t(w) * ht;
            for (size_t k = 0; k < total; k++) {
                const uint32_t v = px[k];
                if (std::max({v & 0xffu, (v >> 8) & 0xffu, (v >> 16) & 0xffu}) <
                    10)
                    dark++;
            }
            if (dark * 1000 >= total * 985)
                ok = false;
            else {
                frame.w = w;
                frame.h = ht;
                frame.pixels.assign(px, px + total);
                frame.at = GetTickCount64();
            }
        }
        SelectObject(from, oldFrom);
        SelectObject(to, oldTo);
    }
    if (from)
        DeleteDC(from);
    if (to)
        DeleteDC(to);
    if (source)
        DeleteObject(source);
    if (target)
        DeleteObject(target);
    return ok;
}
void RefreshPositions(Button& b) {
    RECT combined{};
    bool first = true;
    for (const auto& member : b.members) {
        if (!Alive(member))
            continue;
        if (!IsIconic(member.hwnd)) {
            RECT pos = VisibleRect(member.hwnd);
            if (pos.right > pos.left && pos.bottom > pos.top)
                b.positions[member] = pos;
        }
        auto it = b.positions.find(member);
        if (it == b.positions.end())
            continue;
        if (first) {
            combined = it->second;
            first = false;
        } else
            UnionRect(&combined, &combined, &it->second);
    }
    if (!first)
        b.bounds = combined;
}
void CaptureMembers(Button& b) {
    RefreshPositions(b);
    const ULONGLONG now = GetTickCount64();
    for (const auto& m : b.members) {
        if (!Alive(m) || IsIconic(m.hwnd))
            continue;
        auto cached = b.frames.find(m);
        if (cached != b.frames.end() && now - cached->second.at < 1200)
            continue;
        Frame f;
        if (Capture(m.hwnd, f))
            b.frames[m] = std::move(f);
    }
}
HBITMAP MakePreview(Button& b,
                    int maxWidth,
                    int maxHeight,
                    bool exact = false) {
    RECT bounds = b.bounds;
    if (bounds.right <= bounds.left || bounds.bottom <= bounds.top)
        bounds = {0, 0, 640, 360};
    const int sourceW = bounds.right - bounds.left,
              sourceH = bounds.bottom - bounds.top;
    if (maxWidth <= 0 || maxHeight <= 0)
        return nullptr;
    // Always the full requested canvas, with the composite fitted inside and
    // centered: the Alt+Tab card then has the same size as other apps'
    // instead of shrinking to the group's (usually very wide) aspect.
    const int w = maxWidth, h = maxHeight;
    double scale = std::min(double(w) / sourceW, double(h) / sourceH);
    if (!exact)
        scale = std::min(scale, 1.0);
    const double offsetX = (w - sourceW * scale) / 2,
                 offsetY = (h - sourceH * scale) / 2;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    void* pixels = nullptr;
    HBITMAP result =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
    HDC dc = CreateCompatibleDC(nullptr);
    if (!result || !dc) {
        if (result)
            DeleteObject(result);
        if (dc)
            DeleteDC(dc);
        return nullptr;
    }
    HGDIOBJ old = SelectObject(dc, result);
    RECT all{0, 0, w, h};
    HBRUSH bg =
        CreateSolidBrush(LightTaskbar() ? RGB(243, 243, 243) : RGB(32, 32, 32));
    FillRect(dc, &all, bg);
    DeleteObject(bg);
    for (const auto& member : b.members) {
        auto it = b.positions.find(member);
        if (it == b.positions.end() || !Alive(member))
            continue;
        const RECT& p = it->second;
        RECT cell{int(offsetX + (p.left - bounds.left) * scale),
                  int(offsetY + (p.top - bounds.top) * scale),
                  int(offsetX + (p.right - bounds.left) * scale),
                  int(offsetY + (p.bottom - bounds.top) * scale)};
        const int cw = cell.right - cell.left, ch = cell.bottom - cell.top;
        if (cw <= 0 || ch <= 0)
            continue;
        // Reuse a very recent frame instead of PrintWindow-ing every member on
        // every thumbnail request (taskbar hover + Alt+Tab ask repeatedly).
        auto cachedFrame = b.frames.find(member);
        const bool freshEnough =
            cachedFrame != b.frames.end() && !IsIconic(member.hwnd) &&
            GetTickCount64() - cachedFrame->second.at < 1500;
        if (!freshEnough) {
            Frame fresh;
            if (Capture(member.hwnd, fresh))
                b.frames[member] = std::move(fresh);
        }
        auto cached = b.frames.find(member);
        if (cached != b.frames.end()) {
            const Frame& f = cached->second;
            BITMAPINFO src{};
            src.bmiHeader = {
                sizeof(BITMAPINFOHEADER), f.w, -f.h, 1, 32, BI_RGB};
            SetStretchBltMode(dc, HALFTONE);
            SetBrushOrgEx(dc, 0, 0, nullptr);
            StretchDIBits(dc, cell.left, cell.top, cw, ch, 0, 0, f.w, f.h,
                          f.pixels.data(), &src, DIB_RGB_COLORS, SRCCOPY);
        } else {
            const int side = std::max(1, std::min({cw - 4, ch - 4, 48}));
            HICON icon = AppIcon(member.hwnd);
            if (icon) {
                DrawIconEx(dc, cell.left + (cw - side) / 2,
                           cell.top + (ch - side) / 2, icon, side, side, 0,
                           nullptr, DI_NORMAL);
                DestroyIcon(icon);
            }
        }
    }
    if (b.positions.empty() && b.icon) {
        // Group created while minimized and never captured: composite icon on
        // the same dark background instead of a blank thumbnail.
        const int side = std::max(1, std::min({w - 8, h - 8, 128}));
        DrawIconEx(dc, (w - side) / 2, (h - side) / 2, b.icon, side, side, 0,
                   nullptr, DI_NORMAL);
    }
    GdiFlush();
    auto* px = static_cast<uint32_t*>(pixels);
    for (size_t i = 0; i < size_t(w) * h; i++)
        px[i] |= 0xff000000u;
    SelectObject(dc, old);
    DeleteDC(dc);
    return result;
}
void ReplyThumbnail(HWND hwnd, Button& b, LPARAM lp) {
    RefreshPositions(b);
    const int width = HIWORD(lp) ? HIWORD(lp) : 320,
              height = LOWORD(lp) ? LOWORD(lp) : 213;
    HBITMAP bitmap = MakePreview(b, width, height);
    if (!bitmap)
        return;
    HRESULT hr = DwmSetIconicThumbnail(hwnd, bitmap, 0);
    DeleteObject(bitmap);
    Wh_Log(L"phase=preview thumbnail hr=%08X", unsigned(hr));
}
// Peek / Alt+Tab live preview: same composite, at the proxy's client size.
// The proxy window itself sits over the group's real bounds, so the preview
// appears where the group is, with the group's layout.
void ReplyLivePreview(HWND hwnd, Button& b) {
    RefreshPositions(b);
    RECT client{};
    if (!GetClientRect(hwnd, &client))
        return;
    HBITMAP bitmap = MakePreview(b, client.right - client.left,
                                 client.bottom - client.top, true);
    if (!bitmap)
        return;
    HRESULT hr = DwmSetIconicLivePreviewBitmap(hwnd, bitmap, nullptr, 0);
    DeleteObject(bitmap);
    Wh_Log(L"phase=preview live hr=%08X", unsigned(hr));
}

HRESULT RunNative(Button& b, bool minimize) {
    const ULONGLONG started = GetTickCount64();
    if (minimize)
        CaptureMembers(b);  // last picture before the windows disappear
    const ULONGLONG captured = GetTickCount64();
    b.lastAction = captured;
    g_lastNativeAction.store(b.lastAction, std::memory_order_relaxed);
    HRESULT hr = InvokeNativeGroup(b.members, minimize);
    b.commandFailed = FAILED(hr);
    if (FAILED(hr))
        ClearModelCache();
    // Stamp again after the command: the auto-activation guard is measured
    // from when Windows starts reacting, not from when we started capturing.
    b.lastAction = GetTickCount64();
    g_lastNativeAction.store(b.lastAction, std::memory_order_relaxed);
    Wh_Log(
        L"phase=group native-action=%ls hr=%08X members=%u capture-ms=%llu command-ms=%llu title=%ls",
        minimize ? L"minimize" : L"restore", unsigned(hr),
        unsigned(b.members.size()),
        static_cast<unsigned long long>(captured - started),
        static_cast<unsigned long long>(b.lastAction - captured),
        b.title.c_str());
    if (b.window)
        DwmInvalidateIconicBitmaps(b.window);
    return hr;
}
// The group is "in front" when the topmost real window on its monitor is a member.
bool InFront(const Button& b) {
    for (HWND h = GetTopWindow(nullptr); h; h = GetWindow(h, GW_HWNDNEXT)) {
        if ((GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TOPMOST) ||
            !IsAppWindow(h) || IsIconic(h))
            continue;
        if (MonitorFromWindow(h, MONITOR_DEFAULTTONULL) != b.monitor)
            continue;
        return IsMember(b, h);
    }
    return false;
}
// One decision point for every way the shell can "click" the proxy button:
//   any member minimized                 -> restore the group
//   group in front + click on the bar    -> minimize the group
//   anything else (incl. Alt+Tab select) -> bring the group to the front
// queuedAt is when the shell message arrived, not when we process it: capture
// work can delay processing past the guard window, and a stale auto-activation
// must still be recognised as one.
void HandleClick(Button& b,
                 bool shellMinimize,
                 bool fromActivation,
                 ULONGLONG queuedAt,
                 bool overTaskbar) {
    const ULONGLONG now = GetTickCount64();
    if (b.active)
        return;
    if (fromActivation && !shellMinimize) {
        const ULONGLONG last =
            g_lastNativeAction.load(std::memory_order_relaxed);
        // Activation that began before, or within 700 ms after, any group
        // command from this mod is Windows picking the next window to
        // activate (often another group's proxy), not a user click. Acting on
        // it is what made minimizing one group reopen another. A genuine
        // taskbar click in that window needs a second click; SC_MINIMIZE
        // (click on the active group's button) is never filtered.
        if (last && queuedAt && queuedAt < last + 700) {
            Wh_Log(L"phase=group activation-ignored title=%ls age-ms=%lld",
                   b.title.c_str(),
                   static_cast<long long>(queuedAt) -
                       static_cast<long long>(last));
            return;
        }
        if (now - b.lastAction < 250)
            return;
        const ULONGLONG external =
            g_lastExternalMinimize.load(std::memory_order_relaxed);
        if (external && queuedAt && queuedAt >= external &&
            queuedAt < external + 1000) {
            Wh_Log(
                L"phase=group activation-ignored-external-minimize title=%ls age-ms=%lld",
                b.title.c_str(),
                static_cast<long long>(queuedAt) -
                    static_cast<long long>(external));
            SinkAllProxies();
            return;
        }
    }
    b.active = true;
    bool anyIconic = false;
    for (const auto& i : b.members)
        if (Alive(i) && IsIconic(i.hwnd)) {
            anyIconic = true;
            break;
        }
    const bool inFront = InFront(b);
    const bool minimize =
        !anyIconic && (shellMinimize || (inFront && overTaskbar));
    Wh_Log(
        L"phase=group click title=%ls shell-minimize=%d over-taskbar=%d iconic=%d in-front=%d -> %ls",
        b.title.c_str(), shellMinimize, overTaskbar, anyIconic, inFront,
        minimize ? L"minimize" : L"restore");
    RunNative(b, minimize);
    if (!minimize && !IsMember(b, GetForegroundWindow())) {
        for (auto it = b.members.rbegin(); it != b.members.rend(); ++it)
            if (Alive(*it) && !IsIconic(it->hwnd)) {
                SetForegroundWindow(it->hwnd);
                break;
            }
    }
    SinkAllProxies();
    b.active = false;
}

void CloseGroup(Button& b) {
    Wh_Log(L"phase=group close title=%ls members=%u", b.title.c_str(),
           unsigned(b.members.size()));
    const ULONGLONG now = GetTickCount64();
    g_lastNativeAction.store(now, std::memory_order_relaxed);
    // The members are about to go away on their own: the whole-group close
    // watcher must not treat that as "one member closed" and ask them again.
    b.closingUntil = now + 3000;
    PruneCloseSent(now, 30000);
    for (const auto& i : b.members)
        if (Alive(i)) {
            g_closeSent[i.hwnd] = now;
            PostMessageW(i.hwnd, WM_CLOSE, 0, 0);
        }
    SinkAllProxies();
}
LRESULT CALLBACK ProxyProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    auto* b = reinterpret_cast<Button*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        b = static_cast<Button*>(
            reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(b));
    }
    if (!b)
        return DefWindowProcW(h, msg, wp, lp);
    // Never run native group commands inside the shell's SendMessage: post and
    // handle them from the worker's own loop.
    auto queue = [&](bool shell) {
        if (!b->added)
            return;
        if (shell)
            b->shellMinimize = true;
        if (b->queued)
            return;
        b->queued = true;
        b->queuedAt = GetTickCount64();
        b->queuedOverTaskbar = OverTaskbar(true);
        if (!PostMessageW(h, kInvoke, 0, 0))
            b->queued = false;
    };
    switch (msg) {
        case WM_ACTIVATE:
            if (LOWORD(wp) != WA_INACTIVE && b->added)
                queue(false);
            return 0;
        case kInvoke: {
            b->queued = false;
            if (b->closeQueued) {
                b->closeQueued = false;
                if (b->added)
                    CloseGroup(*b);
                return 0;
            }
            const bool shell = b->shellMinimize;
            b->shellMinimize = false;
            if (b->added)
                HandleClick(*b, shell, !shell, b->queuedAt,
                            b->queuedOverTaskbar);
            return 0;
        }
        case WM_SYSCOMMAND: {
            const UINT cmd = UINT(wp & 0xfff0);
            // The shell sends SC_MINIMIZE when the (active) proxy button is clicked.
            if (cmd == SC_MINIMIZE) {
                queue(true);
                return 0;
            }
            if (cmd == SC_RESTORE || cmd == SC_MAXIMIZE) {
                queue(false);
                return 0;
            }
            if (cmd == SC_CLOSE) {
                if (b->added && !b->queued) {
                    b->closeQueued = true;
                    b->queued = true;
                    PostMessageW(h, kInvoke, 0, 0);
                }
                return 0;
            }
            break;
        }
        case WM_DWMSENDICONICTHUMBNAIL:
            ReplyThumbnail(h, *b, lp);
            return 0;
        case WM_DWMSENDICONICLIVEPREVIEWBITMAP:
            ReplyLivePreview(h, *b);
            return 0;
        case WM_CLOSE:
            if (b->added && !b->queued) {
                b->closeQueued = true;
                b->queued = true;
                PostMessageW(h, kInvoke, 0, 0);
            }
            return 0;
        case WM_NCDESTROY:
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// Standard .ico file, consumed by Mac Island & Dock's relaunch-icon path.
// Only the icon is stored, never a thumbnail or window title.
bool SaveGroupIcon(const std::wstring& path, HICON icon) {
    if (path.empty() || !icon)
        return false;
    ICONINFO ii{};
    if (!GetIconInfo(icon, &ii))
        return false;
    constexpr int side = 256;
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), side, side, 1, 32, BI_RGB};
    std::vector<uint32_t> color(side * side);
    HDC dc = CreateCompatibleDC(nullptr);
    bool read = dc && ii.hbmColor &&
                GetDIBits(dc, ii.hbmColor, 0, side, color.data(), &bi,
                          DIB_RGB_COLORS) == side;
    if (dc)
        DeleteDC(dc);
    if (ii.hbmColor)
        DeleteObject(ii.hbmColor);
    if (ii.hbmMask)
        DeleteObject(ii.hbmMask);
    if (!read)
        return false;
    constexpr DWORD maskStride = ((side + 31) / 32) * 4;
    BYTE mask[side * maskStride]{};
    for (int y = 0; y < side; y++)
        for (int x = 0; x < side; x++)
            if (!(color[y * side + x] >> 24))
                mask[y * maskStride + x / 8] |= BYTE(0x80u >> (x % 8));
    struct Header {
        WORD reserved, type, count;
    };
    struct Entry {
        BYTE width, height, colors, reserved;
        WORD planes, bits;
        DWORD bytes, offset;
    };
    static_assert(sizeof(Header) == 6 && sizeof(Entry) == 16);
    Header header{0, 1, 1};
    Entry entry{
        0,
        0,
        0,
        0,
        1,
        32,
        DWORD(sizeof(BITMAPINFOHEADER) + color.size() * 4 + sizeof(mask)),
        22};
    BITMAPINFOHEADER dib{sizeof(dib),
                         side,
                         side * 2,
                         1,
                         32,
                         BI_RGB,
                         DWORD(color.size() * 4 + sizeof(mask))};
    auto temp = path + L".tmp";
    HANDLE f = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return false;
    auto write = [&](const void* p, DWORD n) {
        DWORD done = 0;
        return WriteFile(f, p, n, &done, nullptr) && done == n;
    };
    bool ok = write(&header, sizeof(header)) && write(&entry, sizeof(entry)) &&
              write(&dib, sizeof(dib)) &&
              write(color.data(), DWORD(color.size() * 4)) &&
              write(mask, sizeof(mask));
    CloseHandle(f);
    if (ok)
        ok = !!MoveFileExW(temp.c_str(), path.c_str(),
                           MOVEFILE_REPLACE_EXISTING);
    if (!ok)
        DeleteFileW(temp.c_str());
    return ok;
}
bool SetProxyProperties(Button& b) {
    GUID id{};
    wchar_t guid[40]{};
    if (FAILED(CoCreateGuid(&id)) ||
        !StringFromGUID2(id, guid, ARRAYSIZE(guid)))
        return false;
    b.appId = L"Windhawk.AppGroups.";
    b.appId += guid;
    ComPtr<IPropertyStore> store;
    HRESULT hr = SHGetPropertyStoreForWindow(b.window, IID_PPV_ARGS(&store));
    if (FAILED(hr) || !store)
        return false;
    PROPVARIANT p{};
    p.vt = VT_LPWSTR;
    p.pwszVal = b.appId.data();
    hr = store->SetValue(PKEY_AppUserModel_ID, p);
    if (FAILED(hr))
        return false;
    p = {};
    p.vt = VT_BOOL;
    p.boolVal = VARIANT_TRUE;
    hr = store->SetValue(PKEY_AppUserModel_PreventPinning, p);
    if (FAILED(hr))
        return false;
    if (!g_dataDir.empty()) {
        b.iconPath = g_dataDir + L"\\" + guid + L".ico";
        bool saved = SaveGroupIcon(b.iconPath, b.icon);
        HRESULT iconHr = E_FAIL;
        if (saved) {
            std::wstring resource = b.iconPath + L",0";
            PROPVARIANT value{};
            value.vt = VT_LPWSTR;
            value.pwszVal = resource.data();
            iconHr =
                store->SetValue(PKEY_AppUserModel_RelaunchIconResource, value);
        }
        Wh_Log(L"phase=dock icon-file=%d relaunch-icon=%08X", saved,
               unsigned(iconHr));
    }
    return true;  // Window properties are immediately stored by SetValue.
}
void MoveProxy(Button& b) {
    // Transparent, click-through, bottom of the z-order, centered on the
    // group. The size is a fixed 3:2 (like a normal app window) instead of
    // the group's full bounds: DWM sizes the Alt+Tab card from the window's
    // aspect, and a full-screen-wide group made its card much shorter than
    // every other app's.
    const RECT& r = b.bounds;
    MONITORINFO mi{sizeof(mi)};
    const bool haveMonitor = GetMonitorInfoW(b.monitor, &mi);
    RECT area = haveMonitor ? mi.rcMonitor : RECT{0, 0, 1920, 1080};
    int width = 960, height = 640;
    if (r.right > r.left && r.bottom > r.top) {
        width = std::clamp(int(r.right - r.left), 480, 960);
        height = width * 2 / 3;
    }
    int x = (r.right > r.left ? (r.left + r.right) / 2
                              : (area.left + area.right) / 2) -
            width / 2;
    int y = (r.bottom > r.top ? (r.top + r.bottom) / 2
                              : (area.top + area.bottom) / 2) -
            height / 2;
    x = std::clamp(x, int(area.left),
                   std::max(int(area.left), int(area.right) - width));
    y = std::clamp(y, int(area.top),
                   std::max(int(area.top), int(area.bottom) - height));
    SetWindowPos(b.window, HWND_BOTTOM, x, y, width, height, SWP_NOACTIVATE);
}
HWND CreatePokeTab(const std::wstring& title,
                   HICON icon,
                   const std::wstring& iconPath,
                   ITaskbarList* list,
                   HINSTANCE instance) {
    HWND poke = CreateWindowExW(
        WS_EX_APPWINDOW | WS_EX_LAYERED | WS_EX_TRANSPARENT, kClass,
        title.c_str(), WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, 0,
        0, 1, 1, nullptr, nullptr, instance, nullptr);
    if (!poke)
        return nullptr;
    SetLayeredWindowAttributes(poke, 0, 0, LWA_ALPHA);
    GUID id{};
    wchar_t guid[40]{};
    if (SUCCEEDED(CoCreateGuid(&id)) &&
        StringFromGUID2(id, guid, ARRAYSIZE(guid))) {
        std::wstring appId = L"Windhawk.AppGroups.Poke.";
        appId += guid;
        ComPtr<IPropertyStore> store;
        if (SUCCEEDED(
                SHGetPropertyStoreForWindow(poke, IID_PPV_ARGS(&store))) &&
            store) {
            PROPVARIANT p{};
            p.vt = VT_LPWSTR;
            p.pwszVal = appId.data();
            store->SetValue(PKEY_AppUserModel_ID, p);
            p = {};
            p.vt = VT_BOOL;
            p.boolVal = VARIANT_TRUE;
            store->SetValue(PKEY_AppUserModel_PreventPinning, p);
            if (!iconPath.empty()) {
                std::wstring resource = iconPath + L",0";
                PROPVARIANT value{};
                value.vt = VT_LPWSTR;
                value.pwszVal = resource.data();
                store->SetValue(PKEY_AppUserModel_RelaunchIconResource, value);
            }
        }
    }
    SendMessageW(poke, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon));
    SendMessageW(poke, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
    ShowWindow(poke, SW_SHOWNOACTIVATE);
    if (FAILED(list->AddTab(poke))) {
        ShowWindow(poke, SW_HIDE);
        DestroyWindow(poke);
        return nullptr;
    }
    return poke;
}
struct PendingPoke {
    HWND window{};
    HICON icon{};
    ULONGLONG removeAt{};
    std::wstring iconPath;
};
std::vector<PendingPoke> g_pendingPokes;  // worker thread only
void Retire(Button& b, ITaskbarList* list, bool shuttingDown = false) {
    b.frames.clear();
    const bool wasAdded = b.added;
    b.added = false;
    if (b.pokeWindow) {
        list->DeleteTab(b.pokeWindow);
        ShowWindow(b.pokeWindow, SW_HIDE);
        DestroyWindow(b.pokeWindow);
        b.pokeWindow = nullptr;
    }
    if (b.window) {
        std::erase(g_proxies, b.window);
        list->DeleteTab(b.window);
        ShowWindow(b.window, SW_HIDE);
        DestroyWindow(b.window);
        b.window = nullptr;
    }
    // The dock only rescans when the button count changes, and a removal can
    // be missed the same way an addition was, leaving a grey stale icon.
    // Poke once more after the removal; keep the icon file until the poke
    // is gone so the dock never resolves a deleted .ico.
    bool keepIconFile = false;
    // No poke while shutting down: nothing would drain g_pendingPokes, the
    // leftover window would keep kClass registered past UnregisterClassW,
    // and the next load could not create group buttons.
    if (!shuttingDown && wasAdded && list &&
        g_macDock.load(std::memory_order_relaxed)) {
        HINSTANCE instance = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&Retire), &instance);
        HICON copy = b.icon ? CopyIcon(b.icon) : nullptr;
        HWND poke = CreatePokeTab(b.title, copy ? copy : b.icon, b.iconPath,
                                  list, instance);
        if (poke) {
            g_pendingPokes.push_back(
                {poke, copy, GetTickCount64() + 550, b.iconPath});
            keepIconFile = true;
            Wh_Log(L"phase=dock retire-poke title=%ls", b.title.c_str());
        } else if (copy)
            DestroyIcon(copy);
    }
    if (b.icon) {
        DestroyIcon(b.icon);
        b.icon = nullptr;
    }
    if (!keepIconFile && !b.iconPath.empty())
        DeleteFileW(b.iconPath.c_str());
}
bool MakeButton(Button& b,
                const Snapshot& snap,
                ITaskbarList* list,
                HINSTANCE instance) {
    b.members = snap.members;
    b.monitor = snap.monitor;
    b.title = GroupName(b.members);
    b.namedAt = GetTickCount64();
    b.icon = Composite(b.members);
    if (!b.icon) {
        Wh_Log(L"phase=taskbar compose-failed");
        return false;
    }
    // A transparent, click-through proxy is a real taskbar target. Size allows
    // the DWM iconic preview request without a visible custom UI.
    b.window = CreateWindowExW(
        WS_EX_APPWINDOW | WS_EX_LAYERED | WS_EX_TRANSPARENT, kClass,
        b.title.c_str(), WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, 0,
        0, 1, 1, nullptr, nullptr, instance, &b);
    if (!b.window)
        return false;
    if (!SetLayeredWindowAttributes(b.window, 0, 0, LWA_ALPHA) ||
        !SetProxyProperties(b))
        return false;
    SendMessageW(b.window, WM_SETICON, ICON_SMALL,
                 reinterpret_cast<LPARAM>(b.icon));
    SendMessageW(b.window, WM_SETICON, ICON_BIG,
                 reinterpret_cast<LPARAM>(b.icon));
    CaptureMembers(b);
    for (const auto& i : b.members)
        if (IsIconic(i.hwnd))
            b.iconic.insert(i);
    BOOL yes = TRUE;
    HRESULT force = DwmSetWindowAttribute(
        b.window, DWMWA_FORCE_ICONIC_REPRESENTATION, &yes, sizeof(yes));
    HRESULT iconic = DwmSetWindowAttribute(b.window, DWMWA_HAS_ICONIC_BITMAP,
                                           &yes, sizeof(yes));
    BOOL no = FALSE;
    DwmSetWindowAttribute(b.window, DWMWA_DISALLOW_PEEK, &no,
                          sizeof(no));  // peek shows our composite
    Wh_Log(L"phase=preview attributes force=%08X iconic=%08X", unsigned(force),
           unsigned(iconic));
    MoveProxy(b);
    ShowWindow(b.window, SW_SHOWNOACTIVATE);
    HRESULT hr = list->AddTab(b.window);
    b.added = SUCCEEDED(hr);
    b.createdAt = GetTickCount64();
    if (b.added)
        g_proxies.push_back(b.window);
    if (b.added) {
        // Read-only probe of the native group: if it resolves, the proxy can drive
        // it, so the member buttons can be hidden right away (no priming click).
        ComPtr<IUnknown> probe;
        HRESULT resolved = ResolveGroup(b.members, probe);
        b.verified = SUCCEEDED(resolved);
        Wh_Log(L"phase=taskbar create members=%u hr=%08X group-resolved=%08X",
               unsigned(b.members.size()), unsigned(hr), unsigned(resolved));
    } else
        Wh_Log(L"phase=taskbar create members=%u hr=%08X",
               unsigned(b.members.size()), unsigned(hr));
    return b.added;
}
// ---- Whole-group minimize and close -----------------------------------------
// Minimize: a member that the user minimizes (its own button, keyboard, ...)
// takes the rest of the group with it as soon as Windows reports it, through
// the same native group command the taskbar button uses. Individual member
// HWNDs are never minimized or closed-by-force here, which could dissolve the
// native Snap Group.
// Close: a member that disappears (destroyed) or is only hidden (apps that
// "close" to the tray) closes the rest of the group with WM_CLOSE, exactly
// like the group button does, so each app still asks to save its own work.
constexpr ULONGLONG kCascadeGuardMs = 800;  // after a native group command of this mod
constexpr ULONGLONG kHideConfirmMs = 150;   // hidden to the tray: must stay hidden this long
constexpr ULONGLONG kMinimizeThenHideMs = 1500;  // minimize-to-tray apps minimize first, then hide
constexpr ULONGLONG kCloseOnceMs = 30000;   // never ask the same window to close twice within this
constexpr ULONGLONG kClosingMs = 3000;

bool Closing(const Button& b, ULONGLONG now) {
    return now < b.closingUntil;
}

// A member was minimized by the user: minimize the others right now.
void CascadeMinimize(Button& b, HWND cause, ULONGLONG eventAt) {
    const ULONGLONG now = GetTickCount64();
    b.lastMinimizeAt = now;
    g_diag.minimizeEvents++;
    auto skip = [&](const wchar_t* why) {
        g_diag.minimizeIgnored++;
        Wh_Log(L"phase=member-minimize ignored reason=%ls hwnd=%p title=%ls",
               why, cause, b.title.c_str());
    };
    if (b.active)
        return skip(L"click-in-progress");
    if (Closing(b, now))
        return skip(L"closing");
    const ULONGLONG last = g_lastNativeAction.load(std::memory_order_relaxed);
    if (last && now - last < kCascadeGuardMs)
        return skip(L"own-native-action");  // this mod's own minimize/restore
    unsigned alive = 0, iconic = 0;
    for (const auto& i : b.members)
        if (Alive(i)) {
            alive++;
            if (IsIconic(i.hwnd))
                iconic++;
        }
    if (alive < 2 || !iconic || iconic == alive)
        return skip(iconic ? L"already-all-minimized" : L"not-minimized");
    b.partialSince = 0;
    const HRESULT hr = RunNative(b, true);
    SinkAllProxies();
    const ULONGLONG took = GetTickCount64() - eventAt;
    if (SUCCEEDED(hr))
        g_diag.minimizeCascades++;
    else
        g_diag.minimizeFailed++;
    g_diag.minimizeTotalMs += took;
    g_diag.minimizeMaxMs = std::max(g_diag.minimizeMaxMs, took);
    Wh_Log(
        L"phase=member-minimized source=event hr=%08X latency-ms=%llu minimized=%u/%u title=%ls",
        unsigned(hr), static_cast<unsigned long long>(took), iconic, alive,
        b.title.c_str());
}

enum class CloseState { None, Pending, Fire };
// Did the user close a member of this group? A destroyed window is final. A
// window that is only hidden has to stay hidden for kHideConfirmMs (apps
// briefly hide windows while they rebuild them) and must not be the tail of a
// minimize (minimize-to-tray apps). Only windows that were seen on screen
// count, so a group that was already half-hidden when found is left alone.
CloseState CheckMemberClosed(Button& b,
                             ULONGLONG now,
                             Identity* cause,
                             const wchar_t** how) {
    if (Closing(b, now)) {
        b.closedSince = 0;
        return CloseState::None;
    }
    bool destroyed = false, hidden = false;
    for (const auto& i : b.members) {
        if (!b.seenVisible.contains(i))
            continue;
        if (!Alive(i)) {
            destroyed = true;
            *cause = i;
            *how = L"destroyed";
        } else if (!destroyed && !IsWindowVisible(i.hwnd) &&
                   !IsIconic(i.hwnd)) {
            hidden = true;
            *cause = i;
            *how = L"hidden";
        }
    }
    if (destroyed) {
        b.closedSince = 0;
        return CloseState::Fire;
    }
    if (!hidden) {
        b.closedSince = 0;
        return CloseState::None;
    }
    if (b.lastMinimizeAt && now - b.lastMinimizeAt < kMinimizeThenHideMs) {
        b.closedSince = 0;  // a minimize that ended hidden, not a close
        return CloseState::None;
    }
    if (!b.closedSince) {
        b.closedSince = now;
        Wh_Log(L"phase=member-close pending how=hidden hwnd=%p title=%ls",
               cause->hwnd, b.title.c_str());
        return CloseState::Pending;
    }
    return now - b.closedSince >= kHideConfirmMs ? CloseState::Fire
                                                 : CloseState::Pending;
}
CloseState CheckMemberClosedIfEnabled(Button& b,
                                      ULONGLONG now,
                                      Identity* cause,
                                      const wchar_t** how) {
    if (!g_closeGroupWithMember.load(std::memory_order_relaxed)) {
        b.closedSince = 0;
        return CloseState::None;
    }
    return CheckMemberClosed(b, now, cause, how);
}
// One member is gone: ask the others to close, same as the group button does.
void CascadeClose(Button& b, const Identity& cause, const wchar_t* how) {
    const ULONGLONG now = GetTickCount64();
    const ULONGLONG waited = b.closedSince ? now - b.closedSince : 0;
    b.closedSince = 0;
    b.closingUntil = now + kClosingMs;
    // Same as CloseGroup: Windows activates "the next window" while members
    // close, and that is not a click on another group's button.
    g_lastNativeAction.store(now, std::memory_order_relaxed);
    unsigned posted = 0, skipped = 0;
    for (const auto& i : b.members) {
        if (i == cause || !Alive(i))
            continue;
        if (!IsWindowVisible(i.hwnd) && !IsIconic(i.hwnd))
            continue;  // already gone to the tray
        auto sent = g_closeSent.find(i.hwnd);
        if (sent != g_closeSent.end() && now - sent->second < kCloseOnceMs) {
            skipped++;
            continue;
        }
        g_closeSent[i.hwnd] = now;
        PostMessageW(i.hwnd, WM_CLOSE, 0, 0);
        posted++;
    }
    PruneCloseSent(now, kCloseOnceMs);
    SinkAllProxies();
    g_diag.closeCascades++;
    g_diag.closePosted += posted;
    g_diag.closeSkipped += skipped;
    g_diag.closeTotalMs += waited;
    g_diag.closeMaxMs = std::max(g_diag.closeMaxMs, waited);
    Wh_Log(
        L"phase=member-closed how=%ls cause=%p posted=%u skipped=%u confirm-ms=%llu title=%ls",
        how, cause.hwnd, posted, skipped,
        static_cast<unsigned long long>(waited), b.title.c_str());
}
// Acts on what the WinEvent hooks recorded since the last call.
void ProcessMemberEvents(ButtonMap& buttons) {
    if (g_memberEvents.empty())
        return;
    std::vector<MemberEvent> events;
    events.swap(g_memberEvents);
    for (const auto& e : events) {
        Button* owner = nullptr;
        for (auto& [key, b] : buttons)
            if (IsMember(*b, e.hwnd)) {
                owner = b.get();
                break;
            }
        if (!owner)
            continue;  // the group was already retired
        if (e.kind == MemberEventKind::Minimize) {
            CascadeMinimize(*owner, e.hwnd, e.at);
            continue;
        }
        g_diag.closeEvents++;
        Identity cause{};
        const wchar_t* how = L"";
        const CloseState state =
            CheckMemberClosedIfEnabled(*owner, GetTickCount64(), &cause, &how);
        if (state == CloseState::Fire)
            CascadeClose(*owner, cause, how);
        else if (state == CloseState::None)
            g_diag.closeIgnored++;
    }
}

// Per-tick maintenance of one button: monitor, minimized state and preview cache.
void UpdateButton(Button& b, const Snapshot& s, bool overTray, ULONGLONG now) {
    if (b.monitor != s.monitor) {
        b.monitor = s.monitor;
        MoveProxy(b);
    }
    std::set<Identity> iconic;
    for (const auto& i : b.members)
        if (Alive(i)) {
            if (IsIconic(i.hwnd))
                iconic.insert(i);
            if (IsWindowVisible(i.hwnd))
                b.seenVisible.insert(i);
        }
    {
        // Safety net for the destroy/hide events: a closed member is also
        // found here, on the regular scan.
        Identity cause{};
        const wchar_t* how = L"";
        if (CheckMemberClosedIfEnabled(b, now, &cause, &how) == CloseState::Fire) {
            CascadeClose(b, cause, how);
            return;
        }
    }
    // One member minimized by the user (keyboard, Win+D partial...) takes the
    // whole group with it. The partial state only has to persist briefly
    // (180 ms, checked every 80 ms) so the rest follows almost at once; the
    // cascade protection is the second condition: right after a command from
    // this mod, a transient partial state during the animation is ignored.
    if (!iconic.empty() && iconic.size() < b.members.size()) {
        if (!b.partialSince)
            b.partialSince = now;
        else if (now - b.partialSince >= 180 &&
                 now - g_lastNativeAction.load(std::memory_order_relaxed) >
                     800) {
            const ULONGLONG waited = now - b.partialSince;
            b.partialSince = 0;
            HRESULT hr = RunNative(b, true);
            Wh_Log(L"phase=member-minimized hr=%08X waited-ms=%llu title=%ls",
                   unsigned(hr), static_cast<unsigned long long>(waited),
                   b.title.c_str());
            SinkAllProxies();
        }
    } else
        b.partialSince = 0;
    if (iconic.empty() && now - b.namedAt >= 5000) {
        b.namedAt = now;
        auto name = GroupName(b.members);
        if (name != b.title) {
            b.title = std::move(name);
            SetWindowTextW(b.window, b.title.c_str());
        }
    }
    bool stateChanged = b.iconic != iconic;
    b.iconic = std::move(iconic);
    const RECT previousBounds = b.bounds;
    RefreshPositions(b);
    if (b.window && b.iconic.empty() &&
        (std::abs(b.bounds.left - previousBounds.left) > 4 ||
         std::abs(b.bounds.top - previousBounds.top) > 4 ||
         std::abs(b.bounds.right - previousBounds.right) > 4 ||
         std::abs(b.bounds.bottom - previousBounds.bottom) > 4))
        MoveProxy(b);
    if (stateChanged && !b.iconic.empty())
        SinkProxy(b);
    if (stateChanged ||
        (overTray && (!b.overTray || now - b.refreshedAt >= 3000))) {
        b.refreshedAt = now;
        DwmInvalidateIconicBitmaps(b.window);
    }
    b.overTray = overTray;
}

// ---- Saved groups ------------------------------------------------------------
constexpr DWORD kStoreMagic = 0x31534741;  // "AGS1"
constexpr unsigned kMaxSlots = 6, kMaxSaved = 32;
struct SavedGroup {
    wchar_t name[256]{};
    wchar_t device[CCHDEVICENAME]{};
    RECT work{};
    unsigned count = 0;
    Slot slots[kMaxSlots]{};
};
std::wstring StorePath() {
    return g_dataDir.empty() ? L"" : g_dataDir + L"\\grupos.dat";
}
std::vector<SavedGroup> LoadGroups() {
    std::vector<SavedGroup> out;
    HANDLE f = CreateFileW(StorePath().c_str(), GENERIC_READ, FILE_SHARE_READ,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return out;
    DWORD header[2]{}, n = 0;
    if (ReadFile(f, header, sizeof(header), &n, nullptr) &&
        n == sizeof(header) && header[0] == kStoreMagic &&
        header[1] <= kMaxSaved) {
        for (DWORD k = 0; k < header[1]; k++) {
            auto g = std::make_unique<SavedGroup>();
            if (!ReadFile(f, g.get(), sizeof(SavedGroup), &n, nullptr) ||
                n != sizeof(SavedGroup))
                break;
            if (g->count < 2 || g->count > kMaxSlots)
                continue;
            g->name[255] = 0;
            g->device[CCHDEVICENAME - 1] = 0;
            for (auto& s : g->slots) {
                s.app[511] = 0;
                s.exe[1023] = 0;
            }
            out.push_back(*g);
        }
    }
    CloseHandle(f);
    return out;
}
bool StoreGroups(const std::vector<SavedGroup>& groups) {
    const auto path = StorePath();
    if (path.empty())
        return false;
    const auto temp = path + L".tmp";
    HANDLE f = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return false;
    DWORD header[2]{kStoreMagic, DWORD(groups.size())}, n = 0;
    bool ok = WriteFile(f, header, sizeof(header), &n, nullptr) &&
              n == sizeof(header);
    for (const auto& g : groups)
        ok = ok && WriteFile(f, &g, sizeof(g), &n, nullptr) && n == sizeof(g);
    ok = ok && FlushFileBuffers(f);
    CloseHandle(f);
    if (ok)
        ok = !!MoveFileExW(temp.c_str(), path.c_str(),
                           MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
    if (!ok)
        DeleteFileW(temp.c_str());
    return ok;
}
// Same set of apps = same saved group, regardless of order or window position.
template <class It>
std::wstring Signature(It first, It last) {
    std::vector<std::wstring> keys;
    for (; first != last; ++first)
        keys.push_back(AppKey(*first));
    std::sort(keys.begin(), keys.end());
    std::wstring out;
    for (const auto& k : keys)
        out += k + L"\n";
    return out;
}
std::wstring Signature(const SavedGroup& g) {
    return Signature(g.slots, g.slots + g.count);
}
bool CaptureLayout(Button& b, SavedGroup& g) {
    RefreshPositions(b);
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (b.members.size() > kMaxSlots || !GetMonitorInfoW(b.monitor, &mi))
        return false;
    g.work = mi.rcWork;
    lstrcpynW(g.device, mi.szDevice, CCHDEVICENAME);
    lstrcpynW(g.name, b.title.c_str(), 256);
    for (const auto& i : b.members) {
        auto it = b.positions.find(i);
        auto& slot = g.slots[g.count];
        if (!Alive(i) || it == b.positions.end() || !Identify(i.hwnd, slot))
            return false;
        slot.box = it->second;
        g.count++;
    }
    return g.count >= 2;
}

struct Restore {
    SavedGroup group;
    ULONGLONG start = 0, deadline = 0, stableSince = 0, lastLaunch = 0;
    int launchTries = 0;
    HWND stable[kMaxSlots]{};
    bool launched = false;
};
struct Find {
    const SavedGroup* group;
    IVirtualDesktopManager* desktops;
    const std::set<HWND>*
        claimed;  // windows already used by another restored group
    HWND found[kMaxSlots]{};
};
BOOL CALLBACK FindMembers(HWND h, LPARAM data) {
    auto& r = *reinterpret_cast<Find*>(data);
    if (!IsWindowVisible(h) || r.claimed->contains(h))
        return TRUE;
    BOOL current = TRUE;
    if (r.desktops &&
        SUCCEEDED(r.desktops->IsWindowOnCurrentVirtualDesktop(h, &current)) &&
        !current)
        return TRUE;
    Slot s{};
    if (!Identify(h, s))
        return TRUE;
    const auto key = AppKey(s);
    for (unsigned j = 0; j < r.group->count; j++) {
        if (r.found[j] || AppKey(r.group->slots[j]) != key)
            continue;
        // Accept a matching window even if it is still settling (cloaked
        // splash, no title yet) as long as it is a real sized window.
        RECT rect{};
        GetWindowRect(h, &rect);
        if (IsAppWindow(h) ||
            (rect.right - rect.left >= 80 && rect.bottom - rect.top >= 60))
            r.found[j] = h;
        break;
    }
    return TRUE;
}
void Launch(const Slot& s, int attempt = 0) {
    // Rotate launch routes on retries: some packaged apps (ChatGPT) ignore
    // one route when another app from the group is already running.
    INT_PTR result = 0;
    const wchar_t* route = L"none";
    const std::wstring target = std::wstring(L"shell:AppsFolder\\") + s.app;
    if (attempt % 3 == 0 && s.app[0] && !StartMenuName(s.app).empty()) {
        route = L"appsfolder";
        result = reinterpret_cast<INT_PTR>(ShellExecuteW(
            nullptr, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL));
        if (result > 32) {
            Wh_Log(L"phase=restore launch route=%ls result=%lld app=%ls", route,
                   static_cast<long long>(result), s.app);
            return;
        }
    }
    if (attempt % 3 != 2 && s.exe[0]) {
        route = L"exe";
        result = reinterpret_cast<INT_PTR>(ShellExecuteW(
            nullptr, L"open", s.exe, nullptr, nullptr, SW_SHOWNORMAL));
        if (result > 32) {
            Wh_Log(L"phase=restore launch route=%ls result=%lld exe=%ls", route,
                   static_cast<long long>(result), s.exe);
            return;
        }
    }
    if (s.app[0]) {
        route = L"explorer-appsfolder";
        result = reinterpret_cast<INT_PTR>(
            ShellExecuteW(nullptr, L"open", L"explorer.exe", target.c_str(),
                          nullptr, SW_SHOWNORMAL));
    }
    Wh_Log(L"phase=restore launch route=%ls result=%lld app=%ls exe=%ls", route,
           static_cast<long long>(result), s.app, s.exe);
}
bool Stopping() {
    return WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT;
}
// Keeps proxies and hooks responsive while the snap animation runs.
void Pump(DWORD ms) {
    // A restore can outlast the Alt+Tab filter's freshness window; the proxy
    // groups have not changed while Arrange runs, so keep them published.
    {
        std::lock_guard lock(g_groupsMutex);
        if (!g_proxyGroups.empty())
            g_publishedAt = GetTickCount64();
    }
    const ULONGLONG end = GetTickCount64() + ms;
    while (WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) {
        const ULONGLONG now = GetTickCount64();
        if (now >= end)
            break;
        if (MsgWaitForMultipleObjects(1, &g_stop, FALSE, DWORD(end - now),
                                      QS_ALLINPUT) == WAIT_OBJECT_0)
            break;
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
    }
}
void SendKey(WORD vk, bool up) {
    INPUT in{};
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = vk;
    const bool extended = vk == VK_LWIN || vk == VK_LEFT || vk == VK_RIGHT ||
                          vk == VK_UP || vk == VK_DOWN;
    in.ki.dwFlags =
        (up ? KEYEVENTF_KEYUP : 0) | (extended ? KEYEVENTF_EXTENDEDKEY : 0);
    SendInput(1, &in, sizeof(in));
}
bool Focus(HWND h) {
    for (int attempt = 0; attempt < 3 && GetForegroundWindow() != h;
         attempt++) {
        // No AttachThreadInput (a hung foreground app would stall the worker)
        // and no Alt tap (it activates classic Win32 menu bars). An empty
        // input event before retrying lifts the foreground lock instead.
        if (attempt) {
            INPUT input{};
            SendInput(1, &input, sizeof(INPUT));
        }
        BringWindowToTop(h);
        SetForegroundWindow(h);
        for (int k = 0; k < 20 && GetForegroundWindow() != h; k++)
            Pump(30);
    }
    return GetForegroundWindow() == h;
}
// The Snap Assist host lives in the shell process (this process: the worker
// only runs there) and is a XAML/CoreWindow popup, never a regular app
// window, a folder window, the taskbar, the desktop or one of our windows.
// Restore input (clicks, Enter, Escape) is only ever sent while this holds.
bool IsSnapAssistHost(HWND h) {
    if (!h || !IsWindowVisible(h))
        return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId())
        return false;
    wchar_t cls[96]{};
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, L"Shell_TrayWnd") ||
        !wcscmp(cls, L"Shell_SecondaryTrayWnd") || !wcscmp(cls, L"Progman") ||
        !wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"CabinetWClass") ||
        !wcscmp(cls, L"ExploreWClass") || !wcscmp(cls, kClass) ||
        !wcscmp(cls, kTrayClass))
        return false;
    if (!wcscmp(cls, L"MultitaskingViewFrame"))
        return true;
    const LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    return wcsstr(cls, L"Xaml") || wcsstr(cls, L"CoreWindow") ||
           wcsstr(cls, L"Shell") ||
           (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE));
}
bool WinArrow(HWND h, WORD arrow, bool dismissAssist = true) {
    if (WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT || !Focus(h))
        return false;  // never snap whatever else happens to be focused
    SendKey(VK_LWIN, false);
    SendKey(arrow, false);
    SendKey(arrow, true);
    SendKey(VK_LWIN, true);
    // Wait for the snap (or Snap Assist) instead of a fixed 650 ms.
    for (int k = 0; k < 36; k++) {
        Pump(25);
        HWND front = GetForegroundWindow();
        if (front != h && IsSnapAssistHost(front))
            break;  // Snap Assist is up
    }
    if (dismissAssist && !Stopping()) {
        HWND front = GetForegroundWindow();
        if (front != h && IsSnapAssistHost(front)) {
            SendKey(VK_ESCAPE, false);
            SendKey(VK_ESCAPE, true);
            Pump(120);
        }
    }
    return true;
}
void ClickAt(int x, int y) {
    POINT cursor{};
    GetCursorPos(&cursor);
    SetCursorPos(x, y);
    INPUT in[2]{};
    in[0].type = INPUT_MOUSE;
    in[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    in[1].type = INPUT_MOUSE;
    in[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
    SendInput(2, in, sizeof(INPUT));
    Pump(35);
    SetCursorPos(cursor.x, cursor.y);
}
bool PlacedInZone(HWND target, const RECT& zone) {
    const RECT placed = VisibleRect(target);
    return std::abs(int(placed.left - zone.left)) < 48 &&
           std::abs(int((placed.right - placed.left) -
                        (zone.right - zone.left))) < 64;
}
struct AssistSearch {
    RECT zone{};
    HWND target{};
    std::vector<HWND> roots;
};
BOOL CALLBACK FindAssistRoots(HWND h, LPARAM data) {
    auto& search = *reinterpret_cast<AssistSearch*>(data);
    if (h == search.target || !IsWindowVisible(h))
        return TRUE;
    // Only the Snap Assist host in the shell process is a UIA root. Another
    // process's foreground window is never used: its elements can carry a
    // name matching the target title (a browser tab, a document) and would
    // receive the click instead.
    if (!IsSnapAssistHost(h))
        return TRUE;
    RECT r{};
    if (!GetWindowRect(h, &r))
        return TRUE;
    RECT overlap{};
    if (!IntersectRect(&overlap, &r, &search.zone))
        return TRUE;
    const long zoneArea = (search.zone.right - search.zone.left) *
                          (search.zone.bottom - search.zone.top);
    const long overlapArea =
        (overlap.right - overlap.left) * (overlap.bottom - overlap.top);
    if (zoneArea > 0 && overlapArea * 4 >= zoneArea)
        search.roots.push_back(h);
    return TRUE;
}
int AssistNameScore(const std::wstring& name,
                    const std::wstring& title,
                    const std::wstring& app) {
    if (name.empty())
        return 0;
    const std::wstring n = Lower(name), t = Lower(title), a = Lower(app);
    if (n == t)
        return 100;
    if (n.find(t) != std::wstring::npos)
        return 85;
    if (t.find(n) != std::wstring::npos && n.size() >= 4)
        return 65;
    if (!a.empty() && n == a)
        return 75;
    if (!a.empty() && n.find(a) != std::wstring::npos)
        return 70;
    return 0;
}
// Pick `target` from the Snap Assist thumbnails. This pick is the step that
// makes Windows create the Snap Group; snapping each window alone does not.
// Strategy: find the assist window wherever it is (it is not always the
// foreground window), click the thumbnail whose UIA name matches the window
// title or app name, and fall back to keyboard navigation reading the
// focused thumbnail's name before pressing Enter.
bool PickFromSnapAssist(HWND target, const RECT& zone) {
    wchar_t text[512]{};
    GetWindowTextW(target, text, ARRAYSIZE(text));
    const std::wstring title = text, app = AppName(target);
    if (!g_uia)
        CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(&g_uia));
    bool assistSeen = false;
    const ULONGLONG deadline = GetTickCount64() + 2000;
    while (GetTickCount64() < deadline &&
           WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) {
        AssistSearch search{zone, target, {}};
        EnumWindows(FindAssistRoots, reinterpret_cast<LPARAM>(&search));
        if (!search.roots.empty())
            assistSeen = true;
        if (g_uia)
            for (HWND rootWindow : search.roots) {
                ComPtr<IUIAutomationElement> root;
                if (FAILED(g_uia->ElementFromHandle(rootWindow, &root)) ||
                    !root)
                    continue;
                ComPtr<IUIAutomationCondition> all;
                ComPtr<IUIAutomationElementArray> elements;
                if (FAILED(g_uia->CreateTrueCondition(&all)) || !all ||
                    FAILED(root->FindAll(TreeScope_Descendants, all.Get(),
                                         &elements)) ||
                    !elements)
                    continue;
                int total = 0;
                elements->get_Length(&total);
                RECT best{};
                int bestScore = 0;
                long bestArea = 0;
                for (int k = 0; k < total; k++) {
                    ComPtr<IUIAutomationElement> element;
                    if (FAILED(elements->GetElement(k, &element)) || !element)
                        continue;
                    RECT r{};
                    if (FAILED(element->get_CurrentBoundingRectangle(&r)))
                        continue;
                    const long w = r.right - r.left, h = r.bottom - r.top;
                    const int cx = int(r.left + w / 2), cy = int(r.top + h / 2);
                    if (w < 70 || h < 40)
                        continue;
                    if (cx < zone.left - 40 || cx > zone.right + 40 ||
                        cy < zone.top - 40 || cy > zone.bottom + 40)
                        continue;
                    BSTR name = nullptr;
                    std::wstring nameText;
                    if (SUCCEEDED(element->get_CurrentName(&name)) && name)
                        nameText = name;
                    if (name)
                        SysFreeString(name);
                    const int score = AssistNameScore(nameText, title, app);
                    if (score > bestScore ||
                        (score == bestScore && score > 0 && w * h > bestArea)) {
                        bestScore = score;
                        bestArea = w * h;
                        best = r;
                    }
                }
                if (bestScore >= 60 && !Stopping() &&
                    IsSnapAssistHost(rootWindow)) {
                    Wh_Log(L"phase=restore assist-pick score=%d title=%ls",
                           bestScore, title.c_str());
                    ClickAt(int((best.left + best.right) / 2),
                            int((best.top + best.bottom) / 2));
                    for (int k = 0; k < 32; k++) {
                        Pump(25);
                        if (PlacedInZone(target, zone))
                            return true;
                    }
                    Wh_Log(L"phase=restore assist-pick-missed title=%ls",
                           title.c_str());
                    return false;
                }
            }
        Pump(70);
    }
    if (!assistSeen) {
        HWND front = GetForegroundWindow();
        DWORD pid = 0;
        GetWindowThreadProcessId(front, &pid);
        wchar_t cls[96]{};
        if (front)
            GetClassNameW(front, cls, ARRAYSIZE(cls));
        Wh_Log(
            L"phase=restore assist-not-seen front-class=%ls front-pid=%lu title=%ls",
            cls, pid, title.c_str());
        // The keyboard below only runs while the foreground window is the
        // Snap Assist host; otherwise no key is sent anywhere.
    }
    // Keyboard fallback: walk the thumbnails, reading the focused name.
    // Arrange primed the MRU order (target focused just before the first
    // window), so the first thumbnail should already be the target.
    if (g_uia)
        for (int step = 0; step < 16 && !Stopping() &&
                           IsSnapAssistHost(GetForegroundWindow());
             step++) {
            ComPtr<IUIAutomationElement> focused;
            if (FAILED(g_uia->GetFocusedElement(&focused)) || !focused)
                break;
            RECT r{};
            BSTR name = nullptr;
            std::wstring nameText;
            if (SUCCEEDED(focused->get_CurrentBoundingRectangle(&r)) &&
                SUCCEEDED(focused->get_CurrentName(&name)) && name)
                nameText = name;
            if (name)
                SysFreeString(name);
            const int cx = int((r.left + r.right) / 2),
                      cy = int((r.top + r.bottom) / 2);
            const bool inZone = r.right - r.left >= 70 &&
                                r.bottom - r.top >= 40 &&
                                cx >= zone.left - 40 && cx <= zone.right + 40 &&
                                cy >= zone.top - 40 && cy <= zone.bottom + 40;
            Wh_Log(L"phase=restore assist-focus step=%d name=%ls in-zone=%d",
                   step, nameText.c_str(), inZone);
            if (!inZone) {
                // Enter with no focused thumbnail name, only while the Snap
                // Assist host is in the foreground (checked by the loop): then
                // it can only be the assist's selected thumbnail.
                HWND front = GetForegroundWindow();
                if (step == 0 && SnapAssistEnabled() &&
                    IsSnapAssistHost(front)) {
                    Wh_Log(L"phase=restore assist-blind-enter title=%ls",
                           title.c_str());
                    SendKey(VK_RETURN, false);
                    SendKey(VK_RETURN, true);
                    for (int k = 0; k < 32; k++) {
                        Pump(25);
                        if (PlacedInZone(target, zone))
                            return true;
                    }
                }
                break;
            }
            if (AssistNameScore(nameText, title, app) >= 60 ||
                (step == 0 && nameText.empty())) {
                SendKey(VK_RETURN, false);
                SendKey(VK_RETURN, true);
                for (int k = 0; k < 32; k++) {
                    Pump(25);
                    if (PlacedInZone(target, zone))
                        return true;
                }
                Wh_Log(L"phase=restore assist-enter-missed title=%ls",
                       title.c_str());
                return false;
            }
            SendKey(VK_RIGHT, false);
            SendKey(VK_RIGHT, true);
            Pump(110);
        }
    Wh_Log(L"phase=restore assist-pick-failed title=%ls", title.c_str());
    return false;
}
struct Display {
    const wchar_t* device;
    RECT work;
};
BOOL CALLBACK FindDisplay(HMONITOR h, HDC, LPRECT, LPARAM data) {
    auto& r = *reinterpret_cast<Display*>(data);
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(h, &mi) && !_wcsicmp(mi.szDevice, r.device)) {
        r.work = mi.rcWork;
        return FALSE;
    }
    return TRUE;
}
void MoveVisible(HWND h, const RECT& r) {
    RECT outer{};
    GetWindowRect(h, &outer);
    const RECT inner = VisibleRect(h);
    SetWindowPos(h, nullptr, r.left - (inner.left - outer.left),
                 r.top - (inner.top - outer.top),
                 r.right - r.left + (outer.right - outer.left) -
                     (inner.right - inner.left),
                 r.bottom - r.top + (outer.bottom - outer.top) -
                     (inner.bottom - inner.top),
                 SWP_NOACTIVATE | SWP_NOZORDER);
}
// Eases every window from where it is to its slot in one short animation
// (all windows together, time based, ease-out so it starts fast and settles),
// then applies the exact final rectangle with MoveVisible as before. Used only
// for layouts that are positioned, not snapped, so no native group is at stake.
template <class Zone>
void AnimateVisible(const HWND* windows, unsigned count, const Zone& zoneOf) {
    constexpr ULONGLONG kMoveMs = 150;
    struct Item {
        HWND h;
        RECT from, to;  // outer rectangles
    };
    std::vector<Item> items;
    for (unsigned j = 0; j < count; j++) {
        HWND h = windows[j];
        RECT outer{}, inner{};
        if (!GetWindowRect(h, &outer))
            continue;
        inner = VisibleRect(h);
        const RECT r = zoneOf(j);
        items.push_back(
            {h, outer,
             RECT{r.left - (inner.left - outer.left),
                  r.top - (inner.top - outer.top),
                  r.right + (outer.right - inner.right),
                  r.bottom + (outer.bottom - inner.bottom)}});
    }
    const ULONGLONG begin = GetTickCount64();
    unsigned frames = 0;
    for (;;) {
        const ULONGLONG elapsed = GetTickCount64() - begin;
        if (elapsed >= kMoveMs || Stopping())
            break;
        const double p = double(elapsed) / kMoveMs;
        const double e = 1 - (1 - p) * (1 - p) * (1 - p);  // cubic ease-out
        auto lerp = [&](LONG a, LONG b) { return a + LONG(std::lround((b - a) * e)); };
        for (const auto& it : items) {
            const LONG l = lerp(it.from.left, it.to.left),
                       t = lerp(it.from.top, it.to.top),
                       r = lerp(it.from.right, it.to.right),
                       b = lerp(it.from.bottom, it.to.bottom);
            // Async: a window that is busy never stalls the animation.
            SetWindowPos(it.h, nullptr, l, t, r - l, b - t,
                         SWP_NOACTIVATE | SWP_NOZORDER | SWP_ASYNCWINDOWPOS);
        }
        frames++;
        Pump(8);
    }
    for (unsigned j = 0; j < count; j++)
        MoveVisible(windows[j], zoneOf(j));
    Wh_Log(L"phase=restore move-animation windows=%u frames=%u total-ms=%llu",
           count, frames,
           static_cast<unsigned long long>(GetTickCount64() - begin));
}
// Returns true when every window was snapped with Win+arrows (which is what makes
// Windows create the group). Other layouts are only positioned.
bool Arrange(const SavedGroup& g, const HWND* windows) {
    if (Stopping())
        return false;
    Display display{g.device, {}};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &display.work, 0);
    EnumDisplayMonitors(nullptr, nullptr, FindDisplay,
                        reinterpret_cast<LPARAM>(&display));
    const RECT a = g.work, t = display.work;
    const double aw = a.right - a.left, ah = a.bottom - a.top;
    const int tw = t.right - t.left, th = t.bottom - t.top;
    if (aw <= 0 || ah <= 0)
        return false;
    bool snappable = tw > th;
    for (unsigned j = 0; j < g.count; j++) {
        const RECT& p = g.slots[j].box;
        const double wf = (p.right - p.left) / aw, hf = (p.bottom - p.top) / ah;
        Wh_Log(L"phase=restore layout slot=%u wf=%.3f hf=%.3f", j, wf, hf);
        snappable &=
            wf > 0.42 && wf < 0.58 && (hf > 0.9 || (hf > 0.42 && hf < 0.58));
    }
    bool twoColumns = false;
    unsigned leftSlot = 0;
    if (g.count == 2 && tw > th) {
        const RECT& p0 = g.slots[0].box;
        const RECT& p1 = g.slots[1].box;
        leftSlot = (p0.left + p0.right) < (p1.left + p1.right) ? 0 : 1;
        const RECT& leftBox = g.slots[leftSlot].box;
        const RECT& rightBox = g.slots[1 - leftSlot].box;
        twoColumns = (leftBox.bottom - leftBox.top) / ah > 0.75 &&
                     (rightBox.bottom - rightBox.top) / ah > 0.75 &&
                     std::abs(int(leftBox.right - rightBox.left)) < 64 &&
                     (leftBox.right - leftBox.left) / aw > 0.2 &&
                     (rightBox.right - rightBox.left) / aw > 0.2;
    }
    if (twoColumns)
        snappable = true;
    Wh_Log(L"phase=restore layout snappable=%d two-columns=%d", snappable,
           twoColumns);
    auto zoneOf = [&](unsigned j) {
        if (twoColumns) {
            const bool left = j == leftSlot;
            return RECT{left ? t.left : t.left + tw / 2, t.top,
                        left ? t.left + tw / 2 : t.right, t.bottom};
        }
        const RECT& p = g.slots[j].box;
        return RECT{t.left + int((p.left - a.left) * tw / aw),
                    t.top + int((p.top - a.top) * th / ah),
                    t.left + int((p.right - a.left) * tw / aw),
                    t.top + int((p.bottom - a.top) * th / ah)};
    };
    for (unsigned j = 0; j < g.count; j++)
        if (IsIconic(windows[j]) || IsZoomed(windows[j])) {
            ShowWindow(windows[j], SW_RESTORE);
            Pump(150);
        }
    if (!snappable) {
        AnimateVisible(windows, g.count, zoneOf);
        return false;
    }
    // Screen order, so Snap Assist zones are filled in the order it offers.
    std::vector<unsigned> order(g.count);
    for (unsigned j = 0; j < g.count; j++)
        order[j] = j;
    std::sort(order.begin(), order.end(), [&](unsigned x, unsigned y) {
        const RECT& px = g.slots[x].box;
        const RECT& py = g.slots[y].box;
        if (std::abs(int(px.left - py.left)) > 40)
            return px.left < py.left;
        return px.top < py.top;
    });
    auto snapAlone = [&](unsigned j) {
        HWND h = windows[j];
        const RECT& p = g.slots[j].box;
        // Start floating in the middle of the saved monitor, so the arrows are predictable.
        SetWindowPos(h, HWND_TOP, t.left + tw / 5, t.top + th / 5, tw * 3 / 5,
                     th * 3 / 5, SWP_NOACTIVATE);
        Pump(60);
        const bool left = (p.left + p.right) / 2.0 - a.left < aw / 2;
        bool ok = WinArrow(h, left ? VK_LEFT : VK_RIGHT, false);
        if ((p.bottom - p.top) / ah < 0.75) {
            const bool top = (p.top + p.bottom) / 2.0 - a.top < ah / 2;
            ok &= WinArrow(h, top ? VK_UP : VK_DOWN, false);
        }
        return ok;
    };
    for (size_t k = order.size(); k-- > 1;) {
        Focus(windows[order[k]]);
        Pump(40);
    }
    bool ok = snapAlone(order[0]);
    bool picked = false;
    for (size_t k = 1; k < order.size(); k++) {
        const unsigned j = order[k];
        if (PickFromSnapAssist(windows[j], zoneOf(j))) {
            picked = true;
            continue;
        }
        // No assist pick (setting off, title mismatch...): dismiss the
        // assist if it is up and snap it alone. Positioned right, but maybe
        // not grouped; the caller verifies and retries once. Escape is only
        // sent to the Snap Assist host, never to whatever is in front.
        if (Stopping())
            return false;
        if (IsSnapAssistHost(GetForegroundWindow())) {
            SendKey(VK_ESCAPE, false);
            SendKey(VK_ESCAPE, true);
            Pump(90);
        }
        ok &= snapAlone(j);
        if (k + 1 < order.size()) {  // leave assist up for the next pick
            HWND front = GetForegroundWindow();
            DWORD pid = 0;
            GetWindowThreadProcessId(front, &pid);
            if (front == windows[j] || pid != GetCurrentProcessId())
                ok = false;
        }
    }
    const bool inHalves =
        twoColumns &&
        std::abs(int(VisibleRect(windows[leftSlot]).right) -
                 (t.left + tw / 2)) < 64 &&
        std::abs(int(VisibleRect(windows[1 - leftSlot]).left) -
                 (t.left + tw / 2)) < 64;
    if (twoColumns && (picked || inHalves)) {
        // Group formed at halves; drag the shared divider to the saved
        // split, which keeps the native group (unlike resizing a window).
        // The grab zone is a few pixels wide, so try offsets around the
        // boundary and verify the left window actually reached the split.
        const RECT& leftBox = g.slots[leftSlot].box;
        const int to = t.left + int((leftBox.right - a.left) * tw / aw);
        HWND leftWindow = windows[leftSlot];
        if (std::abs(to - int(VisibleRect(leftWindow).right)) > 24) {
            POINT cursor{};
            GetCursorPos(&cursor);
            const int y = t.top + th / 2;
            for (int attempt = 0; attempt < 4 && !Stopping(); attempt++) {
                const int from = int(VisibleRect(leftWindow).right);
                if (std::abs(to - from) <= 24)
                    break;
                const int grab = from + (attempt == 1   ? -3
                                         : attempt == 2 ? 3
                                         : attempt == 3 ? -6
                                                        : 0);
                Wh_Log(
                    L"phase=restore divider-drag attempt=%d from=%d grab=%d to=%d",
                    attempt, from, grab, to);
                const ULONGLONG dragStart = GetTickCount64();
                SetCursorPos(grab, y);
                Pump(70);
                INPUT in{};
                in.type = INPUT_MOUSE;
                in.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
                SendInput(1, &in, sizeof(in));
                Pump(60);
                // One continuous, accelerated glide (smoothstep over a fixed
                // time) instead of twelve 50 ms stops. Time based, so it
                // takes the same ~170 ms whatever the timer resolution is.
                constexpr ULONGLONG kGlideMs = 170;
                const ULONGLONG glideStart = GetTickCount64();
                unsigned moves = 0;
                for (;;) {
                    const ULONGLONG elapsed = GetTickCount64() - glideStart;
                    const double p = elapsed >= kGlideMs
                                         ? 1.0
                                         : double(elapsed) / kGlideMs;
                    const double e = p * p * (3 - 2 * p);
                    SetCursorPos(grab + int(std::lround((to - grab) * e)), y);
                    moves++;
                    if (p >= 1.0 || Stopping())
                        break;
                    Pump(8);
                }
                Pump(40);
                in.mi.dwFlags = MOUSEEVENTF_LEFTUP;
                SendInput(1, &in, sizeof(in));
                Pump(130);
                Wh_Log(
                    L"phase=restore divider-drag result right=%ld moves=%u glide-ms=%llu drag-ms=%llu",
                    VisibleRect(leftWindow).right, moves,
                    static_cast<unsigned long long>(GetTickCount64() -
                                                    glideStart),
                    static_cast<unsigned long long>(GetTickCount64() -
                                                    dragStart));
            }
            SetCursorPos(cursor.x, cursor.y);
        }
    }
    return ok;
}

// ---- Tray icon ---------------------------------------------------------------
constexpr UINT kTrayMessage = WM_APP + 62;
constexpr UINT kTrayId = 1;
std::atomic<HWND> g_trayWindow{nullptr};
// Monochrome glyph (two stacked windows) drawn at the taskbar's DPI, white on a
// dark taskbar and black on a light one, like the system icons.
HICON TrayIcon() {
    const UINT dpi = GetDpiForWindow(FindWindowW(L"Shell_TrayWnd", nullptr));
    const int side =
        std::max(16, GetSystemMetricsForDpi(SM_CXSMICON, dpi ? dpi : 96));
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), side, -side, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP color =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP mask = CreateBitmap(side, side, 1, 1, nullptr);
    HICON icon = nullptr;
    if (color && mask) {
        // Rounded rectangle test on a 16x16 design grid.
        auto inside = [](float x, float y, float x0, float y0, float x1,
                         float y1, float r) {
            if (x < x0 || x > x1 || y < y0 || y > y1)
                return false;
            const float dx = x - std::clamp(x, x0 + r, x1 - r),
                        dy = y - std::clamp(y, y0 + r, y1 - r);
            return dx * dx + dy * dy <= r * r;
        };
        const uint32_t rgb = LightTaskbar() ? 0u : 0xffffffu;
        auto* px = static_cast<uint32_t*>(bits);
        for (int y = 0; y < side; y++)
            for (int x = 0; x < side; x++) {
                unsigned hits = 0;
                for (int sy = 0; sy < 4; sy++)
                    for (int sx = 0; sx < 4; sx++) {
                        const float u = (x + (sx + .5f) / 4) * 16 / side,
                                    v = (y + (sy + .5f) / 4) * 16 / side;
                        const bool front = inside(u, v, 5, 5.5f, 15, 14.5f, 2);
                        const bool back =
                            inside(u, v, 1, 1.5f, 11, 10.5f, 2) &&
                            !inside(u, v, 2.2f, 2.7f, 9.8f, 9.3f, 1) &&
                            !inside(u, v, 3.8f, 4.3f, 16.2f, 15.7f, 3);
                        hits += front || back;
                    }
                px[y * side + x] = ((hits * 255 / 16) << 24) | rgb;
            }
        ICONINFO ii{TRUE, 0, 0, mask, color};
        icon = CreateIconIndirect(&ii);
    }
    if (color)
        DeleteObject(color);
    if (mask)
        DeleteObject(mask);
    return icon;
}
NOTIFYICONDATAW TrayData(HWND h) {
    NOTIFYICONDATAW d{};
    d.cbSize = sizeof(d);
    d.hWnd = h;
    d.uID = kTrayId;
    return d;
}
void AddTray(HWND h, HICON icon) {
    auto d = TrayData(h);
    d.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    d.uCallbackMessage = kTrayMessage;
    d.hIcon = icon;
    lstrcpynW(d.szTip,
              Tr(L"AppGroups: salvar e abrir grupos",
                 L"AppGroups: save and open groups"),
              ARRAYSIZE(d.szTip));
    Shell_NotifyIconW(NIM_ADD, &d);
}
void Notify(const std::wstring& text) {
    HWND h = g_trayWindow.load();
    if (!h)
        return;
    auto d = TrayData(h);
    d.uFlags = NIF_INFO;
    d.dwInfoFlags = NIIF_INFO | NIIF_RESPECT_QUIET_TIME;
    lstrcpynW(d.szInfoTitle, L"AppGroups", ARRAYSIZE(d.szInfoTitle));
    lstrcpynW(d.szInfo, text.c_str(), ARRAYSIZE(d.szInfo));
    Shell_NotifyIconW(NIM_MODIFY, &d);
}
struct Tray {
    HWND window = nullptr;
    HICON icon = nullptr;
    UINT taskbarCreated = 0;
    bool clicked = false;
};
LRESULT CALLBACK TrayProc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    auto* t = reinterpret_cast<Tray*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        t = static_cast<Tray*>(
            reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(t));
    }
    if (t) {
        // The menu opens from the worker loop, never from inside this callback.
        if (msg == kTrayMessage) {
            if (LOWORD(l) == WM_LBUTTONUP || LOWORD(l) == WM_RBUTTONUP)
                t->clicked = true;
            return 0;
        }
        if (msg == t->taskbarCreated && msg) {
            AddTray(h, t->icon);
            return 0;
        }
        // Redraw the icon when the theme or the display scale changes.
        if ((msg == WM_SETTINGCHANGE && l &&
             !wcscmp(reinterpret_cast<const wchar_t*>(l),
                     L"ImmersiveColorSet")) ||
            msg == WM_DISPLAYCHANGE) {
            if (HICON icon = TrayIcon()) {
                auto d = TrayData(h);
                d.uFlags = NIF_ICON;
                d.hIcon = icon;
                Shell_NotifyIconW(NIM_MODIFY, &d);
                if (t->icon)
                    DestroyIcon(t->icon);
                t->icon = icon;
            }
        }
    }
    return DefWindowProcW(h, msg, w, l);
}
std::wstring MenuText(const std::wstring& s) {
    std::wstring out;
    for (wchar_t c : s) {
        out += c;
        if (c == L'&')
            out += c;
    }
    return out;
}
void ShowMenu(Tray& tray,
              const std::map<Key, std::unique_ptr<Button>>& buttons,
              std::vector<Restore>& queue) {
    auto saved = LoadGroups();
    HMENU menu = CreatePopupMenu(), remove = CreatePopupMenu();
    std::vector<SavedGroup> current;
    AppendMenuW(menu, MF_STRING | MF_DISABLED, 0,
                buttons.empty()
                    ? Tr(L"Nenhum grupo aberto", L"No open groups")
                    : Tr(L"Grupos abertos (clique para salvar ou remover)",
                         L"Open groups (click to save or remove)"));
    for (const auto& [key, b] : buttons) {
        if (current.size() >= kMaxSaved)
            break;
        SavedGroup g;
        if (!CaptureLayout(*b, g))
            continue;
        const auto signature = Signature(g);
        const bool isSaved = std::any_of(
            saved.begin(), saved.end(),
            [&](const auto& s) { return Signature(s) == signature; });
        AppendMenuW(menu, MF_STRING | (isSaved ? MF_CHECKED : 0),
                    100 + current.size(), MenuText(g.name).c_str());
        current.push_back(g);
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | MF_DISABLED, 0,
                saved.empty() ? Tr(L"Nenhum grupo salvo", L"No saved groups")
                              : Tr(L"Grupos salvos (clique para abrir)",
                                   L"Saved groups (click to open)"));
    for (size_t k = 0; k < saved.size(); k++) {
        AppendMenuW(menu, MF_STRING, 200 + k, MenuText(saved[k].name).c_str());
        AppendMenuW(remove, MF_STRING, 300 + k,
                    MenuText(saved[k].name).c_str());
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    const UINT gray = saved.empty() ? MF_GRAYED : 0;
    AppendMenuW(menu, MF_STRING | gray, 2,
                Tr(L"Abrir todos os salvos", L"Open all saved groups"));
    AppendMenuW(menu, MF_POPUP | gray, reinterpret_cast<UINT_PTR>(remove),
                Tr(L"Excluir grupo salvo", L"Delete saved group"));
    POINT point{};
    GetCursorPos(&point);
    SetForegroundWindow(tray.window);
    const UINT cmd =
        TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                       point.x, point.y, 0, tray.window, nullptr);
    PostMessageW(tray.window, WM_NULL, 0, 0);
    DestroyMenu(menu);
    auto add = [&](const SavedGroup& g) {
        Restore r;
        r.group = g;
        queue.push_back(r);
    };
    if (cmd >= 100 && cmd < 100 + current.size()) {
        const auto& g = current[cmd - 100];
        const auto signature = Signature(g);
        const auto removed = std::erase_if(
            saved, [&](const auto& s) { return Signature(s) == signature; });
        if (!removed && saved.size() >= kMaxSaved) {
            Notify(Tr(L"Limite de 32 grupos salvos atingido.",
                      L"Limit of 32 saved groups reached."));
            return;
        }
        if (!removed)
            saved.push_back(g);
        if (!StoreGroups(saved))
            Notify(Tr(L"Não foi possível gravar os grupos.",
                      L"The groups could not be saved."));
        else
            Notify(std::wstring(removed
                                    ? Tr(L"Removido dos salvos: ", L"Removed: ")
                                    : Tr(L"Grupo salvo: ", L"Group saved: ")) +
                   g.name);
    } else if (cmd == 2) {
        for (const auto& g : saved)
            add(g);
    } else if (cmd >= 200 && cmd < 200 + saved.size())
        add(saved[cmd - 200]);
    else if (cmd >= 300 && cmd < 300 + saved.size()) {
        saved.erase(saved.begin() + (cmd - 300));
        StoreGroups(saved);
    }
}
DWORD ShellPid() {
    DWORD pid = 0;
    GetWindowThreadProcessId(FindWindowW(L"Shell_TrayWnd", nullptr), &pid);
    return pid;
}

namespace visuals {
namespace x = winrt::Windows::UI::Xaml;
using x::FrameworkElement;
using x::XamlRoot;
using x::Media::VisualTreeHelper;
using x::Automation::AutomationProperties;
using Host = void*(WINAPI*)(void*, void**);
void* sites[2]{};
Host hosts[2]{};
void* frameHeight{};
void(WINAPI* releaseHost)(void*){};
int frameOffset{};
bool Resolve() {
    HMODULE module = GetModuleHandleW(L"taskbar.dll");
    if (!module)
        return false;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &sites[0]},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &sites[1],
         nullptr,
         true},
        {{L"public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const "},
         &hosts[0]},
        {{L"public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const "},
         &hosts[1],
         nullptr,
         true},
        {{L"public: int __cdecl TaskbarHost::FrameHeight(void)const "},
         &frameHeight},
        {{L"public: void __cdecl std::_Ref_count_base::_Decref(void)"},
         &releaseHost}};
    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks)))
        return false;
    if (!frameHeight)
        return false;
    // The taskbar element offset is read from FrameHeight's prologue, as in
    // taskbar-multirow. Only a recognized layout is accepted.
#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        auto bytes = static_cast<const BYTE*>(frameHeight);
        if (memcmp(bytes, "\x48\x83\xec", 3) ||
            memcmp(bytes + 4, "\x48\x83\xc1", 3) || !bytes[7] ||
            bytes[7] > 0x78 || bytes[7] % 8)
            return false;
        frameOffset = bytes[7];
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp fp, lr, [sp, #-0x10]!
        // fd030091 mov fp, sp
        // 080c41f8 ldr x8, [x0, #0x10]!
        auto words = static_cast<const DWORD*>(frameHeight);
        if (words[0] != 0xD503237F || (words[1] & 0xFFC07FFF) != 0xA9807BFD ||
            words[2] != 0x910003FD || (words[3] & 0xFFF00FE0) != 0xF8400C00)
            return false;
        const int offset = int((words[3] >> 12) & 0xFF);
        if (!offset || offset > 0x78 || offset % 8)
            return false;
        frameOffset = offset;
    }
#else
#error "Unsupported architecture"
#endif
    return true;
}
// TaskbarHost discovery based on Mac Island & Dock by caliberda, GPL-3.0.
XamlRoot Root(HWND bar, bool secondary) {
    HWND band = secondary
                    ? FindWindowExW(bar, nullptr, L"WorkerW", nullptr)
                    : reinterpret_cast<HWND>(GetPropW(bar, L"TaskbandHWND"));
    if (!band || !sites[secondary] || !hosts[secondary])
        return nullptr;
    auto base = reinterpret_cast<void**>(GetWindowLongPtrW(band, 0));
    if (!base)
        return nullptr;
    MEMORY_BASIC_INFORMATION mem{};
    if (!VirtualQuery(base, &mem, sizeof(mem)) || mem.State != MEM_COMMIT ||
        (mem.Protect & (PAGE_NOACCESS | PAGE_GUARD)))
        return nullptr;
    auto end = reinterpret_cast<uintptr_t>(mem.BaseAddress) + mem.RegionSize;
    for (int j = 0; j <= 20 && reinterpret_cast<uintptr_t>(base + j + 1) <= end;
         j++) {
        if (base[j] != sites[secondary])
            continue;
        void* owner[2]{};
        hosts[secondary](base + j, owner);
        if (!owner[1])
            return nullptr;
        FrameworkElement frame{nullptr};
        if (owner[0]) {
            auto p = *reinterpret_cast<IUnknown**>(
                static_cast<BYTE*>(owner[0]) + frameOffset);
            if (p)
                p->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                  winrt::put_abi(frame));
        }
        releaseHost(owner[1]);
        return frame ? frame.XamlRoot() : nullptr;
    }
    return nullptr;
}
using Names = std::set<std::wstring>;
struct Rule {
    std::wstring proxy;
    Names members;
    bool operator==(const Rule&) const = default;
};
std::vector<Rule> rules;
std::mutex ruleMutex;
Names g_seenProxies;  // rule proxies realized in the tree (ruleMutex)
bool SeenProxy(const std::wstring& lowerAppId) {
    std::lock_guard guard(ruleMutex);
    return g_seenProxies.contains(lowerAppId);
}
constexpr UINT_PTR kTimer = 0xA67A;
struct Saved {
    winrt::weak_ref<FrameworkElement> item;
    winrt::Windows::Foundation::IInspectable previous;
};
struct BarState {
    std::vector<Saved> hidden;
    winrt::weak_ref<FrameworkElement>
        content;  // root we listen to for layout changes
    winrt::event_token token{};
    std::shared_ptr<std::atomic<bool>> pending =
        std::make_shared<std::atomic<bool>>(false);
    std::atomic<unsigned> hiddenCount{0};
    ULONGLONG lastRun{};
    bool timer = false;
};
// BarState holds XAML references (Saved::previous). no_destroy + reset()
// in Stop(): they must not be released off the UI thread at process exit.
[[clang::no_destroy]] std::optional<std::map<HWND, std::unique_ptr<BarState>>>
    bars;
UINT updateMsg{};

// ---- Application identity (worker thread only) -------------------------------
// The taskbar keys its buttons by AppUserModelID; apps without an explicit one are
// keyed by their .exe path with a known-folder GUID prefix, e.g.
// {1AC14E77-...}\notepad.exe. Both forms are produced here, lower-cased.
struct KnownDir {
    std::wstring guid, prefix;
};
std::vector<KnownDir> g_knownDirs;
void InitKnownDirs() {
    static const wchar_t* const ids[] = {
        L"{1AC14E77-02E7-4E5D-B744-2EB1AE5198B7}",
        L"{D65231B0-B2F1-4857-A4CE-A8E7C6EA7D27}",
        L"{F38BF404-1D43-42F2-9305-67DE0B28FC23}",
        L"{905E63B6-C1BF-494E-B29C-65B732D3D21A}",
        L"{7C5A40EF-A0FB-4BFC-874A-C0F2E0B9FA8E}",
        L"{6D809377-6AF0-444B-8957-A3773F02200E}",
        L"{5CD7AEE2-2219-4A67-B85D-6C9CE15660CB}",
        L"{F1B32785-6FBA-4FCF-9D55-7B8E7F157091}",
        L"{3EB685DB-65F9-4CF6-A03A-E3EF65729F3D}",
        L"{62AB5D82-FDC1-4DC3-A9DD-070D1D495D97}",
        L"{5E6C858F-0E22-4760-9AFE-EA3317B67173}"};
    g_knownDirs.clear();
    for (const wchar_t* text : ids) {
        GUID guid{};
        PWSTR path = nullptr;
        if (FAILED(CLSIDFromString(text, &guid)))
            continue;
        if (SUCCEEDED(SHGetKnownFolderPath(guid, 0, nullptr, &path)) && path &&
            *path) {
            std::wstring prefix = Lower(path);
            if (prefix.back() != L'\\')
                prefix += L'\\';
            g_knownDirs.push_back({Lower(text), std::move(prefix)});
        }
        CoTaskMemFree(path);
    }
}
struct IdEntry {
    ULONGLONG at{};
    std::vector<std::wstring> ids;
};
std::map<Identity, IdEntry> g_idCache;

// The taskbar keys many Win32 buttons by the AppUserModelID stored on the
// app's shortcut (com.todoist, microsoft.windows.mediaplayer32,
// com.musicapp.lyra...), which neither the window property nor the exe path
// reveals. That is why those members stayed loose while packaged apps hid.
// Resolve it the way the shell does: Start Menu shortcuts, the Apps folder
// and the AppUserModelId registry keys. Ambiguous keys are dropped.
using IdMap = std::map<std::wstring, std::wstring>;
IdMap g_idByExePath, g_idByExeName, g_idByAppName;
std::set<std::wstring> g_idAmbiguous;
ULONGLONG g_shortcutBuiltAt = 0;
bool g_shortcutMiss = false;
void AddIdMapping(IdMap& map, const std::wstring& key, const std::wstring& id) {
    if (key.empty() || id.empty())
        return;
    const std::wstring k = Lower(key), v = Lower(id);
    if (g_idAmbiguous.contains(k))
        return;
    auto it = map.find(k);
    if (it == map.end())
        map.emplace(k, v);
    else if (it->second != v) {
        map.erase(it);
        g_idAmbiguous.insert(k);
    }
}
std::wstring ExpandEnv(const std::wstring& value) {
    wchar_t buffer[2048]{};
    DWORD n =
        ExpandEnvironmentStringsW(value.c_str(), buffer, ARRAYSIZE(buffer));
    return n && n < ARRAYSIZE(buffer) ? std::wstring(buffer) : value;
}
void ReadShortcut(const std::wstring& path) {
    ComPtr<IPropertyStore> store;
    if (FAILED(SHGetPropertyStoreFromParsingName(
            path.c_str(), nullptr, GPS_DEFAULT, IID_PPV_ARGS(&store))) ||
        !store)
        return;
    PROPVARIANT v{};
    std::wstring appId;
    if (SUCCEEDED(store->GetValue(PKEY_AppUserModel_ID, &v)) &&
        v.vt == VT_LPWSTR && v.pwszVal)
        appId = v.pwszVal;
    PropVariantClear(&v);
    if (appId.empty())
        return;
    std::wstring name = FileName(path);
    if (name.size() > 4)
        name = name.substr(0, name.size() - 4);
    AddIdMapping(g_idByAppName, name, appId);
    ComPtr<IShellLinkW> link;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&link))) ||
        !link)
        return;
    ComPtr<IPersistFile> file;
    if (FAILED(link.As(&file)) || !file ||
        FAILED(file->Load(path.c_str(), STGM_READ)))
        return;
    wchar_t target[MAX_PATH]{};
    WIN32_FIND_DATAW found{};
    if (SUCCEEDED(
            link->GetPath(target, ARRAYSIZE(target), &found, SLGP_RAWPATH)) &&
        target[0]) {
        const std::wstring exe = ExpandEnv(target);
        AddIdMapping(g_idByExePath, exe, appId);
        AddIdMapping(g_idByExeName, FileName(exe), appId);
    }
    // Squirrel/Electron shortcuts launch Update.exe --processStart App.exe:
    // the real exe name is in the arguments.
    wchar_t args[1024]{};
    if (SUCCEEDED(link->GetArguments(args, ARRAYSIZE(args))) && args[0]) {
        std::wstring text = Lower(args);
        for (size_t at = text.find(L".exe"); at != std::wstring::npos;
             at = text.find(L".exe", at + 4)) {
            size_t begin = text.find_last_of(L"\\\"/ ", at);
            begin = begin == std::wstring::npos ? 0 : begin + 1;
            AddIdMapping(g_idByExeName, text.substr(begin, at + 4 - begin),
                         appId);
        }
    }
}
void ScanShortcuts(const std::wstring& dir, int depth, unsigned& budget) {
    if (depth > 6 || !budget)
        return;
    WIN32_FIND_DATAW data{};
    HANDLE find = FindFirstFileW((dir + L"\\*").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE)
        return;
    do {
        if (!budget)
            break;
        const std::wstring name = data.cFileName;
        if (name == L"." || name == L"..")
            continue;
        const std::wstring path = dir + L"\\" + name;
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            ScanShortcuts(path, depth + 1, budget);
        else if (name.size() > 4 &&
                 Lower(name.substr(name.size() - 4)) == L".lnk") {
            --budget;
            ReadShortcut(path);
        }
    } while (FindNextFileW(find, &data));
    FindClose(find);
}
void ScanAppsFolder() {
    ComPtr<IShellItem> folder;
    if (FAILED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr,
                                           IID_PPV_ARGS(&folder))) ||
        !folder)
        return;
    ComPtr<IEnumShellItems> items;
    if (FAILED(folder->BindToHandler(nullptr, BHID_EnumItems,
                                     IID_PPV_ARGS(&items))) ||
        !items)
        return;
    for (unsigned guard = 0; guard < 2000; guard++) {
        ComPtr<IShellItem> item;
        ULONG fetched = 0;
        if (items->Next(1, item.GetAddressOf(), &fetched) != S_OK || !item)
            break;
        PWSTR name = nullptr;
        if (FAILED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) || !name) {
            CoTaskMemFree(name);
            continue;
        }
        ComPtr<IShellItem2> item2;
        PWSTR appId = nullptr;
        if (SUCCEEDED(item.As(&item2)) && item2 &&
            SUCCEEDED(item2->GetString(PKEY_AppUserModel_ID, &appId)) && appId)
            AddIdMapping(g_idByAppName, name, appId);
        CoTaskMemFree(appId);
        CoTaskMemFree(name);
    }
}
void ScanAppIdRegistry(HKEY root) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(root, L"Software\\Classes\\AppUserModelId", 0, KEY_READ,
                      &key) != ERROR_SUCCESS)
        return;
    for (DWORD index = 0; index < 2000; index++) {
        wchar_t appId[512]{};
        DWORD size = ARRAYSIZE(appId);
        if (RegEnumKeyExW(key, index, appId, &size, nullptr, nullptr, nullptr,
                          nullptr) != ERROR_SUCCESS)
            break;
        HKEY sub = nullptr;
        if (RegOpenKeyExW(key, appId, 0, KEY_READ, &sub) != ERROR_SUCCESS)
            continue;
        wchar_t command[2048]{};
        DWORD bytes = sizeof(command), type = 0;
        if (RegQueryValueExW(sub, L"RelaunchCommand", nullptr, &type,
                             reinterpret_cast<BYTE*>(command),
                             &bytes) == ERROR_SUCCESS &&
            (type == REG_SZ || type == REG_EXPAND_SZ)) {
            command[ARRAYSIZE(command) - 1] = 0;
            std::wstring text = Lower(ExpandEnv(command));
            for (size_t at = text.find(L".exe"); at != std::wstring::npos;
                 at = text.find(L".exe", at + 4)) {
                size_t begin = text.find_last_of(L"\\\"", at);
                begin = begin == std::wstring::npos ? 0 : begin + 1;
                const std::wstring exe = text.substr(begin, at + 4 - begin);
                AddIdMapping(g_idByExePath, exe, appId);
                AddIdMapping(g_idByExeName, FileName(exe), appId);
            }
        }
        RegCloseKey(sub);
    }
    RegCloseKey(key);
}
void BuildShortcutIds() {
    const ULONGLONG started = GetTickCount64();
    g_idByExePath.clear();
    g_idByExeName.clear();
    g_idByAppName.clear();
    g_idAmbiguous.clear();
    unsigned budget = 2000;
    for (const GUID& folder : {FOLDERID_Programs, FOLDERID_CommonPrograms}) {
        PWSTR path = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(folder, 0, nullptr, &path)) && path)
            ScanShortcuts(path, 0, budget);
        CoTaskMemFree(path);
    }
    ScanAppsFolder();
    ScanAppIdRegistry(HKEY_CURRENT_USER);
    ScanAppIdRegistry(HKEY_LOCAL_MACHINE);
    g_shortcutBuiltAt = GetTickCount64();
    g_shortcutMiss = false;
    Wh_Log(
        L"phase=visual shortcut-ids path=%u exe=%u name=%u ambiguous=%u ms=%llu",
        unsigned(g_idByExePath.size()), unsigned(g_idByExeName.size()),
        unsigned(g_idByAppName.size()), unsigned(g_idAmbiguous.size()),
        static_cast<unsigned long long>(GetTickCount64() - started));
}
// Every form the taskbar might key this window's button by, unioned: explicit
// AppUserModelID, package id, shortcut AppUserModelID and the exe-path forms.
// Extra candidates are harmless: only an id that matches a real taskbar
// button (and is not protected by an outside window) ever hides anything.
const std::vector<std::wstring>& AppIds(HWND h, bool grouped = false) {
    static const std::vector<std::wstring> none;
    const Identity key = Id(h);
    if (!key.tid)
        return none;
    const ULONGLONG now = GetTickCount64();
    IdEntry& entry = g_idCache[key];
    if (entry.at && now - entry.at < 5000)
        return entry.ids;  // apps may set their id late: refresh every 5 s
    entry.at = now;
    entry.ids.clear();
    std::set<std::wstring> ids;
    Slot slot{};
    if (Identify(h, slot)) {
        if (slot.app[0])
            ids.insert(Lower(slot.app));
        // Package id of the process, in case the window declares a different one.
        HANDLE process =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, key.pid);
        if (process) {
            wchar_t package[512]{};
            UINT32 len = ARRAYSIZE(package);
            if (GetApplicationUserModelId(process, &len, package) ==
                ERROR_SUCCESS)
                ids.insert(Lower(package));
            CloseHandle(process);
        }
        if (slot.exe[0]) {
            const std::wstring exe = Lower(slot.exe);
            // ApplicationFrameHost hosts every UWP window: its path says nothing about the app.
            if (exe.find(L"\\applicationframehost.exe") == std::wstring::npos) {
                ids.insert(exe);
                for (const auto& dir : g_knownDirs)
                    if (exe.size() > dir.prefix.size() &&
                        !exe.compare(0, dir.prefix.size(), dir.prefix))
                        ids.insert(dir.guid + L"\\" +
                                   exe.substr(dir.prefix.size()));
                bool shortcut = false;
                if (auto it = g_idByExePath.find(exe);
                    it != g_idByExePath.end()) {
                    ids.insert(it->second);
                    shortcut = true;
                }
                if (auto it = g_idByExeName.find(Lower(FileName(slot.exe)));
                    it != g_idByExeName.end()) {
                    ids.insert(it->second);
                    shortcut = true;
                }
                if (auto it = g_idByAppName.find(Lower(AppName(h, slot)));
                    it != g_idByAppName.end()) {
                    ids.insert(it->second);
                    shortcut = true;
                }
                if (!shortcut && grouped)
                    g_shortcutMiss =
                        true;  // only grouped members justify a rescan
            }
        }
    }
    entry.ids.assign(ids.begin(), ids.end());
    return entry.ids;
}
struct Match {
    std::set<HWND> grouped;
    Names protectedIds;
    IVirtualDesktopManager* desktops{};
};
// Windows that are NOT in a group but would share a taskbar button with a member
// (same app): their ids are "protected" so that button is left alone.
BOOL CALLBACK Other(HWND h, LPARAM arg) {
    auto& match = *reinterpret_cast<Match*>(arg);
    if (match.grouped.contains(h) || !IsAppWindow(h))
        return TRUE;
    if (match.desktops) {
        // A window on another virtual desktop has no button on this taskbar.
        BOOL current = TRUE;
        if (SUCCEEDED(
                match.desktops->IsWindowOnCurrentVirtualDesktop(h, &current)) &&
            !current)
            return TRUE;
    }
    for (const auto& id : AppIds(h))
        match.protectedIds.insert(id);
    return TRUE;
}
void Buttons(x::DependencyObject const& node,
             std::vector<std::pair<std::wstring, FrameworkElement>>& items,
             int depth) {
    if (!node || depth > 48)
        return;
    if (auto fe = node.try_as<FrameworkElement>();
        fe && fe.Name() == L"WindhawkMacIslandDockShelf")
        g_macDock = true;
    if (winrt::get_class_name(node) == L"Taskbar.TaskListButton") {
        auto e = node.as<FrameworkElement>();
        std::wstring id{AutomationProperties::GetAutomationId(e)};
        if (id.starts_with(L"Appid: "))
            id.erase(0, 7);
        if (!id.empty())
            items.emplace_back(Lower(std::move(id)), e);
        return;
    }
    int count = VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++)
        Buttons(VisualTreeHelper::GetChild(node, i), items, depth + 1);
}

// ---- Taskbar thread ----------------------------------------------------------
void Detach(BarState& state) {
    if (auto content = state.content.get()) {
        try {
            content.LayoutUpdated(state.token);
        } catch (...) {
        }
    }
    state.token = {};
    state.content = nullptr;
}
// Re-evaluate the bar whenever the taskbar lays itself out again (a button was
// added, removed or recycled), so a member button never flashes back.
void Attach(HWND bar, BarState& state, XamlRoot const& root) {
    auto content = root.Content().try_as<FrameworkElement>();
    if (!content)
        return;
    if (state.content.get() == content)
        return;
    Detach(state);
    auto pending = state.pending;
    state.token = content.LayoutUpdated(
        [bar, pending](winrt::Windows::Foundation::IInspectable const&,
                       winrt::Windows::Foundation::IInspectable const&) {
            try {
                if (!pending->exchange(true))
                    PostMessageW(bar, updateMsg, 1, 0);
            } catch (...) {
            }
        });
    state.content = winrt::make_weak(content);
}
void Refresh(HWND bar, BarState& state) {
    state.lastRun = GetTickCount64();
    std::vector<Rule> copy;
    {
        std::lock_guard guard(ruleMutex);
        copy = rules;
    }
    if (copy.empty() && state.hidden.empty()) {
        state.hiddenCount = 0;
        return;
    }
    std::vector<std::pair<std::wstring, FrameworkElement>> items;
    Names wanted, allRuleMembers;
    for (const auto& r : copy)
        allRuleMembers.insert(r.members.begin(), r.members.end());
    if (!copy.empty()) {
        wchar_t type[80]{};
        GetClassNameW(bar, type, 80);
        auto root = Root(bar, !wcscmp(type, L"Shell_SecondaryTrayWnd"));
        if (root) {
            Attach(bar, state, root);
            Buttons(root.Content(), items, 0);
        }
        // A rule only hides members once its proxy button exists on this bar,
        // so the user is never left without a button for the group.
        for (const auto& r : copy)
            if (std::any_of(items.begin(), items.end(), [&](const auto& p) {
                    return p.first == r.proxy;
                })) {
                wanted.insert(r.members.begin(), r.members.end());
                std::lock_guard guard(ruleMutex);
                g_seenProxies.insert(r.proxy);
            }
        // Transient empty tree (taskbar relayout, minimize animation): keep
        // the current hidden state instead of flashing every member back.
        if (items.empty() && !state.hidden.empty())
            return;
    }
    std::erase_if(state.hidden, [&](const Saved& s) {
        auto e = s.item.get();
        if (!e)
            return true;
        // Stay hidden while any rule still claims this id, even if the proxy
        // button is momentarily missing from the tree during a relayout.
        // Restore only when no rule claims it anymore.
        for (auto& [id, item] : items)
            if (e == item && allRuleMembers.contains(id))
                return false;
        if (e.Visibility() == x::Visibility::Collapsed) {
            auto property = x::UIElement::VisibilityProperty();
            if (s.previous == x::DependencyProperty::UnsetValue())
                e.ClearValue(property);
            else
                e.SetValue(property, s.previous);
        }
        return true;
    });
    for (auto& [id, e] : items) {
        if (!wanted.contains(id) || e.Visibility() != x::Visibility::Visible)
            continue;
        auto previous = e.ReadLocalValue(x::UIElement::VisibilityProperty());
        if (previous != x::DependencyProperty::UnsetValue() &&
            !previous.try_as<winrt::Windows::Foundation::IPropertyValue>())
            continue;
        state.hidden.push_back({winrt::make_weak(e), previous});
        e.Visibility(x::Visibility::Collapsed);
        Wh_Log(L"phase=visual collapsed id=%ls", id.c_str());
    }
    state.hiddenCount = unsigned(state.hidden.size());
}
// wParam: 0 = periodic safety refresh, 1 = layout changed (throttled to ~30 Hz),
//         2 = stop (restore everything), 3 = rules changed.
LRESULT CALLBACK Sub(HWND h, UINT msg, WPARAM w, LPARAM l, DWORD_PTR data) {
    auto& state = *reinterpret_cast<BarState*>(data);
    if (msg == updateMsg) {
        try {
            if (w == 2) {
                Detach(state);
                Refresh(h, state);
            } else if (w == 1) {
                state.pending->store(false);
                if (!state.timer) {
                    if (GetTickCount64() - state.lastRun >= 33)
                        Refresh(h, state);
                    else if (SetTimer(h, kTimer, 33, nullptr))
                        state.timer = true;
                }
            } else
                Refresh(h, state);
        } catch (...) {
            Wh_Log(L"phase=visual refresh-failed");
        }
        return 0;
    }
    if (msg == WM_TIMER && w == kTimer) {
        KillTimer(h, kTimer);
        state.timer = false;
        try {
            Refresh(h, state);
        } catch (...) {
            Wh_Log(L"phase=visual refresh-failed");
        }
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        try {
            Detach(state);
        } catch (...) {
        }
        state.hidden.clear();
    }
    return DefSubclassProc(h, msg, w, l);
}
void Poke(HWND h, WPARAM w, UINT timeout = 200) {
    DWORD_PTR ignored = 0;
    SendMessageTimeoutW(h, updateMsg, w, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK,
                        timeout, &ignored);
}
bool AnyHidden() {
    if (bars)
        for (auto& [h, state] : *bars)
            if (state->hiddenCount)
                return true;
    return false;
}

// ---- Worker thread -----------------------------------------------------------
Names g_protectedCache;
std::set<HWND> g_protectedGrouped;
ULONGLONG g_protectedAt = 0;
void Sync(const std::map<Key, std::unique_ptr<Button>>& buttons,
          IVirtualDesktopManager* desktops) {
    if (!bars)
        bars.emplace();
    static ULONGLONG lastPoke = 0;
    const ULONGLONG syncNow = GetTickCount64();
    // Built on the first group; rebuilt at most every 10 min if an app is unknown.
    if ((!g_shortcutBuiltAt && !buttons.empty()) ||
        (g_shortcutMiss && syncNow - g_shortcutBuiltAt > 600000)) {
        BuildShortcutIds();
        g_idCache.clear();
        g_protectedAt = 0;
    }
    std::vector<Rule> next;
    {
        Match match;
        match.desktops = desktops;
        std::vector<const Button*> active;
        for (const auto& [key, b] : buttons)
            if (b->added && b->confirmed()) {
                active.push_back(b.get());
                for (const auto& i : key)
                    if (Alive(i))
                        match.grouped.insert(i.hwnd);
            }
        if (!active.empty()) {
            if (!g_hideAll) {
                // Enumerating every window each tick is the hot path; the
                // protected set only changes when windows open/close, and
                // foreground/minimize events wake the scanner anyway.
                if (match.grouped != g_protectedGrouped ||
                    syncNow - g_protectedAt > 2000) {
                    EnumWindows(Other, reinterpret_cast<LPARAM>(&match));
                    g_protectedCache = match.protectedIds;
                    g_protectedGrouped = match.grouped;
                    g_protectedAt = syncNow;
                } else
                    match.protectedIds = g_protectedCache;
            }
            for (const Button* b : active) {
                Rule r{Lower(b->appId), {}};
                for (const auto& i : b->members) {
                    if (!Alive(i))
                        continue;
                    // Per-id protection: an id shared with a window outside
                    // the group stays visible, but the member's other ids
                    // (the one the taskbar actually keys by) still hide.
                    for (const auto& id : AppIds(i.hwnd, true))
                        if (!match.protectedIds.contains(id))
                            r.members.insert(id);
                }
                if (!r.members.empty())
                    next.push_back(std::move(r));
            }
        }
    }
    bool changed = false, active = false;
    {
        std::lock_guard lock(ruleMutex);
        changed = rules != next;
        rules = std::move(next);
        active = !rules.empty();
    }
    for (auto it = bars->begin(); it != bars->end();) {
        if (!IsWindow(it->first)) {
            it = bars->erase(it);
            continue;
        }
        ++it;
    }
    bool attached = false;
    if (active)
        for (auto cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
            HWND h = nullptr;
            while ((h = FindWindowExW(nullptr, h, cls, nullptr))) {
                DWORD pid = 0;
                GetWindowThreadProcessId(h, &pid);
                if (pid != GetCurrentProcessId() || bars->contains(h))
                    continue;
                auto state = std::make_unique<BarState>();
                if (WindhawkUtils::SetWindowSubclassFromAnyThread(
                        h, Sub, reinterpret_cast<DWORD_PTR>(state.get()))) {
                    bars->emplace(h, std::move(state));
                    attached = true;
                }
            }
        }
    // The layout listener does the continuous work; this only kicks it off when the
    // rules change, plus a slow safety refresh.
    const ULONGLONG now = GetTickCount64();
    if (changed || attached ||
        ((active || AnyHidden()) && now - lastPoke > 3000)) {
        lastPoke = now;
        for (auto& [h, state] : *bars)
            Poke(h, (changed || attached) ? 3 : 0);
    }
    for (auto it = g_idCache.begin(); it != g_idCache.end();) {
        if (!Alive(it->first))
            it = g_idCache.erase(it);
        else
            ++it;
    }
}
void Stop() {
    {
        std::lock_guard lock(ruleMutex);
        rules.clear();
        g_seenProxies.clear();
    }
    if (bars)
        for (auto& [h, state] : *bars)
            if (IsWindow(h)) {
                // Plain SendMessageW, not a timeout: if the taskbar thread looked
                // hung, SMTO_ABORTIFHUNG would give up and the subclass would be
                // removed without Detach running, leaving the LayoutUpdated handler
                // registered after unload. RemoveWindowSubclassFromAnyThread blocks
                // with no timeout anyway, so this costs nothing extra.
                SendMessageW(h, updateMsg, 2, 0);
                WindhawkUtils::RemoveWindowSubclassFromAnyThread(h, Sub);
            }
    bars.reset();
    g_idCache.clear();
    g_protectedCache.clear();
    g_protectedGrouped.clear();
    g_protectedAt = 0;
    g_idByExePath.clear();
    g_idByExeName.clear();
    g_idByAppName.clear();
    g_idAmbiguous.clear();
    g_shortcutBuiltAt = 0;
    g_shortcutMiss = false;
}
}

// See the Mac Island & Dock note in the visuals namespace: a duplicate tab
// that lives ~550 ms so the dock rescans after the proxy button is realized.
void DockPoke(Button& b,
              ITaskbarList* list,
              HINSTANCE instance,
              ULONGLONG now) {
    if (!b.added || b.dockPoked || !list)
        return;
    if (b.pokeWindow) {
        if (now - b.pokeAt < 550)
            return;
        list->DeleteTab(b.pokeWindow);
        ShowWindow(b.pokeWindow, SW_HIDE);
        DestroyWindow(b.pokeWindow);
        b.pokeWindow = nullptr;
        b.dockPoked = true;
        Wh_Log(L"phase=dock poke-remove title=%ls", b.title.c_str());
        return;
    }
    if (!g_macDock.load(std::memory_order_relaxed))
        return;
    const bool seen = visuals::SeenProxy(Lower(b.appId));
    if (!seen && now - b.createdAt < 1500)
        return;  // wait for the button to be realized
    HWND poke = CreatePokeTab(b.title, b.icon, b.iconPath, list, instance);
    if (!poke) {
        b.dockPoked = true;
        return;
    }
    b.pokeWindow = poke;
    b.pokeAt = now;
    Wh_Log(L"phase=dock poke-create seen=%d title=%ls", seen, b.title.c_str());
}

// Wakes the scanner so group changes are noticed without waiting for the poll.
void CALLBACK WinEventProc(HWINEVENTHOOK,
                           DWORD event,
                           HWND hwnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD,
                           DWORD) {
    if (idObject != OBJID_WINDOW)
        return;
    if (event == EVENT_OBJECT_DESTROY || event == EVENT_OBJECT_HIDE) {
        // Fires for every window of every process: only the windows of a
        // live group are worth recording (and waking the worker for).
        if (idChild == CHILDID_SELF && IsWatched(hwnd)) {
            g_memberEvents.push_back(
                {hwnd,
                 event == EVENT_OBJECT_DESTROY ? MemberEventKind::Destroy
                                               : MemberEventKind::Hide,
                 GetTickCount64()});
            g_wake = true;
        }
        return;
    }
    g_wake = true;
    if (event == EVENT_SYSTEM_MINIMIZESTART && idChild == CHILDID_SELF &&
        IsWatched(hwnd))
        g_memberEvents.push_back(
            {hwnd, MemberEventKind::Minimize, GetTickCount64()});
    if (event == EVENT_SYSTEM_MINIMIZESTART ||
        event == EVENT_SYSTEM_MINIMIZEEND) {
        wchar_t cls[96]{};
        if (hwnd)
            GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        if (wcscmp(cls, kClass)) {
            g_lastExternalMinimize.store(GetTickCount64(),
                                         std::memory_order_relaxed);
            SinkAllProxies();
        }
    }
}

DWORD WINAPI Worker(void*) {
    // Only the shell process does the work. Other explorer.exe processes (folder
    // windows) back off so they do not wake up five times a second forever.
    ULONGLONG otherShellSince = 0;
    for (DWORD wait = 200; WaitForSingleObject(g_stop, wait) == WAIT_TIMEOUT;) {
        const DWORD shell = ShellPid();
        if (shell == GetCurrentProcessId())
            break;
        if (shell) {
            // Another process owns the taskbar. Give a shell restart time to
            // settle (the tray may briefly belong to the dying shell), then
            // this is a folder window: stop polling for the mod's lifetime.
            if (!otherShellSince)
                otherShellSince = GetTickCount64();
            else if (GetTickCount64() - otherShellSince >= 30000)
                return 0;
        } else
            otherShellSince = 0;
        wait = shell ? 5000 : 200;
    }
    if (WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT)
        return 0;
    HRESULT init = RoInitialize(RO_INIT_SINGLETHREADED);
    if (FAILED(init)) {
        Wh_Log(L"phase=worker apartment-failed hr=%08X", unsigned(init));
        return 0;
    }
    HINSTANCE instance = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&Worker), &instance);
    WNDCLASSW wc{};
    wc.hInstance = instance;
    wc.lpfnWndProc = ProxyProc;
    wc.lpszClassName = kClass;
    ATOM atom = RegisterClassW(&wc);
    ComPtr<ITaskbarList> list;
    ComPtr<IVirtualDesktopManager> desktops;
    CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_INPROC_SERVER,
                     IID_PPV_ARGS(&desktops));
    std::map<Key, std::unique_ptr<Button>> buttons;
    std::map<Key, ULONGLONG> retryAfter;
    Tray tray;
    tray.icon = TrayIcon();
    tray.taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    WNDCLASSW tc{};
    tc.hInstance = instance;
    tc.lpfnWndProc = TrayProc;
    tc.lpszClassName = kTrayClass;
    const ATOM trayAtom = RegisterClassW(&tc);
    // If registration failed, a stale class from a previous load may still
    // point at unloaded code: don't create a window of that class.
    tray.window = trayAtom ? CreateWindowExW(WS_EX_TOOLWINDOW, kTrayClass, L"",
                                             WS_POPUP, 0, 0, 0, 0, nullptr,
                                             nullptr, instance, &tray)
                           : nullptr;
    if (tray.window) {
        g_trayWindow = tray.window;
        AddTray(tray.window, tray.icon);
    }
    std::vector<Restore> restores;
    std::set<HWND> claimed;
    bool launchedAll = false;  // saved groups only open from the tray menu
    HWINEVENTHOOK eventHooks[5]{
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND,
                        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND,
                        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT),
        // A member closed (destroyed) or sent to the tray (hidden).
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_OBJECT_HIDE, EVENT_OBJECT_HIDE, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT)};
    for (auto hook : eventHooks)
        g_diag.hooks += hook != nullptr;
    Wh_Log(L"phase=worker event-hooks=%u/%u", g_diag.hooks,
           unsigned(ARRAYSIZE(eventHooks)));
    MigrateLegacyData();
    RemoveStaleIcons();
    ULONGLONG next = 0, fastUntil = 0, nextVisualTry = 0;
    int visualTries = 0;
    visuals::updateMsg =
        RegisterWindowMessageW(L"Windhawk.AppGroups.VisualRefresh.101");
    visuals::InitKnownDirs();
    bool visualReady = false;
    Wh_Log(L"phase=worker ready class=%d public-taskbar-api=1", !!atom);
    while (WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) {
        ULONGLONG now = GetTickCount64();
        if (now >= next) {
            if (atom && !list) {
                HRESULT hr =
                    CoCreateInstance(CLSID_TaskbarList, nullptr,
                                     CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&list));
                if (SUCCEEDED(hr) && list)
                    hr = list->HrInit();
                if (FAILED(hr))
                    list.Reset();
                Wh_Log(L"phase=taskbar api-init hr=%08X", unsigned(hr));
            }
            // taskbar.dll may not be loaded yet when the worker starts: keep
            // checking for it, but resolve symbols only once it is loaded.
            // Repeated HookSymbols calls on the same module invalidate its
            // symbol cache, so a failed byte check is not retried.
            if (!visualReady && visuals::updateMsg && visualTries < 20 &&
                now >= nextVisualTry) {
                nextVisualTry = now + 3000;
                if (GetModuleHandleW(L"taskbar.dll")) {
                    visualReady = visuals::Resolve();
                    visualTries = 20;
                    Wh_Log(L"phase=visual ready=%d", visualReady);
                } else
                    ++visualTries;
            }
            Scan scan = ScanGroups(desktops.Get());
            bool enabled = list && atom;
            std::set<Key> live;
            if (enabled && SUCCEEDED(scan.hr))
                for (const auto& s : scan.groups)
                    live.insert(s.key);
            if (list)
                for (auto it = buttons.begin(); it != buttons.end();) {
                    // A transient native model failure is not a dissolution.
                    if (enabled && FAILED(scan.hr)) {
                        ++it;
                        continue;
                    }
                    if (!live.contains(it->first)) {
                        // A member that was closed dissolves the native group
                        // before the close event is handled: close the rest
                        // of the group first, then retire the button. A
                        // window hidden to the tray is confirmed first.
                        Identity cause{};
                        const wchar_t* how = L"";
                        const CloseState closed = CheckMemberClosedIfEnabled(
                            *it->second, GetTickCount64(), &cause, &how);
                        if (closed == CloseState::Pending) {
                            ++it;
                            continue;
                        }
                        if (closed == CloseState::Fire)
                            CascadeClose(*it->second, cause, how);
                        Retire(*it->second, list.Get());
                        it = buttons.erase(it);
                    } else
                        ++it;
                }
            const bool overTray = buttons.empty() ? false : OverTaskbar(true);
            if (enabled && SUCCEEDED(scan.hr))
                for (const auto& s : scan.groups) {
                    if (!buttons.contains(s.key)) {
                        auto retry = retryAfter.find(s.key);
                        if (retry != retryAfter.end() && now < retry->second)
                            continue;
                        auto b = std::make_unique<Button>();
                        if (MakeButton(*b, s, list.Get(), instance)) {
                            buttons.emplace(s.key, std::move(b));
                            retryAfter.erase(s.key);
                            fastUntil =
                                now +
                                2500;  // follow the new button closely until the taskbar shows it
                        } else {
                            Retire(*b, list.Get());
                            retryAfter[s.key] = GetTickCount64() + 10000;
                            Wh_Log(
                                L"phase=taskbar create-failed retry-ms=10000");
                        }
                    }
                    auto it = buttons.find(s.key);
                    if (it == buttons.end())
                        continue;
                    Button& b = *it->second;
                    UpdateButton(b, s, overTray, now);
                }
            if (visualReady)
                visuals::Sync(buttons, desktops.Get());
            if (list)
                for (auto& [key, b] : buttons)
                    DockPoke(*b, list.Get(), instance, now);
            if (list)
                for (auto it = g_pendingPokes.begin();
                     it != g_pendingPokes.end();) {
                    if (now < it->removeAt) {
                        ++it;
                        continue;
                    }
                    list->DeleteTab(it->window);
                    ShowWindow(it->window, SW_HIDE);
                    DestroyWindow(it->window);
                    if (it->icon)
                        DestroyIcon(it->icon);
                    if (!it->iconPath.empty())
                        DeleteFileW(it->iconPath.c_str());
                    it = g_pendingPokes.erase(it);
                }
            std::erase_if(retryAfter, [&](const auto& entry) {
                return !live.contains(entry.first);
            });
            // Alt+Tab filtering covers only groups that have a proxy entry to
            // represent them; other groups keep the native Windows behaviour.
            std::vector<Key> proxyGroups;
            for (auto& [key, b] : buttons)
                if (b->added && b->confirmed())
                    proxyGroups.push_back(key);
            Publish(std::move(proxyGroups));
            UpdateWatched(buttons);
            next = GetTickCount64() + (buttons.empty() && restores.empty()
                                           ? kIdleInterval
                                           : kInterval);
            if (GetTickCount64() < fastUntil)
                next = std::min<ULONGLONG>(next, GetTickCount64() + 150);
            for (auto& [key, b] : buttons) {
                if (b->partialSince)
                    next = std::min<ULONGLONG>(next, GetTickCount64() + 80);
                if (b->closedSince)
                    next = std::min<ULONGLONG>(next, GetTickCount64() + 50);
                if (b->pokeWindow)
                    next = std::min<ULONGLONG>(next, GetTickCount64() + 100);
            }
            if (!g_pendingPokes.empty())
                next = std::min<ULONGLONG>(next, GetTickCount64() + 100);
        }
        now = GetTickCount64();
        if (g_wake.exchange(false))
            next = std::min<ULONGLONG>(next, now + 60);
        DWORD timeout = next > now ? DWORD(next - now) : 0;
        DWORD wait =
            MsgWaitForMultipleObjects(1, &g_stop, FALSE, timeout, QS_ALLINPUT);
        if (wait == WAIT_OBJECT_0)
            break;
        MSG m;
        unsigned processed = 0;
        while (processed++ < 100 &&
               PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        if (g_wake.exchange(false))
            next = std::min<ULONGLONG>(next, GetTickCount64() + 60);
        if (!g_memberEvents.empty()) {
            // Events that arrive while one is being handled (the command
            // itself pumps messages) are handled in the same go.
            for (int pass = 0; pass < 4 && !g_memberEvents.empty(); pass++)
                ProcessMemberEvents(buttons);
            // A hidden window is confirmed a moment later: look again soon.
            for (auto& [key, b] : buttons)
                if (b->closedSince)
                    next = std::min<ULONGLONG>(next, GetTickCount64() + 50);
        }
        if (tray.clicked) {
            tray.clicked = false;
            ShowMenu(tray, buttons, restores);
            next = 0;
        }
        // Apps of every saved group launch in parallel; arranging (which
        // steals focus) still happens one group at a time.
        if (!restores.empty() && list && !launchedAll &&
            GetTickCount64() >= restores.front().start) {
            launchedAll = true;
            std::set<HWND> taken = claimed;
            for (auto& item : restores) {
                if (item.launched)
                    continue;
                Find find{&item.group, desktops.Get(), &taken};
                EnumWindows(FindMembers, reinterpret_cast<LPARAM>(&find));
                item.launched = true;
                item.deadline = GetTickCount64() + 60000;
                item.lastLaunch = GetTickCount64();
                item.launchTries = 1;
                for (unsigned j = 0; j < item.group.count; j++) {
                    if (find.found[j])
                        taken.insert(find.found[j]);
                    else
                        Launch(item.group.slots[j]);
                }
            }
            Wh_Log(L"phase=restore launched-all groups=%u",
                   unsigned(restores.size()));
        }
        if (!restores.empty() && list) {
            Restore& r = restores.front();
            now = GetTickCount64();
            if (now >= r.start) {
                Find find{&r.group, desktops.Get(), &claimed};
                EnumWindows(FindMembers, reinterpret_cast<LPARAM>(&find));
                if (!r.launched) {
                    r.launched = true;
                    r.deadline = now + 60000;
                    r.lastLaunch = now;
                    r.launchTries = 1;
                    for (unsigned j = 0; j < r.group.count; j++)
                        if (!find.found[j])
                            Launch(r.group.slots[j]);
                }
                bool complete = true;
                for (unsigned j = 0; j < r.group.count; j++)
                    complete &= find.found[j] != nullptr;
                if (!complete && r.launchTries < 4 &&
                    now - r.lastLaunch >= 15000) {
                    r.lastLaunch = now;
                    Wh_Log(L"phase=restore relaunch attempt=%d name=%ls",
                           r.launchTries, r.group.name);
                    for (unsigned j = 0; j < r.group.count; j++)
                        if (!find.found[j])
                            Launch(r.group.slots[j], r.launchTries);
                    r.launchTries++;
                }
                // Ready when the same windows have been found for kStableMs:
                // a splash screen being replaced by the main window resets it.
                if (!complete)
                    r.stableSince = 0;
                else if (!std::equal(find.found, find.found + r.group.count,
                                     r.stable)) {
                    std::copy(find.found, find.found + r.group.count, r.stable);
                    r.stableSince = now;
                }
                if (complete && r.stableSince &&
                    now - r.stableSince >= kStableMs) {
                    const SavedGroup group = r.group;
                    Key wanted;
                    for (unsigned j = 0; j < group.count; j++) {
                        wanted.push_back(Id(find.found[j]));
                        claimed.insert(find.found[j]);
                    }
                    std::sort(wanted.begin(), wanted.end());
                    auto isGrouped = [&] {
                        for (const auto& s : ScanGroups(desktops.Get()).groups)
                            if (s.key == wanted)
                                return true;
                        return false;
                    };
                    const ULONGLONG arrangeStart = GetTickCount64();
                    bool snapped = false, grouped = isGrouped();
                    if (grouped)
                        InvokeNativeGroup(
                            wanted,
                            false);  // already together: just bring it up
                    else {
                        if (!SnapAssistEnabled()) {
                            Wh_Log(L"phase=restore snap-assist-disabled");
                            Notify(Tr(
                                L"Ligue a opção de mostrar o que encaixar ao lado em Configurações > Sistema > Multitarefa para o grupo se formar.",
                                L"To form the group, turn on snap suggestions in Settings > System > Multitasking."));
                        }
                        for (int attempt = 0; attempt < 2 && !grouped;
                             attempt++) {
                            snapped = Arrange(group, find.found);
                            for (int k = 0; k < 25 && !grouped; k++) {
                                Pump(60);
                                grouped = isGrouped();
                            }
                        }
                    }
                    Wh_Log(
                        L"phase=restore snapped=%d grouped=%d arrange-ms=%llu name=%ls",
                        snapped, grouped,
                        static_cast<unsigned long long>(GetTickCount64() -
                                                        arrangeStart),
                        group.name);
                    {
                        const ULONGLONG finished = GetTickCount64();
                        const ULONGLONG total = finished - r.start;
                        g_diag.restoreGroups++;
                        g_diag.restoreGrouped += grouped;
                        g_diag.restoreTotalMs += total;
                        g_diag.restoreMaxMs =
                            std::max(g_diag.restoreMaxMs, total);
                        Wh_Log(
                            L"phase=restore timing apps-ready-ms=%llu arrange-ms=%llu total-ms=%llu grouped=%d name=%ls",
                            static_cast<unsigned long long>(arrangeStart -
                                                            r.start),
                            static_cast<unsigned long long>(finished -
                                                            arrangeStart),
                            static_cast<unsigned long long>(total), grouped,
                            group.name);
                    }
                    if (!grouped)
                        Notify(
                            std::wstring(group.name) +
                            Tr(L": janelas abertas. Use Win+Z para reagrupar.",
                               L": windows opened. Use Win+Z to group them again."));
                    restores.erase(restores.begin());
                    next = 0;
                } else if (now >= r.deadline) {
                    for (unsigned j = 0; j < r.group.count; j++)
                        if (!find.found[j])
                            Wh_Log(
                                L"phase=restore timeout missing app=%ls exe=%ls",
                                r.group.slots[j].app, r.group.slots[j].exe);
                    Notify(std::wstring(r.group.name) +
                           Tr(L": um dos apps não abriu a tempo.",
                              L": one of the apps did not open in time."));
                    restores.erase(restores.begin());
                }
            }
            if (restores.empty()) {
                claimed.clear();
                launchedAll = false;
            } else
                next = std::min<ULONGLONG>(next, GetTickCount64() + 100);
        }
    }
    for (auto hook : eventHooks)
        if (hook)
            UnhookWinEvent(hook);
    visuals::Stop();
    if (list)
        for (auto& [key, b] : buttons)
            Retire(*b, list.Get(), true);
    for (auto& poke : g_pendingPokes) {
        if (list)
            list->DeleteTab(poke.window);
        ShowWindow(poke.window, SW_HIDE);
        DestroyWindow(poke.window);
        if (poke.icon)
            DestroyIcon(poke.icon);
        if (!poke.iconPath.empty())
            DeleteFileW(poke.iconPath.c_str());
    }
    g_pendingPokes.clear();
    if (tray.window) {
        g_trayWindow = nullptr;
        auto d = TrayData(tray.window);
        Shell_NotifyIconW(NIM_DELETE, &d);
        DestroyWindow(tray.window);
    }
    if (trayAtom)
        UnregisterClassW(kTrayClass, instance);
    if (tray.icon)
        DestroyIcon(tray.icon);
    buttons.clear();
    Publish({});
    g_watched.clear();
    g_memberEvents.clear();
    g_closeSent.clear();
    Wh_Log(
        L"phase=diag summary hooks=%u minimize[events=%u cascades=%u ignored=%u failed=%u avg-ms=%llu max-ms=%llu] close[events=%u cascades=%u posted=%u skipped=%u ignored=%u avg-confirm-ms=%llu max-confirm-ms=%llu] restore[groups=%u grouped=%u avg-ms=%llu max-ms=%llu]",
        g_diag.hooks, g_diag.minimizeEvents, g_diag.minimizeCascades,
        g_diag.minimizeIgnored, g_diag.minimizeFailed,
        static_cast<unsigned long long>(
            g_diag.minimizeCascades
                ? g_diag.minimizeTotalMs / g_diag.minimizeCascades
                : 0),
        static_cast<unsigned long long>(g_diag.minimizeMaxMs),
        g_diag.closeEvents, g_diag.closeCascades, g_diag.closePosted,
        g_diag.closeSkipped, g_diag.closeIgnored,
        static_cast<unsigned long long>(
            g_diag.closeCascades ? g_diag.closeTotalMs / g_diag.closeCascades
                                 : 0),
        static_cast<unsigned long long>(g_diag.closeMaxMs),
        g_diag.restoreGroups, g_diag.restoreGrouped,
        static_cast<unsigned long long>(
            g_diag.restoreGroups ? g_diag.restoreTotalMs / g_diag.restoreGroups
                                 : 0),
        static_cast<unsigned long long>(g_diag.restoreMaxMs));
    ClearModelCache();
    g_uia.Reset();
    desktops.Reset();
    list.Reset();
    if (atom)
        UnregisterClassW(kClass, instance);
    RoUninitialize();
    Wh_Log(L"phase=worker stopped");
    return 0;
}
void Settings() {
    g_altTab = Wh_GetIntSetting(L"altTabEnabled") != 0;
    g_hideAll = Wh_GetIntSetting(L"hideWithOtherWindows") != 0;
    g_closeGroupWithMember = Wh_GetIntSetting(L"closeGroupWithMember") != 0;
    g_wake = true;
}
}  // namespace
BOOL Wh_ModInit() {
    SetupPaths();
    Settings();
    return HookAltTab();
}
void Wh_ModAfterInit() {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_stop)
        g_worker = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    Wh_Log(L"phase=worker started=%d", !!g_worker);
}
void Wh_ModSettingsChanged() {
    Settings();
}
void Wh_ModBeforeUninit() {
    if (g_stop)
        SetEvent(g_stop);
    if (g_worker) {
        // An open tray menu runs its own loop: close it until the worker exits.
        do {
            if (HWND h = g_trayWindow.load())
                PostMessageW(h, WM_CANCELMODE, 0, 0);
        } while (WaitForSingleObject(g_worker, 100) == WAIT_TIMEOUT);
        CloseHandle(g_worker);
        g_worker = nullptr;
    }
    if (g_stop) {
        CloseHandle(g_stop);
        g_stop = nullptr;
    }
}
void Wh_ModUninit() {
    Wh_Log(L"phase=uninit");
}
