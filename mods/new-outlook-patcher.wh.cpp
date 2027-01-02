// ==WindhawkMod==
// @id              new-outlook-patcher
// @name            New Outlook Patcher
// @name:zh-CN      新版 Outlook 去广告与精简
// @description     Removes ads, promotional sidebar/titlebar items, and tips in New Outlook (olk.exe), and enables F12 DevTools
// @description:zh-CN 屏蔽新版 Outlook (olk.exe) 中的邮件列表广告、OneDrive 横幅、广告面板、提示弹窗、侧边栏/标题栏推广入口，并支持 F12 打开开发者工具。
// @version         1.0.1
// @author          poohpiggy
// @github          https://github.com/poohpiggy
// @include         olk.exe
// @architecture    x86-64
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# New Outlook Patcher

![Before and After](https://i.imgur.com/w6nGv1N.png)

Ports the functionality of [dyang886/NewOutlookPatcher](https://github.com/dyang886/NewOutlookPatcher)
to a single lightweight Windhawk mod without requiring `.NET`, `System32` DLL placement,
or Image File Execution Options (`AppVerifier`) registry modifications.

## Features
- **Advertisements**:
  - First item ad in the email list (including loading shimmer/placeholder)
  - Lower-left OneDrive subscription banner
  - Right/bottom display ads panel
  - "Tips" popups (including Rewards sweepstakes popups)
- **Product placement**:
  - Sidebar icons: Word, Excel, PowerPoint, To Do (legacy & ToDoMetaOs), OneDrive, More apps
  - Title bar buttons: Microsoft Rewards & Buy Microsoft 365 (with right-aligned header group fix)
- **Developer Tools**:
  - Press `F12` to open WebView2 DevTools

## Notes
- Settings can be toggled **without restarting** Outlook.
- Disabling or uninstalling the mod cleanly removes injected styles, attributes, observers, and F12 hooks.
- If `olk.exe` is already running when you enable this mod for the first time, restart Outlook once so its WebView2 initialization can be hooked.

## Credits & Upstream
- Original project: [valinet/NewOutlookPatcher](https://github.com/valinet/NewOutlookPatcher) (GPL-3.0)
- Active fork (rules & modern Outlook fixes): [dyang886/NewOutlookPatcher](https://github.com/dyang886/NewOutlookPatcher) (GPL-3.0)
- WebView2 COM hooking & per-thread teardown infrastructure based on [outlook-refined](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/outlook-refined.wh.cpp) (MIT)

---

# 新版 Outlook 去广告与精简

将 [dyang886/NewOutlookPatcher](https://github.com/dyang886/NewOutlookPatcher) 的全部功能移植为单个轻量级 Windhawk 插件，无需 `.NET` 运行时，无需向 `System32` 写入 DLL，也无需修改 `IFEO` / `AppVerifier` 注册表。

## 主要功能
- **广告屏蔽**：
  - 邮件列表首条广告（含加载占位/骨架屏）
  - 左下角 OneDrive 订阅推广横幅
  - 右侧/底部展示广告面板
  - 各类 Tips 功能提示弹窗（含 Rewards 抽奖弹窗）
- **产品推广入口屏蔽**：
  - 侧边栏图标：Word、Excel、PowerPoint、To Do（新旧版本）、OneDrive、更多应用（More apps）
  - 标题栏按钮：Microsoft Rewards、购买 Microsoft 365（含右侧按钮组对齐修复）
- **开发者工具**：
  - 按 `F12` 打开 WebView2 DevTools

## 使用说明
- 所有 13 项开关均支持**免重启热切换**。
- 禁用或卸载插件时会自动清理注入的样式、属性、`MutationObserver` 与 `F12` 监听。
- 首次启用本插件时，若 `olk.exe` 已在运行，请重启一次新版 Outlook 以完成 WebView2 初始化 Hook。

## 上游来源与致谢
- 原版注入 DLL 项目：[valinet/NewOutlookPatcher](https://github.com/valinet/NewOutlookPatcher)（GPL-3.0）
- 最新活跃 Fork（规则与新版 Outlook 适配参考）：[dyang886/NewOutlookPatcher](https://github.com/dyang886/NewOutlookPatcher)（GPL-3.0）
- WebView2 COM Hook 与跨线程安全卸载架构参考自 [outlook-refined](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/outlook-refined.wh.cpp)（MIT）
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- disableFirstMailAd: true
  $name: Disable ad as first item in e-mails list
  $name:zh-CN: 屏蔽邮件列表首条广告
- disableOneDriveBanner: true
  $name: Disable OneDrive banner
  $name:zh-CN: 屏蔽左下角 OneDrive 横幅
- disableAdsPanel: true
  $name: Disable ads panel
  $name:zh-CN: 屏蔽右侧/底部广告面板
- disableTips: true
  $name: Disable "Tips" popups
  $name:zh-CN: 屏蔽 Tips 提示与抽奖弹窗
- disableWordIcon: true
  $name: Disable Word icon in sidebar
  $name:zh-CN: 隐藏侧边栏 Word 图标
- disableExcelIcon: true
  $name: Disable Excel icon in sidebar
  $name:zh-CN: 隐藏侧边栏 Excel 图标
- disablePowerPointIcon: true
  $name: Disable PowerPoint icon in sidebar
  $name:zh-CN: 隐藏侧边栏 PowerPoint 图标
- disableToDoIcon: true
  $name: Disable To Do icon in sidebar
  $name:zh-CN: 隐藏侧边栏 To Do 图标
- disableOneDriveIcon: true
  $name: Disable OneDrive icon in sidebar
  $name:zh-CN: 隐藏侧边栏 OneDrive 图标
- disableMoreAppsIcon: true
  $name: Disable More apps icon in sidebar
  $name:zh-CN: 隐藏侧边栏“更多应用”图标
- disableRewardsButton: true
  $name: Disable Rewards button in title bar
  $name:zh-CN: 隐藏标题栏 Rewards 按钮
- disableBuyM365Button: true
  $name: Disable Buy Microsoft 365 button in title bar
  $name:zh-CN: 隐藏标题栏“购买 Microsoft 365”按钮
- f12DevTools: true
  $name: F12 opens Developer Tools
  $name:zh-CN: 按 F12 打开开发者工具
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <unknwn.h>

#include <atomic>
#include <cstdint>
#include <string>
#include <vector>

// Interface IDs and vtable slot indices from WebView2.h (1.0.3179.45).
// Defining these inline avoids requiring WebView2.h, WRL, WIL, or C++/WinRT.
constexpr GUID kIID_IUnknown             = {0x00000000, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
constexpr GUID kIID_EnvCompleted         = {0x4e8a3389, 0xc9d8, 0x4bd2, {0xb6, 0xb5, 0x12, 0x4f, 0xee, 0x6c, 0xc1, 0x4d}};
constexpr GUID kIID_ControllerCompleted  = {0x6c4819f3, 0xc9b7, 0x4260, {0x81, 0x27, 0xc9, 0xf5, 0xbd, 0xe7, 0xf6, 0x8c}};
constexpr GUID kIID_CompositionCompleted = {0x02fab84b, 0x1428, 0x4fb7, {0xad, 0x45, 0x1b, 0x2e, 0x64, 0x73, 0x61, 0x84}};
constexpr GUID kIID_ScriptAdded          = {0xb99369f3, 0x9b11, 0x47b5, {0xbc, 0x6f, 0x8e, 0x78, 0x95, 0xfc, 0xea, 0x17}};
constexpr GUID kIID_NavigationCompleted  = {0xd33a35bf, 0x1c49, 0x4f98, {0x93, 0xab, 0x00, 0x6e, 0x05, 0x33, 0xfe, 0x1c}};
constexpr GUID kIID_AcceleratorPressed   = {0xb29c7e28, 0xfa79, 0x41a8, {0x8e, 0x44, 0x65, 0x81, 0x1c, 0x76, 0xdc, 0xb2}};
constexpr GUID kIID_Env3                 = {0x80a22ae3, 0xbe7c, 0x4ce2, {0xaf, 0xe1, 0x5a, 0x50, 0x05, 0x6c, 0xde, 0xeb}};
constexpr GUID kIID_Env10                = {0xee0eb9df, 0x6f12, 0x46ce, {0xb5, 0x3f, 0x3f, 0x47, 0xb9, 0xc9, 0x28, 0xe0}};
constexpr GUID kIID_Controller           = {0x4d00c0d1, 0x9434, 0x4eb6, {0x80, 0x78, 0x86, 0x97, 0xa5, 0x60, 0x33, 0x4f}};

enum {
    kHandler_Invoke                                = 3,

    kEnv_CreateController                          = 3,
    kEnv3_CreateCompositionController              = 9,
    kEnv10_CreateControllerWithOptions             = 21,
    kEnv10_CreateCompositionControllerWithOptions  = 22,

    kController_AddAcceleratorKeyPressed           = 19,
    kController_RemoveAcceleratorKeyPressed        = 20,
    kController_GetParentWindow                    = 21,
    kController_Close                              = 24,
    kController_GetCoreWebView2                    = 25,

    kWebView_AddNavigationCompleted                = 15,
    kWebView_RemoveNavigationCompleted             = 16,
    kWebView_AddScriptOnDocumentCreated            = 27,
    kWebView_RemoveScriptOnDocumentCreated         = 28,
    kWebView_ExecuteScript                         = 29,
    kWebView_OpenDevToolsWindow                    = 51,

    kAccelArgs_GetKeyEventKind                     = 3,
    kAccelArgs_GetVirtualKey                       = 4,
    kAccelArgs_PutHandled                          = 8,

    kKeyEventKind_KeyUp                            = 1,
};

struct EventToken {
    INT64 value;
};

struct Settings {
    bool disableFirstMailAd;
    bool disableOneDriveBanner;
    bool disableAdsPanel;
    bool disableTips;
    bool disableWordIcon;
    bool disableExcelIcon;
    bool disablePowerPointIcon;
    bool disableToDoIcon;
    bool disableOneDriveIcon;
    bool disableMoreAppsIcon;
    bool disableRewardsButton;
    bool disableBuyM365Button;
    bool f12DevTools;
};

SRWLOCK g_scriptLock = SRWLOCK_INIT;
std::wstring g_script;
std::atomic<uint64_t> g_scriptGen{0};
std::atomic<bool> g_f12Enabled{true};

std::atomic<int> g_liveObjects{0};
std::atomic<bool> g_unloading{false};

void* Slot(IUnknown* obj, int index) {
    return (*reinterpret_cast<void***>(obj))[index];
}

using Invoke_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HRESULT, IUnknown*);
HRESULT Forward(IUnknown* handler, HRESULT hr, IUnknown* result) {
    return reinterpret_cast<Invoke_t>(Slot(handler, kHandler_Invoke))(handler, hr, result);
}

// ==== Settings & Script Builder ====

Settings LoadSettings() {
    Settings s{};
    s.disableFirstMailAd    = Wh_GetIntSetting(L"disableFirstMailAd") != 0;
    s.disableOneDriveBanner = Wh_GetIntSetting(L"disableOneDriveBanner") != 0;
    s.disableAdsPanel       = Wh_GetIntSetting(L"disableAdsPanel") != 0;
    s.disableTips           = Wh_GetIntSetting(L"disableTips") != 0;
    s.disableWordIcon       = Wh_GetIntSetting(L"disableWordIcon") != 0;
    s.disableExcelIcon      = Wh_GetIntSetting(L"disableExcelIcon") != 0;
    s.disablePowerPointIcon = Wh_GetIntSetting(L"disablePowerPointIcon") != 0;
    s.disableToDoIcon       = Wh_GetIntSetting(L"disableToDoIcon") != 0;
    s.disableOneDriveIcon   = Wh_GetIntSetting(L"disableOneDriveIcon") != 0;
    s.disableMoreAppsIcon   = Wh_GetIntSetting(L"disableMoreAppsIcon") != 0;
    s.disableRewardsButton  = Wh_GetIntSetting(L"disableRewardsButton") != 0;
    s.disableBuyM365Button  = Wh_GetIntSetting(L"disableBuyM365Button") != 0;
    s.f12DevTools           = Wh_GetIntSetting(L"f12DevTools") != 0;
    return s;
}

void AppendRule(std::wstring& list, bool enabled, const wchar_t* text) {
    if (!enabled) return;
    if (!list.empty()) list += L", ";
    list += text;
}

void AppendComponent(std::wstring& list, bool enabled, const wchar_t* prefix) {
    if (!enabled) return;
    if (!list.empty()) list += L' ';
    list += prefix;
}

std::wstring BuildScriptFromSettings(const Settings& s, uint64_t gen) {
    std::wstring hideSelectors;
    AppendRule(hideSelectors, s.disableFirstMailAd,
               L"#OwaContainer, #OwaContainerSlot1, .kk1xx._Bfyd.iIsOF.IjQyD, .kk1xx.lHRXq.iIsOF.IjQyD, .jYY8g");
    AppendRule(hideSelectors, s.disableOneDriveBanner, L".syTot");
    AppendRule(hideSelectors, s.disableAdsPanel, L".GssDD");
    AppendRule(hideSelectors, s.disableTips, L".ms-Layer:has(img[src*='RewardsSweepstakesIllustration'])");
    AppendRule(hideSelectors, s.disableWordIcon, L"[id='34318026-c018-414b-abb3-3e32dfb9cc4c']");
    AppendRule(hideSelectors, s.disableExcelIcon, L"[id='c5251a9b-a95d-4595-91ee-a39e6eed3db2']");
    AppendRule(hideSelectors, s.disablePowerPointIcon, L"[id='48cb9ead-1c19-4e1f-8ed9-3d60a7e52b18']");
    AppendRule(hideSelectors, s.disableToDoIcon,
               L"[id='59391057-d7d7-49fd-a041-d8e4080f05ec'], [id='0d5c91ee-5be2-4b79-81ed-23e6c4580427']");
    AppendRule(hideSelectors, s.disableOneDriveIcon, L"[id='39109bd4-9389-4731-b8d6-7cc1a128d0b3']");
    AppendRule(hideSelectors, s.disableMoreAppsIcon,
               L"[data-tid='appbar-flyout-button'], .___1fkhojs.f22iagw.f122n59.f1vx9l62.f1c21dwh.fqerorx.f1i5mqs4");
    AppendRule(hideSelectors, s.disableRewardsButton,
               L"#owaRewardsBtn_container, [data-overflow-item]:has(> #owaRewardsBtn_container)");
    AppendRule(hideSelectors, s.disableBuyM365Button, L"#owaBuyMicrosoft365Btn_container");

    std::wstring css;
    if (!hideSelectors.empty()) {
        css += hideSelectors;
        css += L", [data-nop-hidden] { display: none !important; } ";
    }

    std::wstring flexFixSelectors;
    AppendRule(flexFixSelectors, s.disableRewardsButton,
               L"#owaHeaderButtonGroupRight_container:has(#owaRewardsBtn_container)");
    AppendRule(flexFixSelectors, s.disableBuyM365Button,
               L"#owaHeaderButtonGroupRight_container:has(#owaBuyMicrosoft365Btn_container)");
    if (!flexFixSelectors.empty()) {
        css += flexFixSelectors;
        css += L" { justify-content: flex-end !important; width: auto !important; min-width: 0 !important; -webkit-app-region: drag !important; app-region: drag !important; } ";
    }

    std::wstring dragItemSelectors;
    AppendRule(dragItemSelectors, s.disableRewardsButton,
               L"#owaHeaderButtonGroupRight_container:has(#owaRewardsBtn_container) > *");
    AppendRule(dragItemSelectors, s.disableBuyM365Button,
               L"#owaHeaderButtonGroupRight_container:has(#owaBuyMicrosoft365Btn_container) > *");
    if (!dragItemSelectors.empty()) {
        css += dragItemSelectors;
        css += L" { -webkit-app-region: no-drag !important; app-region: no-drag !important; } ";
    }

    std::wstring marginFixSelectors;
    AppendRule(marginFixSelectors, s.disableRewardsButton,
               L"div:has(> #owaHeaderButtonGroupRight_container #owaRewardsBtn_container)");
    AppendRule(marginFixSelectors, s.disableBuyM365Button,
               L"div:has(> #owaHeaderButtonGroupRight_container #owaBuyMicrosoft365Btn_container)");
    if (!marginFixSelectors.empty()) {
        css += marginFixSelectors;
        css += L" { margin-right: 0 !important; width: auto !important; min-width: 0 !important; -webkit-app-region: drag !important; app-region: drag !important; }";
    }

    std::wstring hiddenComponents;
    AppendComponent(hiddenComponents, s.disableFirstMailAd, L"MessageAdList");
    AppendComponent(hiddenComponents, s.disableOneDriveBanner, L"LeftnavUpsell");
    AppendComponent(hiddenComponents, s.disableAdsPanel, L"AdsPanel");
    AppendComponent(hiddenComponents, s.disableTips,
                    L"OutlookTeachingBubble OutlookInlineTips RewardsSweepstakesTip");
    AppendComponent(hiddenComponents, s.disableRewardsButton, L"RewardsMedallion");

    // Escape backslashes and double quotes for embedding inside a JS double-quoted string literal.
    auto jsEscape = [](const std::wstring& in) {
        std::wstring out;
        out.reserve(in.size() + 16);
        for (wchar_t c : in) {
            if (c == L'\\' || c == L'"') out += L'\\';
            out += c;
        }
        return out;
    };

    std::wstring script = LR"JS((() => {
const h = (location.hostname || '').toLowerCase().replace(/\.$/, '');
const allowed = [
    'outlook.office.com', 'outlook.office365.com', 'outlook.live.com',
    'outlook-sdf.office.com', 'outlook-sdf.office365.com', 'outlook-sdf.live.com',
    'outlook.cloud.microsoft', 'outlook-sdf.cloud.microsoft'
];
if (!allowed.some(d => h === d || h.endsWith('.' + d))) return;
const styleId = 'NewOutlookPatcher';
const gen = )JS";
    script += std::to_wstring(gen);
    script += L";\nconst cssText = \"";
    script += jsEscape(css);
    script += L"\";\nconst components = \"";
    script += jsEscape(hiddenComponents);
    script += LR"JS(".split(' ').filter(Boolean);
let state = window.__nop;
if (!state) {
    let fiberKey = null;
    const getFiber = el => {
        if (fiberKey && el[fiberKey]) return el[fiberKey];
        const key = Object.keys(el).find(k => k.startsWith('__reactFiber$'));
        if (key) fiberKey = key;
        return key && el[key];
    };
    const compName = t => t && (t.displayName || t.name || (t.render && (t.render.displayName || t.render.name)) || (t.type && (t.type.displayName || t.type.name)));
    const isHiddenComp = (el, list) => {
        const fiber = getFiber(el);
        for (let owner = fiber && fiber.return; owner; owner = owner.return) {
            if (typeof owner.type === 'string') {
                if (owner.stateNode && owner.stateNode.contains && owner.stateNode.contains(el)) return false;
                continue;
            }
            const name = compName(owner.type);
            if (typeof name === 'string' && list.some(p => name.startsWith(p))) return true;
        }
        return false;
    };
    const hide = (el, list) => { if (isHiddenComp(el, list)) el.setAttribute('data-nop-hidden', ''); };
    const hideAll = (root, list) => { hide(root, list); for (const el of root.getElementsByTagName('*')) hide(el, list); };
    state = {
        gen: -1,
        styleObs: null,
        domObs: null,
        applyStyle(text) {
            if (this.styleObs) { this.styleObs.disconnect(); this.styleObs = null; }
            const existing = document.getElementById(styleId);
            if (!text) { if (existing) existing.remove(); return; }
            if (existing) { existing.textContent = text; return; }
            const inject = () => {
                if (document.getElementById(styleId)) return true;
                const parent = document.head || document.documentElement;
                if (!parent) return false;
                const el = document.createElement('style');
                el.id = styleId;
                el.appendChild(document.createTextNode(text));
                parent.appendChild(el);
                return true;
            };
            if (!inject()) {
                this.styleObs = new MutationObserver((_, obs) => { if (inject()) { obs.disconnect(); this.styleObs = null; } });
                this.styleObs.observe(document, { childList: true });
            }
        },
        update(newGen, newCss, newComps) {
            if (this.gen === newGen) return;
            this.gen = newGen;
            this.applyStyle(newCss);
            if (this.domObs) { this.domObs.disconnect(); this.domObs = null; }
            for (const el of document.querySelectorAll('[data-nop-hidden]')) el.removeAttribute('data-nop-hidden');
            if (!newComps.length || window !== window.top) return;
            if (document.documentElement) hideAll(document.documentElement, newComps);
            this.domObs = new MutationObserver(records => {
                for (const r of records) for (const n of r.addedNodes) if (n.nodeType === 1) hideAll(n, newComps);
            });
            this.domObs.observe(document, { childList: true, subtree: true });
        },
        remove() {
            if (this.styleObs) { this.styleObs.disconnect(); this.styleObs = null; }
            if (this.domObs) { this.domObs.disconnect(); this.domObs = null; }
            const existing = document.getElementById(styleId);
            if (existing) existing.remove();
            for (const el of document.querySelectorAll('[data-nop-hidden]')) el.removeAttribute('data-nop-hidden');
            delete window.__nop;
        }
    };
    window.__nop = state;
}
state.update(gen, cssText, components);
})();)JS";

    return script;
}

void RefreshScriptAndSettings() {
    Settings s = LoadSettings();
    g_f12Enabled.store(s.f12DevTools);
    uint64_t nextGen = ++g_scriptGen;
    std::wstring nextScript = BuildScriptFromSettings(s, nextGen);
    AcquireSRWLockExclusive(&g_scriptLock);
    g_script = std::move(nextScript);
    ReleaseSRWLockExclusive(&g_scriptLock);
}

// ==== COM Handlers ====

class AcceleratorKeyPressedHandler final : public IUnknown {
    std::atomic<ULONG> refs_{1};

   public:
    AcceleratorKeyPressedHandler() { ++g_liveObjects; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, kIID_AcceleratorPressed)) {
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
        if (!n) {
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(IUnknown* sender, IUnknown* args) {
        if (g_unloading.load() || !g_f12Enabled.load() || !sender || !args) return S_OK;

        using GetKind_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, UINT*);
        using GetKey_t  = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, UINT*);
        using PutBool_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, BOOL);
        using GetWV_t   = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, IUnknown**);
        using OpenDT_t  = HRESULT(STDMETHODCALLTYPE*)(IUnknown*);

        UINT kind = 0;
        if (FAILED(reinterpret_cast<GetKind_t>(Slot(args, kAccelArgs_GetKeyEventKind))(args, &kind)) ||
            kind != kKeyEventKind_KeyUp) {
            return S_OK;
        }
        UINT key = 0;
        if (FAILED(reinterpret_cast<GetKey_t>(Slot(args, kAccelArgs_GetVirtualKey))(args, &key)) ||
            key != VK_F12) {
            return S_OK;
        }
        reinterpret_cast<PutBool_t>(Slot(args, kAccelArgs_PutHandled))(args, TRUE);
        IUnknown* webview = nullptr;
        if (SUCCEEDED(reinterpret_cast<GetWV_t>(Slot(sender, kController_GetCoreWebView2))(sender, &webview)) && webview) {
            reinterpret_cast<OpenDT_t>(Slot(webview, kWebView_OpenDevToolsWindow))(webview);
            webview->Release();
        }
        return S_OK;
    }
};

