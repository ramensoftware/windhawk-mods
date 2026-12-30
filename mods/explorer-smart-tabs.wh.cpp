// ==WindhawkMod==
// @id              explorer-smart-tabs
// @name            Explorer Smart Tabs
// @description     Opens folders as tabs in an existing Windows 11 File Explorer window and focuses already-open tabs instead of creating duplicates.
// @description:ar  يفتح المجلدات كعلامات تبويب في نافذة مستكشف الملفات الموجودة في Windows 11 ويركز على التبويبات المفتوحة مسبقاً بدلاً من تكرارها.
// @description:cs  Otevírá složky jako karty v existujícím okně Průzkumníka souborů Windows 11 a místo duplikátů přepíná na již otevřené karty.
// @description:da  Åbner mapper som faner i et eksisterende Windows 11 Stifinder-vindue og fokuserer på allerede åbne faner i stedet for at oprette dubletter.
// @description:de  Öffnet Ordner als Tabs in einem vorhandenen Windows-11-Explorer-Fenster und wechselt zu bereits geöffneten Tabs, statt Duplikate zu erstellen.
// @description:el  Ανοίγει φακέλους ως καρτέλες σε υπάρχον παράθυρο Εξερεύνησης Αρχείων των Windows 11 και εστιάζει σε ήδη ανοιχτές καρτέλες αντί για διπλότυπα.
// @description:es  Abre carpetas como pestañas en una ventana existente del Explorador de archivos de Windows 11 y enfoca las pestañas ya abiertas en lugar de duplicarlas.
// @description:fr  Ouvre les dossiers sous forme d'onglets dans une fenêtre existante de l'Explorateur de fichiers Windows 11 et active les onglets déjà ouverts au lieu d'en créer des doublons.
// @description:hi  फ़ोल्डरों को मौजूदा Windows 11 फ़ाइल एक्सप्लोरर विंडो में टैब के रूप में खोलता है और डुप्लिकेट बनाने के बजाय पहले से खुले टैब पर फ़ोकस करता है।
// @description:hr  Otvara mape kao kartice u postojećem prozoru Istraživača datoteka sustava Windows 11 i fokusira već otvorene kartice umjesto stvaranja duplikata.
// @description:hu  A mappákat lapként nyitja meg egy meglévő Windows 11 Fájlkezelő ablakban, és duplikálás helyett a már megnyitott lapra vált.
// @description:id  Membuka folder sebagai tab di jendela File Explorer Windows 11 yang sudah ada dan memfokuskan tab yang sudah terbuka alih-alih membuat duplikat.
// @description:it  Apre le cartelle come schede in una finestra esistente di Esplora file di Windows 11 e porta in primo piano le schede già aperte invece di crearne duplicati.
// @description:ja  既存の Windows 11 エクスプローラー ウィンドウ内にフォルダーをタブとして開き、重複させずに既に開いているタブへ切り替えます。
// @description:ko  기존 Windows 11 파일 탐색기 창에서 폴더를 탭으로 열고 중복 생성 대신 이미 열린 탭으로 전환합니다.
// @description:nl  Opent mappen als tabbladen in een bestaand Windows 11 Verkenner-venster en schakelt naar reeds geopende tabbladen in plaats van duplicaten te maken.
// @description:pl  Otwiera foldery jako karty w istniejącym oknie Eksploratora plików Windows 11 i przełącza na już otwarte karty zamiast tworzyć duplikaty.
// @description:pt-BR Abre pastas como abas em uma janela existente do Explorador de Arquivos do Windows 11 e foca nas abas já abertas em vez de criar duplicatas.
// @description:ro  Deschide folderele ca file într-o fereastră existentă Explorer din Windows 11 și comută la filele deja deschise în loc să creeze duplicate.
// @description:ru  Открывает папки во вкладках существующего окна Проводника Windows 11 и переключается на уже открытые вкладки вместо создания дубликатов.
// @description:sv  Öppnar mappar som flikar i ett befintligt Windows 11 Utforskaren-fönster och fokuserar på redan öppna flikar i stället för att skapa dubbletter.
// @description:ta  ஏற்கனவே உள்ள Windows 11 கோப்பு உலாவி சாளரத்தில் கோப்புறைகளை தாவல்களாகத் திறந்து, நகல்களை உருவாக்காமல் திறந்திருக்கும் தாவலுக்கு மாற்றுகிறது.
// @description:th  เปิดโฟลเดอร์เป็นแท็บในหน้าต่าง File Explorer ของ Windows 11 ที่มีอยู่ และสลับไปยังแท็บที่เปิดอยู่แล้วแทนการสร้างซ้ำ
// @description:tr  Klasörleri mevcut Windows 11 Dosya Gezgini penceresinde sekme olarak açar ve kopya oluşturmak yerine zaten açık sekmeye odaklanır.
// @description:uk  Відкриває теки у вкладках наявного вікна Провідника Windows 11 та перемикається на вже відкриті вкладки замість створення дублікатів.
// @description:vi  Mở thư mục dưới dạng tab trong cửa sổ File Explorer Windows 11 hiện có và chuyển sang tab đang mở thay vì tạo bản sao.
// @description:zh-CN 在现有的 Windows 11 文件资源管理器窗口中以标签页打开文件夹，并聚焦已打开的标签页而不是重复创建。
// @description:zh-TW 在現有的 Windows 11 檔案總管視窗中以分頁開啟資料夾，並聚焦已開啟的分頁而非重複建立。
// @version         2.0.7
// @author          AFuatK
// @github          https://github.com/AFuatK
// @license         MIT
// @include         explorer.exe
// @include         rundll32.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lshell32 -luuid -lbcrypt
// ==/WindhawkMod==

/*
MIT License

Copyright (c) ALMAS CP
Copyright (c) Explorer Tab Router contributors
Copyright (c) 2026 AFuatK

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

This mod adapts the in-process folder-routing architecture and Windows 11
ExplorerFrame/shell32 symbol hooks from Explorer Tab Router (by afate123) and
Explorer Single Window Tabs (by ALMAS CP), extended with Explorer Smart Tabs
features (target window selection, same-monitor preference, Home tab reuse,
path blacklist/whitelist filtering, max tabs per window, Ctrl bypass, and
double-click empty space to go up).
*/