class NavigationCompletedHandler final : public IUnknown {
    std::atomic<ULONG> refs_{1};

   public:
    NavigationCompletedHandler() { ++g_liveObjects; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, kIID_NavigationCompleted)) {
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
        if (!n) {
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(IUnknown* sender, IUnknown* /*args*/) {
        if (g_unloading.load() || !sender) return S_OK;
        AcquireSRWLockShared(&g_scriptLock);
        std::wstring script = g_script;
        ReleaseSRWLockShared(&g_scriptLock);
        using Execute_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, IUnknown*);
        reinterpret_cast<Execute_t>(Slot(sender, kWebView_ExecuteScript))(sender, script.c_str(), nullptr);
        return S_OK;
    }
};

// ==== Active WebView Tracking ====

struct PageView {
    IUnknown* webview;
    IUnknown* controller;
    HWND window;
    DWORD thread;
    std::wstring scriptId;
    EventToken accelToken;
    EventToken navToken;
};

SRWLOCK g_viewsLock = SRWLOCK_INIT;
std::vector<PageView> g_views;

void AttachF12(IUnknown* controller, EventToken* outToken) {
    outToken->value = 0;
    auto* handler = new AcceleratorKeyPressedHandler();
    using AddAccel_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, IUnknown*, EventToken*);
    HRESULT hr = reinterpret_cast<AddAccel_t>(Slot(controller, kController_AddAcceleratorKeyPressed))(
        controller, handler, outToken);
    handler->Release();
    if (FAILED(hr)) outToken->value = 0;
}

void DetachF12(IUnknown* controller, EventToken* token) {
    if (!token->value) return;
    using RemAccel_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, EventToken);
    reinterpret_cast<RemAccel_t>(Slot(controller, kController_RemoveAcceleratorKeyPressed))(controller, *token);
    token->value = 0;
}

void AttachNavFallback(IUnknown* webview, EventToken* outToken) {
    outToken->value = 0;
    auto* handler = new NavigationCompletedHandler();
    using AddNav_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, IUnknown*, EventToken*);
    HRESULT hr = reinterpret_cast<AddNav_t>(Slot(webview, kWebView_AddNavigationCompleted))(
        webview, handler, outToken);
    handler->Release();
    if (FAILED(hr)) outToken->value = 0;
}

void DetachNavFallback(IUnknown* webview, EventToken* token) {
    if (!token->value) return;
    using RemNav_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, EventToken);
    reinterpret_cast<RemNav_t>(Slot(webview, kWebView_RemoveNavigationCompleted))(webview, *token);
    token->value = 0;
}

void ReleaseView(PageView& view, bool removeScript) {
    if (removeScript) {
        using RemoveScript_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR);
        using Execute_t      = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, IUnknown*);
        if (!view.scriptId.empty()) {
            reinterpret_cast<RemoveScript_t>(Slot(view.webview, kWebView_RemoveScriptOnDocumentCreated))(
                view.webview, view.scriptId.c_str());
        }
        reinterpret_cast<Execute_t>(Slot(view.webview, kWebView_ExecuteScript))(
            view.webview, L"window.__nop && window.__nop.remove()", nullptr);
    }
    DetachNavFallback(view.webview, &view.navToken);
    DetachF12(view.controller, &view.accelToken);
    view.webview->Release();
    view.controller->Release();
}