// ==WindhawkModReadme==
/*
# Explorer Smart Tabs

Opens Windows 11 File Explorer folders as tabs inside an existing Explorer window and switches to already-open tabs instead of creating duplicates.

![Explorer Smart Tabs demo](https://i.imgur.com/bHOXnK6.gif)

## Key Features
* **No Home tab flash & no phantom windows:** Opens routed tabs directly at the target folder instead of flashing a Home tab first, quickly unstages Windows 11's hidden pre-warmed spare Explorer frames when Explorer never calls `ShowWindow` (so they neither pop up nor block the routing queue), keeps `Ctrl`-assisted merges in the same tab, re-reads the source window if you navigate quickly while it loads (e.g., Home → Quick Access), and avoids creating a duplicate tab when Home tab reuse is slow.
* **Smart tab deduplication:** Matches open tabs by exact folder identity (never display-name guessing) and switches directly to the open tab. Optionally search across **all** open Explorer windows (`deduplicateAcrossWindows`).
* **Native behavior preserved:** Runs in-process inside File Explorer—no mouse input swallowing or UI Automation clicking. Normal files, `.zip` archives, phones/cameras under **This PC**, multi-selection, `Alt`+double-click Properties, and middle-click keep their native Windows behavior.
* **Reuse open Home tab:** Navigates a single empty **Home** tab directly instead of opening an extra tab.
* **Double-click empty space to go up (optional):** Enable `doubleClickEmptyToGoUp` to go up one folder level when double-clicking empty space inside a File Explorer folder.
* **Target window & multi-monitor routing:** Choose the `first` or `lastActive` Explorer window, with an optional **same monitor** preference (`preferSameMonitor`).
* **Path filtering, modifiers & limits:** Hold `Shift` to force a separate window, hold `Ctrl` (optional) to bypass deduplication, filter paths in **exclude** or **include** mode (with optional subfolder matching), toggle virtual shell folders (`includeVirtualFolders`), and cap tabs per window (`maxTabsPerWindow`).
* **Full Windhawk localization:** Mod description and all 17 settings are localized across all 28 languages supported by Windhawk.

## Relationship to Existing Mods & Compatibility
* Built on the MIT-licensed routing approach from **Explorer Single Window Tabs** (by ALMAS CP) and **Explorer Tab Router** (by afate123), extending it with direct target-PIDL tab creation (no Home flash), `BrowseObject` `Ctrl`-safe navigation, a fix preventing hidden pre-warmed Explorer frames from being forced visible on timeout (`deferredShows.empty()`), duplicate/stray-window guards, target-window choice, same-monitor routing, Home tab reuse, path filtering, max tabs per window, Ctrl deduplication bypass, and double-click empty space to go up.
* **Do not enable together** with *Explorer Tab Router* or *Explorer Single Window Tabs*, as they hook the same Explorer window-routing path.
* Requires Windows 11 x64 with native File Explorer tabs. Uses internal shell symbols verified on load; future Windows updates may require symbol updates.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- mergeWindows: true
  $name: Route new Explorer windows into tabs
  $name:ar: "توجيه نوافذ المستكشف الجديدة إلى تبويبات"
  $name:cs: "Směrovat nová okna Průzkumníka do karet"
  $name:da: "Send nye Stifinder-vinduer til faner"
  $name:de: "Neue Explorer-Fenster als Tabs öffnen"
  $name:el: "Δρομολόγηση νέων παραθύρων Εξερεύνησης σε καρτέλες"
  $name:es: "Redirigir nuevas ventanas del Explorador a pestañas"
  $name:fr: "Rediriger les nouvelles fenêtres de l Explorateur vers des onglets"
  $name:hi: "नई एक्सप्लोरर विंडो को टैब में भेजें"
  $name:hr: "Preusmjeri nove prozore Istraživača u kartice"
  $name:hu: "Új Fájlkezelő ablakok irányítása lapokra"
  $name:id: "Arahkan jendela Explorer baru ke tab"
  $name:it: "Instrada le nuove finestre di Esplora file in schede"
  $name:ja: "新しいエクスプローラー ウィンドウをタブに統合"
  $name:ko: "새 탐색기 창을 탭으로 통합"
  $name:nl: "Nieuwe Verkenner-vensters naar tabbladen omleiden"
  $name:pl: "Przekieruj nowe okna Eksploratora do kart"
  $name:pt-BR: "Redirecionar novas janelas do Explorador para abas"
  $name:ro: "Redirecționează ferestrele noi Explorer în file"
  $name:ru: "Открывать новые окна Проводника во вкладках"
  $name:sv: "Dirigera nya Utforskaren-fönster till flikar"
  $name:ta: "புதிய உலாவி சாளரங்களை தாவல்களில் திறக்கவும்"
  $name:th: "ส่งหน้าต่าง Explorer ใหม่เข้าไปเป็นแท็บ"
  $name:tr: "Yeni Gezgin pencerelerini sekmelere yönlendir"
  $name:uk: "Спрямовувати нові вікна Провідника у вкладки"
  $name:vi: "Chuyển cửa sổ Explorer mới thành tab"
  $name:zh-CN: "将新的资源管理器窗口路由到标签页"
  $name:zh-TW: "將新的檔案總管視窗路由到分頁"
  $description: Redirects newly opened File Explorer windows into tabs inside an existing Explorer window.
  $description:ar: "يعيد توجيه نوافذ مستكشف الملفات الجديدة إلى علامات تبويب داخل نافذة موجودة."
  $description:cs: "Přesměruje nově otevřená okna Průzkumníka souborů do karet v existujícím okně."
  $description:da: "Omdirigerer nyåbnede Stifinder-vinduer til faner i et eksisterende vindue."
  $description:de: "Leitet neu geöffnete Explorer-Fenster als Tabs in ein vorhandenes Fenster um."
  $description:el: "Ανακατευθύνει τα νέα παράθυρα Εξερεύνησης Αρχείων σε καρτέλες σε υπάρχον παράθυρο."
  $description:es: "Redirige las ventanas recién abiertas del Explorador a pestañas en una ventana existente."
  $description:fr: "Redirige les nouvelles fenêtres vers des onglets d une fenêtre existante."
  $description:hi: "नई खोली गई फ़ाइल एक्सप्लोरर विंडो को मौजूदा विंडो के टैब में रीडायरेक्ट करता है।"
  $description:hr: "Preusmjerava novootvorene prozore Istraživača u kartice postojećeg prozora."
  $description:hu: "Az újonnan megnyitott Fájlkezelő ablakokat egy meglévő ablak lapjaira irányítja."
  $description:id: "Mengarahkan jendela File Explorer yang baru dibuka menjadi tab di jendela yang ada."
  $description:it: "Reindirizza le nuove finestre di Esplora file in schede in una finestra esistente."
  $description:ja: "新しく開かれたエクスプローラー ウィンドウを既存ウィンドウのタブにリダイレクトします。"
  $description:ko: "새로 열린 파일 탐색기 창을 기존 창의 탭으로 리디렉션합니다."
  $description:nl: "Leidt nieuw geopende Verkenner-vensters om naar tabbladen in een bestaand venster."
  $description:pl: "Przekierowuje nowo otwarte okna Eksploratora do kart w istniejącym oknie."
  $description:pt-BR: "Redireciona novas janelas do Explorador para abas em uma janela existente."
  $description:ro: "Redirecționează ferestrele Explorer nou deschise în file într-o fereastră existentă."
  $description:ru: "Перенаправляет новые окна Проводника во вкладки существующего окна."
  $description:sv: "Omdirigerar nyöppnade Utforskaren-fönster till flikar i ett befintligt fönster."
  $description:ta: "புதிதாக திறக்கப்படும் கோப்பு உலாவி சாளரங்களை ஏற்கனவே உள்ள சாளரத்தின் தாவல்களுக்கு திருப்பிவிடுகிறது."
  $description:th: "เปลี่ยนเส้นทางหน้าต่าง File Explorer ที่เปิดใหม่ให้เป็นแท็บในหน้าต่างที่มีอยู่"
  $description:tr: "Yeni açılan Dosya Gezgini pencerelerini mevcut bir penceredeki sekmelere yönlendirir."
  $description:uk: "Перенаправляє нові вікна Провідника у вкладки наявного вікна."
  $description:vi: "Chuyển hướng cửa sổ File Explorer mới mở thành tab trong cửa sổ hiện có."
  $description:zh-CN: "将新打开的文件资源管理器窗口重定向到现有窗口的标签页中。"
  $description:zh-TW: "將新開啟的檔案總管視窗重新導向至現有視窗的分頁中。"
- deduplicateTabs: true
  $name: Focus existing tab instead of duplicating
  $name:ar: "التركيز على علامة التبويب الموجودة بدلاً من التكرار"
  $name:cs: "Přepnout na existující kartu místo duplikování"
  $name:da: "Fokuser eksisterende fane i stedet for at duplikere"
  $name:de: "Vorhandenen Tab fokussieren statt duplizieren"
  $name:el: "Εστίαση σε υπάρχουσα καρτέλα αντί για διπλότυπο"
  $name:es: "Enfocar pestaña existente en lugar de duplicar"
  $name:fr: "Activer l'onglet existant au lieu de dupliquer"
  $name:hi: "डुप्लिकेट करने के बजाय मौजूदा टैब पर फ़ोकस करें"
  $name:hr: "Fokusiraj postojeću karticu umjesto dupliciranja"
  $name:hu: "Váltás a meglévő lapra duplikálás helyett"
  $name:id: "Fokus ke tab yang ada daripada menduplikasi"
  $name:it: "Attiva la scheda esistente invece di duplicare"
  $name:ja: "重複させずに既存のタブへ切り替える"
  $name:ko: "중복 생성 대신 기존 탭으로 전환"
  $name:nl: "Bestaand tabblad activeren in plaats van dupliceren"
  $name:pl: "Przełącz na istniejącą kartę zamiast duplikować"
  $name:pt-BR: "Focar na aba existente em vez de duplicar"
  $name:ro: "Comută la fila existentă în loc de duplicare"
  $name:ru: "Переключаться на существующую вкладку вместо дублирования"
  $name:sv: "Fokusera befintlig flik i stället för att duplicera"
  $name:ta: "நகலெடுக்காமல் ஏற்கனவே உள்ள தாவலுக்கு மாற்றவும்"
  $name:th: "สลับไปยังแท็บที่มีอยู่แทนการสร้างซ้ำ"
  $name:tr: "Kopya açmak yerine mevcut sekmeye odaklan"
  $name:uk: "Перемикатися на наявну вкладку замість дублювання"
  $name:vi: "Chuyển sang tab đang mở thay vì tạo bản sao"
  $name:zh-CN: "聚焦已打开的标签页而不是重复创建"
  $name:zh-TW: "聚焦已開啟的分頁而非重複建立"
  $description: If the folder is already open in a tab, switch to that tab instead of opening a new one.
  $description:ar: "إذا كان المجلد مفتوحاً بالفعل في علامة تبويب، فانتقل إليها بدلاً من فتح أخرى جديدة."
  $description:cs: "Pokud je složka již otevřena na kartě, přepne se na ni místo otevření nové."
  $description:da: "Hvis mappen allerede er åben i en fane, skiftes der til den i stedet for at åbne en ny."
  $description:de: "Wenn der Ordner bereits in einem Tab geöffnet ist, wird dorthin gewechselt statt ein neuer geöffnet."
  $description:el: "Αν ο φάκελος είναι ήδη ανοιχτός σε καρτέλα, μεταβαίνει σε αυτήν αντί να ανοίξει νέα."
  $description:es: "Si la carpeta ya está abierta en una pestaña, cambia a ella en lugar de abrir una nueva."
  $description:fr: "Si le dossier est déjà ouvert dans un onglet, bascule vers celui-ci au lieu d'en ouvrir un nouveau."
  $description:hi: "यदि फ़ोल्डर पहले से किसी टैब में खुला है, तो नया टैब खोलने के बजाय उस पर स्विच करें।"
  $description:hr: "Ako je mapa već otvorena u kartici, prebaci se na nju umjesto otvaranja nove."
  $description:hu: "Ha a mappa már nyitva van egy lapon, új lap nyitása helyett arra vált."
  $description:id: "Jika folder sudah terbuka di tab, beralihlah ke tab tersebut alih-alih membuka tab baru."
  $description:it: "Se la cartella è già aperta in una scheda, passa a quella invece di aprirne una nuova."
  $description:ja: "フォルダーが既にタブで開かれている場合、新しく開かずにそのタブへ切り替えます。"
  $description:ko: "폴더가 이미 탭에 열려 있으면 새 탭을 여는 대신 해당 탭으로 전환합니다."
  $description:nl: "Als de map al in een tabblad is geopend, wordt daarnaar geschakeld in plaats van een nieuw tabblad te openen."
  $description:pl: "Jeśli folder jest już otwarty na karcie, przełącza na nią zamiast otwierać nową."
  $description:pt-BR: "Se a pasta já estiver aberta em uma aba, alterna para ela em vez de abrir uma nova."
  $description:ro: "Dacă folderul este deja deschis într-o filă, comută la aceasta în loc să deschidă una nouă."
  $description:ru: "Если папка уже открыта во вкладке, переключаться на неё вместо открытия новой."
  $description:sv: "Om mappen redan är öppen i en flik växlas det dit i stället för att öppna en ny."
  $description:ta: "கோப்புறை ஏற்கனவே ஒரு தாவலில் திறந்திருந்தால், புதியதைத் திறப்பதற்குப் பதிலாக அதற்கு மாற்றவும்."
  $description:th: "หากโฟลเดอร์เปิดอยู่ในแท็บแล้ว ให้สลับไปยังแท็บนั้นแทนการเปิดใหม่"
  $description:tr: "Klasör zaten bir sekmede açıksa yeni sekme açmak yerine ona geçer."
  $description:uk: "Якщо тека вже відкрита у вкладці, перемикатися на неї замість відкриття нової."
  $description:vi: "Nếu thư mục đã mở trong một tab, hãy chuyển sang tab đó thay vì mở tab mới."
  $description:zh-CN: "如果文件夹已在某个标签页中打开，则切换到该标签页而不是新建标签页。"
  $description:zh-TW: "如果資料夾已在某個分頁中開啟，則切換至該分頁而非新建分頁。"
- deduplicateAcrossWindows: false
  $name: Deduplicate across all Explorer windows
  $name:ar: "منع التكرار عبر جميع نوافذ المستكشف"
  $name:cs: "Zabránit duplikátům napříč všemi okny Průzkumníka"
  $name:da: "Undgå dubletter på tværs af alle Stifinder-vinduer"
  $name:de: "Doppelte Tabs fensterübergreifend vermeiden"
  $name:el: "Αποτροπή διπλότυπων σε όλα τα παράθυρα Εξερεύνησης"
  $name:es: "Evitar duplicados en todas las ventanas del Explorador"
  $name:fr: "Éviter les doublons dans toutes les fenêtres"
  $name:hi: "सभी एक्सप्लोरर विंडो में डुप्लिकेट रोकें"
  $name:hr: "Spriječi duplikate u svim prozorima Istraživača"
  $name:hu: "Duplikáció elkerülése minden Fájlkezelő ablakban"
  $name:id: "Cegah duplikat di semua jendela Explorer"
  $name:it: "Evita duplicati in tutte le finestre di Esplora file"
  $name:ja: "すべてのエクスプローラー ウィンドウで重複を防ぐ"
  $name:ko: "모든 탐색기 창에서 중복 탭 방지"
  $name:nl: "Voorkom duplicaten in alle Verkenner-vensters"
  $name:pl: "Unikaj duplikatów we wszystkich oknach Eksploratora"
  $name:pt-BR: "Evitar duplicatas em todas as janelas do Explorador"
  $name:ro: "Evită duplicatele în toate ferestrele Explorer"
  $name:ru: "Предотвращать дубликаты во всех окнах Проводника"
  $name:sv: "Undvik dubbletter i alla Utforskaren-fönster"
  $name:ta: "அனைத்து கோப்பு உலாவி சாளரங்களிலும் நகல்களைத் தவிர்க்கவும்"
  $name:th: "ป้องกันแท็บซ้ำข้ามทุกหน้าต่าง Explorer"
  $name:tr: "Tüm Gezgin pencerelerinde sekme tekrarını önle"
  $name:uk: "Запобігати дублікатам у всіх вікнах Провідника"
  $name:vi: "Tránh trùng lặp trên mọi cửa sổ Explorer"
  $name:zh-CN: "跨所有资源管理器窗口避免重复标签页"
  $name:zh-TW: "跨所有檔案總管視窗避免重複分頁"
  $description: Search all open File Explorer windows for an existing tab and bring that window forward instead of opening a duplicate.
  $description:ar: "البحث في جميع نوافذ المستكشف المفتوحة عن تبويب موجود وتقديمه للأمام بدلاً من فتح نسخة مكررة."
  $description:cs: "Hledá existující kartu ve všech otevřených oknech Průzkumníka a přenese dané okno do popředí místo otevření duplikátu."
  $description:da: "Søg i alle åbne Stifinder-vinduer efter en eksisterende fane og bring det vindue frem i stedet for at åbne en kopi."
  $description:de: "Sucht in allen offenen Explorer-Fenstern nach einem vorhandenen Tab und holt dieses Fenster nach vorn."
  $description:el: "Αναζητά σε όλα τα ανοιχτά παράθυρα για υπάρχουσα καρτέλα και φέρνει το παράθυρο μπροστά αντί για διπλότυπο."
  $description:es: "Busca en todas las ventanas abiertas una pestaña existente y trae esa ventana al frente en lugar de duplicarla."
  $description:fr: "Recherche un onglet existant dans toutes les fenêtres ouvertes et met cette fenêtre au premier plan."
  $description:hi: "मौजूदा टैब के लिए सभी खुली एक्सप्लोरर विंडो खोजता है और डुप्लिकेट खोलने के बजाय उस विंडो को सामने लाता है।"
  $description:hr: "Pretražuje sve otvorene prozore Istraživača za postojeću karticu i stavlja taj prozor u prvi plan."
  $description:hu: "Minden megnyitott ablakban keresi a meglévő lapot, és azt az ablakot hozza előre duplikálás helyett."
  $description:id: "Mencari tab yang sudah ada di semua jendela Explorer terbuka dan menampilkan jendela itu."
  $description:it: "Cerca una scheda esistente in tutte le finestre aperte di Esplora file e porta quella finestra in primo piano."
  $description:ja: "開いているすべてのエクスプローラー ウィンドウから既存タブを検索し、そのウィンドウを前面に出します。"
  $description:ko: "열려 있는 모든 탐색기 창에서 기존 탭을 찾아 중복 대신 해당 창을 앞으로 가져옵니다."
  $description:nl: "Zoekt in alle open Verkenner-vensters naar een bestaand tabblad en brengt dat venster naar voren."
  $description:pl: "Szuka istniejącej karty we wszystkich otwartych oknach i przenosi to okno na wierzch zamiast otwierać duplikat."
  $description:pt-BR: "Procura uma aba existente em todas as janelas abertas e traz essa janela para a frente em vez de duplicar."
  $description:ro: "Caută o filă existentă în toate ferestrele deschise și aduce acea fereastră în față."
  $description:ru: "Ищет существующую вкладку во всех открытых окнах и выводит нужное окно на передний план."
  $description:sv: "Söker i alla öppna Utforskaren-fönster efter en befintlig flik och tar fram det fönstret."
  $description:ta: "திறந்திருக்கும் அனைத்து சாளரங்களிலும் தேடி, நகலுக்குப் பதிலாக அந்தச் சாளரத்தை முன்னால் கொண்டு வரும்."
  $description:th: "ค้นหาแท็บที่เปิดอยู่แล้วในทุกหน้าต่าง Explorer และดึงหน้าต่างนั้นมาด้านหน้า"
  $description:tr: "Açık olan tüm Dosya Gezgini pencerelerinde aynı klasörü arar; kopya açmak yerine o pencereyi öne getirir."
  $description:uk: "Шукає наявну вкладку у всіх відкритих вікнах та виводить потрібне вікно на передній план."
  $description:vi: "Tìm tab đã mở trên tất cả cửa sổ Explorer và đưa cửa sổ đó lên trước thay vì mở trùng."
  $description:zh-CN: "在所有打开的资源管理器窗口中查找现有标签页并置前该窗口，避免重复打开。"
  $description:zh-TW: "在所有開啟的檔案總管視窗中尋找現有分頁並將該視窗移至最前，避免重複開啟。"
- reuseHomeTab: true
  $name: Reuse open Home tab
  $name:ar: "إعادة استخدام علامة تبويب الرئيسية المفتوحة"
  $name:cs: "Znovu použít otevřenou kartu Domů"
  $name:da: "Genbrug åben Hjem-fane"
  $name:de: "Geöffneten Start-Tab wiederverwenden"
  $name:el: "Επαναχρησιμοποίηση ανοιχτής καρτέλας Αρχική"
  $name:es: "Reutilizar pestaña Inicio abierta"
  $name:fr: "Réutiliser l'onglet Accueil ouvert"
  $name:hi: "खुले होम टैब का पुनः उपयोग करें"
  $name:hr: "Ponovno koristi otvorenu karticu Početna"
  $name:hu: "Nyitott Kezdőlap fül újrahasználata"
  $name:id: "Gunakan kembali tab Beranda yang terbuka"
  $name:it: "Riutilizza la scheda Home aperta"
  $name:ja: "開いているホーム タブを再利用"
  $name:ko: "열린 홈 탭 재사용"
  $name:nl: "Geopend tabblad Start opnieuw gebruiken"
  $name:pl: "Użyj ponownie otwartej karty Strona główna"
  $name:pt-BR: "Reutilizar aba Início aberta"
  $name:ro: "Refolosește fila Acasă deschisă"
  $name:ru: "Повторно использовать открытую вкладку Главная"
  $name:sv: "Återanvänd öppen Hem-flik"
  $name:ta: "திறந்த முகப்பு தாவலை மீண்டும் பயன்படுத்தவும்"
  $name:th: "ใช้แท็บหน้าแรกที่เปิดอยู่ซ้ำ"
  $name:tr: "Açık Giriş sekmesini yeniden kullan"
  $name:uk: "Повторно використовувати відкриту вкладку Головна"
  $name:vi: "Tái sử dụng tab Trang chủ đang mở"
  $name:zh-CN: "复用已打开的主页标签页"
  $name:zh-TW: "重複使用已開啟的首頁分頁"
  $description: Navigate an already-open Home tab directly instead of opening another tab.
  $description:ar: "الانتقال مباشرة في علامة تبويب الرئيسية المفتوحة بدلاً من فتح أخرى جديدة."
  $description:cs: "Přejít přímo na již otevřené kartě Domů místo otevírání další."
  $description:da: "Naviger direkte i en allerede åben Hjem-fane i stedet for at åbne en ny."
  $description:de: "Einen bereits geöffneten Start-Tab direkt verwenden, statt einen weiteren zu öffnen."
  $description:el: "Πλοήγηση απευθείας σε ήδη ανοιχτή καρτέλα Αρχική αντί για άνοιγμα νέας."
  $description:es: "Navegar directamente en una pestaña Inicio ya abierta en lugar de abrir otra."
  $description:fr: "Naviguer directement dans un onglet Accueil déjà ouvert au lieu d'en ouvrir un autre."
  $description:hi: "दूसरा टैब खोलने के बजाय पहले से खुले होम टैब में सीधे नेविगेट करें।"
  $description:hr: "Izravno otvori u već otvorenoj kartici Početna umjesto otvaranja nove."
  $description:hu: "Új lap nyitása helyett közvetlenül a már nyitott Kezdőlap fület használja."
  $description:id: "Arahkan tab Beranda yang sudah terbuka secara langsung alih-alih membuka tab lain."
  $description:it: "Usa direttamente una scheda Home già aperta invece di aprirne un'altra."
  $description:ja: "新しいタブを開く代わりに、既に開いているホーム タブで直接移動します。"
  $description:ko: "새 탭을 열지 않고 이미 열린 홈 탭에서 바로 이동합니다."
  $description:nl: "Navigeer direct in een reeds geopend tabblad Start in plaats van een nieuw tabblad te openen."
  $description:pl: "Przejdź bezpośrednio na już otwartej karcie Strona główna zamiast otwierać kolejną."
  $description:pt-BR: "Navegar diretamente em uma aba Início já aberta em vez de abrir outra."
  $description:ro: "Navighează direct într-o filă Acasă deja deschisă în loc să deschidă alta."
  $description:ru: "Открывать папку прямо в уже открытой вкладке Главная вместо создания новой."
  $description:sv: "Navigera direkt i en redan öppen Hem-flik i stället för att öppna en ny."
  $description:ta: "மற்றொரு தாவலைத் திறப்பதற்குப் பதிலாக ஏற்கனவே திறந்த முகப்பு தாவலைப் பயன்படுத்தவும்."
  $description:th: "ใช้แท็บหน้าแรกที่เปิดอยู่แล้วนำทางโดยตรงแทนการเปิดแท็บใหม่"
  $description:tr: "Yeni sekme açmak yerine zaten açık olan Giriş sekmesini doğrudan hedef klasöre yönlendirir."
  $description:uk: "Відкривати теку прямо у вже відкритій вкладці Головна замість створення нової."
  $description:vi: "Điều hướng trực tiếp trên tab Trang chủ đang mở thay vì mở thêm tab mới."
  $description:zh-CN: "直接使用已打开的主页标签页进行导航，而不是新建标签页。"
  $description:zh-TW: "直接使用已開啟的首頁分頁進行導覽，而非新建分頁。"
- shiftOpensNewWindow: true
  $name: Shift + double-click opens new window
  $name:ar: "Shift + نقر مزدوج يفتح نافذة جديدة"
  $name:cs: "Shift + dvojklik otevře nové okno"
  $name:da: "Shift + dobbeltklik åbner nyt vindue"
  $name:de: "Umschalt + Doppelklick öffnet neues Fenster"
  $name:el: "Shift + διπλό κλικ ανοίγει νέο παράθυρο"
  $name:es: "Shift + doble clic abre una ventana nueva"
  $name:fr: "Maj + double-clic ouvre une nouvelle fenêtre"
  $name:hi: "Shift + डबल-क्लिक नई विंडो खोलता है"
  $name:hr: "Shift + dvoklik otvara novi prozor"
  $name:hu: "Shift + dupla kattintás új ablakot nyit"
  $name:id: "Shift + klik ganda membuka jendela baru"
  $name:it: "Maiusc + doppio clic apre una nuova finestra"
  $name:ja: "Shift + ダブルクリックで新しいウィンドウを開く"
  $name:ko: "Shift + 더블 클릭으로 새 창 열기"
  $name:nl: "Shift + dubbelklik opent nieuw venster"
  $name:pl: "Shift + dwuklik otwiera nowe okno"
  $name:pt-BR: "Shift + clique duplo abre nova janela"
  $name:ro: "Shift + dublu-clic deschide o fereastră nouă"
  $name:ru: "Shift + двойной клик открывает новое окно"
  $name:sv: "Shift + dubbelklick öppnar nytt fönster"
  $name:ta: "Shift + இரட்டைக் கிளிக் புதிய சாளரத்தைத் திறக்கும்"
  $name:th: "Shift + ดับเบิลคลิกเปิดหน้าต่างใหม่"
  $name:tr: "Shift + çift tık yeni pencerede açar"
  $name:uk: "Shift + подвійний клік відкриває нове вікно"
  $name:vi: "Shift + nhấp đúp mở cửa sổ mới"
  $name:zh-CN: "Shift + 双击打开新窗口"
  $name:zh-TW: "Shift + 雙擊開啟新視窗"
  $description: Temporarily bypass tab opening when holding Shift while double-clicking a folder.
  $description:ar: "تجاوز فتح علامة التبويب مؤقتاً عند الضغط باستمرار على Shift أثناء النقر المزدوج على مجلد."
  $description:cs: "Dočasně obejde otevírání na kartě při podržení Shift během dvojkliku na složku."
  $description:da: "Omgå midlertidigt faneåbning, når du holder Shift nede under dobbeltklik på en mappe."
  $description:de: "Tab-Öffnung vorübergehend umgehen, wenn beim Doppelklick auf einen Ordner Umschalt gedrückt wird."
  $description:el: "Προσωρινή παράκαμψη ανοίγματος καρτέλας κρατώντας πατημένο το Shift κατά το διπλό κλικ."
  $description:es: "Omitir temporalmente la apertura en pestaña al mantener Shift al hacer doble clic en una carpeta."
  $description:fr: "Contourner temporairement l'ouverture en onglet en maintenant Maj lors d'un double-clic."
  $description:hi: "फ़ोल्डर पर डबल-क्लिक करते समय Shift दबाए रखने पर टैब खोलने को अस्थायी रूप से बायपास करें।"
  $description:hr: "Privremeno zaobiđi otvaranje kartice dok držiš Shift pri dvokliku na mapu."
  $description:hu: "Ideiglenesen megkerüli a lapnyitást, ha dupla kattintáskor lenyomva tartod a Shiftet."
  $description:id: "Lewati sementara pembukaan tab saat menahan Shift sambil mengklik ganda folder."
  $description:it: "Bypassa temporaneamente l'apertura in scheda tenendo premuto Maiusc durante il doppio clic."
  $description:ja: "Shift キーを押しながらフォルダーをダブルクリックすると、一時的にタブ動作をバイパスします。"
  $description:ko: "Shift 키를 누른 채 폴더를 더블 클릭하면 일시적으로 탭 열기를 건너뜁니다."
  $description:nl: "Sla tijdelijk het openen in tabblad over door Shift ingedrukt te houden bij dubbelklikken."
  $description:pl: "Tymczasowo pomiń otwieranie na karcie, przytrzymując Shift podczas dwukliku."
  $description:pt-BR: "Ignorar temporariamente a abertura em aba ao segurar Shift ao clicar duas vezes."
  $description:ro: "Omite temporar deschiderea în filă ținând apăsat Shift la dublu-clic pe un folder."
  $description:ru: "Временно отключает открытие во вкладке при удержании Shift во время двойного клика."
  $description:sv: "Kringgå tillfälligt fliköppning genom att hålla ned Shift vid dubbelklick på en mapp."
  $description:ta: "கோப்புறையை இரட்டைக் கிளிக் செய்யும்போது Shift ஐப் பிடித்துக் கொண்டால் தற்காலிகமாக புதிய சாளரத்தில் திறக்கும்."
  $description:th: "ข้ามการเปิดในแท็บชั่วคราวเมื่อกด Shift ค้างไว้ขณะดับเบิลคลิกโฟลเดอร์"
  $description:tr: "Klasöre çift tıklarken Shift basılı tutulduğunda sekme açmayı geçici olarak atlar."
  $description:uk: "Тимчасово вимикає відкриття у вкладці при утриманні Shift під час подвійного кліку."
  $description:vi: "Tạm thời bỏ qua việc mở tab khi giữ Shift lúc nhấp đúp vào thư mục."
  $description:zh-CN: "按住 Shift 键双击文件夹时临时绕过标签页打开。"
  $description:zh-TW: "按住 Shift 鍵雙擊資料夾時暫時略過分頁開啟。"
- ctrlBypassDeduplicate: false
  $name: Hold Ctrl to bypass deduplication
  $name:ar: "الضغط على Ctrl لتخطي منع التكرار"
  $name:cs: "Podržením Ctrl přeskočit deduplikaci"
  $name:da: "Hold Ctrl nede for at ignorere dubletkontrol"
  $name:de: "Strg gedrückt halten, um Duplikate zu erlauben"
  $name:el: "Κρατήστε Ctrl για παράκαμψη ελέγχου διπλότυπων"
  $name:es: "Mantener Ctrl para omitir la deduplicación"
  $name:fr: "Maintenir Ctrl pour autoriser un onglet en double"
  $name:hi: "डुप्लिकेट की अनुमति देने के लिए Ctrl दबाए रखें"
  $name:hr: "Drži Ctrl za preskakanje deduplikacije"
  $name:hu: "Ctrl lenyomásával duplikátum engedélyezése"
  $name:id: "Tahan Ctrl untuk melewati deduplikasi"
  $name:it: "Tieni premuto Ctrl per consentire duplicati"
  $name:ja: "Ctrl を押しながらで重複チェックをスキップ"
  $name:ko: "Ctrl을 눌러 중복 방지 건너뛰기"
  $name:nl: "Houd Ctrl ingedrukt om duplicaten toe te staan"
  $name:pl: "Przytrzymaj Ctrl, aby pominąć deduplikację"
  $name:pt-BR: "Segurar Ctrl para ignorar deduplicação"
  $name:ro: "Ține apăsat Ctrl pentru a permite duplicate"
  $name:ru: "Удерживать Ctrl, чтобы разрешить дубликат"
  $name:sv: "Håll Ctrl nedtryckt för att tillåta dubbletter"
  $name:ta: "நகலைத் தவிர்க்க Ctrl-ஐ அழுத்திப் பிடிக்கவும்"
  $name:th: "กด Ctrl ค้างเพื่อข้ามการตรวจแท็บซ้ำ"
  $name:tr: "Ctrl basılıyken tekilleştirmeyi atla"
  $name:uk: "Утримувати Ctrl, щоб дозволити дублікат"
  $name:vi: "Giữ Ctrl để bỏ qua chống trùng lặp"
  $name:zh-CN: "按住 Ctrl 跳过重复标签页检查"
  $name:zh-TW: "按住 Ctrl 略過重複分頁檢查"
  $description: Holding Ctrl while double-clicking forces opening a fresh tab copy even if already open.
  $description:ar: "الضغط على Ctrl أثناء النقر المزدوج يفتح نسخة تبويب جديدة حتى لو كانت مفتوحة."
  $description:cs: "Podržením Ctrl při dvojkliku otevře novou kopii karty i když je již otevřená."
  $description:da: "Holder du Ctrl nede ved dobbeltklik, åbnes en ny fane selvom mappen er åben."
  $description:de: "Mit gedrückter Strg-Taste wird trotz bereits offenem Tab eine neue Kopie geöffnet."
  $description:el: "Κρατώντας Ctrl σε διπλό κλικ ανοίγει νέα καρτέλα ακόμα κι αν υπάρχει ήδη."
  $description:es: "Al mantener Ctrl durante doble clic se abre una nueva pestaña aunque ya esté abierta."
  $description:fr: "Maintenir Ctrl lors d'un double-clic ouvre un nouvel onglet même s'il existe déjà."
  $description:hi: "डबल-क्लिक करते समय Ctrl दबाए रखने पर पहले से खुले होने के बावजूद नया टैब खुलता है।"
  $description:hr: "Držanjem Ctrl pri dvokliku otvara novu kopiju kartice čak i ako je već otvorena."
  $description:hu: "Ctrl lenyomásával dupla kattintáskor új lapnyitást kényszerít."
  $description:id: "Menahan Ctrl saat klik ganda membuka salinan tab baru meski sudah terbuka."
  $description:it: "Tenendo premuto Ctrl durante il doppio clic apre comunque una nuova scheda."
  $description:ja: "ダブルクリック時に Ctrl を押していると、既に開いていても新しいタブを開きます。"
  $description:ko: "더블 클릭 시 Ctrl을 누르고 있으면 이미 열려 있어도 새 탭으로 엽니다."
  $description:nl: "Door Ctrl ingedrukt te houden wordt altijd een nieuw tabblad geopend, ook als het al open staat."
  $description:pl: "Przytrzymanie Ctrl przy podwójnym kliku otwiera nową kartę mimo istniejącej."
  $description:pt-BR: "Segurar Ctrl no clique duplo força abrir uma nova aba mesmo se já estiver aberta."
  $description:ro: "Menținerea Ctrl la dublu clic deschide o filă nouă chiar dacă există deja."
  $description:ru: "Удерживание Ctrl при двойном клике открывает новую копию вкладки даже если она уже открыта."
  $description:sv: "Att hålla Ctrl vid dubbelklick tvingar fram en ny flik även om den redan är öppen."
  $description:ta: "இரட்டை கிளிக் செய்யும்போது Ctrl அழுத்திப் பிடித்தால் புதிய தாவலாகத் திறக்கும்."
  $description:th: "กด Ctrl ค้างขณะดับเบิลคลิกเพื่อเปิดแท็บใหม่แม้เปิดอยู่แล้ว"
  $description:tr: "Çift tık sırasında Ctrl basılı tutulduğunda sekme zaten açık olsa bile yeni kopya sekme açar."
  $description:uk: "Утримування Ctrl під час подвійного кліку відкриває нову копію вкладки."
  $description:vi: "Giữ Ctrl khi nhấp đúp sẽ mở bản sao tab mới dù đã mở."
  $description:zh-CN: "双击时按住 Ctrl，即使文件夹已打开也会强制打开新标签页。"
  $description:zh-TW: "雙擊時按住 Ctrl，即使資料夾已開啟也會強制開啟新分頁。"
- targetWindow: first
  $name: Target Explorer window
  $name:ar: "نافذة المستكشف المستهدفة"
  $name:cs: "Cílové okno Průzkumníka"
  $name:da: "Målvindue i Stifinder"
  $name:de: "Ziel-Explorer-Fenster"
  $name:el: "Παράθυρο προορισμού Εξερεύνησης"
  $name:es: "Ventana de destino del Explorador"
  $name:fr: "Fenêtre cible de l'Explorateur"
  $name:hi: "लक्षित एक्सप्लोरर विंडो"
  $name:hr: "Ciljni prozor Istraživača"
  $name:hu: "Cél Fájlkezelő ablak"
  $name:id: "Jendela Explorer target"
  $name:it: "Finestra di destinazione di Esplora file"
  $name:ja: "対象のエクスプローラー ウィンドウ"
  $name:ko: "대상 탐색기 창"
  $name:nl: "Doelvenster van Verkenner"
  $name:pl: "Docelowe okno Eksploratora"
  $name:pt-BR: "Janela de destino do Explorador"
  $name:ro: "Fereastra Explorer țintă"
  $name:ru: "Целевое окно Проводника"
  $name:sv: "Målfönster i Utforskaren"
  $name:ta: "இலக்கு கோப்பு உலாவி சாளரம்"
  $name:th: "หน้าต่าง Explorer เป้าหมาย"
  $name:tr: "Hedef Gezgin penceresi"
  $name:uk: "Цільове вікно Провідника"
  $name:vi: "Cửa sổ Explorer đích"
  $name:zh-CN: "目标资源管理器窗口"
  $name:zh-TW: "目標檔案總管視窗"
  $description: Which existing File Explorer window receives the new tab when multiple windows are open.
  $description:ar: "أي نافذة موجودة من مستكشف الملفات تستقبل علامة التبويب الجديدة عند فتح عدة نوافذ."
  $description:cs: "Které existující okno Průzkumníka obdrží novou kartu při více otevřených oknech."
  $description:da: "Hvilket eksisterende Stifinder-vindue der modtager den nye fane, når flere vinduer er åbne."
  $description:de: "Welches vorhandene Explorer-Fenster den neuen Tab erhält, wenn mehrere Fenster geöffnet sind."
  $description:el: "Ποιο υπάρχον παράθυρο δέχεται τη νέα καρτέλα όταν είναι ανοιχτά πολλά παράθυρα."
  $description:es: "Qué ventana existente del Explorador recibe la nueva pestaña cuando hay varias abiertas."
  $description:fr: "Quelle fenêtre existante reçoit le nouvel onglet lorsque plusieurs fenêtres sont ouvertes."
  $description:hi: "कई विंडो खुली होने पर कौन सी मौजूदा विंडो नया टैब प्राप्त करेगी।"
  $description:hr: "Koji postojeći prozor Istraživača prima novu karticu kad je otvoreno više prozora."
  $description:hu: "Melyik meglévő Fájlkezelő ablak kapja az új lapot, ha több ablak van nyitva."
  $description:id: "Jendela File Explorer mana yang menerima tab baru saat beberapa jendela terbuka."
  $description:it: "Quale finestra esistente riceve la nuova scheda quando sono aperte più finestre."
  $description:ja: "複数のウィンドウが開いている場合に、どのウィンドウで新しいタブを開くかを選択します。"
  $description:ko: "여러 창이 열려 있을 때 새 탭을 추가할 기존 탐색기 창을 선택합니다."
  $description:nl: "Welk bestaand Verkenner-venster het nieuwe tabblad ontvangt als er meerdere open zijn."
  $description:pl: "Które istniejące okno Eksploratora otrzyma nową kartę, gdy otwartych jest wiele okien."
  $description:pt-BR: "Qual janela existente recebe a nova aba quando várias janelas estão abertas."
  $description:ro: "Care fereastră existentă primește fila nouă când sunt deschise mai multe ferestre."
  $description:ru: "Какое существующее окно Проводника получит новую вкладку при нескольких открытых окнах."
  $description:sv: "Vilket befintligt Utforskaren-fönster som tar emot den nya fliken när flera är öppna."
  $description:ta: "பல சாளரங்கள் திறந்திருக்கும்போது புதிய தாவலைப் பெறும் சாளரத்தைத் தேர்ந்தெடுக்கவும்."
  $description:th: "เลือกหน้าต่าง File Explorer ที่มีอยู่ที่จะรับแท็บใหม่เมื่อเปิดหลายหน้าต่าง"
  $description:tr: "Birden fazla pencere açıkken yeni sekmenin hangi Dosya Gezgini penceresine ekleneceğini belirler."
  $description:uk: "Яке наявне вікно Провідника отримає нову вкладку, якщо відкрито кілька вікон."
  $description:vi: "Cửa sổ File Explorer hiện có nào sẽ nhận tab mới khi có nhiều cửa sổ đang mở."
  $description:zh-CN: "打开多个窗口时，决定由哪个现有资源管理器窗口接收新标签页。"
  $description:zh-TW: "開啟多個視窗時，決定由哪個現有檔案總管視窗接收新分頁。"
  $options:
  - first: First found window
  - lastActive: Most recently active window
  $options:ar:
  - first: "أول نافذة يتم العثور عليها"
  - lastActive: "أحدث نافذة نشطة"
  $options:cs:
  - first: "První nalezené okno"
  - lastActive: "Poslední aktivní okno"
  $options:da:
  - first: "Først fundne vindue"
  - lastActive: "Senest aktive vindue"
  $options:de:
  - first: "Zuerst gefundenes Fenster"
  - lastActive: "Zuletzt aktives Fenster"
  $options:el:
  - first: "Πρώτο παράθυρο που βρέθηκε"
  - lastActive: "Πιο πρόσφατα ενεργό παράθυρο"
  $options:es:
  - first: "Primera ventana encontrada"
  - lastActive: "Última ventana activa"
  $options:fr:
  - first: "Première fenêtre trouvée"
  - lastActive: "Dernière fenêtre active"
  $options:hi:
  - first: "पहली मिली विंडो"
  - lastActive: "हाल ही में सक्रिय विंडो"
  $options:hr:
  - first: "Prvi pronađeni prozor"
  - lastActive: "Zadnje aktivni prozor"
  $options:hu:
  - first: "Első megtalált ablak"
  - lastActive: "Legutóbb aktív ablak"
  $options:id:
  - first: "Jendela pertama yang ditemukan"
  - lastActive: "Jendela terakhir aktif"
  $options:it:
  - first: "Prima finestra trovata"
  - lastActive: "Finestra attiva più di recente"
  $options:ja:
  - first: "最初に見つかったウィンドウ"
  - lastActive: "最後にアクティブだったウィンドウ"
  $options:ko:
  - first: "처음 발견된 창"
  - lastActive: "가장 최근에 활성화된 창"
  $options:nl:
  - first: "Eerst gevonden venster"
  - lastActive: "Laatst actieve venster"
  $options:pl:
  - first: "Pierwsze znalezione okno"
  - lastActive: "Ostatnio aktywne okno"
  $options:pt-BR:
  - first: "Primeira janela encontrada"
  - lastActive: "Janela ativa mais recente"
  $options:ro:
  - first: "Prima fereastră găsită"
  - lastActive: "Ultima fereastră activă"
  $options:ru:
  - first: "Первое найденное окно"
  - lastActive: "Последнее активное окно"
  $options:sv:
  - first: "Först hittade fönster"
  - lastActive: "Senast aktiva fönster"
  $options:ta:
  - first: "முதலில் கிடைத்த சாளரம்"
  - lastActive: "சமீபத்தில் செயலில் இருந்த சாளரம்"
  $options:th:
  - first: "หน้าต่างแรกที่พบ"
  - lastActive: "หน้าต่างที่ใช้งานล่าสุด"
  $options:tr:
  - first: "İlk bulunan pencere"
  - lastActive: "En son aktif pencere"
  $options:uk:
  - first: "Перше знайдене вікно"
  - lastActive: "Останнє активне вікно"
  $options:vi:
  - first: "Cửa sổ tìm thấy đầu tiên"
  - lastActive: "Cửa sổ hoạt động gần đây nhất"
  $options:zh-CN:
  - first: "第一个找到的窗口"
  - lastActive: "最近活动的窗口"
  $options:zh-TW:
  - first: "第一個找到的視窗"
  - lastActive: "最近使用中的視窗"
- preferSameMonitor: false
  $name: Prefer window on the same monitor
  $name:ar: "تفضيل النافذة على نفس الشاشة"
  $name:cs: "Upřednostnit okno na stejném monitoru"
  $name:da: "Foretræk vindue på samme skærm"
  $name:de: "Fenster auf demselben Monitor bevorzugen"
  $name:el: "Προτίμηση παραθύρου στην ίδια οθόνη"
  $name:es: "Preferir ventana en el mismo monitor"
  $name:fr: "Préférer la fenêtre sur le même écran"
  $name:hi: "उसी मॉनिटर की विंडो को प्राथमिकता दें"
  $name:hr: "Preferiraj prozor na istom monitoru"
  $name:hu: "Azonos monitoron lévő ablak előnyben részesítése"
  $name:id: "Utamakan jendela di monitor yang sama"
  $name:it: "Preferisci la finestra sullo stesso monitor"
  $name:ja: "同じモニターのウィンドウを優先"
  $name:ko: "같은 모니터의 창 우선"
  $name:nl: "Voorkeur voor venster op hetzelfde scherm"
  $name:pl: "Preferuj okno na tym samym monitorze"
  $name:pt-BR: "Preferir janela no mesmo monitor"
  $name:ro: "Preferă fereastra pe același monitor"
  $name:ru: "Предпочитать окно на том же мониторе"
  $name:sv: "Föredra fönster på samma skärm"
  $name:ta: "அதே திரையில் உள்ள சாளரத்தை விரும்பு"
  $name:th: "เลือกหน้าต่างบนจอภาพเดียวกันก่อน"
  $name:tr: "Aynı monitördeki pencereyi tercih et"
  $name:uk: "Віддавати перевагу вікну на тому самому моніторі"
  $name:vi: "Ưu tiên cửa sổ trên cùng màn hình"
  $name:zh-CN: "优先使用同一显示器上的窗口"
  $name:zh-TW: "優先使用同一顯示器上的視窗"
  $description: For multi-monitor setups, open new tabs in an Explorer window on the same monitor as the click.
  $description:ar: "لإعدادات الشاشات المتعددة، افتح التبويبات الجديدة في نافذة المستكشف على نفس شاشة النقر."
  $description:cs: "Pro více monitorů otevírá nové karty v okně Průzkumníka na stejném monitoru jako kliknutí."
  $description:da: "Til opsætninger med flere skærme åbnes nye faner i et Stifinder-vindue på samme skærm som klikket."
  $description:de: "Öffnet bei mehreren Monitoren neue Tabs in einem Explorer-Fenster auf demselben Bildschirm wie der Klick."
  $description:el: "Για πολλαπλές οθόνες, ανοίγει νέες καρτέλες σε παράθυρο της ίδιας οθόνης με το κλικ."
  $description:es: "En configuraciones multimonitor, abre pestañas en una ventana del Explorador del mismo monitor que el clic."
  $description:fr: "Pour le multi-écrans, ouvre les nouveaux onglets dans une fenêtre située sur le même écran que le clic."
  $description:hi: "मल्टी-मॉनिटर सेटअप के लिए, क्लिक वाले मॉनिटर की एक्सप्लोरर विंडो में नया टैब खोलता है।"
  $description:hr: "Za više monitora otvara nove kartice u prozoru Istraživača na istom monitoru kao klik."
  $description:hu: "Többmonitoros rendszernél a kattintás monitorján lévő Fájlkezelő ablakban nyitja az új lapot."
  $description:id: "Untuk multi-monitor, buka tab baru di jendela Explorer pada monitor yang sama dengan klik."
  $description:it: "Con più monitor, apre le nuove schede in una finestra di Esplora file sullo stesso monitor del clic."
  $description:ja: "マルチモニター環境で、クリックしたのと同じモニターにあるウィンドウに新しいタブを開きます。"
  $description:ko: "다중 모니터 환경에서 클릭한 위치와 같은 모니터에 있는 탐색기 창에 새 탭을 엽니다."
  $description:nl: "Opent bij meerdere schermen nieuwe tabbladen in een Verkenner-venster op hetzelfde scherm als de klik."
  $description:pl: "W konfiguracji wielomonitorowej otwiera nowe karty w oknie na tym samym monitorze co kliknięcie."
  $description:pt-BR: "Para múltiplos monitores, abre novas abas na janela do Explorador do mesmo monitor do clique."
  $description:ro: "Pentru mai multe monitoare, deschide file noi în fereastra Explorer de pe același monitor."
  $description:ru: "Для нескольких мониторов открывает новые вкладки в окне Проводника на том же экране."
  $description:sv: "För flera skärmar öppnas nya flikar i ett Utforskaren-fönster på samma skärm som klicket."
  $description:ta: "பல திரை அமைப்பில், கிளிக் செய்த அதே திரையில் உள்ள சாளரத்தில் புதிய தாவலைத் திறக்கும்."
  $description:th: "สำหรับหลายจอภาพ จะเปิดแท็บใหม่ในหน้าต่าง Explorer บนจอเดียวกับที่คลิก"
  $description:tr: "Çoklu ekran kullananlarda yeni sekmeyi tıklamanın yapıldığı monitördeki Gezgin penceresinde açar."
  $description:uk: "Для кількох моніторів відкриває нові вкладки у вікні Провідника на тому самому екрані."
  $description:vi: "Với nhiều màn hình, mở tab mới trong cửa sổ Explorer trên cùng màn hình nơi nhấp chuột."
  $description:zh-CN: "在多显示器环境下，于点击所在显示器的资源管理器窗口中打开新标签页。"
  $description:zh-TW: "在多顯示器環境下，於點擊所在顯示器的檔案總管視窗中開啟新分頁。"
- focusWindow: true
  $name: Bring window to foreground
  $name:ar: "إحضار النافذة إلى المقدمة"
  $name:cs: "Přenést okno do popředí"
  $name:da: "Bring vindue i forgrunden"
  $name:de: "Fenster in den Vordergrund bringen"
  $name:el: "Φέρτε το παράθυρο στο προσκήνιο"
  $name:es: "Traer ventana al frente"
  $name:fr: "Mettre la fenêtre au premier plan"
  $name:hi: "विंडो को सामने लाएँ"
  $name:hr: "Dovedi prozor u prvi plan"
  $name:hu: "Ablak előtérbe hozása"
  $name:id: "Bawa jendela ke depan"
  $name:it: "Porta la finestra in primo piano"
  $name:ja: "ウィンドウを最前面に表示"
  $name:ko: "창을 앞으로 가져오기"
  $name:nl: "Venster naar voren brengen"
  $name:pl: "Przenieś okno na pierwszy plan"
  $name:pt-BR: "Trazer janela para frente"
  $name:ro: "Adu fereastra în prim-plan"
  $name:ru: "Выводить окно на передний план"
  $name:sv: "Ta fram fönstret i förgrunden"
  $name:ta: "சாளரத்தை முன்னால் கொண்டு வா"
  $name:th: "นำหน้าต่างขึ้นมาด้านหน้า"
  $name:tr: "Pencereyi öne getir"
  $name:uk: "Виводити вікно на передній план"
  $name:vi: "Đưa cửa sổ lên phía trước"
  $name:zh-CN: "将窗口置前"
  $name:zh-TW: "將視窗置前"
  $description: Restore and focus the target File Explorer window when opening or switching to a tab.
  $description:ar: "استعادة نافذة مستكشف الملفات المستهدفة والتركيز عليها عند فتح علامة تبويب أو التبديل إليها."
  $description:cs: "Obnoví a zaměří cílové okno Průzkumníka při otevření nebo přepnutí na kartu."
  $description:da: "Gendan og fokuser på målvinduet i Stifinder ved åbning eller skift af fane."
  $description:de: "Stellt das Ziel-Explorer-Fenster beim Öffnen oder Wechseln eines Tabs wieder her und fokussiert es."
  $description:el: "Επαναφορά και εστίαση στο παράθυρο προορισμού κατά το άνοιγμα ή την εναλλαγή καρτέλας."
  $description:es: "Restaura y enfoca la ventana de destino al abrir o cambiar a una pestaña."
  $description:fr: "Restaure et active la fenêtre cible lors de l'ouverture ou du basculement vers un onglet."
  $description:hi: "टैब खोलने या स्विच करने पर लक्षित फ़ाइल एक्सप्लोरर विंडो को पुनर्स्थापित और फ़ोकस करें।"
  $description:hr: "Vrati i fokusiraj ciljni prozor Istraživača pri otvaranju ili prebacivanju na karticu."
  $description:hu: "Lap megnyitásakor vagy váltásakor visszaállítja és fókuszba hozza a cél Fájlkezelő ablakot."
  $description:id: "Pulihkan dan fokuskan jendela File Explorer target saat membuka atau beralih ke tab."
  $description:it: "Ripristina e porta in primo piano la finestra di destinazione quando si apre o cambia scheda."
  $description:ja: "タブを開くときや切り替えるときに対象のエクスプローラー ウィンドウを復元して前面に表示します。"
  $description:ko: "탭을 열거나 전환할 때 대상 파일 탐색기 창을 복원하고 포커스를 맞춥니다."
  $description:nl: "Herstel en activeer het doelvenster van Verkenner bij het openen of schakelen van een tabblad."
  $description:pl: "Przywraca i aktywuje docelowe okno Eksploratora podczas otwierania lub przełączania karty."
  $description:pt-BR: "Restaura e foca a janela de destino ao abrir ou alternar para uma aba."
  $description:ro: "Restabilește și focusează fereastra țintă la deschiderea sau comutarea la o filă."
  $description:ru: "Восстанавливает и фокусирует целевое окно Проводника при открытии или переключении вкладки."
  $description:sv: "Återställer och fokuserar målfönstret i Utforskaren när en flik öppnas eller växlas."
  $description:ta: "தாவலைத் திறக்கும்போது அல்லது மாற்றும்போது இலக்கு கோப்பு உலாவி சாளரத்தை மீட்டெடுத்து முன்னால் கொண்டு வா."
  $description:th: "คืนค่าและโฟกัสหน้าต่าง File Explorer เป้าหมายเมื่อเปิดหรือสลับแท็บ"
  $description:tr: "Sekme açıldığında veya sekmeye geçildiğinde hedef Dosya Gezgini penceresini geri yükleyip öne getirir."
  $description:uk: "Відновлює та фокусує цільове вікно Провідника під час відкриття або перемикання вкладки."
  $description:vi: "Khôi phục và đưa cửa sổ File Explorer đích lên trước khi mở hoặc chuyển tab."
  $description:zh-CN: "打开或切换标签页时还原并聚焦目标文件资源管理器窗口。"
  $description:zh-TW: "開啟或切換分頁時還原並聚焦目標檔案總管視窗。"
- includeVirtualFolders: true
  $name: Include virtual shell folders
  $name:ar: "تضمين المجلدات الافتراضية"
  $name:cs: "Zahrnout virtuální složky prostředí"
  $name:da: "Medtag virtuelle shell-mapper"
  $name:de: "Virtuelle Shell-Ordner einbeziehen"
  $name:el: "Συμπερίληψη εικονικών φακέλων κελύφους"
  $name:es: "Incluir carpetas virtuales del shell"
  $name:fr: "Inclure les dossiers virtuels du shell"
  $name:hi: "वर्चुअल शेल फ़ोल्डर शामिल करें"
  $name:hr: "Uključi virtualne mape ljuske"
  $name:hu: "Virtuális shell mappák bevonása"
  $name:id: "Sertakan folder shell virtual"
  $name:it: "Includi cartelle virtuali della shell"
  $name:ja: "仮想シェル フォルダーを含める"
  $name:ko: "가상 셸 폴더 포함"
  $name:nl: "Virtuele shellmappen opnemen"
  $name:pl: "Uwzględnij wirtualne foldery powłoki"
  $name:pt-BR: "Incluir pastas virtuais do shell"
  $name:ro: "Include folderele virtuale shell"
  $name:ru: "Включать виртуальные папки оболочки"
  $name:sv: "Inkludera virtuella shell-mappar"
  $name:ta: "மெய்நிகர் ஷெல் கோப்புறைகளைச் சேர்"
  $name:th: "รวมโฟลเดอร์เชลล์เสมือน"
  $name:tr: "Sanal kabuk klasörlerini dahil et"
  $name:uk: "Включати віртуальні теки оболонки"
  $name:vi: "Bao gồm thư mục shell ảo"
  $name:zh-CN: "包含虚拟 Shell 文件夹"
  $name:zh-TW: "包含虛擬 Shell 資料夾"
  $description: "Handle virtual folders such as This PC (shell: and ::{CLSID} paths) as tabs."
  $description:ar: "التعامل مع المجلدات الافتراضية مثل هذا الكمبيوتر (مسارات shell: و ::{CLSID}) كعلامات تبويب."
  $description:cs: "Zpracovávat virtuální složky jako Tento počítač (cesty shell: a ::{CLSID}) jako karty."
  $description:da: "Håndter virtuelle mapper som Denne pc (shell:- og ::{CLSID}-stier) som faner."
  $description:de: "Virtuelle Ordner wie Dieser PC (shell:- und ::{CLSID}-Pfade) als Tabs behandeln."
  $description:el: "Χειρισμός εικονικών φακέλων όπως Αυτό το PC (διαδρομές shell: και ::{CLSID}) ως καρτέλες."
  $description:es: "Gestiona carpetas virtuales como Este equipo (rutas shell: y ::{CLSID}) como pestañas."
  $description:fr: "Gère les dossiers virtuels comme Ce PC (chemins shell: et ::{CLSID}) en tant qu'onglets."
  $description:hi: "This PC (shell: और ::{CLSID} पथ) जैसे वर्चुअल फ़ोल्डरों को टैब के रूप में खोलें।"
  $description:hr: "Obradi virtualne mape poput Ovo računalo (putanje shell: i ::{CLSID}) kao kartice."
  $description:hu: "A virtuális mappákat, mint Ez a gép (shell: és ::{CLSID} útvonalak), lapként kezeli."
  $description:id: "Tangani folder virtual seperti PC Ini (jalur shell: dan ::{CLSID}) sebagai tab."
  $description:it: "Gestisce le cartelle virtuali come Questo PC (percorsi shell: e ::{CLSID}) come schede."
  $description:ja: "PC (shell: や ::{CLSID} パス) などの仮想フォルダーをタブとして扱います。"
  $description:ko: "내 PC(shell: 및 ::{CLSID} 경로) 같은 가상 폴더를 탭으로 처리합니다."
  $description:nl: "Behandel virtuele mappen zoals Deze pc (shell:- en ::{CLSID}-paden) als tabbladen."
  $description:pl: "Obsługuj wirtualne foldery takie jak Ten komputer (ścieżki shell: i ::{CLSID}) jako karty."
  $description:pt-BR: "Tratar pastas virtuais como Este Computador (caminhos shell: e ::{CLSID}) como abas."
  $description:ro: "Tratează folderele virtuale precum Acest PC (căi shell: și ::{CLSID}) ca file."
  $description:ru: "Открывать виртуальные папки вроде Этот компьютер (пути shell: и ::{CLSID}) во вкладках."
  $description:sv: "Hantera virtuella mappar som Den här datorn (shell:- och ::{CLSID}-sökvägar) som flikar."
  $description:ta: "இந்த கணினி (shell: மற்றும் ::{CLSID} பாதைகள்) போன்ற மெய்நிகர் கோப்புறைகளைத் தாவல்களாகத் திற."
  $description:th: "จัดการโฟลเดอร์เสมือน เช่น พีซีเครื่องนี้ (เส้นทาง shell: และ ::{CLSID}) เป็นแท็บ"
  $description:tr: "Bu Bilgisayar (shell: ve ::{CLSID} yolları) gibi sanal klasörleri sekme olarak açar."
  $description:uk: "Відкривати віртуальні теки на кшталт Цей ПК (шляхи shell: і ::{CLSID}) у вкладках."
  $description:vi: "Xử lý các thư mục ảo như This PC (đường dẫn shell: và ::{CLSID}) dưới dạng tab."
  $description:zh-CN: "将“此电脑”（shell: 和 ::{CLSID} 路径）等虚拟文件夹作为标签页处理。"
  $description:zh-TW: "將「本機」（shell: 與 ::{CLSID} 路徑）等虛擬資料夾作為分頁處理。"
- maxTabsPerWindow: 0
  $name: Maximum tabs per window
  $name:ar: "الحد الأقصى لعلامات التبويب لكل نافذة"
  $name:cs: "Maximální počet karet na okno"
  $name:da: "Maksimum antal faner pr. vindue"
  $name:de: "Maximale Tabs pro Fenster"
  $name:el: "Μέγιστες καρτέλες ανά παράθυρο"
  $name:es: "Máximo de pestañas por ventana"
  $name:fr: "Nombre maximal d'onglets par fenêtre"
  $name:hi: "प्रति विंडो अधिकतम टैब"
  $name:hr: "Maksimalan broj kartica po prozoru"
  $name:hu: "Maximális lapszám ablakonként"
  $name:id: "Maksimum tab per jendela"
  $name:it: "Numero massimo di schede per finestra"
  $name:ja: "ウィンドウごとの最大タブ数"
  $name:ko: "창당 최대 탭 수"
  $name:nl: "Maximum aantal tabbladen per venster"
  $name:pl: "Maksymalna liczba kart na okno"
  $name:pt-BR: "Máximo de abas por janela"
  $name:ro: "Număr maxim de file pe fereastră"
  $name:ru: "Максимум вкладок на окно"
  $name:sv: "Max antal flikar per fönster"
  $name:ta: "ஒரு சாளரத்திற்கு அதிகபட்ச தாவல்கள்"
  $name:th: "จำนวนแท็บสูงสุดต่อหน้าต่าง"
  $name:tr: "Pencere başına maksimum sekme sayısı"
  $name:uk: "Максимум вкладок на вікно"
  $name:vi: "Số tab tối đa mỗi cửa sổ"
  $name:zh-CN: "每个窗口的最大标签页数"
  $name:zh-TW: "每個視窗的最大分頁數"
  $description: Open a new Explorer window when the target window reaches this tab count (0 means unlimited, max 100).
  $description:ar: "افتح نافذة مستكشف جديدة عندما تصل النافذة المستهدفة إلى عدد علامات التبويب هذا (0 يعني غير محدود، الحد الأقصى 100)."
  $description:cs: "Otevře nové okno Průzkumníka, když cílové okno dosáhne tohoto počtu karet (0 = neomezeno, max. 100)."
  $description:da: "Åbn et nyt Stifinder-vindue, når målvinduet når dette antal faner (0 betyder ubegrænset, maks. 100)."
  $description:de: "Öffnet ein neues Explorer-Fenster, sobald das Zielfenster diese Tab-Anzahl erreicht (0 = unbegrenzt, max. 100)."
  $description:el: "Ανοίγει νέο παράθυρο όταν το παράθυρο προορισμού φτάσει αυτόν τον αριθμό καρτελών (0 = απεριόριστο, μέγ. 100)."
  $description:es: "Abre una nueva ventana del Explorador cuando se alcance este número de pestañas (0 = ilimitado, máx. 100)."
  $description:fr: "Ouvre une nouvelle fenêtre lorsque la fenêtre cible atteint ce nombre d'onglets (0 = illimité, max. 100)."
  $description:hi: "लक्षित विंडो के इस टैब संख्या तक पहुँचने पर नई विंडो खोलें (0 = असीमित, अधिकतम 100)।"
  $description:hr: "Otvara novi prozor Istraživača kad ciljni prozor dosegne ovaj broj kartica (0 = neograničeno, maks. 100)."
  $description:hu: "Új Fájlkezelő ablakot nyit, ha a célablak eléri ezt a lapszámot (0 = korlátlan, max. 100)."
  $description:id: "Buka jendela Explorer baru saat jendela target mencapai jumlah tab ini (0 berarti tak terbatas, maks 100)."
  $description:it: "Apre una nuova finestra quando quella di destinazione raggiunge questo numero di schede (0 = illimitato, max 100)."
  $description:ja: "対象ウィンドウがこのタブ数に達すると新しいエクスプローラー ウィンドウを開きます (0 は無制限、最大 100)。"
  $description:ko: "대상 창이 이 탭 수에 도달하면 새 탐색기 창을 엽니다(0은 무제한, 최대 100)."
  $description:nl: "Opent een nieuw Verkenner-venster zodra het doelvenster dit aantal tabbladen bereikt (0 = onbeperkt, max. 100)."
  $description:pl: "Otwiera nowe okno Eksploratora, gdy docelowe okno osiągnie tę liczbę kart (0 = bez limitu, maks. 100)."
  $description:pt-BR: "Abre uma nova janela do Explorador quando a janela atingir esse número de abas (0 = ilimitado, máx. 100)."
  $description:ro: "Deschide o fereastră Explorer nouă când fereastra țintă atinge acest număr de file (0 = nelimitat, max. 100)."
  $description:ru: "Открывает новое окно Проводника, когда целевое окно достигает этого числа вкладок (0 = без лимита, макс. 100)."
  $description:sv: "Öppnar ett nytt Utforskaren-fönster när målfönstret når detta antal flikar (0 = obegränsat, max 100)."
  $description:ta: "இலக்கு சாளரம் இந்தத் தாவல் எண்ணிக்கையை அடைந்ததும் புதிய சாளரத்தைத் திற (0 = வரம்பில்லை, அதிகபட்சம் 100)."
  $description:th: "เปิดหน้าต่าง Explorer ใหม่เมื่อหน้าต่างเป้าหมายถึงจำนวนแท็บนี้ (0 = ไม่จำกัด สูงสุด 100)"
  $description:tr: "Hedef pencere bu sekme sayısına ulaştığında yeni Explorer penceresi açar (0 sınırsız, en fazla 100)."
  $description:uk: "Відкриває нове вікно Провідника, коли цільове вікно досягає цієї кількості вкладок (0 = без ліміту, макс. 100)."
  $description:vi: "Mở cửa sổ Explorer mới khi cửa sổ đích đạt số lượng tab này (0 là không giới hạn, tối đa 100)."
  $description:zh-CN: "目标窗口达到此标签页数量时打开新窗口（0 表示无限制，最大 100）。"
  $description:zh-TW: "目標視窗達到此分頁數量時開啟新視窗（0 表示無限制，最大 100）。"
- pathFilterMode: exclude
  $name: Path filter mode
  $name:ar: "وضع تصفية المسارات"
  $name:cs: "Režim filtrování cest"
  $name:da: "Stifiltertilstand"
  $name:de: "Pfadfiltermodus"
  $name:el: "Λειτουργία φίλτρου διαδρομών"
  $name:es: "Modo de filtro de rutas"
  $name:fr: "Mode de filtre des chemins"
  $name:hi: "पथ फ़िल्टर मोड"
  $name:hr: "Način filtriranja putanja"
  $name:hu: "Elérési út szűrési mód"
  $name:id: "Mode filter jalur"
  $name:it: "Modalità filtro percorsi"
  $name:ja: "パス フィルター モード"
  $name:ko: "경로 필터 모드"
  $name:nl: "Padfiltermodus"
  $name:pl: "Tryb filtrowania ścieżek"
  $name:pt-BR: "Modo de filtro de caminhos"
  $name:ro: "Mod filtrare căi"
  $name:ru: "Режим фильтрации путей"
  $name:sv: "Sökvägsfilterläge"
  $name:ta: "பாதை வடிகட்டி முறை"
  $name:th: "โหมดตัวกรองเส้นทาง"
  $name:tr: "Yol filtreleme modu"
  $name:uk: "Режим фільтрації шляхів"
  $name:vi: "Chế độ lọc đường dẫn"
  $name:zh-CN: "路径筛选模式"
  $name:zh-TW: "路徑篩選模式"
  $description: Choose whether the path list below excludes folders (blacklist) or includes only those folders (whitelist).
  $description:ar: "اختر ما إذا كانت القائمة أدناه تستبعد المجلدات أو تشملها فقط."
  $description:cs: "Zvolte, zda seznam níže složky vylučuje (černá listina), nebo povoluje pouze je (bílá listina)."
  $description:da: "Vælg om listen nedenfor udelukker mapper (sortliste) eller kun tillader dem (hvidliste)."
  $description:de: "Wählen Sie, ob die Liste unten Ordner ausschließt (Blacklist) oder nur diese erlaubt (Whitelist)."
  $description:el: "Επιλέξτε αν η λίστα παρακάτω εξαιρεί φακέλους ή επιτρέπει μόνο αυτούς."
  $description:es: "Elige si la lista siguiente excluye carpetas (lista negra) o solo permite esas (lista blanca)."
  $description:fr: "Choisissez si la liste ci-dessous exclut les dossiers ou autorise uniquement ceux-ci."
  $description:hi: "चुनें कि नीचे दी गई सूची फ़ोल्डरों को बाहर रखती है या केवल उन्हें ही अनुमति देती है।"
  $description:hr: "Odaberite isključuje li popis ispod mape ili dopušta samo te mape."
  $description:hu: "Válassza ki, hogy az alábbi lista kizárja-e a mappákat, vagy csak azokat engedélyezi-e."
  $description:id: "Pilih apakah daftar di bawah mengecualikan folder atau hanya mengizinkan folder tersebut."
  $description:it: "Scegli se l'elenco seguente esclude le cartelle o include solo quelle indicate."
  $description:ja: "下のリストを除外リスト（ブラックリスト）として使うか、対象リスト（ホワイトリスト）として使うか選びます。"
  $description:ko: "아래 경로 목록을 제외 목록으로 쓸지 허용 목록으로 쓸지 선택합니다."
  $description:nl: "Kies of de lijst hieronder mappen uitsluit of juist alleen die mappen opent in tabbladen."
  $description:pl: "Wybierz, czy poniższa lista wyklucza foldery, czy zezwala tylko na nie."
  $description:pt-BR: "Escolha se a lista abaixo exclui pastas ou permite apenas essas pastas."
  $description:ro: "Alegeți dacă lista de mai jos exclude folderele sau le include doar pe acestea."
  $description:ru: "Выберите, исключает ли список ниже папки (чёрный список) или разрешает только их (белый список)."
  $description:sv: "Välj om listan nedan exkluderar mappar eller endast tillåter dem."
  $description:ta: "கீழே உள்ள பட்டியல் கோப்புறைகளைத் தவிர்க்குமா அல்லது அவற்றை மட்டும் அனுமதிக்குமா எனத் தேர்ந்தெடுக்கவும்."
  $description:th: "เลือกว่าจะใช้รายการด้านล่างเป็นรายการยกเว้นหรือรายการที่อนุญาตเท่านั้น"
  $description:tr: "Aşağıdaki yol listesinin hariç tutma (kara liste) mı yoksa yalnızca izin verme (beyaz liste) olarak mı çalışacağını seçin."
  $description:uk: "Виберіть, чи список нижче виключає теки (чорний список), чи дозволяє лише їх (білий список)."
  $description:vi: "Chọn xem danh sách bên dưới loại trừ thư mục hay chỉ cho phép các thư mục đó."
  $description:zh-CN: "选择下方路径列表是用于排除文件夹（黑名单）还是仅允许这些文件夹（白名单）。"
  $description:zh-TW: "選擇下方路徑清單是用於排除資料夾（黑名單）還是僅允許這些資料夾（白名單）。"
  $options:
    - exclude: Exclude listed paths (blacklist)
    - include: Only include listed paths (whitelist)
  $options:ar:
    - exclude: "استبعاد المسارات المدرجة (القائمة السوداء)"
    - include: "تضمين المسارات المدرجة فقط (القائمة البيضاء)"
  $options:cs:
    - exclude: "Vyloučit uvedené cesty (černá listina)"
    - include: "Pouze uvedené cesty (bílá listina)"
  $options:da:
    - exclude: "Udeluk anførte stier (sortliste)"
    - include: "Inkludér kun anførte stier (hvidliste)"
  $options:de:
    - exclude: "Aufgelistete Pfade ausschließen (Blacklist)"
    - include: "Nur aufgelistete Pfade einschließen (Whitelist)"
  $options:el:
    - exclude: "Εξαίρεση διαδρομών (μαύρη λίστα)"
    - include: "Μόνο οι διαδρομές της λίστας (λευκή λίστα)"
  $options:es:
    - exclude: "Excluir rutas de la lista (lista negra)"
    - include: "Solo incluir rutas de la lista (lista blanca)"
  $options:fr:
    - exclude: "Exclure les chemins listés (liste noire)"
    - include: "Inclure uniquement les chemins listés (liste blanche)"
  $options:hi:
    - exclude: "सूचीबद्ध पथ बाहर रखें (ब्लैकलिस्ट)"
    - include: "केवल सूचीबद्ध पथ शामिल करें (व्हाइटलिस्ट)"
  $options:hr:
    - exclude: "Isključi navedene putanje (crna lista)"
    - include: "Uključi samo navedene putanje (bijela lista)"
  $options:hu:
    - exclude: "Listázott útvonalak kizárása (feketelista)"
    - include: "Csak listázott útvonalak (fehérlista)"
  $options:id:
    - exclude: "Kecualikan jalur terdaftar (daftar hitam)"
    - include: "Hanya sertakan jalur terdaftar (daftar putih)"
  $options:it:
    - exclude: "Escludi i percorsi elencati (blacklist)"
    - include: "Includi solo i percorsi elencati (whitelist)"
  $options:ja:
    - exclude: "リストのパスを除外（ブラックリスト）"
    - include: "リストのパスのみ対象（ホワイトリスト）"
  $options:ko:
    - exclude: "목록 경로 제외 (블랙리스트)"
    - include: "목록 경로만 포함 (화이트리스트)"
  $options:nl:
    - exclude: "Vermelde paden uitsluiten (zwarte lijst)"
    - include: "Alleen vermelde paden opnemen (witte lijst)"
  $options:pl:
    - exclude: "Wyklucz podane ścieżki (czarna lista)"
    - include: "Uwzględnij tylko podane ścieżki (biała lista)"
  $options:pt-BR:
    - exclude: "Excluir caminhos listados (lista negra)"
    - include: "Incluir apenas caminhos listados (lista branca)"
  $options:ro:
    - exclude: "Exclude căile listate (listă neagră)"
    - include: "Include doar căile listate (listă albă)"
  $options:ru:
    - exclude: "Исключать указанные пути (чёрный список)"
    - include: "Только указанные пути (белый список)"
  $options:sv:
    - exclude: "Exkludera listade sökvägar (svartlista)"
    - include: "Inkludera endast listade sökvägar (vitlista)"
  $options:ta:
    - exclude: "பட்டியலிட்ட பாதைகளைத் தவிர்க்கவும் (கருப்பு பட்டியல்)"
    - include: "பட்டியலிட்ட பாதைகளை மட்டும் சேர்க்கவும் (வெள்ளை பட்டியல்)"
  $options:th:
    - exclude: "ยกเว้นเส้นทางในรายการ (บัญชีดำ)"
    - include: "รวมเฉพาะเส้นทางในรายการ (บัญชีขาว)"
  $options:tr:
    - exclude: "Listedeki yolları hariç tut (kara liste)"
    - include: "Yalnızca listedeki yolları dahil et (beyaz liste)"
  $options:uk:
    - exclude: "Виключати вказані шляхи (чорний список)"
    - include: "Лише вказані шляхи (білий список)"
  $options:vi:
    - exclude: "Loại trừ đường dẫn trong danh sách (danh sách đen)"
    - include: "Chỉ bao gồm đường dẫn trong danh sách (danh sách trắng)"
  $options:zh-CN:
    - exclude: "排除列表中的路径（黑名单）"
    - include: "仅包含列表中的路径（白名单）"
  $options:zh-TW:
    - exclude: "排除清單中的路徑（黑名單）"
    - include: "僅包含清單中的路徑（白名單）"
- excludedPaths: [""]
  $name: Filtered folder paths
  $name:ar: "مسارات المجلدات المستثناة"
  $name:cs: "Vyloučené cesty složek"
  $name:da: "Ekskluderede mappestier"
  $name:de: "Ausgeschlossene Ordnerpfade"
  $name:el: "Εξαιρούμενες διαδρομές φακέλων"
  $name:es: "Rutas de carpetas excluidas"
  $name:fr: "Chemins de dossiers exclus"
  $name:hi: "बहिष्कृत फ़ोल्डर पथ"
  $name:hr: "Izuzete putanje mapa"
  $name:hu: "Kizárt mappaútvonalak"
  $name:id: "Jalur folder yang dikecualikan"
  $name:it: "Percorsi cartelle esclusi"
  $name:ja: "除外するフォルダー パス"
  $name:ko: "제외된 폴더 경로"
  $name:nl: "Uitgesloten mappaden"
  $name:pl: "Wykluczone ścieżki folderów"
  $name:pt-BR: "Caminhos de pastas excluídos"
  $name:ro: "Căi de foldere excluse"
  $name:ru: "Исключённые пути папок"
  $name:sv: "Undantagna mappsökvägar"
  $name:ta: "விலக்கப்பட்ட கோப்புறைப் பாதைகள்"
  $name:th: "เส้นทางโฟลเดอร์ที่ยกเว้น"
  $name:tr: "Filtrelenecek klasör yolları"
  $name:uk: "Виключені шляхи тек"
  $name:vi: "Đường dẫn thư mục bị loại trừ"
  $name:zh-CN: "排除的文件夹路径"
  $name:zh-TW: "排除的資料夾路徑"
  $description: Folder paths used by the filter mode above (always open in a new window in exclude mode, or only route into tabs in include mode).
  $description:ar: "مسارات المجلدات المستخدمة بواسطة وضع التصفية أعلاه (تُفتح دائماً في نافذة جديدة في وضع الاستثناء، أو تُفتح كتبويبات فقط في وضع التضمين)."
  $description:cs: "Cesty složek používané výše uvedeným režimem filtru (v režimu vyloučení se vždy otevřou v novém okně, v režimu zahrnutí se otevírají jako karty pouze tyto)."
  $description:da: "Mappestier, der bruges af filtertilstanden ovenfor (åbnes altid i et nyt vindue i ekskludertilstand, eller åbnes kun som faner i inkludertilstand)."
  $description:de: "Ordnerpfade für den Filtermodus oben (werden im Ausschlussmodus immer in einem neuen Fenster geöffnet; im Einschlussmodus werden nur diese als Tabs geöffnet)."
  $description:el: "Διαδρομές φακέλων για τη λειτουργία φίλτρου παραπάνω (ανοίγουν πάντα σε νέο παράθυρο σε λειτουργία εξαίρεσης ή μόνο ως καρτέλες σε λειτουργία συμπερίληψης)."
  $description:es: "Rutas de carpetas usadas por el modo de filtro anterior (en modo exclusión se abren siempre en una ventana nueva; en modo inclusión solo estas se abren como pestañas)."
  $description:fr: "Chemins de dossiers utilisés par le mode de filtre ci-dessus (ouverts dans une nouvelle fenêtre en mode exclusion, ou uniquement en onglets en mode inclusion)."
  $description:hi: "ऊपर दिए गए फ़िल्टर मोड द्वारा उपयोग किए जाने वाले फ़ोल्डर पथ (बहिष्कृत मोड में हमेशा नई विंडो में खुलते हैं, केवल-शामिल मोड में केवल ये टैब में खुलते हैं)।"
  $description:hr: "Putanje mapa koje koristi gornji način filtriranja (u načinu izuzimanja uvijek se otvaraju u novom prozoru, a u načinu uključivanja samo se one otvaraju kao kartice)."
  $description:hu: "A fenti szűrőmód által használt mappaútvonalak (kizáró módban mindig új ablakban nyílnak meg, csak befoglaló módban csak ezek nyílnak meg lapként)."
  $description:id: "Jalur folder yang digunakan oleh mode filter di atas (selalu dibuka di jendela baru pada mode kecualikan, atau hanya dibuka sebagai tab pada mode sertakan)."
  $description:it: "Percorsi di cartelle usati dalla modalità filtro sopra (in modalità esclusione si aprono in una nuova finestra; in modalità inclusione solo questi si aprono come schede)."
  $description:ja: "上のフィルター モードで使用するフォルダー パス（除外モードでは常に新しいウィンドウで開き、含めるモードではこれらのみタブで開きます）。"
  $description:ko: "위 필터 모드에서 사용하는 폴더 경로(제외 모드에서는 항상 새 창에서 열리고, 포함 전용 모드에서는 이 경로만 탭으로 열립니다)."
  $description:nl: "Mappaden voor de filtermodus hierboven (in uitsluitmodus altijd in een nieuw venster geopend; in alleen-opnemen-modus worden alleen deze als tabblad geopend)."
  $description:pl: "Ścieżki folderów używane przez powyższy tryb filtra (w trybie wykluczania otwierają się w nowym oknie, a w trybie tylko uwzględniania tylko one otwierają się jako karty)."
  $description:pt-BR: "Caminhos de pastas usados pelo modo de filtro acima (no modo excluir abrem em uma nova janela; no modo somente incluir apenas estes abrem como abas)."
  $description:ro: "Căi de foldere folosite de modul de filtru de mai sus (în modul excludere se deschid într-o fereastră nouă; în modul doar includere doar acestea se deschid ca file)."
  $description:ru: "Пути папок для режима фильтра выше (в режиме исключения открываются в новом окне, в режиме только включения только они открываются во вкладках)."
  $description:sv: "Mappsökvägar som används av filterläget ovan (öppnas alltid i ett nytt fönster i undantagsläge, eller endast som flikar i inkluderingsläge)."
  $description:ta: "மேலே உள்ள வடிகட்டி பயன்முறை பயன்படுத்தும் கோப்புறைப் பாதைகள் (விலக்கு முறையில் புதிய சாளரத்திலும், சேர் முறையில் இவை மட்டும் தாவலாகவும் திறக்கும்)."
  $description:th: "เส้นทางโฟลเดอร์ที่ใช้โดยโหมดตัวกรองด้านบน (ในโหมดยกเว้นจะเปิดในหน้าต่างใหม่เสมอ ในโหมดรวมเท่านั้นจะเปิดเป็นแท็บเฉพาะเส้นทางเหล่านี้)"
  $description:tr: "Yukarıdaki filtre modu tarafından kullanılan klasör yolları (hariç tutma modunda yeni pencerede açılır, yalnızca dahil etme modunda sadece bu yollar sekme olarak açılır)."
  $description:uk: "Шляхи тек для режиму фільтра вище (у режимі виключення відкриваються в новому вікні, у режимі лише включення лише вони відкриваються у вкладках)."
  $description:vi: "Các đường dẫn thư mục dùng cho chế độ bộ lọc ở trên (ở chế độ loại trừ luôn mở trong cửa sổ mới; ở chế độ chỉ bao gồm chỉ các đường dẫn này mở thành tab)."
  $description:zh-CN: "上述筛选模式使用的文件夹路径（在排除模式下始终在新窗口中打开；在仅包含模式下仅这些路径会在标签页中打开）。"
  $description:zh-TW: "上述篩選模式使用的資料夾路徑（在排除模式下始終在新視窗中開啟；在僅包含模式下僅這些路徑會在分頁中開啟）。"
- excludeSubfolders: false
  $name: Match subfolders of filtered paths
  $name:ar: "مطابقة المجلدات الفرعية للمسارات المفلترة"
  $name:cs: "Použít filtr i na podsložky"
  $name:da: "Match undermapper for filtrerede stier"
  $name:de: "Unterordner gefilterter Pfade einbeziehen"
  $name:el: "Εφαρμογή φίλτρου και στους υποφακέλους"
  $name:es: "Incluir subcarpetas de rutas filtradas"
  $name:fr: "Appliquer le filtre aux sous-dossiers"
  $name:hi: "फ़िल्टर किए गए पथों के सबफ़ोल्डर मिलान करें"
  $name:hr: "Primijeni filtar na podmape"
  $name:hu: "Szűrt útvonalak almappáinak egyeztetése"
  $name:id: "Cocokkan subfolder dari jalur yang difilter"
  $name:it: "Applica il filtro alle sottocartelle"
  $name:ja: "フィルター対象パスのサブフォルダーも一致させる"
  $name:ko: "필터링된 경로의 하위 폴더도 포함"
  $name:nl: "Submappen van gefilterde paden meenemen"
  $name:pl: "Uwzględnij podfoldery filtrowanych ścieżek"
  $name:pt-BR: "Incluir subpastas dos caminhos filtrados"
  $name:ro: "Potrivește subfolderele căilor filtrate"
  $name:ru: "Учитывать подпапки фильтруемых путей"
  $name:sv: "Matcha undermappar till filtrerade sökvägar"
  $name:ta: "வடிகட்டப்பட்ட பாதைகளின் துணைக் கோப்புறைகளையும் பொருத்து"
  $name:th: "จับคู่โฟลเดอร์ย่อยของเส้นทางที่กรอง"
  $name:tr: "Filtrelenen yolların alt klasörlerini de eşleştir"
  $name:uk: "Враховувати підтеки фільтрованих шляхів"
  $name:vi: "Áp dụng bộ lọc cho thư mục con"
  $name:zh-CN: "匹配已筛选路径的子文件夹"
  $name:zh-TW: "比對已篩選路徑的子資料夾"
  $description: Also apply the path filter to subfolders inside any listed folder path (both exclude and include-only modes).
  $description:ar: "تطبيق مرشح المسار أيضاً على المجلدات الفرعية داخل أي مسار مدرج (في وضعي الاستثناء والتضمين فقط)."
  $description:cs: "Použít filtr cest také na podsložky uvnitř uvedených cest (pro režim vyloučení i zahrnutí)."
  $description:da: "Anvend også stifilteret på undermapper i enhver angivet mappesti (både ekskluder- og inkluder-tilstand)."
  $description:de: "Den Pfadfilter auch auf Unterordner innerhalb angegebener Pfade anwenden (im Ausschluss- und Einschlussmodus)."
  $description:el: "Εφαρμογή του φίλτρου διαδρομών και στους υποφακέλους μέσα σε κάθε καταχωρισμένη διαδρομή (σε λειτουργία εξαίρεσης και συμπερίληψης)."
  $description:es: "Aplicar también el filtro de rutas a las subcarpetas dentro de cualquier ruta indicada (en los modos de exclusión y solo inclusión)."
  $description:fr: "Appliquer également le filtre de chemin aux sous-dossiers des chemins listés (en modes exclusion et inclusion uniquement)."
  $description:hi: "किसी भी सूचीबद्ध फ़ोल्डर पथ के सबफ़ोल्डरों पर भी पथ फ़िल्टर लागू करें (बहिष्कृत और केवल-शामिल दोनों मोड में)।"
  $description:hr: "Primijeni filtar putanja i na podmape unutar navedenih putanja (u oba načina: izuzimanje i samo uključivanje)."
  $description:hu: "Az útvonalszűrőt a megadott mappák almappáira is alkalmazza (kizáró és csak befoglaló módban is)."
  $description:id: "Terapkan juga filter jalur ke subfolder di dalam jalur yang tercantum (baik mode kecualikan maupun hanya sertakan)."
  $description:it: "Applica il filtro dei percorsi anche alle sottocartelle nei percorsi elencati (in modalità esclusione e solo inclusione)."
  $description:ja: "指定されたフォルダー パス内のサブフォルダーにもパス フィルターを適用します（除外モード・含めるモードの両方）。"
  $description:ko: "지정된 폴더 경로 내부의 하위 폴더에도 경로 필터를 적용합니다(제외 및 포함 전용 모드 모두)."
  $description:nl: "Pas het padfilter ook toe op submappen binnen opgegeven paden (in zowel uitsluit- als alleen-opnemen-modus)."
  $description:pl: "Stosuj filtr ścieżek również do podfolderów wewnątrz podanych ścieżek (w trybie wykluczania i tylko uwzględniania)."
  $description:pt-BR: "Aplicar também o filtro de caminhos às subpastas dentro de qualquer caminho listado (nos modos excluir e somente incluir)."
  $description:ro: "Aplică filtrul de căi și subfolderelor din căile listate (atât în modul excludere, cât și doar includere)."
  $description:ru: "Применять фильтр путей также к подпапкам внутри указанных путей (в режимах исключения и только включения)."
  $description:sv: "Tillämpa även sökvägsfiltret på undermappar i angivna mappar (både undanta- och inkludera-läge)."
  $description:ta: "பட்டியலிடப்பட்ட பாதைகளின் துணைக் கோப்புறைகளுக்கும் பாதை வடிகட்டியைப் பயன்படுத்து (விலக்கு மற்றும் சேர் ஆகிய இரு முறைகளிலும்)."
  $description:th: "ใช้ตัวกรองเส้นทางกับโฟลเดอร์ย่อยภายในเส้นทางที่ระบุด้วย (ทั้งโหมดยกเว้นและโหมดรวมเท่านั้น)"
  $description:tr: "Yol filtresini listedeki klasörlerin alt klasörlerine de uygular (hem hariç tutma hem yalnızca dahil etme modunda)."
  $description:uk: "Застосовувати фільтр шляхів також до підтек усередині вказаних шляхів (у режимах виключення та лише включення)."
  $description:vi: "Cũng áp dụng bộ lọc đường dẫn cho thư mục con trong các đường dẫn đã liệt kê (cả chế độ loại trừ và chỉ bao gồm)."
  $description:zh-CN: "将路径筛选同时应用于所列文件夹路径内的子文件夹（排除和仅包含模式均适用）。"
  $description:zh-TW: "將路徑篩選同時套用於所列資料夾路徑內的子資料夾（排除和僅包含模式皆適用）。"
- activateNewTabs: true
  $name: Activate tabs opened from folder context menu
  $name:ar: "تنشيط التبويبات المفتوحة من قائمة سياق المجلد"
  $name:cs: "Aktivovat karty otevřené z místní nabídky složky"
  $name:da: "Aktiver faner åbnet fra mappens genvejsmenu"
  $name:de: "Tabs aus dem Ordner-Kontextmenü aktivieren"
  $name:el: "Ενεργοποίηση καρτελών από το μενού περιβάλλοντος φακέλου"
  $name:es: "Activar pestañas abiertas desde el menú contextual"
  $name:fr: "Activer les onglets ouverts depuis le menu contextuel"
  $name:hi: "फ़ोल्डर संदर्भ मेनू से खोले गए टैब सक्रिय करें"
  $name:hr: "Aktiviraj kartice otvorene iz kontekstnog izbornika mape"
  $name:hu: "Mappa helyi menüből nyitott lapok aktiválása"
  $name:id: "Aktifkan tab yang dibuka dari menu konteks folder"
  $name:it: "Attiva le schede aperte dal menu contestuale della cartella"
  $name:ja: "フォルダーの右クリックメニューから開いたタブをアクティブ化"
  $name:ko: "폴더 컨텍스트 메뉴에서 연 탭 활성화"
  $name:nl: "Tabbladen geopend via contextmenu activeren"
  $name:pl: "Aktywuj karty otwarte z menu kontekstowego folderu"
  $name:pt-BR: "Ativar abas abertas pelo menu de contexto da pasta"
  $name:ro: "Activează filele deschise din meniul contextual al folderului"
  $name:ru: "Активировать вкладки из контекстного меню папки"
  $name:sv: "Aktivera flikar öppnade från mappens snabbmeny"
  $name:ta: "கோப்புறை சூழல் மெனுவிலிருந்து திறக்கப்பட்ட தாவல்களை செயல்படுத்து"
  $name:th: "สลับไปยังแท็บที่เปิดจากเมนูคลิกขวาของโฟลเดอร์"
  $name:tr: "Klasör sağ tık menüsünden açılan sekmeye geç"
  $name:uk: "Активувати вкладки з контекстного меню теки"
  $name:vi: "Kích hoạt tab mở từ menu chuột phải của thư mục"
  $name:zh-CN: "激活从文件夹右键菜单打开的标签页"
  $name:zh-TW: "啟用從資料夾右鍵選單開啟的分頁"
  $description: Automatically switches to the new tab when choosing Open in new tab from a folder context menu. Middle-click stays native.
  $description:ar: "يتحول تلقائياً إلى علامة التبويب الجديدة عند اختيار فتح في علامة تبويب جديدة."
  $description:cs: "Automaticky přepne na novou kartu při volbě Otevřít na nové kartě."
  $description:da: "Skifter automatisk til den nye fane ved valg af Åbn i ny fane."
  $description:de: "Wechselt automatisch zum neuen Tab bei In neuem Tab öffnen. Mittelklick bleibt nativ."
  $description:el: "Μεταβαίνει αυτόματα στη νέα καρτέλα κατά το Άνοιγμα σε νέα καρτέλα."
  $description:es: "Cambia automáticamente a la nueva pestaña al elegir Abrir en nueva pestaña."
  $description:fr: "Bascule automatiquement vers le nouvel onglet lors de Ouvrir dans un nouvel onglet."
  $description:hi: "फ़ोल्डर मेनू से नया टैब खोलने पर स्वचालित रूप से उस पर स्विच करता है।"
  $description:hr: "Automatski prelazi na novu karticu pri odabiru Otvori u novoj kartici."
  $description:hu: "Automatikusan az új lapra vált a Megnyitás új lapon választásakor."
  $description:id: "Otomatis beralih ke tab baru saat memilih Buka di tab baru."
  $description:it: "Passa automaticamente alla nuova scheda scegliendo Apri in una nuova scheda."
  $description:ja: "右クリックメニューの「新しいタブで開く」を選択したときに自動で切り替えます。"
  $description:ko: "폴더 메뉴에서 새 탭으로 열기를 선택하면 자동으로 전환합니다."
  $description:nl: "Schakelt automatisch naar het nieuwe tabblad bij Openen in nieuw tabblad."
  $description:pl: "Automatycznie przełącza na nową kartę po wybraniu Otwórz w nowej karcie."
  $description:pt-BR: "Alterna automaticamente para a nova aba ao escolher Abrir em nova aba."
  $description:ro: "Comută automat la fila nouă când alegeți Deschide într-o filă nouă."
  $description:ru: "Автоматически переключается на новую вкладку при выборе Открыть в новой вкладке."
  $description:sv: "Växlar automatiskt till den nya fliken vid Öppna i ny flik."
  $description:ta: "புதிய தாவலில் திற என்பதைத் தேர்ந்தெடுக்கும்போது தானாகவே அந்தத் தாவலுக்கு மாறும்."
  $description:th: "สลับไปยังแท็บใหม่โดยอัตโนมัติเมื่อเลือกเปิดในแท็บใหม่"
  $description:tr: "Klasör sağ tık menüsünden Yeni sekmede aç seçildiğinde yeni sekmeye otomatik geçer. Orta tık doğal davranışını korur."
  $description:uk: "Автоматично перемикається на нову вкладку під час вибору Відкрити у новій вкладці."
  $description:vi: "Tự động chuyển sang tab mới khi chọn Mở trong tab mới."
  $description:zh-CN: "从文件夹右键菜单选择「在新标签页中打开」时自动切换。中键保持系统原生行为。"
  $description:zh-TW: "從資料夾右鍵選單選擇「在新分頁中開啟」時自動切換。中鍵保持系統原生行為。"
- activateShellLookups: true
  $name: Activate matching tab on ShellWindows lookup
  $name:ar: "تنشيط التبويب المطابق عند البحث عبر ShellWindows"
  $name:cs: "Aktivovat odpovídající kartu při vyhledání ShellWindows"
  $name:da: "Aktiver matchende fane ved ShellWindows-opslag"
  $name:de: "Passenden Tab bei ShellWindows-Abfrage aktivieren"
  $name:el: "Ενεργοποίηση καρτέλας κατά την αναζήτηση ShellWindows"
  $name:es: "Activar pestaña coincidente en búsquedas de ShellWindows"
  $name:fr: "Activer l onglet correspondant lors d une recherche ShellWindows"
  $name:hi: "ShellWindows खोज पर मेल खाने वाला टैब सक्रिय करें"
  $name:hr: "Aktiviraj odgovarajuću karticu pri ShellWindows pretrazi"
  $name:hu: "Egyező lap aktiválása ShellWindows lekérdezéskor"
  $name:id: "Aktifkan tab yang cocok saat pencarian ShellWindows"
  $name:it: "Attiva la scheda corrispondente alla ricerca ShellWindows"
  $name:ja: "ShellWindows 検索で一致したタブをアクティブ化"
  $name:ko: "ShellWindows 조회 시 일치하는 탭 활성화"
  $name:nl: "Overeenkomend tabblad activeren bij ShellWindows-opzoekactie"
  $name:pl: "Aktywuj pasującą kartę przy wyszukiwaniu ShellWindows"
  $name:pt-BR: "Ativar aba correspondente na consulta ShellWindows"
  $name:ro: "Activează fila corespunzătoare la căutarea ShellWindows"
  $name:ru: "Активировать совпадающую вкладку при запросе ShellWindows"
  $name:sv: "Aktivera matchande flik vid ShellWindows-sökning"
  $name:ta: "ShellWindows தேடலில் பொருந்தும் தாவலை செயல்படுத்து"
  $name:th: "สลับไปยังแท็บที่ตรงกันเมื่อมีการค้นหาผ่าน ShellWindows"
  $name:tr: "ShellWindows sorgusunda eşleşen sekmeyi öne getir"
  $name:uk: "Активувати відповідну вкладку під час запиту ShellWindows"
  $name:vi: "Kích hoạt tab khớp khi truy vấn ShellWindows"
  $name:zh-CN: "在 ShellWindows 查询命中时激活对应标签页"
  $name:zh-TW: "在 ShellWindows 查詢命中時啟用對應分頁"
  $description: Helps external apps and file-reveal requests activate an already-open folder tab. Disable if read-only queries unexpectedly switch tabs.
  $description:ar: "يساعد التطبيقات الخارجية على تنشيط تبويب المجلد المفتوح بالفعل."
  $description:cs: "Pomáhá externím aplikacím aktivovat již otevřenou kartu složky."
  $description:da: "Hjælper eksterne apps med at aktivere en allerede åben mappefane."
  $description:de: "Hilft externen Apps, einen bereits geöffneten Ordner-Tab zu aktivieren."
  $description:el: "Βοηθά εξωτερικές εφαρμογές να ενεργοποιήσουν μια ήδη ανοιχτή καρτέλα φακέλου."
  $description:es: "Ayuda a aplicaciones externas a activar una pestaña de carpeta ya abierta."
  $description:fr: "Aide les applications externes à activer un onglet de dossier déjà ouvert."
  $description:hi: "बाहरी ऐप्स को पहले से खुले फ़ोल्डर टैब को सक्रिय करने में मदद करता है।"
  $description:hr: "Pomaže vanjskim aplikacijama aktivirati već otvorenu karticu mape."
  $description:hu: "Segít a külső alkalmazásoknak a már nyitott mappalap aktiválásában."
  $description:id: "Membantu aplikasi eksternal mengaktifkan tab folder yang sudah terbuka."
  $description:it: "Aiuta le app esterne ad attivare una scheda di cartella già aperta."
  $description:ja: "外部アプリや「フォルダー内で表示」操作で既存タブをアクティブ化します。"
  $description:ko: "외부 앱이 이미 열린 폴더 탭을 활성화하도록 돕습니다."
  $description:nl: "Helpt externe apps om een al geopend maptabblad te activeren."
  $description:pl: "Pomaga zewnętrznym aplikacjom aktywować już otwartą kartę folderu."
  $description:pt-BR: "Ajuda apps externos a ativar uma aba de pasta já aberta."
  $description:ro: "Ajută aplicațiile externe să activeze o filă de folder deja deschisă."
  $description:ru: "Помогает внешним приложениям активировать уже открытую вкладку папки."
  $description:sv: "Hjälper externa appar att aktivera en redan öppen mappflik."
  $description:ta: "திறந்திருக்கும் கோப்புறை தாவலை வெளிப்புற பயன்பாடுகள் செயல்படுத்த உதவுகிறது."
  $description:th: "ช่วยให้แอปภายนอกสลับไปยังแท็บโฟลเดอร์ที่เปิดอยู่แล้วได้"
  $description:tr: "Dış uygulamaların ve dosyayı klasörde göster isteklerinin açık sekmeyi öne getirmesine yardımcı olur. Salt okunur sorgular beklenmedik geçiş yaparsa kapatabilirsiniz."
  $description:uk: "Допомагає зовнішнім програмам активувати вже відкриту вкладку теки."
  $description:vi: "Giúp ứng dụng bên ngoài kích hoạt tab thư mục đang mở."
  $description:zh-CN: "帮助外部应用和「在文件夹中显示」请求激活已打开的文件夹标签页。如果纯查询意外切换标签页，可关闭此项。"
  $description:zh-TW: "協助外部應用程式與「在資料夾中顯示」請求啟用已開啟的資料夾分頁。若純查詢意外切換分頁，可關閉此項。"
- doubleClickEmptyToGoUp: false
  $name: Double-click empty space to go up
  $name:ar: "النقر المزدوج على المساحة الفارغة للصعود للأعلى"
  $name:cs: "Dvojklik na prázdné místo pro přechod o úroveň výš"
  $name:da: "Dobbeltklik på tom plads for at gå op"
  $name:de: "Doppelklick auf freie Fläche für übergeordneten Ordner"
  $name:el: "Διπλό κλικ σε κενό χώρο για μετάβαση προς τα πάνω"
  $name:es: "Doble clic en espacio vacío para subir"
  $name:fr: "Double-clic dans l'espace vide pour remonter"
  $name:hi: "ऊपर जाने के लिए खाली जगह पर डबल-क्लिक करें"
  $name:hr: "Dvoklik na prazan prostor za razinu više"
  $name:hu: "Dupla kattintás üres helyre a feljebb lépéshez"
  $name:id: "Klik ganda area kosong untuk naik satu level"
  $name:it: "Doppio clic sullo spazio vuoto per salire di livello"
  $name:ja: "空白をダブルクリックして上の階層へ移動"
  $name:ko: "빈 공간 더블 클릭으로 상위 폴더 이동"
  $name:nl: "Dubbelklik op lege ruimte om omhoog te gaan"
  $name:pl: "Dwuklik na puste miejsce, aby przejść wyżej"
  $name:pt-BR: "Clique duplo no espaço vazio para subir"
  $name:ro: "Dublu-clic pe spațiu gol pentru a urca un nivel"
  $name:ru: "Двойной клик по пустому месту для перехода вверх"
  $name:sv: "Dubbelklicka på tom yta för att gå uppåt"
  $name:ta: "மேலே செல்ல வெற்று இடத்தில் இரட்டைக் கிளிக் செய்க"
  $name:th: "ดับเบิลคลิกพื้นที่ว่างเพื่อขึ้นหนึ่งระดับ"
  $name:tr: "Üst klasöre çıkmak için boş alana çift tıkla"
  $name:uk: "Подвійний клік по порожньому місцю для переходу вгору"
  $name:vi: "Nhấp đúp vào khoảng trống để lên thư mục cha"
  $name:zh-CN: "双击空白处返回上级文件夹"
  $name:zh-TW: "雙擊空白處返回上層資料夾"
  $description: Navigate up one folder level when double-clicking empty space inside File Explorer.
  $description:ar: "الانتقال إلى المجلد الأعلى عند النقر المزدوج على مساحة فارغة داخل مستكشف الملفات."
  $description:cs: "Přejde o jednu úroveň složky výš při dvojkliku na prázdné místo v Průzkumníku."
  $description:da: "Gå et mappeniveau op ved dobbeltklik på tom plads i Stifinder."
  $description:de: "Wechselt eine Ordnerebene nach oben, wenn auf eine freie Fläche im Explorer doppelgeklickt wird."
  $description:el: "Μεταβαίνει ένα επίπεδο φακέλου επάνω με διπλό κλικ σε κενό χώρο στην Εξερεύνηση."
  $description:es: "Sube un nivel de carpeta al hacer doble clic en un espacio vacío del Explorador."
  $description:fr: "Remonte d'un niveau de dossier lors d'un double-clic dans une zone vide de l'Explorateur."
  $description:hi: "फ़ाइल एक्सप्लोरर के अंदर खाली जगह पर डबल-क्लिक करने पर एक फ़ोल्डर स्तर ऊपर जाएँ।"
  $description:hr: "Prebacuje jednu razinu mape više pri dvokliku na prazan prostor u Istraživaču."
  $description:hu: "Egy mappaszinttel feljebb lép, ha üres helyre duplán kattintasz a Fájlkezelőben."
  $description:id: "Naik satu level folder saat mengklik ganda ruang kosong di dalam File Explorer."
  $description:it: "Sale di un livello di cartella quando si fa doppio clic nello spazio vuoto in Esplora file."
  $description:ja: "エクスプローラー内の空白部分をダブルクリックすると、1 つ上のフォルダーへ移動します。"
  $description:ko: "파일 탐색기 내 빈 공간을 더블 클릭하면 한 단계 상위 폴더로 이동합니다."
  $description:nl: "Ga één mapniveau omhoog bij dubbelklikken op lege ruimte in Verkenner."
  $description:pl: "Przechodzi o jeden poziom wyżej po dwukrotnym kliknięciu pustego miejsca w Eksploratorze."
  $description:pt-BR: "Sobe um nível de pasta ao clicar duas vezes no espaço vazio do Explorador."
  $description:ro: "Urcă un nivel de folder la dublu-clic pe spațiu gol în Explorer."
  $description:ru: "Переходит на один уровень вверх при двойном клике по пустому месту в Проводнике."
  $description:sv: "Går upp en mappnivå vid dubbelklick på tom yta i Utforskaren."
  $description:ta: "கோப்பு உலாவியின் வெற்று இடத்தில் இரட்டைக் கிளிக் செய்யும்போது ஒரு கோப்புறை நிலை மேலே செல்லும்."
  $description:th: "ขึ้นไปหนึ่งระดับโฟลเดอร์เมื่อดับเบิลคลิกพื้นที่ว่างภายใน File Explorer"
  $description:tr: "Dosya Gezgini içinde boş bir alana çift tıklandığında dizinde bir üst klasöre gider."
  $description:uk: "Переходить на один рівень угору при подвійному кліку по порожньому місцю в Провіднику."
  $description:vi: "Lên một cấp thư mục khi nhấp đúp vào khoảng trống bên trong File Explorer."
  $description:zh-CN: "在文件资源管理器内双击空白处时返回上一级文件夹。"
  $description:zh-TW: "在檔案總管內雙擊空白處時返回上層資料夾。"
*/
// ==/WindhawkModSettings==