void AddView(IUnknown* webview, IUnknown* controller, HWND window, PCWSTR scriptId) {
    if (g_unloading.load()) {
        PageView late{webview, controller, window, GetCurrentThreadId(), scriptId ? scriptId : L"", EventToken{}, EventToken{}};
        webview->AddRef();
        controller->AddRef();
        ReleaseView(late, true);
        return;
    }

    EventToken accelToken{};
    if (g_f12Enabled.load()) {
        AttachF12(controller, &accelToken);
    }

    EventToken navToken{};
    AttachNavFallback(webview, &navToken);

    webview->AddRef();
    controller->AddRef();

    AcquireSRWLockExclusive(&g_viewsLock);
    if (g_unloading.load()) {
        ReleaseSRWLockExclusive(&g_viewsLock);
        PageView late{webview, controller, window, GetCurrentThreadId(), scriptId ? scriptId : L"", accelToken, navToken};
        ReleaseView(late, true);
        return;
    }
    g_views.push_back({webview, controller, window, GetCurrentThreadId(), scriptId ? scriptId : L"", accelToken, navToken});
    ReleaseSRWLockExclusive(&g_viewsLock);
}

// Updates scriptId in g_views when AddScriptToExecuteOnDocumentCreated completes after a settings change.
class ScriptUpdatedHandler final : public IUnknown {
    std::atomic<ULONG> refs_{1};
    IUnknown* controllerKey_;
    IUnknown* webview_;
    uint64_t gen_;

   public:
    ScriptUpdatedHandler(IUnknown* controllerKey, IUnknown* webview, uint64_t gen)
        : controllerKey_(controllerKey), webview_(webview), gen_(gen) {
        webview_->AddRef();
        ++g_liveObjects;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, kIID_ScriptAdded)) {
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
        if (!n) {
            webview_->Release();
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr, LPCWSTR id) {
        if (FAILED(hr) || !id) return S_OK;
        bool kept = false;
        if (!g_unloading.load() && gen_ == g_scriptGen.load()) {
            AcquireSRWLockExclusive(&g_viewsLock);
            for (PageView& v : g_views) {
                if (v.controller == controllerKey_) {
                    v.scriptId = id;
                    kept = true;
                    break;
                }
            }
            ReleaseSRWLockExclusive(&g_viewsLock);
        }
        if (!kept) {
            using RemoveScript_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR);
            reinterpret_cast<RemoveScript_t>(Slot(webview_, kWebView_RemoveScriptOnDocumentCreated))(
                webview_, id);
        }
        return S_OK;
    }
};

// Waits for AddScriptToExecuteOnDocumentCreated to finish before handing the controller to Outlook,
// ensuring the script is registered prior to the first navigation and avoiding initial ad flicker.
class ScriptAdded final : public IUnknown {
    std::atomic<ULONG> refs_{1};
    std::atomic<bool> forwarded_{false};
    IUnknown* outlook_;
    IUnknown* controllerResult_;
    IUnknown* controller_;
    IUnknown* webview_;
    HWND window_;