#include <bcrypt.h>
#include <exdisp.h>
#include <exdispid.h>
#include <ocidl.h>
#include <olectl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <wrl/client.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <condition_variable>
#include <cwchar>
#include <cwctype>
#include <deque>
#include <iterator>
#include <limits>
#include <memory>
#include <mutex>
#include <new>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct SmartTabsSettings {
    bool mergeWindows = true;
    bool deduplicateTabs = true;
    bool deduplicateAcrossWindows = false;
    bool reuseHomeTab = true;
    bool shiftOpensNewWindow = true;
    bool ctrlBypassDeduplicate = false;
    std::wstring targetWindow = L"first";
    bool preferSameMonitor = false;
    bool focusWindow = true;
    bool includeVirtualFolders = true;
    int maxTabsPerWindow = 0;
    std::wstring pathFilterMode = L"exclude";
    std::vector<std::wstring> filterPaths;
    bool excludeSubfolders = false;
    bool activateNewTabs = true;
    bool activateShellLookups = true;
    bool doubleClickEmptyToGoUp = false;
};

static std::mutex g_settingsMutex;
static SmartTabsSettings g_settings;
static std::atomic<bool> g_mergeWindows{true};
static std::atomic<bool> g_shiftOpensNewWindow{true};
static std::atomic<bool> g_activateNewTabs{true};
static std::atomic<bool> g_activateShellLookups{true};
static std::atomic<bool> g_focusWindow{true};
static std::atomic<bool> g_doubleClickEmptyToGoUp{false};