   public:
    ScriptAdded(IUnknown* outlook, IUnknown* controllerResult, IUnknown* controller, IUnknown* webview, HWND window)
        : outlook_(outlook),
          controllerResult_(controllerResult),
          controller_(controller),
          webview_(webview),
          window_(window) {
        outlook_->AddRef();
        controllerResult_->AddRef();
        controller_->AddRef();
        webview_->AddRef();
        ++g_liveObjects;
    }
    void ForwardOnce() {
        if (!forwarded_.exchange(true)) Forward(outlook_, S_OK, controllerResult_);
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, kIID_ScriptAdded)) {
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
        if (!n) {
            ForwardOnce();
            outlook_->Release();
            controllerResult_->Release();
            controller_->Release();
            webview_->Release();
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr, LPCWSTR id) {
        if (FAILED(hr)) {
            Wh_Log(L"AddScriptToExecuteOnDocumentCreated failed: 0x%08X", hr);
        } else {
            AddView(webview_, controller_, window_, id);
        }
        ForwardOnce();
        return S_OK;
    }
};

using Handle_t = HRESULT (*)(HRESULT hr, IUnknown* result, IUnknown* outlook);

class WrappedHandler final : public IUnknown {
    std::atomic<ULONG> refs_{1};
    GUID iid_;
    IUnknown* inner_;
    Handle_t handle_;

   public:
    WrappedHandler(REFIID iid, IUnknown* inner, Handle_t handle) : iid_(iid), inner_(inner), handle_(handle) {
        inner_->AddRef();
        ++g_liveObjects;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, iid_)) {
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
        if (!n) {
            inner_->Release();
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr, IUnknown* result) { return handle_(hr, result, inner_); }
};

// ==== WebView2 Hooks ====

thread_local int g_inCreate = 0;

using ControllerClose_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*);
ControllerClose_t ControllerClose_Original = nullptr;

HRESULT STDMETHODCALLTYPE ControllerClose_Hook(IUnknown* controller) {
    PageView view{};
    bool found = false;
    AcquireSRWLockExclusive(&g_viewsLock);
    for (auto it = g_views.begin(); it != g_views.end(); ++it) {
        if (it->controller == controller) {
            view = *it;
            found = true;
            g_views.erase(it);
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_viewsLock);
    if (found) ReleaseView(view, false);
    return ControllerClose_Original(controller);
}

std::atomic<bool> g_controllerHooked{false};

void HookControllerClose(IUnknown* controller) {
    if (g_controllerHooked.exchange(true)) return;
    WindhawkUtils::SetFunctionHook(
        reinterpret_cast<ControllerClose_t>(Slot(controller, kController_Close)),
        ControllerClose_Hook, &ControllerClose_Original);
    Wh_ApplyHookOperations();
}

HRESULT OnController(HRESULT result_hr, IUnknown* result, IUnknown* outlook) {
    if (FAILED(result_hr) || !result || g_unloading.load()) {
        return Forward(outlook, result_hr, result);
    }
    IUnknown* controller = nullptr;
    if (FAILED(result->QueryInterface(kIID_Controller, (void**)&controller)) || !controller) {
        return Forward(outlook, result_hr, result);
    }
    IUnknown* webview = nullptr;
    using GetWV_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, IUnknown**);
    HRESULT hr = reinterpret_cast<GetWV_t>(Slot(controller, kController_GetCoreWebView2))(controller, &webview);

    HWND window = nullptr;
    using GetWnd_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HWND*);
    reinterpret_cast<GetWnd_t>(Slot(controller, kController_GetParentWindow))(controller, &window);

    HookControllerClose(controller);

    if (FAILED(hr) || !webview) {
        controller->Release();
        return Forward(outlook, result_hr, result);
    }

    AcquireSRWLockShared(&g_scriptLock);
    std::wstring script = g_script;
    ReleaseSRWLockShared(&g_scriptLock);

    auto* done = new ScriptAdded(outlook, result, controller, webview, window);
    controller->Release();

    using AddScript_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, IUnknown*);
    hr = reinterpret_cast<AddScript_t>(Slot(webview, kWebView_AddScriptOnDocumentCreated))(webview, script.c_str(), done);
    webview->Release();

    if (FAILED(hr)) done->ForwardOnce();
    done->Release();
    return S_OK;
}

using CreateController_t    = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HWND, IUnknown*);
using CreateControllerOpt_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HWND, IUnknown*, IUnknown*);
CreateController_t    CreateController_Original    = nullptr;
CreateController_t    CreateComposition_Original   = nullptr;
CreateControllerOpt_t CreateControllerOpt_Original = nullptr;
CreateControllerOpt_t CreateCompositionOpt_Original= nullptr;

template <typename Fn>
HRESULT CallWrapped(REFIID iid, IUnknown* handler, Fn call) {
    ++g_inCreate;
    IUnknown* h = handler;
    if (h && g_inCreate == 1) {
        h = new WrappedHandler(iid, handler, OnController);
    } else if (h) {
        h->AddRef();
    }
    HRESULT hr = call(h);
    if (h) h->Release();
    --g_inCreate;
    return hr;
}

HRESULT STDMETHODCALLTYPE CreateController_Hook(IUnknown* env, HWND parent, IUnknown* handler) {
    return CallWrapped(kIID_ControllerCompleted, handler,
                       [&](IUnknown* h) { return CreateController_Original(env, parent, h); });
}

HRESULT STDMETHODCALLTYPE CreateComposition_Hook(IUnknown* env, HWND parent, IUnknown* handler) {
    return CallWrapped(kIID_CompositionCompleted, handler,
                       [&](IUnknown* h) { return CreateComposition_Original(env, parent, h); });
}

HRESULT STDMETHODCALLTYPE CreateControllerOpt_Hook(IUnknown* env, HWND parent, IUnknown* opts, IUnknown* handler) {
    return CallWrapped(kIID_ControllerCompleted, handler,
                       [&](IUnknown* h) { return CreateControllerOpt_Original(env, parent, opts, h); });
}

HRESULT STDMETHODCALLTYPE CreateCompositionOpt_Hook(IUnknown* env, HWND parent, IUnknown* opts, IUnknown* handler) {
    return CallWrapped(kIID_CompositionCompleted, handler,
                       [&](IUnknown* h) { return CreateCompositionOpt_Original(env, parent, opts, h); });
}

std::atomic<bool> g_envMethodsHooked{false};

void HookEnvironment(IUnknown* env) {
    if (g_envMethodsHooked.exchange(true)) return;
    WindhawkUtils::SetFunctionHook(
        reinterpret_cast<CreateController_t>(Slot(env, kEnv_CreateController)),
        CreateController_Hook, &CreateController_Original);

    IUnknown* env3 = nullptr;
    if (SUCCEEDED(env->QueryInterface(kIID_Env3, (void**)&env3)) && env3) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<CreateController_t>(Slot(env3, kEnv3_CreateCompositionController)),
            CreateComposition_Hook, &CreateComposition_Original);
        env3->Release();
    }

    IUnknown* env10 = nullptr;
    if (SUCCEEDED(env->QueryInterface(kIID_Env10, (void**)&env10)) && env10) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<CreateControllerOpt_t>(Slot(env10, kEnv10_CreateControllerWithOptions)),
            CreateControllerOpt_Hook, &CreateControllerOpt_Original);
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<CreateControllerOpt_t>(Slot(env10, kEnv10_CreateCompositionControllerWithOptions)),
            CreateCompositionOpt_Hook, &CreateCompositionOpt_Original);
        env10->Release();
    }

    Wh_ApplyHookOperations();
}

HRESULT OnEnvironment(HRESULT hr, IUnknown* env, IUnknown* outlook) {
    if (SUCCEEDED(hr) && env) HookEnvironment(env);
    return Forward(outlook, hr, env);
}

using CreateEnv_t = HRESULT(WINAPI*)(PCWSTR, PCWSTR, IUnknown*, IUnknown*);
CreateEnv_t CreateEnv_Original = nullptr;

HRESULT WINAPI CreateEnv_Hook(PCWSTR browserFolder, PCWSTR userDataFolder, IUnknown* options, IUnknown* handler) {
    if (!handler) return CreateEnv_Original(browserFolder, userDataFolder, options, handler);
    auto* wrapped = new WrappedHandler(kIID_EnvCompleted, handler, OnEnvironment);
    HRESULT hr = CreateEnv_Original(browserFolder, userDataFolder, options, wrapped);
    wrapped->Release();
    return hr;
}

std::atomic<bool> g_loaderHooked{false};