static std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](wchar_t c) { return static_cast<wchar_t>(std::towlower(c)); });
    return s;
}

static std::wstring TrimTrailingSlashes(std::wstring s) {
    while (!s.empty() && (s.back() == L'\\' || s.back() == L'/')) {
        s.pop_back();
    }
    return s;
}

static std::wstring NormalizeFilterPath(const std::wstring& path) {
    if (path.empty()) return L"";
    std::wstring lower = ToLower(path);
    if (lower.rfind(L"::{", 0) == 0 || lower.rfind(L"shell:", 0) == 0) {
        return lower;
    }
    wchar_t full[MAX_PATH * 2] = {};
    DWORD len = GetFullPathNameW(path.c_str(), static_cast<DWORD>(std::size(full)), full, nullptr);
    if (len > 0 && len < std::size(full)) {
        return ToLower(TrimTrailingSlashes(full));
    }
    return ToLower(TrimTrailingSlashes(path));
}

static void LoadSettings() {
    SmartTabsSettings next;
    next.mergeWindows = Wh_GetIntSetting(L"mergeWindows") != 0;
    next.deduplicateTabs = Wh_GetIntSetting(L"deduplicateTabs") != 0;
    next.deduplicateAcrossWindows = Wh_GetIntSetting(L"deduplicateAcrossWindows") != 0;
    next.reuseHomeTab = Wh_GetIntSetting(L"reuseHomeTab") != 0;
    next.shiftOpensNewWindow = Wh_GetIntSetting(L"shiftOpensNewWindow") != 0;
    next.ctrlBypassDeduplicate = Wh_GetIntSetting(L"ctrlBypassDeduplicate") != 0;
    next.preferSameMonitor = Wh_GetIntSetting(L"preferSameMonitor") != 0;
    next.focusWindow = Wh_GetIntSetting(L"focusWindow") != 0;
    next.includeVirtualFolders = Wh_GetIntSetting(L"includeVirtualFolders") != 0;
    next.maxTabsPerWindow = Wh_GetIntSetting(L"maxTabsPerWindow");
    if (next.maxTabsPerWindow < 0) next.maxTabsPerWindow = 0;
    if (next.maxTabsPerWindow > 100) next.maxTabsPerWindow = 100;
    next.excludeSubfolders = Wh_GetIntSetting(L"excludeSubfolders") != 0;
    next.activateNewTabs = Wh_GetIntSetting(L"activateNewTabs") != 0;
    next.activateShellLookups = Wh_GetIntSetting(L"activateShellLookups") != 0;
    next.doubleClickEmptyToGoUp = Wh_GetIntSetting(L"doubleClickEmptyToGoUp") != 0;

    {
        auto target = WindhawkUtils::StringSetting::make(L"targetWindow");
        std::wstring value = ToLower(target.get());
        if (value == L"lastactive" || value == L"first") {
            next.targetWindow = value;
        }
    }
    {
        auto filterMode = WindhawkUtils::StringSetting::make(L"pathFilterMode");
        std::wstring value = ToLower(filterMode.get());
        if (value == L"include" || value == L"exclude") {
            next.pathFilterMode = value;
        }
    }
    for (int i = 0; i < 64; ++i) {
        auto item = WindhawkUtils::StringSetting::make(L"excludedPaths[%d]", i);
        if (!*item.get()) break;
        std::wstring normalized = NormalizeFilterPath(item.get());
        if (!normalized.empty()) {
            next.filterPaths.push_back(std::move(normalized));
        }
    }

    g_mergeWindows.store(next.mergeWindows, std::memory_order_relaxed);
    g_shiftOpensNewWindow.store(next.shiftOpensNewWindow, std::memory_order_relaxed);
    g_activateNewTabs.store(next.activateNewTabs, std::memory_order_relaxed);
    g_activateShellLookups.store(next.activateShellLookups, std::memory_order_relaxed);
    g_focusWindow.store(next.focusWindow, std::memory_order_relaxed);
    g_doubleClickEmptyToGoUp.store(next.doubleClickEmptyToGoUp, std::memory_order_relaxed);

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(next);
}

static SmartTabsSettings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