bool HookLoader(bool apply) {
    HMODULE loader = GetModuleHandleW(L"WebView2Loader.dll");
    if (!loader || g_loaderHooked.exchange(true)) return false;
    auto target = reinterpret_cast<CreateEnv_t>(
        GetProcAddress(loader, "CreateCoreWebView2EnvironmentWithOptions"));
    if (!target) return false;
    WindhawkUtils::SetFunctionHook(target, CreateEnv_Hook, &CreateEnv_Original);
    if (apply) Wh_ApplyHookOperations();
    return true;
}

using LoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR, HANDLE, DWORD);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && !g_loaderHooked.load()) HookLoader(true);
    return module;
}

// ==== Cross-Thread Dispatch for Hot Reload & Clean Unload ====

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

struct RunFromWindowThreadParam {
    RunFromWindowThreadProc_t proc;
    PVOID param;
};

UINT g_runFromWindowThreadMessage = 0;

LRESULT CALLBACK CallWndProcForRunFromWindowThread(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
        if (cwp->message == g_runFromWindowThreadMessage) {
            auto* param = (RunFromWindowThreadParam*)cwp->lParam;
            param->proc(param->param);
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

bool RunOnThread(DWORD thread, HWND window, RunFromWindowThreadProc_t proc, PVOID procParam) {
    if (!thread || !window) return false;
    if (thread == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, CallWndProcForRunFromWindowThread, nullptr, thread);
    if (!hook) return false;
    RunFromWindowThreadParam parcel{proc, procParam};
    SendMessageW(window, g_runFromWindowThreadMessage, 0, (LPARAM)&parcel);
    UnhookWindowsHookEx(hook);
    return true;
}

struct FindWindowOnThread {
    DWORD thread;
    HWND found;
};

BOOL CALLBACK TakeFirstWindow(HWND window, LPARAM param) {
    auto* search = (FindWindowOnThread*)param;
    search->found = window;
    return FALSE;
}

bool RunForView(const PageView& view, RunFromWindowThreadProc_t proc, PVOID procParam) {
    DWORD thread = view.window ? GetWindowThreadProcessId(view.window, nullptr) : 0;
    if (thread) return RunOnThread(thread, view.window, proc, procParam);
    FindWindowOnThread search{view.thread, nullptr};
    EnumThreadWindows(view.thread, TakeFirstWindow, (LPARAM)&search);
    return RunOnThread(view.thread, search.found, proc, procParam);
}

void WINAPI UpdateViewOnThread(PVOID param) {
    IUnknown* controllerKey = static_cast<IUnknown*>(param);
    IUnknown* webview = nullptr;
    std::wstring oldScriptId;

    AcquireSRWLockExclusive(&g_viewsLock);
    for (PageView& v : g_views) {
        if (v.controller == controllerKey) {
            webview = v.webview;
            oldScriptId = v.scriptId;
            v.scriptId.clear();
            bool wantF12 = g_f12Enabled.load();
            if (wantF12 && !v.accelToken.value) {
                AttachF12(v.controller, &v.accelToken);
            } else if (!wantF12 && v.accelToken.value) {
                DetachF12(v.controller, &v.accelToken);
            }
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_viewsLock);

    if (!webview) return;

    using RemoveScript_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR);
    using AddScript_t    = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, IUnknown*);
    using Execute_t      = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, IUnknown*);

    if (!oldScriptId.empty()) {
        reinterpret_cast<RemoveScript_t>(Slot(webview, kWebView_RemoveScriptOnDocumentCreated))(
            webview, oldScriptId.c_str());
    }

    AcquireSRWLockShared(&g_scriptLock);
    std::wstring script = g_script;
    ReleaseSRWLockShared(&g_scriptLock);
    uint64_t gen = g_scriptGen.load();

    auto* updated = new ScriptUpdatedHandler(controllerKey, webview, gen);
    reinterpret_cast<AddScript_t>(Slot(webview, kWebView_AddScriptOnDocumentCreated))(
        webview, script.c_str(), updated);
    updated->Release();

    reinterpret_cast<Execute_t>(Slot(webview, kWebView_ExecuteScript))(
        webview, script.c_str(), nullptr);
}

void WINAPI ReleaseViewOnThread(PVOID param) {
    ReleaseView(*static_cast<PageView*>(param), true);
}

// ==== Windhawk Entry Points ====

BOOL Wh_ModInit() {
    g_runFromWindowThreadMessage = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_new-outlook-patcher");
    RefreshScriptAndSettings();
    if (HookLoader(false)) return TRUE;

    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    auto target = kernelBase ? reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(kernelBase, "LoadLibraryExW"))
                             : nullptr;
    if (!target) return FALSE;
    WindhawkUtils::SetFunctionHook(target, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    RefreshScriptAndSettings();

    std::vector<PageView> snapshot;
    AcquireSRWLockShared(&g_viewsLock);
    snapshot = g_views;  // v.controller is only used as a lookup key on the view's thread
    ReleaseSRWLockShared(&g_viewsLock);

    for (const PageView& v : snapshot) {
        RunForView(v, UpdateViewOnThread, v.controller);
    }
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);

    std::vector<PageView> views;
    AcquireSRWLockExclusive(&g_viewsLock);
    views.swap(g_views);
    ReleaseSRWLockExclusive(&g_viewsLock);

    for (PageView& view : views) {
        if (!RunForView(view, ReleaseViewOnThread, &view)) {
            Wh_Log(L"No window left on WebView thread %lu; skipping teardown", view.thread);
        }
    }
}

void Wh_ModUninit() {
    for (int i = 0; i < 2400 && g_liveObjects.load() > 0; ++i) {
        Sleep(50);
    }
    if (g_liveObjects.load() > 0) {
        Wh_Log(L"WebView2 still holds %d handlers after timeout", g_liveObjects.load());
    }
}