static bool IsPathBlockedByFilter(const std::wstring& address,
                                  const SmartTabsSettings& settings) {
    if (settings.filterPaths.empty()) return false;
    std::wstring normalized = NormalizeFilterPath(address);
    if (normalized.empty()) return false;

    bool matched = false;
    for (const auto& entry : settings.filterPaths) {
        if (normalized == entry) {
            matched = true;
            break;
        }
        if (settings.excludeSubfolders &&
            normalized.size() > entry.size() &&
            normalized.compare(0, entry.size(), entry) == 0 &&
            (normalized[entry.size()] == L'\\' || normalized[entry.size()] == L'/')) {
            matched = true;
            break;
        }
    }
    return (settings.pathFilterMode == L"include") ? !matched : matched;
}

namespace est {
inline bool HasWindowClass(HWND window, PCWSTR expected) noexcept {
    wchar_t name[64]{};
    return GetClassNameW(window, name, static_cast<int>(std::size(name))) &&
           wcscmp(name, expected) == 0;
}

inline constexpr wchar_t kRedirectingProperty[] = L"EST.Redirecting";
inline constexpr wchar_t kConstructionShowProperty[] = L"EST.ConstructionShow";
inline constexpr wchar_t kAwaitShowProperty[] = L"EST.AwaitFirstShow";

inline bool IsStagingFrame(HWND window) noexcept {
    if (GetPropW(window, kRedirectingProperty) ||
        GetPropW(window, kConstructionShowProperty))
        return true;
    BYTE alpha = 255;
    DWORD flags = 0;
    return GetLayeredWindowAttributes(window, nullptr, &alpha, &flags) &&
           (flags & LWA_ALPHA) && alpha == 0;
}

inline bool CanHostFrame(HWND frame, HWND excluded = nullptr) noexcept {
    return frame && frame != GetAncestor(excluded, GA_ROOT) &&
           HasWindowClass(frame, L"CabinetWClass") && IsWindowVisible(frame) &&
           !IsStagingFrame(frame);
}

inline int CountTabsInFrame(HWND frame) noexcept {
    int count = 0;
    for (HWND tab = nullptr;
         (tab = FindWindowExW(frame, tab, L"ShellTabWindowClass", nullptr));)
        ++count;
    return count;
}

enum class IntentPropertyKind { Window, Tab };

class IntentPropertyChannel {
    static constexpr wchar_t kNamespace[] = L"EST.Intent.1.";
    static constexpr ULONGLONG kLifetime = 10000;
    static constexpr size_t kCapacity = 128;
    std::atomic<bool> ready_{false};
    std::atomic<bool> closing_{false};
    std::atomic<ULONGLONG> sequence_{0};
    wchar_t origin_[40]{};

    struct Candidate {
        std::wstring name;
        ULONGLONG expiry;
    };
    struct Snapshot {
        std::vector<Candidate> items;
        const wchar_t* prefix = kNamespace;
        size_t prefixLength = std::size(kNamespace) - 1;
        bool failed = false;
    };
    static BOOL CALLBACK Collect(HWND,
                                 LPWSTR name,
                                 HANDLE value,
                                 ULONG_PTR data) noexcept {
        auto& snapshot = *reinterpret_cast<Snapshot*>(data);
        if (IS_INTRESOURCE(name) ||
            std::wcsncmp(name, snapshot.prefix, snapshot.prefixLength))
            return TRUE;
        try {
            snapshot.items.push_back(
                {name,
                 static_cast<ULONGLONG>(reinterpret_cast<ULONG_PTR>(value))});
        } catch (...) {
            snapshot.failed = true;
            return FALSE;
        }
        return TRUE;
    }
    static bool Read(HWND anchor, Snapshot& snapshot) noexcept {
        EnumPropsExW(anchor, Collect, reinterpret_cast<LPARAM>(&snapshot));
        return !snapshot.failed;
    }
    static bool ValidKind(IntentPropertyKind kind) noexcept {
        return kind == IntentPropertyKind::Window ||
               kind == IntentPropertyKind::Tab;
    }
    static wchar_t KindLetter(IntentPropertyKind kind) noexcept {
        return kind == IntentPropertyKind::Window ? L'W' : L'T';
    }
    static bool Hash(PCIDLIST_ABSOLUTE pidl, wchar_t (&hex)[65]) noexcept {
        if (!pidl)
            return false;
        const UINT bytes = ILGetSize(pidl);
        if (bytes < sizeof(USHORT))
            return false;
        unsigned char digest[32]{};
        // Windhawk's MinGW bcrypt.h does not declare BCRYPT_SHA256_ALG_HANDLE
        // for the one-call BCryptHash shortcut.
        BCRYPT_ALG_HANDLE hAlg = nullptr;
        BCRYPT_HASH_HANDLE hHash = nullptr;
        NTSTATUS status = BCryptOpenAlgorithmProvider(
            &hAlg, BCRYPT_SHA256_ALGORITHM, nullptr, 0);
        if (status >= 0) {
            status = BCryptCreateHash(hAlg, &hHash, nullptr, 0, nullptr, 0, 0);
        }
        if (status >= 0) {
            status = BCryptHashData(
                hHash,
                reinterpret_cast<PUCHAR>(const_cast<ITEMIDLIST*>(pidl)),
                bytes, 0);
        }
        if (status >= 0) {
            status = BCryptFinishHash(hHash, digest, sizeof(digest), 0);
        }
        if (hHash) BCryptDestroyHash(hHash);
        if (hAlg) BCryptCloseAlgorithmProvider(hAlg, 0);
        if (status < 0)
            return false;
        constexpr wchar_t digits[] = L"0123456789abcdef";
        for (size_t i = 0; i < sizeof(digest); ++i) {
            hex[2 * i] = digits[digest[i] >> 4];
            hex[2 * i + 1] = digits[digest[i] & 15];
        }
        hex[64] = L'\0';
        return true;
    }
    static std::wstring Prefix(IntentPropertyKind kind, const wchar_t* hash) {
        std::wstring name = kNamespace;
        name += KindLetter(kind);
        name += L'.';
        name += hash;
        name += L'.';
        return name;
    }
    ULONGLONG Next() noexcept {
        ULONGLONG previous = sequence_.load(std::memory_order_relaxed);
        do {
            if (previous == std::numeric_limits<ULONGLONG>::max())
                return 0;
        } while (!sequence_.compare_exchange_weak(previous, previous + 1,
                                                  std::memory_order_relaxed));
        return previous + 1;
    }
    static size_t Prune(HWND anchor,
                        Snapshot& snapshot,
                        ULONGLONG now) noexcept {
        size_t active = 0;
        for (const auto& item : snapshot.items) {
            if (!item.expiry || item.expiry <= now)
                RemovePropW(anchor, item.name.c_str());
            else
                ++active;
        }
        return active;
    }
    struct Scan {
        IntentPropertyChannel* self;
        const wchar_t* prefix;
        size_t prefixLength;
        ULONGLONG now;
        bool consumed = false;
    };
    static BOOL CALLBACK ConsumeWindow(HWND window, LPARAM data) noexcept {
        auto& scan = *reinterpret_cast<Scan*>(data);
        if (HasWindowClass(window, L"CabinetWClass"))
            scan.consumed = scan.self->ConsumePrefix(
                window, scan.prefix, scan.prefixLength, scan.now);
        return !scan.consumed;
    }
    bool ConsumePrefix(HWND anchor,
                       const wchar_t* prefix,
                       size_t length,
                       ULONGLONG now) noexcept {
        if (Closing())
            return false;
        Snapshot snapshot;
        snapshot.prefix = prefix;
        snapshot.prefixLength = length;
        if (!Read(anchor, snapshot))
            return false;
        for (const auto& item : snapshot.items) {
            if (Closing())
                return false;
            const auto expiry =
                static_cast<ULONGLONG>(reinterpret_cast<ULONG_PTR>(
                    RemovePropW(anchor, item.name.c_str())));
            if (expiry > now)
                return true;
        }
        return false;
    }
    struct Cleanup {
        const IntentPropertyChannel* self;
        bool all;
        IntentPropertyKind kind;
        ULONGLONG token;
    };
    static BOOL CALLBACK CleanupWindow(HWND window, LPARAM data) noexcept {
        auto& cleanup = *reinterpret_cast<Cleanup*>(data);
        try {
            Snapshot snapshot;
            Read(window, snapshot);
            if (snapshot.items.empty())
                return TRUE;
            std::wstring suffix = L".";
            suffix += cleanup.self->origin_;
            suffix += L'.';
            if (!cleanup.all)
                suffix += std::to_wstring(cleanup.token);
            for (const auto& item : snapshot.items) {
                constexpr size_t kindOffset = std::size(kNamespace) - 1;
                constexpr size_t originOffset = kindOffset + 2 + 64;
                if (item.name.size() <= originOffset ||
                    item.name[originOffset] != L'.')
                    continue;
                if (cleanup.all) {
                    if (item.name.compare(originOffset, suffix.size(),
                                          suffix) == 0)
                        RemovePropW(window, item.name.c_str());
                } else if (item.name[kindOffset] == KindLetter(cleanup.kind) &&
                           item.name.compare(originOffset, std::wstring::npos,
                                             suffix) == 0)
                    RemovePropW(window, item.name.c_str());
            }
        } catch (...) {
        }
        return TRUE;
    }

   public:
    IntentPropertyChannel() noexcept = default;
    ~IntentPropertyChannel() = default;
    IntentPropertyChannel(const IntentPropertyChannel&) = delete;
    IntentPropertyChannel& operator=(const IntentPropertyChannel&) = delete;

    bool Initialize() noexcept {
        static_assert(sizeof(ULONG_PTR) == sizeof(ULONGLONG),
                      "Intent channel requires x64");
        if (Closing())
            return false;
        if (Ready())
            return true;
        GUID guid{};
        if (FAILED(CoCreateGuid(&guid)) ||
            !StringFromGUID2(guid, origin_,
                             static_cast<int>(std::size(origin_))))
            return false;
        ready_.store(true, std::memory_order_release);
        return true;
    }
    bool Ready() const noexcept {
        return ready_.load(std::memory_order_acquire) && !Closing();
    }
    bool Closing() const noexcept {
        return closing_.load(std::memory_order_acquire);
    }

    ULONGLONG Publish(HWND anchor,
                      IntentPropertyKind kind,
                      PCIDLIST_ABSOLUTE pidl,
                      ULONGLONG now) noexcept {
        if (!Ready() || !anchor || !ValidKind(kind) ||
            now > std::numeric_limits<ULONGLONG>::max() - kLifetime)
            return 0;
        wchar_t hash[65];
        if (!Hash(pidl, hash))
            return 0;
        try {
            Snapshot before;
            if (!Read(anchor, before) ||
                Prune(anchor, before, now) >= kCapacity || Closing())
                return 0;
            const ULONGLONG token = Next();
            if (!token)
                return 0;
            std::wstring name = Prefix(kind, hash);
            name += origin_;
            name += L'.';
            name += std::to_wstring(token);
            if (Closing() ||
                !SetPropW(anchor, name.c_str(),
                          reinterpret_cast<HANDLE>(
                              static_cast<ULONG_PTR>(now + kLifetime))))
                return 0;
            if (Closing()) {
                RemovePropW(anchor, name.c_str());
                return 0;
            }
            Snapshot after;
            if (!Read(anchor, after) || Prune(anchor, after, now) > kCapacity ||
                Closing()) {
                RemovePropW(anchor, name.c_str());
                return 0;
            }
            return token;
        } catch (...) {
            return 0;
        }
    }
    bool Consume(IntentPropertyKind kind,
                 PCIDLIST_ABSOLUTE pidl,
                 ULONGLONG now) noexcept {
        if (!Ready() || !pidl || !ValidKind(kind))
            return false;
        wchar_t hash[65];
        if (!Hash(pidl, hash))
            return false;
        try {
            std::wstring prefix = Prefix(kind, hash);
            Scan scan{this, prefix.c_str(), prefix.size(), now};
            EnumWindows(ConsumeWindow, reinterpret_cast<LPARAM>(&scan));
            return scan.consumed;
        } catch (...) {
            return false;
        }
    }
    void Cancel(IntentPropertyKind kind, ULONGLONG token) noexcept {
        if (!ready_.load(std::memory_order_acquire) || !token ||
            !ValidKind(kind))
            return;
        Cleanup cleanup{this, false, kind, token};
        EnumWindows(CleanupWindow, reinterpret_cast<LPARAM>(&cleanup));
    }
    void Close() noexcept {
        closing_.store(true, std::memory_order_release);
        if (!ready_.load(std::memory_order_acquire))
            return;
        Cleanup cleanup{this, true, IntentPropertyKind::Window, 0};
        EnumWindows(CleanupWindow, reinterpret_cast<LPARAM>(&cleanup));
    }
};

enum class DestinationKind { Unavailable, ShellAlias, ControlPanel, Folder };

constexpr wchar_t FoldShellAscii(wchar_t c) noexcept {
    return c >= L'A' && c <= L'Z' ? c + (L'a' - L'A') : c;
}
constexpr bool ShellPrefixEqual(std::wstring_view value,
                                std::wstring_view prefix) noexcept {
    if (value.size() < prefix.size())
        return false;
    for (size_t i = 0; i < prefix.size(); ++i)
        if (FoldShellAscii(value[i]) != FoldShellAscii(prefix[i]))
            return false;
    return true;
}
constexpr DestinationKind ClassifyShellDestination(
    std::wstring_view address) noexcept {
    if (address.empty())
        return DestinationKind::Unavailable;
    if (ShellPrefixEqual(address, L"shell:::{"))
        return DestinationKind::ShellAlias;
    constexpr std::array roots = {
        std::wstring_view{L"::{26EE0668-A00A-44D7-9371-BEB064C98683}"},
        std::wstring_view{L"::{21EC2020-3AEA-1069-A2DD-08002B30309D}"},
        std::wstring_view{L"::{5399E694-6CE5-4D6C-8FCE-1D8870FDCBA0}"}};
    if (ShellPrefixEqual(address, L"::{")) {
        for (size_t offset = 0; offset < address.size();) {
            auto component = address.substr(offset);
            for (auto root : roots)
                if (ShellPrefixEqual(component, root) &&
                    (component.size() == root.size() ||
                     component[root.size()] == L'\\' ||
                     component[root.size()] == L'/'))
                    return DestinationKind::ControlPanel;
            size_t next = address.find_first_of(L"\\/", offset);
            if (next == address.npos)
                break;
            offset = next + 1;
        }
    }
    return DestinationKind::Folder;
}

inline bool IsVirtualShellAddress(std::wstring_view address) noexcept {
    return ShellPrefixEqual(address, L"::{") ||
           ShellPrefixEqual(address, L"shell:");
}

inline bool IsHomeAddress(std::wstring_view address) noexcept {
    constexpr std::wstring_view kHomeGuid =
        L"{f874310e-b6b7-47dc-bc84-b9e6b38f5903}";
    if (address.empty())
        return false;
    std::wstring lower(address);
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](wchar_t c) { return static_cast<wchar_t>(std::towlower(c)); });
    return lower == L"::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}" ||
           lower == L"shell:::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}" ||
           lower.find(kHomeGuid) != std::wstring::npos;
}

using Microsoft::WRL::ComPtr;
struct ShellMemoryDeleter {
    void operator()(void* p) const noexcept { CoTaskMemFree(p); }
};
using OwnedPidl = std::unique_ptr<ITEMIDLIST, ShellMemoryDeleter>;
using OwnedShellText = std::unique_ptr<wchar_t, ShellMemoryDeleter>;

inline ComPtr<IShellBrowser> AcquireShellBrowser(IDispatch* dispatch) {
    ComPtr<IServiceProvider> services;
    ComPtr<IShellBrowser> browser;
    if (dispatch &&
        SUCCEEDED(dispatch->QueryInterface(IID_PPV_ARGS(&services))))
        services->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser));
    return browser;
}

struct FolderLocation {
    ComPtr<IDispatch> dispatch;
    ComPtr<IShellBrowser> browser;
    HWND tab = nullptr;
    ComPtr<IShellView> view;
    OwnedPidl identity;
    std::wstring address;
};

class ShellTabCatalog {
    ComPtr<IShellWindows> windows_;
    ULONGLONG nextConnectAttempt_ = 0;
    const DWORD apartmentThread_ = GetCurrentThreadId();

    bool EnsureConnection() {
        if (GetCurrentThreadId() != apartmentThread_)
            return false;
        if (windows_)
            return true;
        if (GetTickCount64() < nextConnectAttempt_)
            return false;
        nextConnectAttempt_ = GetTickCount64() + 100;
        CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                         IID_PPV_ARGS(&windows_));
        return windows_ != nullptr;
    }

    struct TabAccess {
        HWND frame, tab;
        ComPtr<IDispatch> dispatch;
        ComPtr<IShellBrowser> browser;
    };
    template <class Visitor>
    void VisitTabs(Visitor visitor) {
        if (!EnsureConnection())
            return;
        long count = 0;
        if (FAILED(windows_->get_Count(&count))) {
            windows_.Reset();
            return;
        }
        for (long index = 0; index < count; ++index) {
            VARIANT key{};
            key.vt = VT_I4;
            key.lVal = index;
            ComPtr<IDispatch> dispatch;
            if (FAILED(windows_->Item(key, &dispatch)) || !dispatch)
                continue;
            TabAccess access{};
            access.dispatch = dispatch;
            access.browser = AcquireShellBrowser(dispatch.Get());
            if (!access.browser ||
                FAILED(access.browser->GetWindow(&access.tab)) ||
                !HasWindowClass(access.tab, L"ShellTabWindowClass"))
                continue;
            access.frame = GetAncestor(access.tab, GA_ROOT);
            if (!HasWindowClass(access.frame, L"CabinetWClass"))
                continue;
            if (visitor(access))
                return;
        }
    }

    static std::optional<FolderLocation> Inspect(const TabAccess& access) {
        FolderLocation result;
        result.dispatch = access.dispatch;
        result.browser = access.browser;
        result.tab = access.tab;
        ComPtr<IFolderView> folderView;
        ComPtr<IPersistFolder2> folder;
        if (FAILED(access.browser->QueryActiveShellView(&result.view)) ||
            !result.view || FAILED(result.view.As(&folderView)) ||
            FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder))))
            return std::nullopt;
        PIDLIST_ABSOLUTE pidl = nullptr;
        HRESULT hr = folder->GetCurFolder(&pidl);
        result.identity.reset(pidl);
        if (FAILED(hr) || !result.identity)
            return std::nullopt;
        PWSTR text = nullptr;
        hr = SHGetNameFromIDList(result.identity.get(),
                                 SIGDN_DESKTOPABSOLUTEPARSING, &text);
        OwnedShellText ownedText(text);
        if (SUCCEEDED(hr) && ownedText && *ownedText)
            result.address = ownedText.get();
        return result;
    }

   public:
    ShellTabCatalog() { EnsureConnection(); }
    ShellTabCatalog(const ShellTabCatalog&) = delete;
    ShellTabCatalog& operator=(const ShellTabCatalog&) = delete;

    std::optional<TabAccess> FindTab(HWND wanted) {
        std::optional<TabAccess> result;
        VisitTabs([&](const TabAccess& access) {
            if (access.tab != wanted)
                return false;
            result = access;
            return true;
        });
        return result;
    }

    std::optional<FolderLocation> FindFolder(PCIDLIST_ABSOLUTE requested,
                                             HWND excluded = nullptr,
                                             HWND onlyFrame = nullptr) {
        std::optional<FolderLocation> result;
        if (!requested)
            return result;
        VisitTabs([&](const TabAccess& access) {
            if (onlyFrame && access.frame != onlyFrame)
                return false;
            if (!CanHostFrame(access.frame, excluded))
                return false;
            auto location = Inspect(access);
            if (!location || !ILIsEqual(location->identity.get(), requested) ||
                !CanHostFrame(access.frame, excluded))
                return false;
            result = std::move(location);
            return true;
        });
        return result;
    }

    std::optional<FolderLocation> ReadFrameDestination(HWND target) {
        if (!IsWindow(target))
            return std::nullopt;
        HWND frame = HasWindowClass(target, L"ShellTabWindowClass")
                         ? GetAncestor(target, GA_ROOT)
                         : target;
        if (!HasWindowClass(frame, L"CabinetWClass"))
            return std::nullopt;
        HWND wanted =
            target == frame
                ? FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr)
                : target;
        if (!wanted)
            return std::nullopt;
        std::optional<FolderLocation> result;
        VisitTabs([&](const TabAccess& access) {
            if (access.frame != frame || access.tab != wanted)
                return false;
            result = Inspect(access);
            if (result && result->address.empty())
                result.reset();
            return true;
        });
        return result;
    }

    HWND ChooseRoutingHost(HWND excluded,
                           const SmartTabsSettings& settings,
                           HWND preferred = nullptr,
                           HMONITOR preferredMonitor = nullptr,
                           bool ignoreTabLimit = false) {
        if (excluded)
            excluded = GetAncestor(excluded, GA_ROOT);
        if (!preferred)
            preferred = GetAncestor(GetForegroundWindow(), GA_ROOT);
        if (settings.preferSameMonitor && !preferredMonitor && preferred)
            preferredMonitor = MonitorFromWindow(preferred, MONITOR_DEFAULTTONEAREST);

        struct Candidate {
            HWND frame;
            HMONITOR monitor;
            bool isPreferred;
        };
        std::vector<Candidate> candidates;
        std::unordered_set<HWND> inspected;
        VisitTabs([&](const TabAccess& access) {
            if (!CanHostFrame(access.frame, excluded) ||
                access.tab != FindWindowExW(access.frame, nullptr,
                                            L"ShellTabWindowClass", nullptr) ||
                !inspected.insert(access.frame).second)
                return false;
            if (!ignoreTabLimit && settings.maxTabsPerWindow > 0 &&
                CountTabsInFrame(access.frame) >= settings.maxTabsPerWindow)
                return false;
            auto location = Inspect(access);
            if (!location || ClassifyShellDestination(location->address) !=
                                 DestinationKind::Folder ||
                !CanHostFrame(access.frame, excluded) ||
                FindWindowExW(access.frame, nullptr, L"ShellTabWindowClass",
                              nullptr) != access.tab)
                return false;
            HMONITOR mon = MonitorFromWindow(access.frame, MONITOR_DEFAULTTONEAREST);
            candidates.push_back({access.frame, mon, access.frame == preferred});
            return false;
        });

        if (candidates.empty())
            return nullptr;

        auto pickFrom = [&](const std::vector<Candidate>& pool) -> HWND {
            if (pool.empty()) return nullptr;
            if (settings.targetWindow == L"lastactive") {
                for (const auto& c : pool)
                    if (c.isPreferred) return c.frame;
                return pool.front().frame;
            }
            // "first": preserve IShellWindows enumeration order (creation order)
            // rather than numeric HWND value, which reuses freed slots.
            return pool.front().frame;
        };

        if (settings.preferSameMonitor && preferredMonitor) {
            std::vector<Candidate> sameMon;
            for (const auto& c : candidates) {
                if (c.monitor == preferredMonitor) sameMon.push_back(c);
            }
            if (HWND match = pickFrom(sameMon)) {
                return CanHostFrame(match, excluded) ? match : nullptr;
            }
        }

        HWND chosen = pickFrom(candidates);
        return CanHostFrame(chosen, excluded) ? chosen : nullptr;
    }
};

inline bool IsShellWindowsServiceCommand(const wchar_t* command) {
    int count = 0;
    wchar_t** arguments = CommandLineToArgvW(command, &count);
    if (!arguments)
        return false;
    bool matches = false;
    if (count >= 3) {
        std::wstring_view library = arguments[1];
        size_t separator = library.find_last_of(L"\\/");
        if (separator != library.npos)
            library.remove_prefix(separator + 1);
        matches = _wcsicmp(library.data(),
                           L"shell32.dll,SHCreateLocalServerRunDll") == 0 &&
                  _wcsicmp(arguments[2],
                           L"{9BA05972-F6A8-11CF-A442-00A0C90A8F39}") == 0;
    }
    LocalFree(arguments);
    return matches;
}
}  // namespace est

using Microsoft::WRL::ComPtr;

static bool SameFolder(IShellView* view, PCIDLIST_ABSOLUTE requested) {
    if (!view || !requested)
        return false;
    ComPtr<IFolderView> folderView;
    ComPtr<IPersistFolder2> folder;
    PIDLIST_ABSOLUTE raw = nullptr;
    if (FAILED(view->QueryInterface(IID_PPV_ARGS(&folderView))) ||
        FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder))))
        return false;
    const HRESULT hr = folder->GetCurFolder(&raw);
    est::OwnedPidl actual(raw);
    return SUCCEEDED(hr) && actual && ILIsEqual(actual.get(), requested);
}

namespace est {
struct SelectionSnapshot {
    OwnedPidl parent;
    std::vector<OwnedPidl> children;
};
}  // namespace est

static bool ApplySelection(IShellView* view,
                           PCIDLIST_ABSOLUTE expected,
                           const est::SelectionSnapshot& selection) {
    if (!view || !expected || !selection.parent ||
        !ILIsEqual(selection.parent.get(), expected) ||
        !SameFolder(view, expected))
        return false;
    for (size_t i = 0; i < selection.children.size(); ++i) {
        if (!selection.children[i])
            return false;
        UINT select = SVSI_SELECT | SVSI_ENSUREVISIBLE;
        if (i == 0)
            select |= SVSI_DESELECTOTHERS | SVSI_FOCUSED;
        if (FAILED(view->SelectItem(selection.children[i].get(), select)))
            return false;
    }
    return SameFolder(view, expected);
}

struct ExplorerTabOrder : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetTabIdAtIndex(UINT index, GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetTabIndex(const GUID* id,
                                                  UINT* index) = 0;
};
static const GUID kExplorerTabOrderIID = {
    0x9f8df3b4,
    0x87ae,
    0x4631,
    {0xa7, 0xb2, 0x92, 0x69, 0x51, 0x04, 0xcd, 0x1b}};
struct ExplorerTabPrefix {
    IUnknown* host;
    IUnknown* state;
    GUID id{};
};
static_assert(sizeof(ExplorerTabPrefix) == 32);

using FrameCommand_t = void (*)(void*, WPARAM, LPARAM);
using FrameTabOrder_t = HRESULT (*)(void*, UINT, IUnknown**);
using FrameBrowserTab_t = HRESULT (*)(const void*, GUID, void*);
static FrameCommand_t FrameCommand_Original;
static FrameTabOrder_t FrameTabOrder_Original;
static FrameBrowserTab_t FrameBrowserTab_Original;
static UINT g_activateTabCommand;
static std::atomic<bool> g_directActivationBroken{false};

static bool SelectTabOnFrameThread(void* frameObject, HWND wanted) {
    if (g_directActivationBroken || !FrameCommand_Original ||
        !FrameTabOrder_Original || !FrameBrowserTab_Original ||
        !IsWindow(wanted))
        return false;
    const HWND frame = GetAncestor(wanted, GA_ROOT);
    if (!est::CanHostFrame(frame))
        return false;
    DWORD process = 0;
    const DWORD thread = GetWindowThreadProcessId(frame, &process);
    if (process != GetCurrentProcessId() || thread != GetCurrentThreadId() ||
        !est::HasWindowClass(wanted, L"ShellTabWindowClass"))
        return false;
    size_t count = static_cast<size_t>(est::CountTabsInFrame(frame));
    ComPtr<IUnknown> unverifiedOrder;
    if (FAILED(FrameTabOrder_Original(frameObject, 0xA221, &unverifiedOrder)) ||
        !unverifiedOrder)
        return false;
    ComPtr<ExplorerTabOrder> order;
    if (FAILED(unverifiedOrder->QueryInterface(
            kExplorerTabOrderIID,
            reinterpret_cast<void**>(order.GetAddressOf()))) ||
        !order) {
        if (!g_directActivationBroken.exchange(true))
            Wh_Log(L"Unsupported Explorer tab-order interface; disabling direct activation");
        return false;
    }
    const ULONGLONG deadline = GetTickCount64() + 1000;
    for (size_t index = 0; index < count; ++index) {
        if (GetTickCount64() >= deadline)
            return false;
        GUID id{};
        if (FAILED(order->GetTabIdAtIndex(static_cast<UINT>(index), &id)))
            return false;
        alignas(16) std::array<BYTE, 256> record{};
        if (FAILED(FrameBrowserTab_Original(frameObject, id, record.data())))
            return false;
        ExplorerTabPrefix prefix{};
        memcpy(&prefix, record.data(), sizeof(prefix));
        if (!IsEqualGUID(prefix.id, id)) {
            if (!g_directActivationBroken.exchange(true))
                Wh_Log(L"Unexpected Explorer tab-record layout; disabling direct activation");
            return false;
        }
        ComPtr<IUnknown> host, state;
        host.Attach(prefix.host);
        state.Attach(prefix.state);
        if (!host)
            return false;
        ComPtr<IOleWindow> window;
        HWND handle = nullptr;
        if (FAILED(host.As(&window)) || FAILED(window->GetWindow(&handle)))
            return false;
        if (handle != wanted)
            continue;
        GUID current{};
        if (GetTickCount64() >= deadline || !IsWindow(wanted) ||
            GetAncestor(wanted, GA_ROOT) != frame ||
            FAILED(order->GetTabIdAtIndex(static_cast<UINT>(index), &current)) ||
            !IsEqualGUID(id, current))
            return false;
        FrameCommand_Original(frameObject, 0xA221,
                              static_cast<LPARAM>(index + 1));
        return FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) == wanted;
    }
    return false;
}

static void FrameCommand_Hook(void* self, WPARAM command, LPARAM parameter) {
    if (g_activateTabCommand && command == g_activateTabCommand) {
        (void)SelectTabOnFrameThread(self, reinterpret_cast<HWND>(parameter));
        return;
    }
    FrameCommand_Original(self, command, parameter);
}

static bool ActivateShellTab(HWND tab, bool focusWindow) {
    if (!IsWindow(tab))
        return false;
    const HWND frame = GetAncestor(tab, GA_ROOT);
    if (!est::CanHostFrame(frame))
        return false;
    if (FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) != tab) {
        if (!g_activateTabCommand)
            return false;
        DWORD_PTR ignored = 0;
        if (!SendMessageTimeoutW(frame, WM_COMMAND, g_activateTabCommand,
                                 reinterpret_cast<LPARAM>(tab),
                                 SMTO_ABORTIFHUNG, 1200, &ignored) ||
            !IsWindow(tab) || GetAncestor(tab, GA_ROOT) != frame ||
            FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) != tab)
            return false;
    }
    if (focusWindow) {
        if (IsIconic(frame))
            ShowWindowAsync(frame, SW_RESTORE);
        SetForegroundWindow(frame);
    }
    return true;
}

namespace est {
enum class FolderIntent { Ordinary, NewTab, NewWindow };
struct FolderCommand {
    FolderIntent intent = FolderIntent::Ordinary;
    bool foreground = false;
    bool tabSelectionPrepared = false;
    ULONGLONG revision = 0;
};
inline FolderCommand ClassifyFolderCommand(PCWSTR name,
                                           DWORD flags,
                                           bool initialized) {
    if (!initialized)
        return {};
    if ((name && _wcsicmp(name, L"opennewwindow") == 0) || (flags & 1))
        return {FolderIntent::NewWindow, false};
    if (name && _wcsicmp(name, L"opennewtab") == 0)
        return {FolderIntent::NewTab, true};
    return {};
}
template <typename T>
class ScopedValue {
    T& target_;
    T previous_;

   public:
    ScopedValue(T& target, T value) : target_(target), previous_(target) {
        target_ = value;
    }
    ~ScopedValue() { target_ = previous_; }
    ScopedValue(const ScopedValue&) = delete;
    ScopedValue& operator=(const ScopedValue&) = delete;
};
class FolderCommandRegistry {
    struct Record {
        FolderCommand command;
        ULONGLONG expires;
    };
    std::unordered_map<void*, Record> commands_;
    ULONGLONG nextRevision_ = 0;
    void Prune(ULONGLONG now) {
        std::erase_if(commands_, [=](const auto& item) {
            return now >= item.second.expires;
        });
    }

   public:
    void Set(void* identity, FolderCommand command, ULONGLONG now) {
        Prune(now);
        if (!identity)
            return;
        commands_.erase(identity);
        if (command.intent == FolderIntent::Ordinary)
            return;
        if (commands_.size() >= 256) {
            auto oldest =
                std::min_element(commands_.begin(), commands_.end(),
                                 [](const auto& a, const auto& b) {
                                     return a.second.expires < b.second.expires;
                                 });
            commands_.erase(oldest);
        }
        if (++nextRevision_ == 0)
            ++nextRevision_;
        command.revision = nextRevision_;
        command.tabSelectionPrepared = false;
        commands_.emplace(identity, Record{command, now + 10000});
    }
    FolderCommand Get(void* identity, ULONGLONG now) {
        Prune(now);
        auto found = commands_.find(identity);
        if (found == commands_.end())
            return {};
        return found->second.command;
    }
    bool SetPrepared(void* identity,
                     ULONGLONG revision,
                     bool prepared,
                     ULONGLONG now) {
        Prune(now);
        auto found = commands_.find(identity);
        if (found == commands_.end() ||
            found->second.command.revision != revision ||
            found->second.command.intent != FolderIntent::NewTab ||
            !found->second.command.foreground)
            return false;
        found->second.command.tabSelectionPrepared = prepared;
        return true;
    }
    bool MarkPrepared(void* identity, ULONGLONG revision, ULONGLONG now) {
        return SetPrepared(identity, revision, true, now);
    }
    void ClearPrepared(void* identity, ULONGLONG revision, ULONGLONG now) {
        (void)SetPrepared(identity, revision, false, now);
    }
};
class PidlIntentRegistry {
    struct Request {
        OwnedPidl identity;
        ULONGLONG expires;
        ULONGLONG token;
    };
    std::vector<Request> requests_;
    ULONGLONG nextToken_ = 0;
    void Prune(ULONGLONG now) {
        std::erase_if(requests_, [=](const auto& request) {
            return now >= request.expires;
        });
    }

   public:
    ULONGLONG Add(PCIDLIST_ABSOLUTE pidl, ULONGLONG now) {
        Prune(now);
        if (!pidl)
            return 0;
        OwnedPidl identity(ILCloneFull(pidl));
        if (!identity)
            return 0;
        if (requests_.size() >= 128)
            requests_.erase(requests_.begin());
        if (++nextToken_ == 0)
            ++nextToken_;
        requests_.push_back({std::move(identity), now + 10000, nextToken_});
        return nextToken_;
    }
    bool Consume(PCIDLIST_ABSOLUTE pidl, ULONGLONG now) {
        Prune(now);
        if (!pidl)
            return false;
        for (auto i = requests_.begin(); i != requests_.end(); ++i) {
            if (ILIsEqual(i->identity.get(), pidl)) {
                requests_.erase(i);
                return true;
            }
        }
        return false;
    }
    void Cancel(ULONGLONG token) {
        std::erase_if(requests_, [=](const auto& request) {
            return request.token == token;
        });
    }
};
}  // namespace est

static thread_local bool g_foregroundNewTabCall = false;
static std::mutex g_explicitMutex;
static est::FolderCommandRegistry g_folderVerbs;
static est::PidlIntentRegistry g_explicitWindows;
static est::PidlIntentRegistry g_explicitNewTabs;
using AddTabAtIndex_t = HRESULT (*)(void*, PCIDLIST_ABSOLUTE, int, int, GUID*);
static AddTabAtIndex_t AddTabAtIndex_Original;

static bool CanPublishFolderIntent(est::IntentPropertyKind kind) noexcept {
    return kind == est::IntentPropertyKind::Window
               ? g_mergeWindows.load(std::memory_order_relaxed)
               : g_activateNewTabs.load(std::memory_order_relaxed) && AddTabAtIndex_Original;
}

static est::IntentPropertyChannel g_intentProperties;
static HWND FastPrimary(HWND exclude);
static constexpr ULONGLONG kSharedIntent = ULONGLONG{1} << 63;

static est::PidlIntentRegistry& LocalIntentRegistry(est::IntentPropertyKind kind) {
    return kind == est::IntentPropertyKind::Window ? g_explicitWindows
                                                   : g_explicitNewTabs;
}

static ULONGLONG RegisterFolderIntent(est::IntentPropertyKind kind,
                                      PCIDLIST_ABSOLUTE pidl,
                                      ULONGLONG now) {
    if (!CanPublishFolderIntent(kind) || g_intentProperties.Closing())
        return 0;
    if (g_intentProperties.Ready()) {
        const auto token =
            g_intentProperties.Publish(FastPrimary(nullptr), kind, pidl, now);
        if (token && !(token & kSharedIntent))
            return token | kSharedIntent;
        if (token)
            g_intentProperties.Cancel(kind, token);
    }
    std::lock_guard lock(g_explicitMutex);
    return LocalIntentRegistry(kind).Add(pidl, now);
}

static void CancelFolderIntent(est::IntentPropertyKind kind, ULONGLONG token) {
    if (!token)
        return;
    if (token & kSharedIntent) {
        g_intentProperties.Cancel(kind, token & ~kSharedIntent);
        return;
    }
    std::lock_guard lock(g_explicitMutex);
    LocalIntentRegistry(kind).Cancel(token);
}

static bool ConsumeFolderIntent(est::IntentPropertyKind kind,
                                PCIDLIST_ABSOLUTE pidl,
                                ULONGLONG now) {
    if (g_intentProperties.Ready() &&
        g_intentProperties.Consume(kind, pidl, now))
        return true;
    std::lock_guard lock(g_explicitMutex);
    return LocalIntentRegistry(kind).Consume(pidl, now);
}

static thread_local bool g_explicitWindowCall = false;
static thread_local bool g_explicitWindowCreated = false;
static thread_local bool g_foregroundTabCommand = false;

using InvokeFolderMenu_t = HRESULT (*)(void*,
                                       IContextMenu*,
                                       CMINVOKECOMMANDINFOEX*);
static InvokeFolderMenu_t InvokeFolderMenu_Original;
static HRESULT InvokeFolderMenu_Hook(void* self,
                                     IContextMenu* menu,
                                     CMINVOKECOMMANDINFOEX* request) {
    est::ScopedValue invoking(g_foregroundTabCommand, true);
    return InvokeFolderMenu_Original(self, menu, request);
}

static void* CommandIdentity(void* self) {
    ComPtr<IUnknown> identity;
    if (!self || FAILED(reinterpret_cast<IUnknown*>(self)->QueryInterface(
                     IID_PPV_ARGS(&identity))))
        return nullptr;
    return identity.Get();
}

static void QueueFocus(HWND tab, bool guardInput = true);
static void ScheduleNewTab(HWND tab) {
    if (!g_activateNewTabs.load(std::memory_order_relaxed) || !g_foregroundNewTabCall)
        return;
    HWND frame = GetAncestor(tab, GA_ROOT);
    if (est::CountTabsInFrame(frame) < 2)
        return;
    QueueFocus(tab, false);
}

static bool ConsumeExplicitWindow(PCIDLIST_ABSOLUTE pidl) {
    return ConsumeFolderIntent(est::IntentPropertyKind::Window, pidl,
                               GetTickCount64());
}

using FolderInitialize_t = HRESULT (*)(void*, PCWSTR, IPropertyBag*);
using FolderExecute_t = HRESULT (*)(void*);
using FolderShow_t = HRESULT (*)(void*, PCIDLIST_ABSOLUTE, bool);
static FolderInitialize_t FolderInitialize_Original;
static FolderExecute_t FolderExecute_Original;
static FolderShow_t FolderShow_Original;

static HRESULT FolderInitialize_Hook(void* self,
                                     PCWSTR name,
                                     IPropertyBag* bag) {
    HRESULT hr = FolderInitialize_Original(self, name, bag);
    VARIANT flags{};
    if (bag)
        bag->Read(L"LaunchExplorerFlags", &flags, nullptr);
    DWORD value = flags.vt == VT_UI4  ? flags.ulVal
                  : flags.vt == VT_I4 ? flags.lVal
                                      : 0;
    void* identity = CommandIdentity(self);
    VariantClear(&flags);
    auto command = est::ClassifyFolderCommand(name, value, SUCCEEDED(hr));
    if (command.intent == est::FolderIntent::NewTab)
        command.foreground = g_foregroundTabCommand;
    if (GetKeyState(VK_MBUTTON) & 0x8000)
        command.foreground = false;
    {
        std::lock_guard<std::mutex> lock(g_explicitMutex);
        g_folderVerbs.Set(identity, command, GetTickCount64());
    }
    return hr;
}

static HRESULT FolderShow_Hook(void* self, PCIDLIST_ABSOLUTE pidl, bool flag) {
    est::FolderCommand command;
    void* identity = CommandIdentity(self);
    {
        std::lock_guard<std::mutex> lock(g_explicitMutex);
        command = g_folderVerbs.Get(identity, GetTickCount64());
    }
    if (GetKeyState(VK_MBUTTON) & 0x8000)
        command.foreground = false;
    const bool separate = command.intent == est::FolderIntent::NewWindow;
    const bool foregroundTab =
        command.intent == est::FolderIntent::NewTab && command.foreground;
    ULONGLONG windowToken = 0, tabToken = 0;
    if (separate && !g_explicitWindowCall)
        windowToken = RegisterFolderIntent(est::IntentPropertyKind::Window,
                                           pidl, GetTickCount64());
    if (foregroundTab && !command.tabSelectionPrepared)
        tabToken = RegisterFolderIntent(est::IntentPropertyKind::Tab, pidl,
                                        GetTickCount64());
    bool previous = g_explicitWindowCall,
         previousCreated = g_explicitWindowCreated;
    g_explicitWindowCall = previous || separate;
    g_explicitWindowCreated = false;
    HRESULT hr = FolderShow_Original(self, pidl, flag);
    if (g_explicitWindowCreated || FAILED(hr))
        CancelFolderIntent(est::IntentPropertyKind::Window, windowToken);
    if (FAILED(hr))
        CancelFolderIntent(est::IntentPropertyKind::Tab, tabToken);
    const bool createdSynchronously = g_explicitWindowCreated;
    g_explicitWindowCall = previous;
    g_explicitWindowCreated =
        previousCreated || (previous && createdSynchronously);
    return hr;
}

static bool ReadFolderCommandSelection(
    void* self,
    std::vector<est::OwnedPidl>& destinations) {
    destinations.clear();
    ComPtr<IObjectWithSelection> object;
    ComPtr<IShellItemArray> selection;
    DWORD count = 0;
    if (!self ||
        FAILED(reinterpret_cast<IUnknown*>(self)->QueryInterface(
            IID_PPV_ARGS(&object))) ||
        !object || FAILED(object->GetSelection(IID_PPV_ARGS(&selection))) ||
        !selection || FAILED(selection->GetCount(&count)) || count == 0)
        return false;
    try {
        destinations.reserve(count);
        for (DWORD i = 0; i < count; ++i) {
            ComPtr<IShellItem> item;
            if (FAILED(selection->GetItemAt(i, &item)) || !item) {
                destinations.clear();
                return false;
            }
            PIDLIST_ABSOLUTE pidl = nullptr;
            const HRESULT hr = SHGetIDListFromObject(item.Get(), &pidl);
            est::OwnedPidl owned(pidl);
            if (FAILED(hr) || !owned) {
                destinations.clear();
                return false;
            }
            destinations.push_back(std::move(owned));
        }
    } catch (...) {
        destinations.clear();
        return false;
    }
    return true;
}

static HRESULT FolderExecute_Hook(void* self) {
    void* identity = CommandIdentity(self);
    est::FolderCommand command;
    {
        std::lock_guard<std::mutex> lock(g_explicitMutex);
        command = g_folderVerbs.Get(identity, GetTickCount64());
    }
    std::vector<ULONGLONG> tokens;
    bool prepared = false;
    auto rollback = [&] {
        for (ULONGLONG token : tokens)
            CancelFolderIntent(est::IntentPropertyKind::Tab, token);
        tokens.clear();
        if (prepared) {
            std::lock_guard<std::mutex> lock(g_explicitMutex);
            g_folderVerbs.ClearPrepared(identity, command.revision,
                                        GetTickCount64());
            prepared = false;
        }
    };
    if (command.intent == est::FolderIntent::NewTab && command.foreground &&
        CanPublishFolderIntent(est::IntentPropertyKind::Tab)) {
        std::vector<est::OwnedPidl> destinations;
        if (ReadFolderCommandSelection(self, destinations)) {
            try {
                tokens.reserve(destinations.size());
                {
                    std::lock_guard<std::mutex> lock(g_explicitMutex);
                    prepared = g_folderVerbs.MarkPrepared(
                        identity, command.revision, GetTickCount64());
                }
                if (prepared) {
                    for (const auto& pidl : destinations) {
                        const ULONGLONG token =
                            RegisterFolderIntent(est::IntentPropertyKind::Tab,
                                                 pidl.get(), GetTickCount64());
                        if (!token) {
                            rollback();
                            break;
                        }
                        tokens.push_back(token);
                    }
                }
            } catch (...) {
                rollback();
            }
        } else {
            std::lock_guard<std::mutex> lock(g_explicitMutex);
            g_folderVerbs.ClearPrepared(identity, command.revision,
                                        GetTickCount64());
        }
    }
    const HRESULT hr = FolderExecute_Original(self);
    if (FAILED(hr))
        rollback();
    return hr;
}

struct PendingTabPidlOverride {
    est::OwnedPidl pidl;
    ULONGLONG expiresAt = 0;
    UINT64 token = 0;
};

static std::mutex g_tabPidlOverrideMutex;
static std::unordered_map<DWORD, PendingTabPidlOverride> g_tabPidlOverrides;
static std::atomic<UINT64> g_nextTabPidlOverrideToken{1};

static UINT64 StageTabPidlOverride(HWND frame,
                                   PCIDLIST_ABSOLUTE pidl,
                                   ULONGLONG ttlMs) {
    if (!AddTabAtIndex_Original || !frame || !pidl)
        return 0;
    DWORD pid = 0;
    const DWORD tid = GetWindowThreadProcessId(frame, &pid);
    if (!tid || pid != GetCurrentProcessId())
        return 0;
    est::OwnedPidl copy(ILCloneFull(pidl));
    if (!copy)
        return 0;
    const UINT64 token =
        g_nextTabPidlOverrideToken.fetch_add(1, std::memory_order_relaxed);
    const ULONGLONG expiresAt = GetTickCount64() + ttlMs;
    std::lock_guard<std::mutex> lock(g_tabPidlOverrideMutex);
    g_tabPidlOverrides[tid] =
        PendingTabPidlOverride{std::move(copy), expiresAt, token};
    return token;
}

static bool CancelOrCheckTabPidlOverrideConsumed(DWORD tid, UINT64 token) {
    if (!tid || !token)
        return false;
    std::lock_guard<std::mutex> lock(g_tabPidlOverrideMutex);
    auto it = g_tabPidlOverrides.find(tid);
    if (it != g_tabPidlOverrides.end() && it->second.token == token) {
        g_tabPidlOverrides.erase(it);
        return false;
    }
    return true;
}

static est::OwnedPidl TakeTabPidlOverrideForCurrentThread() {
    const DWORD tid = GetCurrentThreadId();
    const ULONGLONG now = GetTickCount64();
    std::lock_guard<std::mutex> lock(g_tabPidlOverrideMutex);
    auto it = g_tabPidlOverrides.find(tid);
    if (it == g_tabPidlOverrides.end())
        return {};
    if (now > it->second.expiresAt) {
        g_tabPidlOverrides.erase(it);
        return {};
    }
    est::OwnedPidl pidl = std::move(it->second.pidl);
    g_tabPidlOverrides.erase(it);
    return pidl;
}

static HRESULT AddTabAtIndex_Hook(void* self,
                                  PCIDLIST_ABSOLUTE pidl,
                                  int entryPoint,
                                  int index,
                                  GUID* id) {
    est::OwnedPidl overridePidl = TakeTabPidlOverrideForCurrentThread();
    const PCIDLIST_ABSOLUTE effectivePidl =
        overridePidl ? overridePidl.get() : pidl;
    const bool foreground = ConsumeFolderIntent(est::IntentPropertyKind::Tab,
                                                effectivePidl, GetTickCount64());
    est::ScopedValue creating(g_foregroundNewTabCall, foreground);
    return AddTabAtIndex_Original(self, effectivePidl, entryPoint, index, id);
}

static constexpr UINT kNewTabCommand = 0xA21B;

namespace est {

struct DeferredForeground {
    HWND previousWindow;
    DWORD inputTime;
    bool inputKnown;

    static DeferredForeground Capture() noexcept {
        LASTINPUTINFO input{sizeof(input), 0};
        const bool known = GetLastInputInfo(&input);
        return {GetForegroundWindow(), input.dwTime, known};
    }

    void Replay(HWND window) const noexcept {
        if (!g_focusWindow.load(std::memory_order_relaxed))
            return;
        LASTINPUTINFO input{sizeof(input), 0};
        if (inputKnown && GetLastInputInfo(&input) && input.dwTime == inputTime &&
            GetForegroundWindow() == previousWindow && IsWindowVisible(window) &&
            !IsIconic(window))
            (void)SetForegroundWindow(window);
    }
};

struct DeferredFrameActivation {
    HHOOK hook = nullptr;
    std::optional<DeferredForeground> foreground;
};

class WindowPresentationStore final {
   public:
    static constexpr const wchar_t* PropertyName = kRedirectingProperty;
    static constexpr const wchar_t* ConstructionPropertyName =
        kConstructionShowProperty;

    WindowPresentationStore() = default;
    WindowPresentationStore(const WindowPresentationStore&) = delete;
    WindowPresentationStore& operator=(const WindowPresentationStore&) = delete;
    ~WindowPresentationStore() = default;

    [[nodiscard]] std::optional<ULONG_PTR> Stage(
        HWND window,
        std::vector<int>* deferredShows = nullptr,
        HANDLE constructionToken = nullptr,
        DeferredFrameActivation* activation = nullptr) {
        if (!::IsWindow(window) ||
            ::GetPropW(window, PropertyName) != nullptr ||
            (constructionToken &&
             ::GetPropW(window, ConstructionPropertyName) != constructionToken)) {
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return std::nullopt;
        }
        const auto token = AllocateToken();
        if (!token) {
            ::SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return std::nullopt;
        }
        std::shared_ptr<Entry> entry;
        try {
            entry = std::make_shared<Entry>(window, *token);
        } catch (...) {
            ::SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return std::nullopt;
        }
        entry->threadId = ::GetWindowThreadProcessId(window, &entry->processId);
        if (!entry->threadId || !ReadExStyle(window, entry->exStyle)) {
            ::SetLastError(LastErrorOr(ERROR_INVALID_WINDOW_HANDLE));
            return std::nullopt;
        }
        if ((entry->exStyle & WS_EX_LAYERED) &&
            !::GetLayeredWindowAttributes(window, &entry->colorKey,
                                          &entry->alpha,
                                          &entry->layeredFlags)) {
            ::SetLastError(LastErrorOr(ERROR_NOT_SUPPORTED));
            return std::nullopt;
        }
        std::shared_ptr<Entry> previous;
        DWORD error = ERROR_SUCCESS;
        try {
            {
                std::lock_guard lock(mutex_);
                if (stopping_) {
                    error = ERROR_OPERATION_ABORTED;
                } else if (const auto old = entries_.find(window);
                           old != entries_.end()) {
                    if (old->second->state != State::Staged) {
                        error = ERROR_BUSY;
                    } else {
                        previous = old->second;
                        previous->state = State::Operating;
                    }
                } else {
                    entries_.emplace(window, entry);
                    if (deferredShows)
                        entry->deferredShows.swap(*deferredShows);
                }
            }
            if (error) {
                ::SetLastError(error);
                return std::nullopt;
            }
            if (previous) {
                if (HasToken(*previous)) {
                    SetState(previous, State::Staged);
                    ::SetLastError(ERROR_ALREADY_EXISTS);
                    return std::nullopt;
                }
                Finish(previous);
                {
                    std::lock_guard lock(mutex_);
                    if (stopping_)
                        error = ERROR_OPERATION_ABORTED;
                    else if (!entries_.emplace(window, entry).second)
                        error = ERROR_BUSY;
                    else if (deferredShows)
                        entry->deferredShows.swap(*deferredShows);
                }
                if (error) {
                    ::SetLastError(error);
                    return std::nullopt;
                }
            }
        } catch (...) {
            ::SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return std::nullopt;
        }

        bool installed = false, touched = false;
        const auto fail = [&](DWORD failure) -> std::optional<ULONG_PTR> {
            if (installed && touched)
                (void)Restore(entry, true);
            else {
                if (installed)
                    (void)RemoveOwnedProperty(*entry);
                if (deferredShows) {
                    std::lock_guard lock(mutex_);
                    deferredShows->swap(entry->deferredShows);
                }
                Finish(entry);
            }
            ::SetLastError(failure);
            return std::nullopt;
        };
        if (!SameWindow(*entry) ||
            ::GetPropW(window, PropertyName) != nullptr ||
            (constructionToken &&
             ::GetPropW(window, ConstructionPropertyName) != constructionToken))
            return fail(ERROR_INVALID_WINDOW_HANDLE);
        if (!::SetPropW(window, PropertyName, TokenHandle(entry->token)))
            return fail(LastErrorOr(ERROR_ACCESS_DENIED));
        installed = true;
        if (!HasToken(*entry))
            return fail(ERROR_INVALID_WINDOW_HANDLE);
        touched = true;
        if (!WriteExStyle(window, entry->exStyle | WS_EX_LAYERED))
            return fail(LastErrorOr(ERROR_ACCESS_DENIED));
        if (!HasToken(*entry) ||
            !::SetLayeredWindowAttributes(window, 0, 0, LWA_ALPHA))
            return fail(LastErrorOr(ERROR_INVALID_WINDOW_HANDLE));
        if (!HasToken(*entry))
            return fail(ERROR_INVALID_WINDOW_HANDLE);
        if (activation) {
            entry->activation = *activation;
            *activation = {};
        }
        SetState(entry, State::Staged);
        return entry->token;
    }

    [[nodiscard]] bool Owns(HWND window, ULONG_PTR token) const {
        const auto entry = Find(window, token);
        if (!entry)
            return false;
        {
            std::lock_guard lock(mutex_);
            if (entry->state == State::Staging ||
                entry->state == State::Finished)
                return false;
        }
        return HasToken(*entry);
    }

    [[nodiscard]] bool RequestedDisplay(HWND window, ULONG_PTR token) const {
        const auto entry = Find(window, token);
        if (!entry)
            return false;
        std::lock_guard lock(mutex_);
        for (int command : entry->deferredShows) {
            if (command != SW_HIDE)
                return true;
        }
        return false;
    }

    [[nodiscard]] bool DeferShow(HWND window, int command) {
        const auto entry = Find(window);
        if (!entry || !SameWindow(*entry))
            return false;
        const HANDLE property = ::GetPropW(window, PropertyName);
        std::lock_guard lock(mutex_);
        if (entry->state == State::Presenting ||
            entry->state == State::Finished ||
            (property != TokenHandle(entry->token) &&
             !(entry->state == State::Staging && property == nullptr)))
            return false;
        try {
            entry->deferredShows.push_back(command);
            return true;
        } catch (...) {
            return false;
        }
    }

    [[nodiscard]] bool DeferForeground(HWND window) {
        const auto entry = Find(window);
        if (!entry || !HasToken(*entry))
            return false;
        const auto request = DeferredForeground::Capture();
        std::lock_guard lock(mutex_);
        if (entry->state != State::Staged && entry->state != State::Operating)
            return false;
        if (!entry->activation.foreground)
            entry->activation.foreground = request;
        return true;
    }

    [[nodiscard]] bool Reveal(HWND window, ULONG_PTR token) {
        const auto entry = Find(window, token);
        return entry && Begin(entry) && Restore(entry, true);
    }

    [[nodiscard]] bool Retire(HWND window, ULONG_PTR token) {
        const auto entry = Find(window, token);
        if (!entry || !Begin(entry))
            return false;
        if (!HasToken(*entry)) {
            Finish(entry);
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return false;
        }
        if (!::PostMessageW(window, WM_CLOSE, 0, 0)) {
            const DWORD error = LastErrorOr(ERROR_ACCESS_DENIED);
            (void)Restore(entry, true);
            ::SetLastError(error);
            return false;
        }
        (void)RemoveOwnedProperty(*entry);
        Finish(entry);
        return true;
    }

    void RestoreAll() {
        {
            std::lock_guard lock(mutex_);
            if (restoreSweepActive_)
                return;
            restoreSweepActive_ = true;
            stopping_ = true;
        }
        struct EndSweep final {
            WindowPresentationStore& store;
            ~EndSweep() {
                std::lock_guard lock(store.mutex_);
                store.restoreSweepActive_ = false;
            }
        } endSweep{*this};
        ULONG_PTR lastVisited = 0;
        for (;;) {
            std::shared_ptr<Entry> entry;
            {
                std::unique_lock lock(mutex_);
                for (const auto& item : entries_) {
                    if (item.second->token > lastVisited &&
                        (!entry || item.second->token < entry->token))
                        entry = item.second;
                }
                if (!entry)
                    return;
                lastVisited = entry->token;
                changed_.wait(lock, [&] {
                    return entry->state == State::Staged ||
                           entry->state == State::Finished;
                });
                if (entry->state == State::Finished)
                    continue;
                entry->state = State::Operating;
            }
            ReleaseActivationHook(*entry);
            (void)Restore(entry, true);
        }
    }

    [[nodiscard]] static bool IsExplorerFrame(HWND window) noexcept {
        return HasWindowClass(window, L"CabinetWClass");
    }

   private:
    enum class State { Staging, Staged, Operating, Presenting, Finished };
    struct Entry final {
        Entry(HWND value, ULONG_PTR identity)
            : window(value), token(identity) {}
        const HWND window;
        const ULONG_PTR token;
        DWORD threadId{}, processId{};
        LONG_PTR exStyle{};
        COLORREF colorKey{};
        BYTE alpha{255};
        DWORD layeredFlags{};
        DeferredFrameActivation activation;
        State state{State::Staging};
        std::vector<int> deferredShows;
    };
    [[nodiscard]] static HANDLE TokenHandle(ULONG_PTR token) noexcept {
        return reinterpret_cast<HANDLE>(token);
    }
    [[nodiscard]] static std::optional<ULONG_PTR> AllocateToken() noexcept {
        static std::atomic<ULONG_PTR> next{1};
        ULONG_PTR value = next.load(std::memory_order_relaxed);
        while (value != (std::numeric_limits<ULONG_PTR>::max)()) {
            if (next.compare_exchange_weak(value, value + 1,
                                           std::memory_order_relaxed))
                return value;
        }
        return std::nullopt;
    }
    [[nodiscard]] static DWORD LastErrorOr(DWORD fallback) noexcept {
        const DWORD error = ::GetLastError();
        return error == ERROR_SUCCESS ? fallback : error;
    }
    [[nodiscard]] static bool ReadExStyle(HWND window,
                                          LONG_PTR& value) noexcept {
        const DWORD savedError = ::GetLastError();
        ::SetLastError(ERROR_SUCCESS);
        value = ::GetWindowLongPtrW(window, GWL_EXSTYLE);
        const DWORD error = ::GetLastError();
        if (value == 0 && error != ERROR_SUCCESS) {
            ::SetLastError(error);
            return false;
        }
        ::SetLastError(savedError);
        return true;
    }
    [[nodiscard]] static bool WriteExStyle(HWND window,
                                           LONG_PTR value) noexcept {
        const DWORD savedError = ::GetLastError();
        ::SetLastError(ERROR_SUCCESS);
        const LONG_PTR previous =
            ::SetWindowLongPtrW(window, GWL_EXSTYLE, value);
        const DWORD error = ::GetLastError();
        if (previous == 0 && error != ERROR_SUCCESS) {
            ::SetLastError(error);
            return false;
        }
        ::SetLastError(savedError);
        return true;
    }
    [[nodiscard]] static bool SameWindow(const Entry& entry) noexcept {
        DWORD process{};
        const DWORD thread = ::GetWindowThreadProcessId(entry.window, &process);
        return thread != 0 && thread == entry.threadId &&
               process == entry.processId;
    }
    [[nodiscard]] static bool HasToken(const Entry& entry) noexcept {
        return SameWindow(entry) &&
               ::GetPropW(entry.window, PropertyName) == TokenHandle(entry.token);
    }
    [[nodiscard]] static bool RemoveOwnedProperty(const Entry& entry) noexcept {
        return HasToken(entry) &&
               ::RemovePropW(entry.window, PropertyName) == TokenHandle(entry.token);
    }
    [[nodiscard]] std::shared_ptr<Entry> Find(HWND window) const {
        std::lock_guard lock(mutex_);
        const auto found = entries_.find(window);
        return found == entries_.end() ? std::shared_ptr<Entry>{}
                                       : found->second;
    }
    [[nodiscard]] std::shared_ptr<Entry> Find(HWND window,
                                              ULONG_PTR token) const {
        const auto entry = Find(window);
        return entry && entry->token == token ? entry
                                              : std::shared_ptr<Entry>{};
    }
    [[nodiscard]] bool Begin(const std::shared_ptr<Entry>& entry) {
        bool reserved = false;
        {
            std::lock_guard lock(mutex_);
            if (entry->state == State::Staged) {
                entry->state = State::Operating;
                reserved = true;
            }
        }
        if (!reserved)
            ::SetLastError(ERROR_BUSY);
        return reserved;
    }
    void SetState(const std::shared_ptr<Entry>& entry, State state) {
        {
            std::lock_guard lock(mutex_);
            entry->state = state;
        }
        changed_.notify_all();
    }
    static void ReleaseActivationHook(Entry& entry) noexcept {
        const HHOOK hook = entry.activation.hook;
        entry.activation.hook = nullptr;
        if (hook)
            UnhookWindowsHookEx(hook);
    }
    void Finish(const std::shared_ptr<Entry>& entry) {
        {
            std::lock_guard lock(mutex_);
            entry->state = State::Finished;
            const auto found = entries_.find(entry->window);
            if (found != entries_.end() && found->second == entry)
                entries_.erase(found);
        }
        ReleaseActivationHook(*entry);
        changed_.notify_all();
    }
    [[nodiscard]] bool Restore(const std::shared_ptr<Entry>& entry, bool show) {
        if (!HasToken(*entry)) {
            Finish(entry);
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return false;
        }
        if (!WriteExStyle(entry->window, entry->exStyle)) {
            SetState(entry, State::Staged);
            return false;
        }
        if (!HasToken(*entry)) {
            Finish(entry);
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return false;
        }
        if ((entry->exStyle & WS_EX_LAYERED) &&
            !::SetLayeredWindowAttributes(entry->window, entry->colorKey,
                                          entry->alpha, entry->layeredFlags)) {
            SetState(entry, State::Staged);
            return false;
        }
        if (!HasToken(*entry)) {
            Finish(entry);
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return false;
        }
        if (!::SetWindowPos(entry->window, nullptr, 0, 0, 0, 0,
                            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                                SWP_NOACTIVATE | SWP_FRAMECHANGED)) {
            SetState(entry, State::Staged);
            return false;
        }
        std::vector<int> deferredShows;
        std::optional<DeferredForeground> foreground;
        {
            std::lock_guard lock(mutex_);
            entry->state = State::Presenting;
            deferredShows.swap(entry->deferredShows);
            foreground = entry->activation.foreground;
        }
        if (HasToken(*entry)) {
            (void)::RedrawWindow(entry->window, nullptr, nullptr,
                                 RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN);
            if (show) {
                if (!deferredShows.empty()) {
                    for (int command : deferredShows) {
                        if (!HasToken(*entry))
                            break;
                        (void)::ShowWindow(entry->window, command);
                    }
                    if (foreground && HasToken(*entry))
                        foreground->Replay(entry->window);
                }
            }
            (void)RemoveOwnedProperty(*entry);
        }
        Finish(entry);
        return true;
    }

    mutable std::mutex mutex_;
    std::condition_variable changed_;
    std::unordered_map<HWND, std::shared_ptr<Entry>> entries_;
    bool stopping_{};
    bool restoreSweepActive_{};
};

}  // namespace est

static est::WindowPresentationStore g_presentations;

struct MergeRequest {
    HWND stagingFrame;
    HWND destinationHint;
    HMONITOR preferredMonitor;
    bool ctrlHeld;
    ULONGLONG deadline = 0;
    ULONG_PTR lease = 0;
};

static std::atomic<bool> g_stop{false};
static HANDLE g_stopEvent = nullptr, g_wakeEvent = nullptr,
              g_readyEvent = nullptr, g_worker = nullptr;
static std::atomic<bool> g_workerReady{false};
static DWORD g_workerId = 0;
static std::mutex g_queueMutex;
static std::deque<MergeRequest*> g_redirectQueue;

struct FocusTask {
    HWND tab;
    ULONGLONG due;
    HWND foreground;
    HWND activeBefore;
    DWORD inputTime;
    bool guardInput;
};
static std::unordered_map<HWND, FocusTask> g_focusQueue;

static void ExecuteMergeRequest(MergeRequest*);

static void PumpFocus() {
    std::vector<FocusTask> ready;
    ULONGLONG now = GetTickCount64();
    {
        std::lock_guard<std::mutex> lock(g_queueMutex);
        for (auto i = g_focusQueue.begin(); i != g_focusQueue.end();) {
            if (!IsWindow(i->first) || !IsWindow(i->second.tab)) {
                i = g_focusQueue.erase(i);
                continue;
            }
            if (i->second.due <= now) {
                ready.push_back(i->second);
                i = g_focusQueue.erase(i);
            } else
                ++i;
        }
    }
    const bool focusWin = g_focusWindow.load(std::memory_order_relaxed);
    for (auto f : ready) {
        if (g_stop)
            break;
        if ((f.guardInput && !g_activateShellLookups.load(std::memory_order_relaxed)) ||
            (!f.guardInput && !g_activateNewTabs.load(std::memory_order_relaxed)))
            continue;
        const HWND current = GetForegroundWindow();
        const HWND frame = GetAncestor(f.tab, GA_ROOT);
        LASTINPUTINFO input{sizeof(input), 0};
        const bool inputChanged = f.guardInput && f.inputTime &&
                                  GetLastInputInfo(&input) &&
                                  input.dwTime != f.inputTime;
        const HWND active =
            FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr);
        const bool changedTab = inputChanged && current == frame &&
                                active != f.activeBefore && active != f.tab;
        if (!changedTab && (current == f.foreground || current == frame))
            ActivateShellTab(f.tab, focusWin);
    }
}

static bool CooperativeWait(DWORD ms) {
    ULONGLONG until = GetTickCount64() + ms;
    do {
        if (g_stop)
            return false;
        PumpFocus();
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        DWORD left = static_cast<DWORD>(std::min<ULONGLONG>(
            25, until > GetTickCount64() ? until - GetTickCount64() : 0));
        if (WaitForSingleObject(g_stopEvent, left) == WAIT_OBJECT_0)
            return false;
    } while (GetTickCount64() < until);
    return !g_stop;
}

static DWORD WINAPI RouterWorker(void*) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_workerReady = SUCCEEDED(hr);
    SetEvent(g_readyEvent);
    if (FAILED(hr))
        return 1;
    CoEnableCallCancellation(nullptr);
    while (!g_stop) {
        MergeRequest* next = nullptr;
        bool focusPending = false;
        {
            std::lock_guard<std::mutex> lock(g_queueMutex);
            if (!g_redirectQueue.empty()) {
                next = g_redirectQueue.front();
                g_redirectQueue.pop_front();
            }
            focusPending = !g_focusQueue.empty();
        }
        if (next) {
            if (!g_presentations.Owns(next->stagingFrame, next->lease)) {
                delete next;
                continue;
            }
            if (GetTickCount64() > next->deadline) {
                (void)g_presentations.Reveal(next->stagingFrame, next->lease);
                delete next;
            } else {
                ExecuteMergeRequest(next);
            }
            continue;
        }
        PumpFocus();
        HANDLE handles[] = {g_stopEvent, g_wakeEvent};
        if (MsgWaitForMultipleObjects(2, handles, FALSE,
                                      focusPending ? 25 : INFINITE,
                                      QS_ALLINPUT) == WAIT_OBJECT_0)
            break;
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    std::deque<MergeRequest*> pending;
    {
        std::lock_guard<std::mutex> lock(g_queueMutex);
        pending.swap(g_redirectQueue);
        g_focusQueue.clear();
    }
    for (auto* p : pending) {
        if (g_presentations.Owns(p->stagingFrame, p->lease))
            (void)g_presentations.Reveal(p->stagingFrame, p->lease);
        delete p;
    }
    CoDisableCallCancellation(nullptr);
    CoUninitialize();
    return 0;
}

static bool StartRouter() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_stopEvent && g_wakeEvent && g_readyEvent)
        g_worker =
            CreateThread(nullptr, 0, RouterWorker, nullptr, 0, &g_workerId);
    if (!g_worker)
        return false;
    WaitForSingleObject(g_readyEvent, INFINITE);
    return g_workerReady;
}

static void StopRouter() {
    {
        std::lock_guard<std::mutex> lock(g_queueMutex);
        g_stop = true;
    }
    if (g_stopEvent)
        SetEvent(g_stopEvent);
    if (g_worker) {
        CoCancelCall(g_workerId, 0);
        WaitForSingleObject(g_worker, INFINITE);
    }
    g_presentations.RestoreAll();
}

static void CloseRouter() {
    if (g_worker)
        CloseHandle(g_worker);
    if (g_stopEvent)
        CloseHandle(g_stopEvent);
    if (g_wakeEvent)
        CloseHandle(g_wakeEvent);
    if (g_readyEvent)
        CloseHandle(g_readyEvent);
}

static void QueueRedirect(MergeRequest* info) {
    bool queued = false;
    {
        std::lock_guard<std::mutex> lock(g_queueMutex);
        if (!g_stop && g_redirectQueue.size() < 16) {
            info->deadline = GetTickCount64() + 8000;
            g_redirectQueue.push_back(info);
            queued = true;
            SetEvent(g_wakeEvent);
        }
    }
    if (!queued) {
        (void)g_presentations.Reveal(info->stagingFrame, info->lease);
        delete info;
    }
}

static HWND FastPrimary(HWND exclude) {
    const HWND preferred = GetAncestor(GetForegroundWindow(), GA_ROOT);
    if (est::CanHostFrame(preferred, exclude))
        return preferred;
    struct Search {
        HWND exclude, result;
    } search{exclude, nullptr};
    EnumWindows(
        [](HWND window, LPARAM parameter) -> BOOL {
            auto* state = reinterpret_cast<Search*>(parameter);
            if (est::CanHostFrame(window, state->exclude)) {
                state->result = window;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&search));
    return search.result;
}

static void QueueFocus(HWND tab, bool guardInput) {
    if (g_stop)
        return;
    HWND frame = GetAncestor(tab, GA_ROOT);
    LASTINPUTINFO input{sizeof(input), 0};
    const DWORD inputTime = GetLastInputInfo(&input) ? input.dwTime : 0;
    const HWND foreground = GetForegroundWindow();
    const HWND activeBefore =
        FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr);
    std::lock_guard<std::mutex> lock(g_queueMutex);
    if (!g_stop) {
        g_focusQueue[frame] = {tab,        GetTickCount64() + 120,
                               foreground, activeBefore,
                               inputTime,  guardInput};
        SetEvent(g_wakeEvent);
    }
}

namespace est {
struct NavigationState {
    HANDLE event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    std::atomic<bool> live{true}, dirty{false}, quit{false};
    ~NavigationState() {
        if (event)
            CloseHandle(event);
    }
};

class BrowserEventSink final : public IDispatch {
    std::atomic<ULONG> references_{1};
    std::shared_ptr<NavigationState> state_;

   public:
    explicit BrowserEventSink(std::shared_ptr<NavigationState> state)
        : state_(std::move(state)) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out)
            return E_POINTER;
        *out = nullptr;
        if (iid != IID_IUnknown && iid != IID_IDispatch &&
            iid != DIID_DWebBrowserEvents2)
            return E_NOINTERFACE;
        *out = static_cast<IDispatch*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++references_; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG left = --references_;
        if (!left)
            delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* count) override {
        if (!count)
            return E_POINTER;
        *count = 0;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) override {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE
    GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID id,
                                     REFIID,
                                     LCID,
                                     WORD,
                                     DISPPARAMS*,
                                     VARIANT*,
                                     EXCEPINFO*,
                                     UINT*) override {
        if (!state_->live.load())
            return S_OK;
        if (id == DISPID_NAVIGATECOMPLETE2 || id == DISPID_DOCUMENTCOMPLETE ||
            id == DISPID_NAVIGATEERROR || id == DISPID_ONQUIT) {
            if (id == DISPID_ONQUIT)
                state_->quit = true;
            state_->dirty = true;
            if (state_->event)
                SetEvent(state_->event);
        }
        return S_OK;
    }
};

class NavigationSubscription {
    ComPtr<IConnectionPoint> point_;
    ComPtr<BrowserEventSink> sink_;
    std::shared_ptr<NavigationState> state_;
    DWORD cookie_ = 0;

   public:
    NavigationSubscription() = default;
    NavigationSubscription(const NavigationSubscription&) = delete;
    NavigationSubscription& operator=(const NavigationSubscription&) = delete;
    ~NavigationSubscription() { Close(); }
    const std::shared_ptr<NavigationState>& State() const { return state_; }
    HRESULT Attach(IConnectionPoint* point) {
        Close();
        if (!point)
            return E_POINTER;
        state_ = std::make_shared<NavigationState>();
        if (!state_->event)
            return HRESULT_FROM_WIN32(GetLastError());
        sink_.Attach(new (std::nothrow) BrowserEventSink(state_));
        if (!sink_)
            return E_OUTOFMEMORY;
        point_ = point;
        const HRESULT hr = point_->Advise(sink_.Get(), &cookie_);
        if (FAILED(hr))
            Close();
        return hr;
    }
    HRESULT Open(IWebBrowser2* browser) {
        ComPtr<IConnectionPointContainer> container;
        ComPtr<IConnectionPoint> point;
        if (!browser)
            return E_POINTER;
        HRESULT hr = browser->QueryInterface(IID_PPV_ARGS(&container));
        if (SUCCEEDED(hr))
            hr = container->FindConnectionPoint(DIID_DWebBrowserEvents2, &point);
        return SUCCEEDED(hr) ? Attach(point.Get()) : hr;
    }
    void Close() {
        if (state_) {
            state_->live = false;
            state_->dirty = false;
        }
        if (point_ && cookie_) {
            const HRESULT hr = point_->Unadvise(cookie_);
            cookie_ = 0;
            if (FAILED(hr) && hr != CONNECT_E_NOCONNECTION) {
                Wh_Log(L"Navigation Unadvise failed hr=%08lx", hr);
                CoDisconnectObject(sink_.Get(), 0);
            }
        }
        point_.Reset();
        sink_.Reset();
        state_.reset();
    }
};

class NavigationCheckSchedule {
    ULONGLONG start_, deadline_;
    size_t next_ = 0;
    static constexpr ULONGLONG offsets_[] = {0, 100, 250, 500, 1000, 2000, 3500};

   public:
    NavigationCheckSchedule(ULONGLONG start, ULONGLONG deadline)
        : start_(start), deadline_(deadline) {}
    bool ShouldInspect(ULONGLONG now, bool notice) {
        bool due = false;
        while (next_ < std::size(offsets_) && now >= start_ + offsets_[next_]) {
            ++next_;
            due = true;
        }
        return now < deadline_ && (notice || due);
    }
    DWORD NextWait(ULONGLONG now) const {
        ULONGLONG wake = deadline_;
        if (next_ < std::size(offsets_))
            wake = std::min(wake, start_ + offsets_[next_]);
        return static_cast<DWORD>(
            wake > now ? std::min<ULONGLONG>(25, wake - now) : 0);
    }
};

class OwnedVariant {
   public:
    VARIANT value{};
    ~OwnedVariant() { VariantClear(&value); }
    OwnedVariant() = default;
    OwnedVariant(const OwnedVariant&) = delete;
    OwnedVariant& operator=(const OwnedVariant&) = delete;
};
}  // namespace est

static ComPtr<IWebBrowser2> BrowserForTab(
    est::ShellTabCatalog& catalog,
    HWND wanted,
    ComPtr<IShellBrowser>* shell = nullptr) {
    auto access = catalog.FindTab(wanted);
    ComPtr<IWebBrowser2> browser;
    if (access) {
        access->dispatch.As(&browser);
        if (shell)
            *shell = access->browser;
    }
    return browser;
}

template <class Catalog>
static std::optional<est::SelectionSnapshot>
CaptureSelection(Catalog& catalog, HWND frame, PCIDLIST_ABSOLUTE expected) {
    auto location = catalog.ReadFrameDestination(frame);
    if (!location || !expected ||
        !ILIsEqual(location->identity.get(), expected))
        return std::nullopt;
    ComPtr<IFolderView> folderView;
    ComPtr<IEnumIDList> items;
    if (FAILED(location->view.As(&folderView)))
        return std::nullopt;
    est::SelectionSnapshot result;
    result.parent = std::move(location->identity);
    int selected = -1;
    if (folderView->ItemCount(SVGIO_SELECTION, &selected) == S_OK &&
        selected == 0) {
        return SameFolder(location->view.Get(), expected)
                   ? std::optional<est::SelectionSnapshot>(std::move(result))
                   : std::nullopt;
    }
    if (FAILED(folderView->Items(SVGIO_SELECTION, IID_PPV_ARGS(&items))) ||
        !items)
        return std::nullopt;
    for (;;) {
        PITEMID_CHILD raw = nullptr;
        ULONG fetched = 0;
        const HRESULT hr = items->Next(1, &raw, &fetched);
        est::OwnedPidl child(raw);
        if (hr == S_FALSE && !fetched)
            break;
        if (FAILED(hr) || fetched != 1 || !child)
            return std::nullopt;
        result.children.push_back(std::move(child));
    }
    if (!SameFolder(location->view.Get(), expected))
        return std::nullopt;
    return result;
}

static HRESULT NavigateToPidl(IShellBrowser* shell,
                                IWebBrowser2* browser,
                                PCIDLIST_ABSOLUTE folder) {
    if (!folder)
        return E_POINTER;
    // Prefer IShellBrowser::BrowseObject with SBSP_SAMEBROWSER so holding Ctrl
    // during a merge cannot be interpreted by Explorer as "open in new window".
    if (shell) {
        const HRESULT browseHr =
            shell->BrowseObject(folder, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
        if (SUCCEEDED(browseHr))
            return browseHr;
        Wh_Log(L"NavigateToPidl: BrowseObject failed hr=%08lx, falling back to Navigate2",
               browseHr);
    }
    if (!browser)
        return E_POINTER;
    est::OwnedVariant target;
    target.value.vt = VT_ARRAY | VT_UI1;
    target.value.parray = SafeArrayCreateVector(VT_UI1, 0, ILGetSize(folder));
    if (!target.value.parray)
        return E_OUTOFMEMORY;
    void* data = nullptr;
    HRESULT hr = SafeArrayAccessData(target.value.parray, &data);
    if (FAILED(hr))
        return hr;
    memcpy(data, folder, ILGetSize(folder));
    hr = SafeArrayUnaccessData(target.value.parray);
    if (FAILED(hr))
        return hr;
    VARIANT empty{};
    return browser->Navigate2(&target.value, &empty, &empty, &empty, &empty);
}

static ComPtr<IShellView> WaitForNavigation(IShellBrowser* browser,
                                            PCIDLIST_ABSOLUTE expected,
                                            est::NavigationSubscription& events,
                                            ULONGLONG deadline) {
    est::NavigationCheckSchedule schedule(GetTickCount64(), deadline);
    const auto state = events.State();
    while (!g_stop && GetTickCount64() < deadline) {
        const bool notice = state && state->dirty.exchange(false);
        if (schedule.ShouldInspect(GetTickCount64(), notice)) {
            ComPtr<IShellView> view;
            if (browser && SUCCEEDED(browser->QueryActiveShellView(&view)) &&
                view && SameFolder(view.Get(), expected))
                return view;
        }
        if (state && state->quit)
            break;
        PumpFocus();
        HANDLE handles[3] = {g_stopEvent, g_wakeEvent,
                             state ? state->event : nullptr};
        const DWORD count = handles[2] ? 3 : 2;
        if (MsgWaitForMultipleObjectsEx(
                count, handles, schedule.NextWait(GetTickCount64()),
                QS_ALLINPUT, MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0)
            break;
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    if (!g_stop && browser) {
        ComPtr<IShellView> view;
        HRESULT qhr = browser->QueryActiveShellView(&view);
        if (SUCCEEDED(qhr) && view) {
            if (SameFolder(view.Get(), expected))
                return view;
            ComPtr<IFolderView> fv;
            ComPtr<IPersistFolder2> pf;
            PIDLIST_ABSOLUTE rawActual = nullptr;
            if (SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&fv))) &&
                SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(&pf))) &&
                SUCCEEDED(pf->GetCurFolder(&rawActual)) && rawActual) {
                est::OwnedPidl actual(rawActual);
                PWSTR actualText = nullptr, expectedText = nullptr;
                SHGetNameFromIDList(actual.get(), SIGDN_DESKTOPABSOLUTEPARSING, &actualText);
                SHGetNameFromIDList(expected, SIGDN_DESKTOPABSOLUTEPARSING, &expectedText);
                est::OwnedShellText ownedActual(actualText), ownedExpected(expectedText);
                Wh_Log(L"WaitForNavigation mismatch: actual='%s' expected='%s'",
                       ownedActual ? ownedActual.get() : L"<null>",
                       ownedExpected ? ownedExpected.get() : L"<null>");
            } else {
                Wh_Log(L"WaitForNavigation timeout: got view=%p but GetCurFolder failed", view.Get());
            }
        } else {
            Wh_Log(L"WaitForNavigation timeout: QueryActiveShellView failed hr=%08lx", qhr);
        }
    }
    return nullptr;
}

static ComPtr<IShellView> ActiveFolderView(IShellBrowser* browser,
                                           HWND frame,
                                           HWND tab,
                                           PCIDLIST_ABSOLUTE folder) {
    ComPtr<IShellView> view;
    if (!frame || !browser || FAILED(browser->QueryActiveShellView(&view)) ||
        !SameFolder(view.Get(), folder) ||
        !est::CanHostFrame(frame) ||
        FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) != tab)
        return nullptr;
    return view;
}

static void CompleteMerge(HWND source,
                          ULONG_PTR token,
                          HWND tab,
                          IShellBrowser* browser,
                          PCIDLIST_ABSOLUTE folder,
                          const est::SelectionSnapshot& selection,
                          bool focusWindow,
                          ULONGLONG deadline) {
    if (g_stop || !g_presentations.Owns(source, token) || !browser ||
        !ActivateShellTab(tab, focusWindow))
        return;
    const HWND frame = GetAncestor(tab, GA_ROOT);
    auto view = ActiveFolderView(browser, frame, tab, folder);
    if (!view || g_stop || !g_presentations.Retire(source, token))
        return;

    LASTINPUTINFO initialInput{sizeof(initialInput), 0};
    const bool canRetry = GetLastInputInfo(&initialInput);
    const HWND initialForeground = GetForegroundWindow();
    const ULONGLONG retryUntil = std::min(deadline, GetTickCount64() + 400);
    bool focused = false;
    bool restored = selection.children.empty();
    for (;;) {
        if (g_stop)
            return;
        const bool foreground = GetForegroundWindow() == frame;
        if (focusWindow && foreground && !focused)
            focused = SUCCEEDED(view->UIActivate(SVUIA_ACTIVATE_FOCUS));
        if (!restored)
            restored = ApplySelection(view.Get(), folder, selection);
        if (restored && (focused || !foreground || !focusWindow))
            return;

        const ULONGLONG now = GetTickCount64();
        if (!canRetry || now >= retryUntil ||
            !CooperativeWait(static_cast<DWORD>(
                std::min<ULONGLONG>(50, retryUntil - now))))
            break;
        LASTINPUTINFO input{sizeof(input), 0};
        const HWND currentForeground = GetForegroundWindow();
        if (!GetLastInputInfo(&input) || input.dwTime != initialInput.dwTime ||
            (currentForeground != frame &&
             currentForeground != initialForeground))
            return;
        auto current = ActiveFolderView(browser, frame, tab, folder);
        if (!current)
            return;
        if (current.Get() != view.Get()) {
            focused = false;
            restored = selection.children.empty();
        }
        view = std::move(current);
    }
    Wh_Log(L"Merged Explorer tab presentation incomplete: focus=%d selection=%d",
           focused, restored);
}

static void ExecuteMergeRequest(MergeRequest* parameter) {
    std::unique_ptr<MergeRequest> info(parameter);
    const HWND source = info->stagingFrame;
    const ULONG_PTR token = info->lease;
    if (!g_presentations.Owns(source, token))
        return;
    const wchar_t* abortReason = L"unspecified";
    struct RecoverPresentation {
        HWND source;
        ULONG_PTR token;
        const wchar_t** reason;
        ~RecoverPresentation() {
            if (g_presentations.Owns(source, token)) {
                Wh_Log(L"ExecuteMergeRequest: revealed unmerged source=%p reason=%s",
                       source, *reason ? *reason : L"unknown");
                (void)g_presentations.Reveal(source, token);
            }
        }
    } recovery{source, token, &abortReason};

    const SmartTabsSettings settings = GetSettings();
    if (g_stop || !settings.mergeWindows) {
        abortReason = L"stopping_or_disabled";
        return;
    }

    const ULONGLONG deadline =
        info->deadline ? info->deadline : GetTickCount64() + 8000;
    auto waitWithinDeadline = [&](DWORD delay) {
        const ULONGLONG now = GetTickCount64();
        return now < deadline && g_presentations.Owns(source, token) &&
               CooperativeWait(static_cast<DWORD>(
                   std::min<ULONGLONG>(delay, deadline - now)));
    };

    est::ShellTabCatalog catalog;
    std::optional<est::FolderLocation> destination;
    const ULONGLONG sourceDeadline =
        std::min(deadline, GetTickCount64() + 5000);
    const ULONGLONG spareDeadline =
        std::min(sourceDeadline, GetTickCount64() + 600);
    DWORD sourceDelay = 50;
    while (!g_stop && GetTickCount64() < sourceDeadline &&
           g_presentations.Owns(source, token)) {
        if (!g_presentations.RequestedDisplay(source, token)) {
            const ULONGLONG now = GetTickCount64();
            if (now >= spareDeadline) {
                // Unstage a hidden pre-warmed spare frame promptly, but stamp
                // it with kAwaitShowProperty so ResumeFirstShow catches its
                // first real ShowWindow when Windows later reuses it.
                if (!IsWindowVisible(source) && g_presentations.Owns(source, token) &&
                    SetPropW(source, est::kAwaitShowProperty,
                             reinterpret_cast<HANDLE>(token))) {
                    if (!g_presentations.Owns(source, token) ||
                        g_presentations.RequestedDisplay(source, token)) {
                        if (GetPropW(source, est::kAwaitShowProperty) ==
                            reinterpret_cast<HANDLE>(token))
                            RemovePropW(source, est::kAwaitShowProperty);
                        continue;
                    }
                }
                abortReason = L"prewarmed_spare_deferred";
                return;
            }
            if (!waitWithinDeadline(static_cast<DWORD>(
                    std::min<ULONGLONG>(spareDeadline - now, 100)))) {
                abortReason = L"wait_source_cancelled";
                return;
            }
            continue;
        }
        destination = catalog.ReadFrameDestination(source);
        if (destination)
            break;
        if (!waitWithinDeadline(sourceDelay)) {
            abortReason = L"wait_source_cancelled";
            return;
        }
        sourceDelay = std::min<DWORD>(500, sourceDelay * 2);
    }
    if (!destination) {
        abortReason = L"source_destination_timeout";
        return;
    }
    if (est::ClassifyShellDestination(destination->address) !=
        est::DestinationKind::Folder) {
        abortReason = L"not_a_folder";
        return;
    }
    if (est::IsVirtualShellAddress(destination->address) &&
        !settings.includeVirtualFolders) {
        abortReason = L"virtual_folder_disabled";
        return;
    }
    if (IsPathBlockedByFilter(destination->address, settings)) {
        abortReason = L"path_filtered";
        return;
    }
    if (ConsumeExplicitWindow(destination->identity.get())) {
        abortReason = L"explicit_new_window";
        return;
    }

    est::OwnedPidl folder = std::move(destination->identity);
    if (!waitWithinDeadline(10)) {
        abortReason = L"wait_before_selection_cancelled";
        return;
    }
    auto selection = CaptureSelection(catalog, source, folder.get());
    if (!selection) {
        // The source window may have navigated (e.g., Home -> Quick Access)
        // while we read it. Re-read once before giving up and revealing it.
        auto refreshed = catalog.ReadFrameDestination(source);
        if (!refreshed ||
            est::ClassifyShellDestination(refreshed->address) !=
                est::DestinationKind::Folder ||
            (est::IsVirtualShellAddress(refreshed->address) &&
             !settings.includeVirtualFolders) ||
            IsPathBlockedByFilter(refreshed->address, settings) ||
            ConsumeExplicitWindow(refreshed->identity.get())) {
            abortReason = L"selection_refresh_rejected";
            return;
        }
        folder = std::move(refreshed->identity);
        selection = CaptureSelection(catalog, source, folder.get());
        if (!selection) {
            abortReason = L"selection_capture_failed";
            return;
        }
    }

    HWND primary = catalog.ChooseRoutingHost(source, settings,
                                             info->destinationHint,
                                             info->preferredMonitor,
                                             /*ignoreTabLimit=*/false);

    const bool bypassDedup = info->ctrlHeld && settings.ctrlBypassDeduplicate;
    const bool doDedup = settings.deduplicateTabs && !bypassDedup;
    HWND dedupScope = nullptr;
    if (!settings.deduplicateAcrossWindows) {
        dedupScope = primary ? primary
                             : catalog.ChooseRoutingHost(
                                   source, settings, info->destinationHint,
                                   info->preferredMonitor,
                                   /*ignoreTabLimit=*/true);
    }

    if (doDedup && (settings.deduplicateAcrossWindows ||
                    (dedupScope && dedupScope != source))) {
        const auto match = catalog.FindFolder(folder.get(), source, dedupScope);
        if (match) {
            CompleteMerge(source, token, match->tab, match->browser.Get(),
                          folder.get(), *selection, settings.focusWindow, deadline);
            return;
        }
    }

    if (!primary || primary == source) {
        abortReason = L"no_routing_host";
        return;
    }

    if (!est::CanHostFrame(primary, source))
        primary = catalog.ChooseRoutingHost(source, settings, nullptr,
                                            info->preferredMonitor);
    if (!primary) {
        abortReason = L"host_became_invalid";
        return;
    }

    // Optional Home tab reuse: navigate a single empty Home tab in-place.
    if (settings.reuseHomeTab && est::CountTabsInFrame(primary) == 1) {
        auto homeLoc = catalog.ReadFrameDestination(primary);
        if (homeLoc && est::IsHomeAddress(homeLoc->address)) {
            ComPtr<IWebBrowser2> homeBrowser;
            if (homeLoc->dispatch &&
                SUCCEEDED(homeLoc->dispatch.As(&homeBrowser)) && homeBrowser) {
                est::NavigationSubscription events;
                (void)events.Open(homeBrowser.Get());
                if (SUCCEEDED(NavigateToPidl(homeLoc->browser.Get(),
                                             homeBrowser.Get(), folder.get()))) {
                    auto view = WaitForNavigation(
                        homeLoc->browser.Get(), folder.get(), events,
                        std::min(deadline, GetTickCount64() + 4000));
                    events.Close();
                    if (view && g_presentations.Owns(source, token)) {
                        CompleteMerge(source, token, homeLoc->tab,
                                      homeLoc->browser.Get(), folder.get(),
                                      *selection, settings.focusWindow, deadline);
                    } else {
                        abortReason = L"reuse_home_timeout";
                    }
                    // Do not fall through and create a duplicate tab if the
                    // Home tab navigation is already in flight on a slow path.
                    return;
                }
            }
        }
    }

    std::vector<HWND> before;
    for (HWND tab = nullptr;
         (tab = FindWindowExW(primary, tab, L"ShellTabWindowClass", nullptr));)
        before.push_back(tab);
    HWND active =
        FindWindowExW(primary, nullptr, L"ShellTabWindowClass", nullptr);

    const DWORD primaryTid = GetWindowThreadProcessId(primary, nullptr);
    UINT64 overrideToken = 0;
    if (!active || !est::CanHostFrame(primary, source))
        return;
    overrideToken = StageTabPidlOverride(primary, folder.get(), 2500);
    if (!PostMessageW(active, WM_COMMAND, kNewTabCommand, 0)) {
        (void)CancelOrCheckTabPidlOverrideConsumed(primaryTid, overrideToken);
        return;
    }

    HWND created = nullptr;
    ComPtr<IWebBrowser2> browser;
    ComPtr<IShellBrowser> shell;
    const ULONGLONG creationDeadline =
        std::min(deadline, GetTickCount64() + 3000);
    ULONGLONG nextBrowserProbe = 0;
    DWORD browserProbeDelay = 100;
    while (!g_stop && GetTickCount64() < creationDeadline &&
           est::CanHostFrame(primary, source)) {
        for (HWND tab = nullptr;
             !created &&
             (tab = FindWindowExW(primary, tab, L"ShellTabWindowClass", nullptr));)
            if (std::find(before.begin(), before.end(), tab) == before.end())
                created = tab;
        if (created && GetTickCount64() >= nextBrowserProbe) {
            browser = BrowserForTab(catalog, created, &shell);
            if (browser && shell)
                break;
            nextBrowserProbe = GetTickCount64() + browserProbeDelay;
            browserProbeDelay = std::min<DWORD>(500, browserProbeDelay * 2);
        }
        if (!waitWithinDeadline(25)) {
            (void)CancelOrCheckTabPidlOverrideConsumed(primaryTid, overrideToken);
            return;
        }
    }
    const bool overrideConsumed =
        overrideToken && CancelOrCheckTabPidlOverrideConsumed(primaryTid, overrideToken);
    if (!browser || !shell || GetAncestor(created, GA_ROOT) != primary ||
        !est::CanHostFrame(primary, source))
        return;

    est::NavigationSubscription events;
    (void)events.Open(browser.Get());
    ComPtr<IShellView> view;
    if (overrideConsumed) {
        // Tab was created directly with target PIDL inside AddTabAtIndex_Hook — no Home flash!
        view = WaitForNavigation(shell.Get(), folder.get(), events,
                                 std::min(deadline, GetTickCount64() + 1500));
        if (!view && !g_stop && g_presentations.Owns(source, token) &&
            GetTickCount64() < deadline) {
            Wh_Log(L"Merge: override tab did not reach target, falling back to BrowseObject");
            if (SUCCEEDED(NavigateToPidl(shell.Get(), browser.Get(), folder.get()))) {
                view = WaitForNavigation(shell.Get(), folder.get(), events,
                                         std::min(deadline, GetTickCount64() + 2500));
            }
        }
    } else {
        const ULONGLONG readyDeadline = std::min(deadline, GetTickCount64() + 500);
        while (!g_stop && GetTickCount64() < readyDeadline &&
               g_presentations.Owns(source, token)) {
            ComPtr<IShellView> initView;
            if (SUCCEEDED(shell->QueryActiveShellView(&initView)) && initView) {
                break;
            }
            if (!waitWithinDeadline(15))
                return;
        }
        HRESULT navHr = NavigateToPidl(shell.Get(), browser.Get(), folder.get());
        if (FAILED(navHr))
            return;
        view = WaitForNavigation(
            shell.Get(), folder.get(), events,
            std::min(deadline, GetTickCount64() + 600));
        if (!view && !g_stop && g_presentations.Owns(source, token) &&
            GetTickCount64() < deadline) {
            navHr = NavigateToPidl(shell.Get(), browser.Get(), folder.get());
            if (SUCCEEDED(navHr)) {
                view = WaitForNavigation(shell.Get(), folder.get(), events,
                                         std::min(deadline, GetTickCount64() + 3400));
            }
        }
    }
    events.Close();
    if (!view || !g_presentations.Owns(source, token))
        return;

    auto late = CaptureSelection(catalog, source, folder.get());
    if (!late) {
        const auto current = catalog.ReadFrameDestination(source);
        if (!current || !ILIsEqual(current->identity.get(), folder.get()))
            return;
    } else if (!late->children.empty()) {
        selection = std::move(late);
    }
    CompleteMerge(source, token, created, shell.Get(), folder.get(),
                  *selection, settings.focusWindow, deadline);
}

namespace est {
enum class CreatedWindowRole { Other, ExplorerFrame, ExplorerTab };

inline CreatedWindowRole DescribeWindowClass(LPCWSTR name) noexcept {
    if (!name || IS_INTRESOURCE(name))
        return CreatedWindowRole::Other;
    const std::wstring_view value{name};
    if (value == L"CabinetWClass")
        return CreatedWindowRole::ExplorerFrame;
    if (value == L"ShellTabWindowClass")
        return CreatedWindowRole::ExplorerTab;
    return CreatedWindowRole::Other;
}

class ConstructionVisibilityScope {
   public:
    struct DeferredShows final {
        HWND window{};
        DWORD threadId{}, processId{};
        ULONG_PTR token{};
        std::vector<int> commands;

        [[nodiscard]] HANDLE Token() const noexcept {
            return reinterpret_cast<HANDLE>(token);
        }
        [[nodiscard]] bool Owns() const noexcept {
            DWORD process{};
            const DWORD thread = ::GetWindowThreadProcessId(window, &process);
            return thread != 0 && thread == threadId && process == processId &&
                   ::GetPropW(
                       window,
                       WindowPresentationStore::ConstructionPropertyName) ==
                       Token();
        }
        void Release() const noexcept {
            if (Owns())
                (void)::RemovePropW(
                    window, WindowPresentationStore::ConstructionPropertyName);
        }
        void Replay(decltype(&ShowWindow) show) {
            for (int command : commands) {
                if (!Owns())
                    break;
                (void)show(window, command);
            }
            commands.clear();
            Release();
        }
    };

   private:
    inline static thread_local ConstructionVisibilityScope* current_ = nullptr;
    inline static thread_local unsigned pending_ = 0;
    inline static std::atomic<ULONG_PTR> nextToken_{1};
    ConstructionVisibilityScope* previous_;
    bool active_;
    HWND frame_ = nullptr;
    DeferredFrameActivation activation_;
    std::unordered_map<HWND, DeferredShows> deferred_;

    static LRESULT CALLBACK GuardFrameActivation(int code,
                                                 WPARAM wParam,
                                                 LPARAM lParam) {
        const HWND window = reinterpret_cast<HWND>(wParam);
        if (!window)
            return CallNextHookEx(nullptr, code, wParam, lParam);
        if (code == HCBT_ACTIVATE && !g_stop.load() &&
            g_presentations.DeferForeground(window))
            return 1;
        if (code == HCBT_CREATEWND && current_ && current_->active_ &&
            !current_->frame_) {
            const auto* creation = reinterpret_cast<const CBT_CREATEWNDW*>(lParam);
            if (creation && creation->lpcs &&
                (DescribeWindowClass(creation->lpcs->lpszClass) ==
                     CreatedWindowRole::ExplorerFrame ||
                 WindowPresentationStore::IsExplorerFrame(window)))
                current_->frame_ = window;
        } else if (code == HCBT_ACTIVATE || code == HCBT_DESTROYWND) {
            for (auto* scope = current_; scope; scope = scope->previous_) {
                if (scope->frame_ != window)
                    continue;
                if (code == HCBT_DESTROYWND) {
                    scope->frame_ = nullptr;
                    scope->activation_.foreground.reset();
                } else if (scope->active_) {
                    if (!scope->activation_.foreground)
                        scope->activation_.foreground =
                            DeferredForeground::Capture();
                    return 1;
                }
                break;
            }
        }
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }

   public:
    explicit ConstructionVisibilityScope(bool active) noexcept
        : previous_(current_), active_(active) {
        current_ = this;
        if (active_) {
            ++pending_;
            activation_.hook = SetWindowsHookExW(
                WH_CBT, GuardFrameActivation, nullptr, GetCurrentThreadId());
        }
    }
    ~ConstructionVisibilityScope() {
        if (active_)
            --pending_;
        if (activation_.hook)
            UnhookWindowsHookEx(activation_.hook);
        current_ = previous_;
    }
    [[nodiscard]] DeferredFrameActivation* ActivationFor(HWND window) noexcept {
        return frame_ == window ? &activation_ : nullptr;
    }
    static bool DeferShow(HWND window, int command) {
        auto* scope = current_;
        if (!scope || !scope->active_)
            return false;
        auto existing = scope->deferred_.find(window);
        if (existing != scope->deferred_.end()) {
            if (existing->second.Owns()) {
                try {
                    existing->second.commands.push_back(command);
                    return true;
                } catch (...) {
                    return false;
                }
            }
            scope->deferred_.erase(existing);
        }
        if (::GetPropW(window,
                       WindowPresentationStore::ConstructionPropertyName))
            return false;
        DeferredShows record;
        record.window = window;
        record.threadId = ::GetWindowThreadProcessId(window, &record.processId);
        if (!record.threadId)
            return false;
        ULONG_PTR value = nextToken_.load(std::memory_order_relaxed);
        while (value != (std::numeric_limits<ULONG_PTR>::max)()) {
            if (nextToken_.compare_exchange_weak(value, value + 1,
                                                 std::memory_order_relaxed))
                break;
        }
        if (value == (std::numeric_limits<ULONG_PTR>::max)())
            return false;
        record.token = value;
        try {
            record.commands.push_back(command);
            auto [found, inserted] =
                scope->deferred_.emplace(window, std::move(record));
            if (!inserted)
                return false;
            if (!::SetPropW(window,
                            WindowPresentationStore::ConstructionPropertyName,
                            found->second.Token()) ||
                !found->second.Owns()) {
                found->second.Release();
                scope->deferred_.erase(found);
                return false;
            }
            return true;
        } catch (...) {
            return false;
        }
    }
    [[nodiscard]] DeferredShows* PendingFor(HWND window) {
        const auto found = deferred_.find(window);
        return found == deferred_.end() ? nullptr : &found->second;
    }
    void ReplayRemaining(decltype(&ShowWindow) show, HWND result) {
        if (active_) {
            active_ = false;
            --pending_;
        }
        for (auto& item : deferred_)
            item.second.Replay(show);
        deferred_.clear();
        if (result && frame_ == result && activation_.foreground) {
            activation_.foreground->Replay(result);
            activation_.foreground.reset();
        }
    }
    ConstructionVisibilityScope(const ConstructionVisibilityScope&) = delete;
    ConstructionVisibilityScope& operator=(const ConstructionVisibilityScope&) =
        delete;
};
}  // namespace est

static decltype(&CreateWindowExW) g_nextWindowBuild = nullptr;
static decltype(&ShowWindow) g_nextVisibilityChange = nullptr;

static HWND WINAPI RouteWindowCreation(DWORD extendedStyle,
                                       LPCWSTR classIdentifier,
                                       LPCWSTR caption,
                                       DWORD style,
                                       int left,
                                       int top,
                                       int width,
                                       int height,
                                       HWND owner,
                                       HMENU menu,
                                       HINSTANCE module,
                                       LPVOID context) {
    const auto role = est::DescribeWindowClass(classIdentifier);
    const bool explicitFrame =
        role == est::CreatedWindowRole::ExplorerFrame && g_explicitWindowCall;
    const bool shiftBypass =
        g_shiftOpensNewWindow.load(std::memory_order_relaxed) &&
        ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0);
    const bool ctrlHeld = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    const bool permitRouting = g_mergeWindows.load(std::memory_order_relaxed) &&
                               role == est::CreatedWindowRole::ExplorerFrame &&
                               !g_stop.load() && !explicitFrame && !shiftBypass;
    HWND destinationHint = permitRouting ? FastPrimary(nullptr) : nullptr;
    HMONITOR preferredMonitor = nullptr;
    if (destinationHint) {
        POINT pt{};
        if (GetCursorPos(&pt))
            preferredMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    }
    const bool strippedVisible =
        destinationHint != nullptr && (style & WS_VISIBLE) != 0;
    const DWORD buildStyle =
        strippedVisible ? (style & ~static_cast<DWORD>(WS_VISIBLE)) : style;
    est::ConstructionVisibilityScope constructing(destinationHint != nullptr);
    HWND result =
        g_nextWindowBuild(extendedStyle, classIdentifier, caption, buildStyle,
                          left, top, width, height, owner, menu, module,
                          context);
    const DWORD nativeError = GetLastError();
    if (result) {
        if (explicitFrame)
            g_explicitWindowCreated = true;
        if (role == est::CreatedWindowRole::ExplorerTab && !g_stop.load())
            ScheduleNewTab(result);
        if (destinationHint) {
            auto* deferred = constructing.PendingFor(result);
            std::vector<int> noShows;
            if (strippedVisible && !deferred)
                noShows.push_back(SW_SHOW);
            auto lease =
                !g_stop.load() && (!deferred || deferred->Owns())
                    ? g_presentations.Stage(
                          result, deferred ? &deferred->commands : &noShows,
                          deferred ? deferred->Token() : nullptr,
                          constructing.ActivationFor(result))
                    : std::nullopt;
            if (lease) {
                if (deferred)
                    deferred->Release();
                constructing.ReplayRemaining(g_nextVisibilityChange, result);
                auto* request = new (std::nothrow)
                    MergeRequest{result, destinationHint, preferredMonitor, ctrlHeld, 0, *lease};
                if (request)
                    QueueRedirect(request);
                else
                    (void)g_presentations.Reveal(result, *lease);
            } else if (strippedVisible && !deferred) {
                g_nextVisibilityChange(result, SW_SHOW);
            }
        }
    }
    constructing.ReplayRemaining(g_nextVisibilityChange, result);
    SetLastError(nativeError);
    return result;
}

static bool ResumeFirstShow(HWND window, int command) {
    if (command == SW_HIDE || !GetPropW(window, est::kAwaitShowProperty))
        return false;
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(window, &pid) || pid != GetCurrentProcessId() ||
        !RemovePropW(window, est::kAwaitShowProperty))
        return false;
    const bool shiftBypass =
        g_shiftOpensNewWindow.load(std::memory_order_relaxed) &&
        ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0);
    if (GetPropW(window, est::kRedirectingProperty) ||
        !g_mergeWindows.load(std::memory_order_relaxed) ||
        g_explicitWindowCall || shiftBypass) {
        if (g_explicitWindowCall)
            g_explicitWindowCreated = true;
        return false;
    }
    HWND destinationHint = FastPrimary(window);
    if (!destinationHint)
        return false;
    HMONITOR preferredMonitor = nullptr;
    POINT pt{};
    if (GetCursorPos(&pt))
        preferredMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    const bool ctrlHeld = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    std::vector<int> commands;
    try {
        commands.push_back(command);
    } catch (...) {
        return false;
    }
    auto lease = g_presentations.Stage(window, &commands);
    if (!lease)
        return commands.empty();
    if (IsWindowVisible(window)) {
        SetWindowPos(window, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                         SWP_NOACTIVATE | SWP_HIDEWINDOW);
    }
    auto* request = new (std::nothrow) MergeRequest{
        window, destinationHint, preferredMonitor, ctrlHeld, 0, *lease};
    if (request)
        QueueRedirect(request);
    else
        (void)g_presentations.Reveal(window, *lease);
    return true;
}

static BOOL WINAPI RouteWindowVisibility(HWND window, int request) {
    if (!g_stop.load() &&
        est::WindowPresentationStore::IsExplorerFrame(window) &&
        (g_presentations.DeferShow(window, request) ||
         est::ConstructionVisibilityScope::DeferShow(window, request) ||
         ResumeFirstShow(window, request)))
        return TRUE;
    return g_nextVisibilityChange(window, request);
}

using FindWindowSW_t = HRESULT(STDMETHODCALLTYPE*)(void*,
                                                   VARIANT*,
                                                   VARIANT*,
                                                   int,
                                                   LONG*,
                                                   int,
                                                   IDispatch**);
static FindWindowSW_t FindWindowSW_Original;
static HRESULT STDMETHODCALLTYPE FindWindowSW_Hook(void* self,
                                                   VARIANT* loc,
                                                   VARIANT* root,
                                                   int cls,
                                                   LONG* frame,
                                                   int options,
                                                   IDispatch** out) {
    HRESULT hr =
        FindWindowSW_Original(self, loc, root, cls, frame, options, out);
    const bool shiftBypass =
        g_shiftOpensNewWindow.load(std::memory_order_relaxed) &&
        ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0);
    if (g_activateShellLookups.load(std::memory_order_relaxed) &&
        SUCCEEDED(hr) && hr != S_FALSE && out && *out && cls != SWC_DESKTOP &&
        (options & SWFO_NEEDDISPATCH) && !shiftBypass) {
        auto browser = est::AcquireShellBrowser(*out);
        HWND tab = nullptr;
        if (browser && SUCCEEDED(browser->GetWindow(&tab)) && tab) {
            QueueFocus(tab);
        }
    }
    return hr;
}

static bool InstallExplorerFrameHooks(bool shellService) {
    if (!shellService) {
        HMODULE shell = LoadLibraryExW(L"shell32.dll", nullptr,
                                       LOAD_LIBRARY_SEARCH_SYSTEM32);
        WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
            {{L"private: long __cdecl CDefView::_InvokeContextMenu(struct "
              L"IContextMenu *,struct _CMINVOKECOMMANDINFOEX *)"},
             &InvokeFolderMenu_Original,
             InvokeFolderMenu_Hook,
             true},
        };
        if (!shell || !WindhawkUtils::HookSymbols(shell, shell32DllHooks,
                                                  std::size(shell32DllHooks)))
            return false;
        if (!InvokeFolderMenu_Original)
            Wh_Log(L"Folder-menu activation unavailable: exact menu symbol not found");
    }

    HMODULE module = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module)
        return false;

    WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[] = {
        {{L"public: virtual long __cdecl CSDWindows::FindWindowSW(struct "
          L"tagVARIANT *,struct tagVARIANT *,int,long *,int,struct IDispatch * "
          L"*)"},
         &FindWindowSW_Original,
         FindWindowSW_Hook},
        {{L"public: virtual long __cdecl CExecuteFolder::Initialize(unsigned "
          L"short const *,struct IPropertyBag *)"},
         &FolderInitialize_Original,
         FolderInitialize_Hook},
        {{L"protected: long __cdecl CExecuteFolder::ShowFolder(struct "
          L"_ITEMIDLIST_ABSOLUTE const *,bool)"},
         &FolderShow_Original,
         FolderShow_Hook},
        {{L"public: virtual long __cdecl CExecuteFolder::Execute(void)"},
         &FolderExecute_Original,
         FolderExecute_Hook,
         true},
        {{L"public: virtual long __cdecl CExplorerFrame::AddTabAtIndex(struct "
          L"_ITEMIDLIST_ABSOLUTE const *,enum NewTabEntryPoint,int,struct "
          L"_GUID *)"},
         &AddTabAtIndex_Original,
         AddTabAtIndex_Hook,
         true},
        {{L"private: void __cdecl CExplorerFrame::_OnCommand(unsigned "
          L"__int64,__int64)"},
         &FrameCommand_Original,
         FrameCommand_Hook,
         true},
        {{L"private: long __cdecl "
          L"CExplorerFrame::TryGetFileExplorerTabsExtensionHelpers("
          L"unsigned int,struct IFileExplorerTabsExtensionHelpers * *)"},
         &FrameTabOrder_Original,
         nullptr,
         true},
        {{L"private: long __cdecl "
          L"CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct "
          L"FEBrowserTab &)const ",
          L"private: long __cdecl "
          L"CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct "
          L"FEBrowserTab &)const",
          L"private: long __cdecl "
          L"CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct "
          L"FEBrowserTab &) const"},
         &FrameBrowserTab_Original,
         nullptr,
         true},
    };
    const size_t count = shellService ? 1 : std::size(explorerFrameDllHooks);
    if (!WindhawkUtils::HookSymbols(module, explorerFrameDllHooks, count))
        return false;
    if (!shellService && (!FrameCommand_Original || !FrameTabOrder_Original ||
                          !FrameBrowserTab_Original))
        Wh_Log(L"Direct tab activation unavailable: exact frame symbols not found");
    if (!shellService && !AddTabAtIndex_Original)
        Wh_Log(L"Explicit new-tab activation unavailable: exact AddTabAtIndex symbol not found");
    return true;
}

static LRESULT(WINAPI* g_nextDispatchMessage)(const MSG*) = nullptr;

static bool IsEmptySpaceDoubleClickTarget(HWND hwnd) noexcept {
    if (!hwnd || !IsWindow(hwnd))
        return false;
    wchar_t cls[64]{};
    if (!GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls))) ||
        (wcscmp(cls, L"DirectUIHWND") != 0 &&
         wcscmp(cls, L"SysListView32") != 0))
        return false;
    const HWND parent = GetParent(hwnd);
    if (!parent ||
        !GetClassNameW(parent, cls, static_cast<int>(std::size(cls))) ||
        wcscmp(cls, L"SHELLDLL_DefView") != 0)
        return false;
    const HWND root = GetAncestor(hwnd, GA_ROOT);
    if (!root ||
        !GetClassNameW(root, cls, static_cast<int>(std::size(cls))) ||
        wcscmp(cls, L"CabinetWClass") != 0)
        return false;
    return true;
}

static LRESULT WINAPI RouteDispatchMessage(const MSG* msg) {
    struct LastClickState {
        HWND hwnd = nullptr;
        DWORD time = 0;
        POINT pt{};
    };
    thread_local LastClickState lastClick{};

    bool checkEmptyDblClick = false;
    if (msg &&
        (msg->message == WM_LBUTTONDOWN || msg->message == WM_LBUTTONDBLCLK) &&
        g_doubleClickEmptyToGoUp.load(std::memory_order_relaxed) &&
        !(GetKeyState(VK_CONTROL) & 0x8000) &&
        !(GetKeyState(VK_SHIFT) & 0x8000) &&
        !(GetKeyState(VK_MENU) & 0x8000) &&
        IsEmptySpaceDoubleClickTarget(msg->hwnd)) {
        if (msg->message == WM_LBUTTONDBLCLK) {
            lastClick = {};
            checkEmptyDblClick = true;
        } else {
            const DWORD now = msg->time ? msg->time : GetTickCount();
            const DWORD elapsed = now - lastClick.time;
            const int maxDx = std::max(1, GetSystemMetrics(SM_CXDOUBLECLK) / 2);
            const int maxDy = std::max(1, GetSystemMetrics(SM_CYDOUBLECLK) / 2);
            if (lastClick.hwnd == msg->hwnd && elapsed > 0 &&
                elapsed <= GetDoubleClickTime() &&
                std::abs(msg->pt.x - lastClick.pt.x) <= maxDx &&
                std::abs(msg->pt.y - lastClick.pt.y) <= maxDy) {
                lastClick = {};
                checkEmptyDblClick = true;
            } else {
                lastClick = {msg->hwnd, now, msg->pt};
            }
        }
    }

    const HWND targetHwnd = checkEmptyDblClick ? msg->hwnd : nullptr;
    const HWND preFrame =
        (targetHwnd && IsWindow(targetHwnd)) ? GetAncestor(targetHwnd, GA_ROOT) : nullptr;
    est::OwnedPidl preFolder;
    if (preFrame && IsWindow(preFrame)) {
        est::ShellTabCatalog catalog;
        if (auto preLoc = catalog.ReadFrameDestination(preFrame);
            preLoc && preLoc->identity && !est::IsHomeAddress(preLoc->address)) {
            preFolder = std::move(preLoc->identity);
        }
    }

    const LRESULT result = g_nextDispatchMessage(msg);

    if (checkEmptyDblClick && preFolder && IsWindow(targetHwnd) &&
        IsWindow(preFrame)) {
        est::ShellTabCatalog catalog;
        auto loc = catalog.ReadFrameDestination(preFrame);
        if (loc && loc->view && loc->browser && loc->identity &&
            !est::IsHomeAddress(loc->address) &&
            ILIsEqual(loc->identity.get(), preFolder.get())) {
            ComPtr<IFolderView> folderView;
            int selected = -1;
            if (SUCCEEDED(loc->view.As(&folderView)) &&
                folderView->ItemCount(SVGIO_SELECTION, &selected) == S_OK &&
                selected == 0) {
                (void)loc->browser->BrowseObject(
                    nullptr, SBSP_PARENT | SBSP_SAMEBROWSER);
            }
        }
    }
    return result;
}

BOOL Wh_ModInit() {
    g_activateTabCommand =
        RegisterWindowMessageW(L"ExplorerSmartTabs.ActivateTab.v2");
    if (!g_activateTabCommand)
        return FALSE;
    LoadSettings();
    wchar_t image[MAX_PATH]{};
    GetModuleFileNameW(nullptr, image, static_cast<DWORD>(std::size(image)));
    const bool shellService =
        _wcsicmp(PathFindFileNameW(image), L"rundll32.exe") == 0;
    if (shellService) {
        if (!est::IsShellWindowsServiceCommand(GetCommandLineW()))
            return FALSE;
        if (!InstallExplorerFrameHooks(true))
            return FALSE;
        if (!StartRouter()) {
            StopRouter();
            CloseRouter();
            return FALSE;
        }
        return TRUE;
    }
    if (!g_intentProperties.Initialize())
        Wh_Log(L"Cross-process intent channel initialization failed; local fallback only");
    if (!InstallExplorerFrameHooks(false))
        return FALSE;
    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, RouteWindowCreation,
                                        &g_nextWindowBuild))
        return FALSE;
    if (!WindhawkUtils::SetFunctionHook(ShowWindow, RouteWindowVisibility,
                                        &g_nextVisibilityChange))
        return FALSE;
    if (!WindhawkUtils::SetFunctionHook(DispatchMessageW, RouteDispatchMessage,
                                        &g_nextDispatchMessage))
        return FALSE;
    if (!StartRouter()) {
        StopRouter();
        CloseRouter();
        return FALSE;
    }
    return TRUE;
}

void Wh_ModBeforeUninit() {
    StopRouter();
    EnumWindows(
        [](HWND window, LPARAM) -> BOOL {
            DWORD pid = 0;
            if (GetWindowThreadProcessId(window, &pid) &&
                pid == GetCurrentProcessId() &&
                GetPropW(window, est::kAwaitShowProperty)) {
                RemovePropW(window, est::kAwaitShowProperty);
            }
            return TRUE;
        },
        0);
    {
        std::lock_guard<std::mutex> lock(g_tabPidlOverrideMutex);
        g_tabPidlOverrides.clear();
    }
    g_intentProperties.Close();
}

void Wh_ModUninit() {
    CloseRouter();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
