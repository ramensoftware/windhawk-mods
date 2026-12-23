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
// @version         1.7.1
// @author          AFuatK
// @github          https://github.com/AFuatK
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshell32 -luuid -lshlwapi -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Smart Tabs

Forces Windows 11 File Explorer to open folders as tabs inside an existing Explorer window rather than spawning new windows.

## Key Features
* **Smart tab deduplication:** Switches to an already-open tab instead of creating a duplicate (including virtual shell folders like **This PC**). Optionally search across **all** open Explorer windows (`deduplicateAcrossWindows`).
* **Reuse open Home tab:** Directly navigates an empty **Home** (`Giriş`) tab instead of creating another tab (skipped for background middle-clicks).
* **Middle-click tabs:** Open folders in background or foreground tabs via middle-click, with independent desktop and deduplication options. Also offers a **native Windows middle-click** toggle inside Explorer for a smoother transition with no Home tab flash.
* **Shortcuts & `.zip` archives:** Resolves `.lnk` folder shortcuts (including network drives) and optionally opens `.zip` archives inside tabs.
* **External window capture (beta):** Optional setting (`captureExternalWindows`) redirects newly opened Explorer windows from third-party docks or launchers into tabs while automatically ignoring torn-off dragged tabs.
* **Multi-monitor & targeting:** Choose the first or last-active Explorer window, with an optional **same monitor** preference (`preferSameMonitor`).
* **Path filtering, modifiers & limits:** Hold `Shift` to force a new window, hold `Ctrl` (optional) to bypass deduplication, filter paths in **blacklist** (`exclude`) or **whitelist** (`include`) mode with optional subfolder matching, and cap maximum tabs per window.
* **Double-click empty space to go up:** Optionally navigate to the parent folder when double-clicking empty space inside File Explorer.
* **Tuning for slower PCs:** Adjustable polling interval, timeout, and pre-navigation wait settings with built-in guidance for slower CPUs or older systems.
* **Safe dialog handling & native APIs:** Strictly ignores **Open / Save As** dialogs (`#32770`) and uses native COM (`IShellWindows`) and UI Automation (`IUIAutomation`) instead of sending `Ctrl+T`.
* **Full Windhawk localization:** Mod description and all 25 settings are localized across all 28 languages supported by Windhawk.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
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
- explorerDoubleClickMode: deduplicateOnly
  $name: Inside File Explorer double-click behavior
  $name:ar: "سلوك النقر المزدوج داخل مستكشف الملفات"
  $name:cs: "Chování dvojkliku uvnitř Průzkumníka souborů"
  $name:da: "Dobbeltklikadfærd inde i Stifinder"
  $name:de: "Doppelklick-Verhalten im Explorer"
  $name:el: "Συμπεριφορά διπλού κλικ μέσα στην Εξερεύνηση Αρχείων"
  $name:es: "Comportamiento del doble clic dentro del Explorador"
  $name:fr: "Comportement du double-clic dans l'Explorateur"
  $name:hi: "फ़ाइल एक्सप्लोरर के अंदर डबल-क्लिक व्यवहार"
  $name:hr: "Ponašanje dvoklika unutar Istraživača datoteka"
  $name:hu: "Dupla kattintás viselkedése a Fájlkezelőn belül"
  $name:id: "Perilaku klik ganda di dalam File Explorer"
  $name:it: "Comportamento doppio clic in Esplora file"
  $name:ja: "エクスプローラー内でのダブルクリック動作"
  $name:ko: "파일 탐색기 내 더블 클릭 동작"
  $name:nl: "Dubbelklikgedrag in Verkenner"
  $name:pl: "Zachowanie dwukliku wewnątrz Eksploratora"
  $name:pt-BR: "Comportamento do clique duplo no Explorador"
  $name:ro: "Comportamentul dublu-clic în Explorer"
  $name:ru: "Поведение двойного клика внутри Проводника"
  $name:sv: "Dubbelklickbeteende i Utforskaren"
  $name:ta: "கோப்பு உலாவிக்குள் இரட்டைக் கிளிக் நடத்தை"
  $name:th: "พฤติกรรมการดับเบิลคลิกภายใน File Explorer"
  $name:tr: "Dosya Gezgini içi çift tıklama davranışı"
  $name:uk: "Поведінка подвійного кліку всередині Провідника"
  $name:vi: "Hành vi nhấp đúp bên trong File Explorer"
  $name:zh-CN: "文件资源管理器内的双击行为"
  $name:zh-TW: "檔案總管內的雙擊行為"
  $description: Controls what happens when double-clicking folders inside an open File Explorer window.
  $description:ar: "يتحكم في ما يحدث عند النقر المزدوج على المجلدات داخل نافذة مستكشف الملفات المفتوحة."
  $description:cs: "Určuje, co se stane při dvojkliku na složky uvnitř otevřeného okna Průzkumníka."
  $description:da: "Styrer hvad der sker, når du dobbeltklikker på mapper i et åbent Stifinder-vindue."
  $description:de: "Legt fest, was beim Doppelklick auf Ordner in einem geöffneten Explorer-Fenster passiert."
  $description:el: "Ελέγχει τι συμβαίνει όταν κάνετε διπλό κλικ σε φακέλους μέσα σε ανοιχτό παράθυρο."
  $description:es: "Controla qué sucede al hacer doble clic en carpetas dentro de una ventana abierta del Explorador."
  $description:fr: "Contrôle ce qui se passe lors d'un double-clic sur un dossier dans une fenêtre ouverte."
  $description:hi: "खुली फ़ाइल एक्सप्लोरर विंडो के अंदर फ़ोल्डरों पर डबल-क्लिक करने पर क्या होता है, यह नियंत्रित करता है।"
  $description:hr: "Određuje što se događa pri dvokliku na mape unutar otvorenog prozora Istraživača."
  $description:hu: "Szabályozza, mi történjen mappára dupla kattintáskor egy nyitott Fájlkezelő ablakban."
  $description:id: "Mengatur apa yang terjadi saat mengklik ganda folder di dalam jendela File Explorer yang terbuka."
  $description:it: "Controlla cosa succede quando si fa doppio clic sulle cartelle in una finestra aperta."
  $description:ja: "開いているエクスプローラー ウィンドウ内でフォルダーをダブルクリックしたときの動作を制御します。"
  $description:ko: "열려 있는 파일 탐색기 창에서 폴더를 더블 클릭할 때의 동작을 제어합니다."
  $description:nl: "Bepaalt wat er gebeurt bij het dubbelklikken op mappen in een geopend Verkenner-venster."
  $description:pl: "Określa, co się dzieje po dwukrotnym kliknięciu folderu w otwartym oknie Eksploratora."
  $description:pt-BR: "Controla o que acontece ao clicar duas vezes em pastas dentro de uma janela aberta."
  $description:ro: "Controlează ce se întâmplă la dublu-clic pe foldere într-o fereastră Explorer deschisă."
  $description:ru: "Определяет действие при двойном клике по папкам внутри открытого окна Проводника."
  $description:sv: "Styr vad som händer vid dubbelklick på mappar i ett öppet Utforskaren-fönster."
  $description:ta: "திறந்திருக்கும் கோப்பு உலாவி சாளரத்திற்குள் கோப்புறைகளை இரட்டைக் கிளிக் செய்யும்போது என்ன நடக்கும் என்பதைக் கட்டுப்படுத்துகிறது."
  $description:th: "ควบคุมสิ่งที่จะเกิดขึ้นเมื่อดับเบิลคลิกโฟลเดอร์ภายในหน้าต่าง File Explorer ที่เปิดอยู่"
  $description:tr: "Açık bir Dosya Gezgini penceresi içinde klasörlere çift tıklandığında ne olacağını belirler."
  $description:uk: "Визначає дію під час подвійного кліку по теках усередині відкритого вікна Провідника."
  $description:vi: "Kiểm soát hành động khi nhấp đúp vào thư mục bên trong cửa sổ File Explorer đang mở."
  $description:zh-CN: "控制在已打开的文件资源管理器窗口内双击文件夹时的行为。"
  $description:zh-TW: "控制在已開啟的檔案總管視窗內雙擊資料夾時的行為。"
  $options:
  - deduplicateOnly: Switch if already open, otherwise stay in the same tab
  - newTab: Always open in a new tab
  $options:ar:
  - deduplicateOnly: "التبديل إذا كانت مفتوحة، وإلا البقاء في نفس علامة التبويب"
  - newTab: "الفتح دائماً في علامة تبويب جديدة"
  $options:cs:
  - deduplicateOnly: "Přepnout, pokud je již otevřená, jinak zůstat na stejné kartě"
  - newTab: "Vždy otevřít na nové kartě"
  $options:da:
  - deduplicateOnly: "Skift hvis den allerede er åben, ellers bliv i samme fane"
  - newTab: "Åbn altid i en ny fane"
  $options:de:
  - deduplicateOnly: "Wechseln, wenn bereits geöffnet, sonst im selben Tab bleiben"
  - newTab: "Immer in einem neuen Tab öffnen"
  $options:el:
  - deduplicateOnly: "Μετάβαση αν είναι ήδη ανοιχτός, αλλιώς παραμονή στην ίδια καρτέλα"
  - newTab: "Πάντα άνοιγμα σε νέα καρτέλα"
  $options:es:
  - deduplicateOnly: "Cambiar si ya está abierta; de lo contrario, permanecer en la misma pestaña"
  - newTab: "Abrir siempre en una nueva pestaña"
  $options:fr:
  - deduplicateOnly: "Basculer si déjà ouvert, sinon rester dans le même onglet"
  - newTab: "Toujours ouvrir dans un nouvel onglet"
  $options:hi:
  - deduplicateOnly: "पहले से खुला हो तो स्विच करें, नहीं तो उसी टैब में रहें"
  - newTab: "हमेशा नए टैब में खोलें"
  $options:hr:
  - deduplicateOnly: "Prebaci ako je već otvorena, inače ostani u istoj kartici"
  - newTab: "Uvijek otvori u novoj kartici"
  $options:hu:
  - deduplicateOnly: "Váltás, ha már nyitva van, egyébként maradás ugyanazon a lapon"
  - newTab: "Mindig új lapon nyíljon meg"
  $options:id:
  - deduplicateOnly: "Beralih jika sudah terbuka, selain itu tetap di tab yang sama"
  - newTab: "Selalu buka di tab baru"
  $options:it:
  - deduplicateOnly: "Passa alla scheda se già aperta, altrimenti resta nella stessa"
  - newTab: "Apri sempre in una nuova scheda"
  $options:ja:
  - deduplicateOnly: "既に開いている場合は切り替え、そうでなければ同じタブで開く"
  - newTab: "常に新しいタブで開く"
  $options:ko:
  - deduplicateOnly: "이미 열려 있으면 전환, 그렇지 않으면 현재 탭 유지"
  - newTab: "항상 새 탭에서 열기"
  $options:nl:
  - deduplicateOnly: "Schakelen als al geopend, anders in hetzelfde tabblad blijven"
  - newTab: "Altijd openen in een nieuw tabblad"
  $options:pl:
  - deduplicateOnly: "Przełącz, jeśli już otwarty, w przeciwnym razie pozostań na tej samej karcie"
  - newTab: "Zawsze otwieraj na nowej karcie"
  $options:pt-BR:
  - deduplicateOnly: "Alternar se já estiver aberta; caso contrário, permanecer na mesma aba"
  - newTab: "Sempre abrir em uma nova aba"
  $options:ro:
  - deduplicateOnly: "Comută dacă este deja deschis, altfel rămâi în aceeași filă"
  - newTab: "Deschide mereu într-o filă nouă"
  $options:ru:
  - deduplicateOnly: "Переключиться, если уже открыта, иначе остаться в той же вкладке"
  - newTab: "Всегда открывать в новой вкладке"
  $options:sv:
  - deduplicateOnly: "Växla om redan öppen, stanna annars i samma flik"
  - newTab: "Öppna alltid i en ny flik"
  $options:ta:
  - deduplicateOnly: "ஏற்கனவே திறந்திருந்தால் மாற்றவும், இல்லையெனில் அதே தாவலில் இருக்கவும்"
  - newTab: "எப்போதும் புதிய தாவலில் திறக்கவும்"
  $options:th:
  - deduplicateOnly: "สลับหากเปิดอยู่แล้ว มิฉะนั้นอยู่ในแท็บเดิม"
  - newTab: "เปิดในแท็บใหม่เสมอ"
  $options:tr:
  - deduplicateOnly: "Zaten açıksa o sekmeye geç, değilse aynı sekmede kal"
  - newTab: "Her zaman yeni sekmede aç"
  $options:uk:
  - deduplicateOnly: "Перемкнутися, якщо вже відкрита, інакше залишитися в тій самій вкладці"
  - newTab: "Завжди відкривати в новій вкладці"
  $options:vi:
  - deduplicateOnly: "Chuyển sang nếu đã mở, nếu không thì ở lại cùng tab"
  - newTab: "Luôn mở trong tab mới"
  $options:zh-CN:
  - deduplicateOnly: "如果已打开则切换，否则留在当前标签页"
  - newTab: "始终在新标签页中打开"
  $options:zh-TW:
  - deduplicateOnly: "如果已開啟則切換，否則留在目前分頁"
  - newTab: "始終在新分頁中開啟"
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
- captureDesktop: true
  $name: Capture desktop double-clicks
  $name:ar: "التقاط النقر المزدوج على سطح المكتب"
  $name:cs: "Zachytávat dvojkliky na ploše"
  $name:da: "Opfang dobbeltklik på skrivebordet"
  $name:de: "Doppelklicks auf dem Desktop abfangen"
  $name:el: "Καταγραφή διπλού κλικ στην επιφάνεια εργασίας"
  $name:es: "Capturar dobles clics en el escritorio"
  $name:fr: "Capturer les doubles-clics sur le bureau"
  $name:hi: "डेस्कटॉप डबल-क्लिक कैप्चर करें"
  $name:hr: "Hvataj dvoklike na radnoj površini"
  $name:hu: "Asztali dupla kattintások elfogása"
  $name:id: "Tangkap klik ganda di desktop"
  $name:it: "Cattura i doppi clic sul desktop"
  $name:ja: "デスクトップ上のダブルクリックを検出"
  $name:ko: "바탕 화면 더블 클릭 감지"
  $name:nl: "Dubbelklikken op bureaublad opvangen"
  $name:pl: "Przechwytuj dwukliki na pulpicie"
  $name:pt-BR: "Capturar cliques duplos na área de trabalho"
  $name:ro: "Capturează dublu-clicul pe desktop"
  $name:ru: "Перехватывать двойные клики на рабочем столе"
  $name:sv: "Fånga dubbelklick på skrivbordet"
  $name:ta: "டெஸ்க்டாப் இரட்டைக் கிளிக்குகளைக் கைப்பற்று"
  $name:th: "ดักจับการดับเบิลคลิกบนเดสก์ท็อป"
  $name:tr: "Masaüstü çift tıklamalarını yakala"
  $name:uk: "Перехоплювати подвійні кліки на робочому столі"
  $name:vi: "Bắt nhấp đúp trên màn hình nền"
  $name:zh-CN: "捕获桌面双击"
  $name:zh-TW: "擷取桌面雙擊"
  $description: Intercept double-clicks on folders on the desktop and open them as tabs.
  $description:ar: "اعتراض النقر المزدوج على المجلدات على سطح المكتب وفتحها كعلامات تبويب."
  $description:cs: "Zachytí dvojkliky na složky na ploše a otevře je jako karty."
  $description:da: "Opfang dobbeltklik på mapper på skrivebordet og åbn dem som faner."
  $description:de: "Fängt Doppelklicks auf Ordner auf dem Desktop ab und öffnet sie als Tabs."
  $description:el: "Παρακολουθεί τα διπλά κλικ σε φακέλους στην επιφάνεια εργασίας και τους ανοίγει ως καρτέλες."
  $description:es: "Intercepta los dobles clics en carpetas del escritorio y las abre como pestañas."
  $description:fr: "Intercepte les doubles-clics sur les dossiers du bureau et les ouvre en onglets."
  $description:hi: "डेस्कटॉप पर फ़ोल्डरों के डबल-क्लिक को रोककर उन्हें टैब में खोलता है।"
  $description:hr: "Presreće dvoklike na mape na radnoj površini i otvara ih kao kartice."
  $description:hu: "Elfogja az asztalon lévő mappákra történő dupla kattintást, és lapként nyitja meg őket."
  $description:id: "Cegat klik ganda pada folder di desktop dan buka sebagai tab."
  $description:it: "Intercetta i doppi clic sulle cartelle sul desktop e le apre come schede."
  $description:ja: "デスクトップ上のフォルダーへのダブルクリックを検出し、タブとして開きます。"
  $description:ko: "바탕 화면의 폴더 더블 클릭을 가로채 탭으로 엽니다."
  $description:nl: "Onderschept dubbelklikken op mappen op het bureaublad en opent ze als tabbladen."
  $description:pl: "Przechwytuje dwukliki na folderach na pulpicie i otwiera je jako karty."
  $description:pt-BR: "Intercepta cliques duplos em pastas na área de trabalho e as abre como abas."
  $description:ro: "Interceptează dublu-clicul pe folderele de pe desktop și le deschide ca file."
  $description:ru: "Перехватывает двойные клики по папкам на рабочем столе и открывает их во вкладках."
  $description:sv: "Fångar dubbelklick på mappar på skrivbordet och öppnar dem som flikar."
  $description:ta: "டெஸ்க்டாப்பில் உள்ள கோப்புறைகளின் இரட்டைக் கிளிக்குகளைத் தடுத்து தாவல்களாகத் திறக்கிறது."
  $description:th: "ดักจับการดับเบิลคลิกโฟลเดอร์บนเดสก์ท็อปและเปิดเป็นแท็บ"
  $description:tr: "Masaüstündeki klasörlere çift tıklamayı yakalar ve sekme olarak açar."
  $description:uk: "Перехоплює подвійні кліки по теках на робочому столі та відкриває їх у вкладках."
  $description:vi: "Bắt sự kiện nhấp đúp vào thư mục trên màn hình nền và mở chúng dưới dạng tab."
  $description:zh-CN: "拦截桌面上文件夹的双击并以标签页打开。"
  $description:zh-TW: "攔截桌面上資料夾的雙擊並以分頁開啟。"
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
  $description:zh-TW: "在檔案總管內雙擊空白處時返回上一層資料夾。"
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
- excludedPaths: [""]
  $name: Excluded folder paths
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
  $name:tr: "Hariç tutulan klasör yolları"
  $name:uk: "Виключені шляхи тек"
  $name:vi: "Đường dẫn thư mục bị loại trừ"
  $name:zh-CN: "排除的文件夹路径"
  $name:zh-TW: "排除的資料夾路徑"
  $description: Folder paths (one per entry) that should always open in a new window instead of a tab.
  $description:ar: "مسارات المجلدات (مسار واحد لكل إدخال) التي يجب فتحها دائماً في نافذة جديدة بدلاً من علامة تبويب."
  $description:cs: "Cesty složek (jedna na položku), které se mají vždy otevírat v novém okně místo na kartě."
  $description:da: "Mappestier (én pr. post), der altid skal åbnes i et nyt vindue i stedet for en fane."
  $description:de: "Ordnerpfade (einer pro Eintrag), die immer in einem neuen Fenster statt in einem Tab geöffnet werden."
  $description:el: "Διαδρομές φακέλων (μία ανά καταχώριση) που θα ανοίγουν πάντα σε νέο παράθυρο αντί για καρτέλα."
  $description:es: "Rutas de carpetas (una por entrada) que siempre deben abrirse en una ventana nueva."
  $description:fr: "Chemins de dossiers (un par entrée) devant toujours s'ouvrir dans une nouvelle fenêtre."
  $description:hi: "फ़ोल्डर पथ (प्रति प्रविष्टि एक) जो हमेशा टैब के बजाय नई विंडो में खुलेंगे।"
  $description:hr: "Putanje mapa (jedna po unosu) koje se uvijek otvaraju u novom prozoru umjesto u kartici."
  $description:hu: "Mappaútvonalak (egy bejegyzésenként), amelyek mindig új ablakban nyíljanak meg."
  $description:id: "Jalur folder (satu per entri) yang harus selalu dibuka di jendela baru."
  $description:it: "Percorsi di cartelle (uno per voce) che devono aprirsi sempre in una nuova finestra."
  $description:ja: "タブではなく常に新しいウィンドウで開くフォルダー パス (1 項目につき 1 つ)。"
  $description:ko: "탭 대신 항상 새 창에서 열 폴더 경로(항목당 하나)입니다."
  $description:nl: "Mappaden (één per invoer) die altijd in een nieuw venster moeten openen."
  $description:pl: "Ścieżki folderów (po jednej na wpis), które zawsze mają otwierać się w nowym oknie."
  $description:pt-BR: "Caminhos de pastas (um por entrada) que devem sempre abrir em uma nova janela."
  $description:ro: "Căi de foldere (una per intrare) care se vor deschide mereu într-o fereastră nouă."
  $description:ru: "Пути папок (по одному на строку), которые всегда должны открываться в новом окне."
  $description:sv: "Mappsökvägar (en per post) som alltid ska öppnas i ett nytt fönster."
  $description:ta: "தாவலுக்குப் பதிலாக எப்போதும் புதிய சாளரத்தில் திறக்க வேண்டிய கோப்புறைப் பாதைகள்."
  $description:th: "เส้นทางโฟลเดอร์ (หนึ่งรายการต่อช่อง) ที่ควรเปิดในหน้าต่างใหม่เสมอ"
  $description:tr: "Sekme yerine her zaman yeni pencerede açılması gereken klasör yolları (her satıra bir tane)."
  $description:uk: "Шляхи тек (по одному на запис), які завжди мають відкриватися в новому вікні."
  $description:vi: "Các đường dẫn thư mục (mỗi mục một đường dẫn) luôn mở trong cửa sổ mới thay vì tab."
  $description:zh-CN: "始终在新窗口而非标签页中打开的文件夹路径（每项一个）。"
  $description:zh-TW: "始終在新視窗而非分頁中開啟的資料夾路徑（每項一個）。"
- excludeSubfolders: false
  $name: Exclude subfolders of excluded paths
  $name:ar: "استثناء المجلدات الفرعية للمسارات المستثناة"
  $name:cs: "Vyloučit podsložky vyloučených cest"
  $name:da: "Ekskluder undermapper til ekskluderede stier"
  $name:de: "Unterordner ausgeschlossener Pfade ausschließen"
  $name:el: "Εξαίρεση υποφακέλων των εξαιρούμενων διαδρομών"
  $name:es: "Excluir subcarpetas de rutas excluidas"
  $name:fr: "Exclure les sous-dossiers des chemins exclus"
  $name:hi: "बहिष्कृत पथों के सबफ़ोल्डर बहिष्कृत करें"
  $name:hr: "Izuzmi podmape izuzetih putanja"
  $name:hu: "Kizárt útvonalak almappáinak kizárása"
  $name:id: "Kecualikan subfolder dari jalur yang dikecualikan"
  $name:it: "Escludi le sottocartelle dei percorsi esclusi"
  $name:ja: "除外パスのサブフォルダーも除外"
  $name:ko: "제외된 경로의 하위 폴더도 제외"
  $name:nl: "Submappen van uitgesloten paden uitsluiten"
  $name:pl: "Wyklucz podfoldery wykluczonych ścieżek"
  $name:pt-BR: "Excluir subpastas dos caminhos excluídos"
  $name:ro: "Exclude subfolderele căilor excluse"
  $name:ru: "Исключать подпапки исключённых путей"
  $name:sv: "Undanta undermappar till undantagna sökvägar"
  $name:ta: "விலக்கப்பட்ட பாதைகளின் துணைக் கோப்புறைகளையும் விலக்கு"
  $name:th: "ยกเว้นโฟลเดอร์ย่อยของเส้นทางที่ยกเว้น"
  $name:tr: "Hariç tutulan yolların alt klasörlerini de hariç tut"
  $name:uk: "Виключати підтеки виключених шляхів"
  $name:vi: "Loại trừ các thư mục con của đường dẫn bị loại trừ"
  $name:zh-CN: "排除已排除路径的子文件夹"
  $name:zh-TW: "排除已排除路徑的子資料夾"
  $description: Also open subfolders inside any excluded folder path in a new window.
  $description:ar: "فتح المجلدات الفرعية داخل أي مسار مستثنى في نافذة جديدة أيضاً."
  $description:cs: "Otevírat v novém okně také podsložky uvnitř vyloučených cest."
  $description:da: "Åbn også undermapper i enhver ekskluderet mappesti i et nyt vindue."
  $description:de: "Unterordner innerhalb eines ausgeschlossenen Pfads ebenfalls in einem neuen Fenster öffnen."
  $description:el: "Άνοιγμα και των υποφακέλων μέσα σε κάθε εξαιρούμενη διαδρομή σε νέο παράθυρο."
  $description:es: "Abrir también en una ventana nueva las subcarpetas dentro de cualquier ruta excluida."
  $description:fr: "Ouvrir également dans une nouvelle fenêtre les sous-dossiers situés dans un chemin exclu."
  $description:hi: "किसी भी बहिष्कृत फ़ोल्डर पथ के अंदर के सबफ़ोल्डरों को भी नई विंडो में खोलें।"
  $description:hr: "Otvara i podmape unutar bilo koje izuzete putanje u novom prozoru."
  $description:hu: "A kizárt útvonalakon belüli almappákat is új ablakban nyitja meg."
  $description:id: "Buka juga subfolder di dalam jalur folder yang dikecualikan di jendela baru."
  $description:it: "Apre in una nuova finestra anche le sottocartelle nei percorsi esclusi."
  $description:ja: "除外されたフォルダー パス内のサブフォルダーも新しいウィンドウで開きます。"
  $description:ko: "제외된 폴더 경로 내부의 하위 폴더도 새 창에서 엽니다."
  $description:nl: "Open ook submappen binnen een uitgesloten mappad in een nieuw venster."
  $description:pl: "Otwieraj w nowym oknie również podfoldery znajdujące się w wykluczonych ścieżkach."
  $description:pt-BR: "Também abrir subpastas dentro de qualquer caminho excluído em uma nova janela."
  $description:ro: "Deschide într-o fereastră nouă și subfolderele din orice cale exclusă."
  $description:ru: "Открывать подпапки внутри любого исключённого пути также в новом окне."
  $description:sv: "Öppna även undermappar i alla undantagna mappsökvägar i ett nytt fönster."
  $description:ta: "விலக்கப்பட்ட கோப்புறைப் பாதையில் உள்ள துணைக் கோப்புறைகளையும் புதிய சாளரத்தில் திற."
  $description:th: "เปิดโฟลเดอร์ย่อยภายในเส้นทางที่ยกเว้นในหน้าต่างใหม่ด้วย"
  $description:tr: "Hariç tutulan herhangi bir klasör yolunun altındaki alt klasörleri de yeni pencerede açar."
  $description:uk: "Відкривати підтеки всередині будь-якого виключеного шляху також у новому вікні."
  $description:vi: "Cũng mở các thư mục con bên trong đường dẫn bị loại trừ trong cửa sổ mới."
  $description:zh-CN: "将任意排除路径内的子文件夹也在新窗口中打开。"
  $description:zh-TW: "將任意排除路徑內的子資料夾也在新視窗中開啟。"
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
- middleClickNewTab: false
  $name: Middle-click opens folder in tab
  $name:ar: "النقر بالزر الأوسط يفتح المجلد في علامة تبويب"
  $name:cs: "Střední tlačítko otevře složku na kartě"
  $name:da: "Midterklik åbner mappe i fane"
  $name:de: "Mittelklick öffnet Ordner in Tab"
  $name:el: "Μεσαίο κλικ ανοίγει φάκελο σε καρτέλα"
  $name:es: "Clic central abre carpeta en pestaña"
  $name:fr: "Clic molette ouvre le dossier dans un onglet"
  $name:hi: "मध्य-क्लिक फ़ोल्डर को टैब में खोलता है"
  $name:hr: "Srednji klik otvara mapu u kartici"
  $name:hu: "Középső kattintás lapon nyitja a mappát"
  $name:id: "Klik tengah membuka folder di tab"
  $name:it: "Clic centrale apre la cartella in una scheda"
  $name:ja: "中クリックでフォルダーをタブで開く"
  $name:ko: "가운데 클릭으로 폴더를 탭에서 열기"
  $name:nl: "Middelklik opent map in tabblad"
  $name:pl: "Środkowy klik otwiera folder na karcie"
  $name:pt-BR: "Clique do meio abre pasta em aba"
  $name:ro: "Clic mijloc deschide folderul în filă"
  $name:ru: "Средний клик открывает папку во вкладке"
  $name:sv: "Mittenklick öppnar mapp i flik"
  $name:ta: "நடுக் கிளிக் கோப்புறையைத் தாவலில் திறக்கும்"
  $name:th: "คลิกกลางเปิดโฟลเดอร์ในแท็บ"
  $name:tr: "Orta tık klasörü sekmede açar"
  $name:uk: "Середній клік відкриває теку у вкладці"
  $name:vi: "Nhấp chuột giữa mở thư mục trong tab"
  $name:zh-CN: "中键点击在标签页中打开文件夹"
  $name:zh-TW: "中鍵點擊在分頁中開啟資料夾"
  $description: Open folders in a tab when clicked with the middle mouse button.
  $description:ar: "فتح المجلدات في علامة تبويب عند النقر عليها بزر الماوس الأوسط."
  $description:cs: "Otevře složky na kartě při kliknutí středním tlačítkem myši."
  $description:da: "Åbn mapper i en fane ved klik med midterste museknap."
  $description:de: "Öffnet Ordner beim Klick mit der mittleren Maustaste in einem Tab."
  $description:el: "Ανοίγει φακέλους σε καρτέλα με κλικ του μεσαίου κουμπιού του ποντικιού."
  $description:es: "Abre carpetas en una pestaña al hacer clic con el botón central del ratón."
  $description:fr: "Ouvre les dossiers dans un onglet lors d'un clic avec le bouton central."
  $description:hi: "मध्य माउस बटन से क्लिक करने पर फ़ोल्डर को टैब में खोलता है।"
  $description:hr: "Otvara mape u kartici kada se kliknu srednjom tipkom miša."
  $description:hu: "A középső egérgombbal kattintott mappákat lapon nyitja meg."
  $description:id: "Buka folder di tab saat diklik dengan tombol tengah mouse."
  $description:it: "Apre le cartelle in una scheda quando cliccate con il tasto centrale del mouse."
  $description:ja: "マウスのホイール（中ボタン）でクリックしたフォルダーをタブで開きます。"
  $description:ko: "마우스 휠(가운데 버튼)로 클릭한 폴더를 탭에서 엽니다."
  $description:nl: "Opent mappen in een tabblad bij klikken met de middelste muisknop."
  $description:pl: "Otwiera foldery na karcie po kliknięciu środkowym przyciskiem myszy."
  $description:pt-BR: "Abre pastas em uma aba ao clicar com o botão do meio do mouse."
  $description:ro: "Deschide folderele într-o filă la clic cu butonul din mijloc."
  $description:ru: "Открывает папки во вкладке при нажатии средней кнопкой мыши."
  $description:sv: "Öppnar mappar i en flik vid klick med mittenknappen."
  $description:ta: "நடு சுட்டி பொத்தானால் கிளிக் செய்யும்போது கோப்புறைகளைத் தாவலில் திறக்கும்."
  $description:th: "เปิดโฟลเดอร์ในแท็บเมื่อคลิกด้วยปุ่มกลางเมาส์"
  $description:tr: "Fare orta tuşuyla (tekerlek) tıklanan klasörleri sekmede açar."
  $description:uk: "Відкриває теки у вкладці при натисканні середньою кнопкою миші."
  $description:vi: "Mở thư mục trong tab khi nhấp bằng nút chuột giữa."
  $description:zh-CN: "使用鼠标中键点击文件夹时在标签页中打开。"
  $description:zh-TW: "使用滑鼠中鍵點擊資料夾時在分頁中開啟。"
- middleClickOpenInBackground: true
  $name: Middle-click opens in background tab
  $name:ar: "النقر بالزر الأوسط يفتح في علامة تبويب بالخلفية"
  $name:cs: "Střední tlačítko otevře na pozadí"
  $name:da: "Midterklik åbner i baggrundsfane"
  $name:de: "Mittelklick öffnet im Hintergrundtab"
  $name:el: "Μεσαίο κλικ ανοίγει σε καρτέλα παρασκηνίου"
  $name:es: "Clic central abre en segundo plano"
  $name:fr: "Clic molette ouvre en arrière-plan"
  $name:hi: "मध्य-क्लिक पृष्ठभूमि टैब में खोलता है"
  $name:hr: "Srednji klik otvara u pozadinskoj kartici"
  $name:hu: "Középső kattintás háttérlapon nyitja meg"
  $name:id: "Klik tengah membuka di tab latar belakang"
  $name:it: "Clic centrale apre in una scheda in background"
  $name:ja: "中クリックでバックグラウンド タブに開く"
  $name:ko: "가운데 클릭 시 백그라운드 탭으로 열기"
  $name:nl: "Middelklik opent in achtergrondtabblad"
  $name:pl: "Środkowy klik otwiera w karcie w tle"
  $name:pt-BR: "Clique do meio abre em aba em segundo plano"
  $name:ro: "Clic mijloc deschide într-o filă în fundal"
  $name:ru: "Средний клик открывает в фоновой вкладке"
  $name:sv: "Mittenklick öppnar i bakgrundsflik"
  $name:ta: "நடுக் கிளிக் பின்னணித் தாவலில் திறக்கும்"
  $name:th: "คลิกกลางเปิดในแท็บพื้นหลัง"
  $name:tr: "Orta tık arka plan sekmesinde açar"
  $name:uk: "Середній клік відкриває у фоновій вкладці"
  $name:vi: "Nhấp chuột giữa mở trong tab nền"
  $name:zh-CN: "中键点击在后台标签页打开"
  $name:zh-TW: "中鍵點擊在背景分頁開啟"
  $description: Restore focus to the previously active tab after opening a folder via middle-click.
  $description:ar: "إعادة التركيز إلى علامة التبويب النشطة سابقاً بعد فتح مجلد بالنقر الأوسط."
  $description:cs: "Vrátí zaměření na předchozí aktivní kartu po otevření složky středním tlačítkem."
  $description:da: "Gendan fokus til den tidligere aktive fane efter åbning af en mappe med midterklik."
  $description:de: "Wechselt nach dem Öffnen per Mittelklick zurück zum vorherigen aktiven Tab."
  $description:el: "Επαναφέρει την εστίαση στην προηγούμενη καρτέλα μετά το άνοιγμα με μεσαίο κλικ."
  $description:es: "Restaura el foco a la pestaña activa anterior tras abrir una carpeta con clic central."
  $description:fr: "Redonne le focus à l'onglet précédent après l'ouverture par clic molette."
  $description:hi: "मध्य-क्लिक से फ़ोल्डर खोलने के बाद पहले के सक्रिय टैब पर वापस फ़ोकस करें।"
  $description:hr: "Vraća fokus na prethodno aktivnu karticu nakon otvaranja mape srednjim klikom."
  $description:hu: "Visszaállítja a fókuszt az előző aktív lapra középső kattintás után."
  $description:id: "Kembalikan fokus ke tab aktif sebelumnya setelah membuka folder dengan klik tengah."
  $description:it: "Ripristina il focus sulla scheda precedente dopo l'apertura con clic centrale."
  $description:ja: "中クリックでフォルダーを開いた後、元のアクティブ タブにフォーカスを戻します。"
  $description:ko: "가운데 클릭으로 폴더를 연 후 이전 활성 탭으로 포커스를 되돌립니다."
  $description:nl: "Herstelt de focus naar het vorige actieve tabblad na openen met middelklik."
  $description:pl: "Przywraca fokus do poprzedniej aktywnej karty po otwarciu folderu środkowym klikiem."
  $description:pt-BR: "Restaura o foco na aba ativa anterior após abrir uma pasta com clique do meio."
  $description:ro: "Restabilește focusul pe fila activă anterioară după deschiderea cu clic mijloc."
  $description:ru: "Возвращает фокус на предыдущую активную вкладку после открытия средним кликом."
  $description:sv: "Återställer fokus till föregående aktiva flik efter öppning med mittenklick."
  $description:ta: "நடுக் கிளிக் மூலம் திறந்த பிறகு முந்தைய செயலில் இருந்த தாவலுக்கு மாற்றும்."
  $description:th: "คืนโฟกัสไปยังแท็บเดิมหลังจากเปิดโฟลเดอร์ด้วยการคลิกกลาง"
  $description:tr: "Orta tıkla klasör açıldıktan sonra odağı önceki aktif sekmeye geri döndürür."
  $description:uk: "Повертає фокус на попередню активну вкладку після відкриття середнім кліком."
  $description:vi: "Khôi phục tiêu điểm về tab hoạt động trước đó sau khi mở bằng nhấp chuột giữa."
  $description:zh-CN: "通过中键打开文件夹后将焦点恢复到之前活动的标签页。"
  $description:zh-TW: "透過中鍵開啟資料夾後將焦點還原至先前使用中的分頁。"
- middleClickCaptureDesktop: false
  $name: Middle-click captures desktop folders
  $name:ar: "النقر الأوسط يلتقط مجلدات سطح المكتب"
  $name:cs: "Střední tlačítko zachytává složky na ploše"
  $name:da: "Midterklik opfanger skrivebordsmapper"
  $name:de: "Mittelklick erfasst Desktop-Ordner"
  $name:el: "Μεσαίο κλικ καταγράφει φακέλους επιφάνειας εργασίας"
  $name:es: "Clic central captura carpetas del escritorio"
  $name:fr: "Clic molette capture les dossiers du bureau"
  $name:hi: "मध्य-क्लिक डेस्कटॉप फ़ोल्डरों को कैप्चर करता है"
  $name:hr: "Srednji klik hvata mape na radnoj površini"
  $name:hu: "Középső kattintás elfogja az asztali mappákat"
  $name:id: "Klik tengah menangkap folder desktop"
  $name:it: "Clic centrale cattura le cartelle del desktop"
  $name:ja: "中クリックでデスクトップのフォルダーを検出"
  $name:ko: "가운데 클릭으로 바탕 화면 폴더 감지"
  $name:nl: "Middelklik vangt bureaubladmappen op"
  $name:pl: "Środkowy klik przechwytuje foldery pulpitu"
  $name:pt-BR: "Clique do meio captura pastas da área de trabalho"
  $name:ro: "Clic mijloc capturează folderele de pe desktop"
  $name:ru: "Средний клик перехватывает папки рабочего стола"
  $name:sv: "Mittenklick fångar skrivbordsmappar"
  $name:ta: "நடுக் கிளிக் டெஸ்க்டாப் கோப்புறைகளைக் கைப்பற்றுகிறது"
  $name:th: "คลิกกลางดักจับโฟลเดอร์บนเดสก์ท็อป"
  $name:tr: "Orta tık masaüstü klasörlerini yakalar"
  $name:uk: "Середній клік перехоплює теки робочого столу"
  $name:vi: "Nhấp chuột giữa bắt thư mục màn hình nền"
  $name:zh-CN: "中键点击捕获桌面文件夹"
  $name:zh-TW: "中鍵點擊擷取桌面資料夾"
  $description: Allow middle-click interception on folders located on the desktop.
  $description:ar: "السماح باعتراض النقر بالزر الأوسط على المجلدات الموجودة على سطح المكتب."
  $description:cs: "Povolí zachycení středního tlačítka na složkách umístěných na ploše."
  $description:da: "Tillad opfangning af midterklik på mapper placeret på skrivebordet."
  $description:de: "Erlaubt das Abfangen von Mittelklicks auf Ordner auf dem Desktop."
  $description:el: "Επιτρέπει την καταγραφή μεσαίου κλικ σε φακέλους στην επιφάνεια εργασίας."
  $description:es: "Permite interceptar el clic central en carpetas ubicadas en el escritorio."
  $description:fr: "Permet d'intercepter le clic molette sur les dossiers du bureau."
  $description:hi: "डेस्कटॉप पर स्थित फ़ोल्डरों पर मध्य-क्लिक रोकने की अनुमति देता है।"
  $description:hr: "Dopušta presretanje srednjeg klika na mapama na radnoj površini."
  $description:hu: "Engedélyezi a középső kattintás elfogását az asztalon lévő mappákon."
  $description:id: "Izinkan pencegatan klik tengah pada folder yang ada di desktop."
  $description:it: "Consente di intercettare il clic centrale sulle cartelle sul desktop."
  $description:ja: "デスクトップ上にあるフォルダーへの中クリック検出を許可します。"
  $description:ko: "바탕 화면에 있는 폴더에서 가운데 클릭을 가로챌 수 있도록 허용합니다."
  $description:nl: "Staat het opvangen van middelklikken op mappen op het bureaublad toe."
  $description:pl: "Pozwala przechwytywać środkowy klik na folderach znajdujących się na pulpicie."
  $description:pt-BR: "Permite interceptar o clique do meio em pastas da área de trabalho."
  $description:ro: "Permite interceptarea clicului mijloc pe folderele de pe desktop."
  $description:ru: "Разрешает перехват среднего клика по папкам на рабочем столе."
  $description:sv: "Tillåter att mittenklick fångas på mappar på skrivbordet."
  $description:ta: "டெஸ்க்டாப்பில் உள்ள கோப்புறைகளில் நடுக் கிளிக்கைத் தடுக்க அனுமதிக்கிறது."
  $description:th: "อนุญาตให้ดักจับการคลิกกลางบนโฟลเดอร์ที่อยู่บนเดสก์ท็อป"
  $description:tr: "Masaüstünde bulunan klasörlerde orta tık yakalamayı etkinleştirir."
  $description:uk: "Дозволяє перехоплювати середній клік по теках на робочому столі."
  $description:vi: "Cho phép bắt nhấp chuột giữa trên các thư mục nằm trên màn hình nền."
  $description:zh-CN: "允许拦截桌面上文件夹的中键点击。"
  $description:zh-TW: "允許攔截桌面上資料夾的中鍵點擊。"
- middleClickDeduplicate: true
  $name: Middle-click deduplicates open tabs
  $name:ar: "النقر الأوسط يمنع تكرار علامات التبويب المفتوحة"
  $name:cs: "Střední tlačítko zabraňuje duplicitním kartám"
  $name:da: "Midterklik undgår dublerede åbne faner"
  $name:de: "Mittelklick vermeidet doppelte Tabs"
  $name:el: "Μεσαίο κλικ αποτρέπει διπλότυπες καρτέλες"
  $name:es: "Clic central evita pestañas duplicadas"
  $name:fr: "Clic molette évite les onglets en double"
  $name:hi: "मध्य-क्लिक खुले टैब का दोहराव रोकता है"
  $name:hr: "Srednji klik sprječava duplikate kartica"
  $name:hu: "Középső kattintás elkerüli a duplikált lapokat"
  $name:id: "Klik tengah mencegah tab duplikat"
  $name:it: "Clic centrale evita schede duplicate"
  $name:ja: "中クリックで重複タブを防ぐ"
  $name:ko: "가운데 클릭 시 중복 탭 방지"
  $name:nl: "Middelklik voorkomt dubbele tabbladen"
  $name:pl: "Środkowy klik zapobiega duplikatom kart"
  $name:pt-BR: "Clique do meio evita abas duplicadas"
  $name:ro: "Clic mijloc evită filele duplicate"
  $name:ru: "Средний клик предотвращает дублирование вкладок"
  $name:sv: "Mittenklick undviker dubblettflikar"
  $name:ta: "நடுக் கிளிக் நகல் தாவல்களைத் தவிர்க்கிறது"
  $name:th: "คลิกกลางป้องกันแท็บซ้ำ"
  $name:tr: "Orta tıkta açık sekmeleri tekrarlama"
  $name:uk: "Середній клік запобігає дублюванню вкладок"
  $name:vi: "Nhấp chuột giữa tránh mở tab trùng lặp"
  $name:zh-CN: "中键点击避免重复标签页"
  $name:zh-TW: "中鍵點擊避免重複分頁"
  $description: Switch to an already-open tab on middle-click instead of opening a duplicate.
  $description:ar: "التبديل إلى علامة تبويب مفتوحة بالفعل عند النقر بالزر الأوسط بدلاً من فتح نسخة مكررة."
  $description:cs: "Při kliknutí středním tlačítkem přepne na již otevřenou kartu místo otevření duplikátu."
  $description:da: "Skift til en allerede åben fane ved midterklik i stedet for at åbne en kopi."
  $description:de: "Wechselt bei Mittelklick zu einem bereits offenen Tab, statt einen doppelten zu öffnen."
  $description:el: "Μετάβαση σε ήδη ανοιχτή καρτέλα με μεσαίο κλικ αντί για άνοιγμα διπλότυπης."
  $description:es: "Cambia a una pestaña ya abierta al hacer clic central en lugar de abrir una duplicada."
  $description:fr: "Bascule vers un onglet déjà ouvert lors d'un clic molette au lieu d'en ouvrir un double."
  $description:hi: "मध्य-क्लिक करने पर डुप्लिकेट खोलने के बजाय पहले से खुले टैब पर स्विच करें।"
  $description:hr: "Prebacuje na već otvorenu karticu na srednji klik umjesto otvaranja duplikata."
  $description:hu: "Középső kattintáskor a már nyitott lapra vált új duplikátum megnyitása helyett."
  $description:id: "Beralih ke tab yang sudah terbuka saat klik tengah alih-alih membuka duplikat."
  $description:it: "Passa a una scheda già aperta con clic centrale invece di aprirne una duplicata."
  $description:ja: "中クリック時に重複して開かず、既に開いているタブへ切り替えます。"
  $description:ko: "가운데 클릭 시 중복으로 여는 대신 이미 열려 있는 탭으로 전환합니다."
  $description:nl: "Schakelt bij middelklik naar een al geopend tabblad in plaats van een duplicaat te openen."
  $description:pl: "Przełącza na już otwartą kartę po środkowym kliku zamiast otwierać duplikat."
  $description:pt-BR: "Alterna para uma aba já aberta no clique do meio em vez de abrir uma duplicada."
  $description:ro: "Comută la o filă deja deschisă la clic mijloc în loc să deschidă un duplicat."
  $description:ru: "Переключается на уже открытую вкладку при среднем клике вместо открытия дубликата."
  $description:sv: "Växlar till en redan öppen flik vid mittenklick i stället för att öppna en dubblett."
  $description:ta: "நடுக் கிளிக் செய்யும்போது நகல் தாவலைத் திறப்பதற்குப் பதிலாக ஏற்கனவே திறந்த தாவலுக்கு மாற்றும்."
  $description:th: "สลับไปยังแท็บที่เปิดอยู่แล้วเมื่อคลิกกลางแทนที่จะเปิดซ้ำ"
  $description:tr: "Orta tıkta yeni bir kopya açmak yerine zaten açık olan sekmeye geçer."
  $description:uk: "Перемикається на вже відкриту вкладку при середньому кліку замість відкриття дубліката."
  $description:vi: "Chuyển sang tab đã mở khi nhấp chuột giữa thay vì mở tab trùng."
  $description:zh-CN: "中键点击时切换到已打开的标签页，而不是打开重复标签页。"
  $description:zh-TW: "中鍵點擊時切換到已開啟的分頁，而不是開啟重複分頁。"
- middleClickUseNativeExplorer: false
  $name: Use native Windows middle-click in Explorer (smoother)
  $name:ar: "استخدام النقر الأوسط الأصلي في المستكشف (أكثر سلاسة)"
  $name:cs: "Použít nativní střední klik v Průzkumníku (plynulejší)"
  $name:da: "Brug Windows' eget midterklik i Stifinder (glattere)"
  $name:de: "Nativen Windows-Mittelklick im Explorer nutzen (flüssiger)"
  $name:el: "Χρήση εγγενούς μεσαίου κλικ των Windows (πιο ομαλό)"
  $name:es: "Usar clic central nativo de Windows en el Explorador (más fluido)"
  $name:fr: "Utiliser le clic molette natif de Windows (plus fluide)"
  $name:hi: "एक्सप्लोरर में नेटिव Windows मध्य-क्लिक उपयोग करें (स्मूथ)"
  $name:hr: "Koristi izvorni Windows srednji klik u Istraživaču (glađe)"
  $name:hu: "Natív Windows középső kattintás a Fájlkezelőben (gördülékenyebb)"
  $name:id: "Gunakan klik tengah asli Windows di Explorer (lebih mulus)"
  $name:it: "Usa clic centrale nativo di Windows in Esplora file (più fluido)"
  $name:ja: "エクスプローラー内で Windows 標準の中クリックを使用（滑らか）"
  $name:ko: "탐색기에서 Windows 기본 가운데 클릭 사용 (더 부드러움)"
  $name:nl: "Gebruik native Windows-middelklik in Verkenner (vloeiender)"
  $name:pl: "Używaj natywnego środkowego kliku Windows w Eksploratorze (płynniej)"
  $name:pt-BR: "Usar clique do meio nativo do Windows no Explorador (mais fluido)"
  $name:ro: "Folosește clic mijloc nativ Windows în Explorer (mai fluent)"
  $name:ru: "Использовать родной средний клик Windows в Проводнике (плавнее)"
  $name:sv: "Använd inbyggt Windows-mittenklick i Utforskaren (smidigare)"
  $name:ta: "உலாவியில் Windows இயல்புநிலை நடுக் கிளிக்கைப் பயன்படுத்து (மென்மையானது)"
  $name:th: "ใช้การคลิกกลางแบบเดิมของ Windows ใน Explorer (ลื่นไหลกว่า)"
  $name:tr: "Gezgin içinde Windows yerel orta tıkını kullan (daha akıcı)"
  $name:uk: "Використовувати рідний середній клік Windows у Провіднику (плавніше)"
  $name:vi: "Dùng nhấp chuột giữa gốc của Windows trong Explorer (mượt hơn)"
  $name:zh-CN: "在资源管理器中使用 Windows 原生中键点击（更流畅）"
  $name:zh-TW: "在檔案總管中使用 Windows 原生中鍵點擊（更流暢）"
  $description: Lets Windows 11 handle middle-clicks inside Explorer directly for a smoother transition with no Home tab flash. Switches focus to the newly opened tab; desktop middle-clicks still use the mod if enabled.
  $description:ar: "يترك لنظام Windows 11 معالجة النقر الأوسط داخل المستكشف مباشرةً لأداء أكثر سلاسة بدون وميض الرئيسية. ينتقل إلى التبويب الجديد."
  $description:cs: "Ponechá střední klik v Průzkumníku přímo na Windows 11 pro plynulejší otevření bez probliknutí Domovské stránky. Přepne na novou kartu."
  $description:da: "Lader Windows 11 håndtere midterklik direkte for en glattere åbning uden Start-blink. Skifter til den nye fane."
  $description:de: "Lässt Windows 11 Mittelklicks im Explorer direkt ausführen – flüssiger und ohne kurzes Startseite-Aufblitzen. Wechselt zum neuen Tab."
  $description:el: "Αφήνει τα Windows 11 να χειρίζονται το μεσαίο κλικ για πιο ομαλό άνοιγμα χωρίς αναλαμπή Αρχικής. Μεταβαίνει στη νέα καρτέλα."
  $description:es: "Permite que Windows 11 gestione el clic central en el Explorador para una apertura más fluida sin destello de Inicio. Cambia a la nueva pestaña."
  $description:fr: "Laisse Windows 11 gérer le clic molette directement pour un rendu plus fluide sans flash d'Accueil. Bascule vers le nouvel onglet."
  $description:hi: "अधिक स्मूथ अनुभव और होम टैब फ़्लैश के बिना Windows 11 को सीधे मध्य-क्लिक संभालने देता है। नए टैब पर स्विच करता है।"
  $description:hr: "Prepustite sustavu Windows 11 izravno upravljanje srednjim klikom za glađe otvaranje bez bljeska Početne. Prebacuje na novu karticu."
  $description:hu: "A Windows 11 közvetlenül kezeli a középső kattintást a gördülékenyebb megnyitásért, Kezdőlap felvillanás nélkül. Átvált az új lapra."
  $description:id: "Biarkan Windows 11 menangani klik tengah langsung agar lebih mulus tanpa kilatan Beranda. Beralih ke tab baru."
  $description:it: "Lascia che Windows 11 gestisca direttamente il clic centrale per un'apertura più fluida senza flash di Home. Passa alla nuova scheda."
  $description:ja: "Windows 11 標準の中クリックでホーム画面の一瞬表示なく滑らかに開きます。新しいタブへ切り替わります。"
  $description:ko: "Windows 11 기본 가운데 클릭을 사용해 홈 탭 깜빡임 없이 더 부드럽게 엽니다. 새 탭으로 전환됩니다."
  $description:nl: "Laat Windows 11 middelklikken direct afhandelen voor een vloeiendere overgang zonder startpagina-flits. Schakelt naar het nieuwe tabblad."
  $description:pl: "Pozwala Windows 11 bezpośrednio obsługiwać środkowy klik – płynniej i bez mignięcia strony głównej. Przełącza na nową kartę."
  $description:pt-BR: "Deixa o Windows 11 lidar diretamente com o clique do meio para uma abertura mais fluida sem flash de Início. Alterna para a nova aba."
  $description:ro: "Lasă Windows 11 să gestioneze direct clicul mijloc pentru o deschidere mai fluentă fără flash Pornire. Comută la fila nouă."
  $description:ru: "Передаёт средний клик самому Windows 11 — плавнее и без мелькания «Главной». Переключает на новую вкладку."
  $description:sv: "Låter Windows 11 hantera mittenklick direkt för en smidigare öppning utan Start-blink. Växlar till den nya fliken."
  $description:ta: "முகப்பு தாவல் மின்னல் இல்லாமல் மென்மையாகத் திறக்க Windows 11 நேரடியாகக் கையாளும். புதிய தாவலுக்கு மாறும்."
  $description:th: "ให้ Windows 11 จัดการคลิกกลางโดยตรงเพื่อความลื่นไหลยิ่งขึ้นโดยไม่มีหน้าแรกกะพริบ และจะสลับไปยังแท็บใหม่"
  $description:tr: "Daha akıcı bir açılış ve Giriş sekmesi parlaması olmaması için Gezgin içindeki orta tıkları doğrudan Windows 11'e bırakır. Açılan yeni sekmeye geçer; masaüstü orta tıkları açıksa modda kalır."
  $description:uk: "Передає середній клік самому Windows 11 — плавніше та без блимання «Головної». Перемикає на нову вкладку."
  $description:vi: "Để Windows 11 xử lý trực tiếp nhấp chuột giữa để mượt hơn và không nháy Trang chủ. Chuyển sang tab mới mở."
  $description:zh-CN: "让 Windows 11 直接处理资源管理器内的中键点击，过渡更流畅且无主页闪烁，但会切换到新打开的标签页。"
  $description:zh-TW: "讓 Windows 11 直接處理檔案總管內的中鍵點擊，過渡更流暢且無首頁閃爍，但會切換到新開啟的分頁。"
- pollIntervalMs: 10
  $name: New tab poll interval (ms)
  $name:ar: "الفاصل الزمني لفحص علامة التبويب الجديدة (مللي ثانية)"
  $name:cs: "Interval kontroly nové karty (ms)"
  $name:da: "Kontrolinterval for ny fane (ms)"
  $name:de: "Abfrageintervall für neuen Tab (ms)"
  $name:el: "Διάστημα ελέγχου νέας καρτέλας (ms)"
  $name:es: "Intervalo de comprobación de nueva pestaña (ms)"
  $name:fr: "Intervalle de vérification du nouvel onglet (ms)"
  $name:hi: "नया टैब जाँच अंतराल (ms)"
  $name:hr: "Interval provjere nove kartice (ms)"
  $name:hu: "Új lap lekérdezési intervalluma (ms)"
  $name:id: "Interval pengecekan tab baru (ms)"
  $name:it: "Intervallo di controllo nuova scheda (ms)"
  $name:ja: "新しいタブの確認間隔 (ms)"
  $name:ko: "새 탭 확인 간격 (ms)"
  $name:nl: "Controle-interval nieuw tabblad (ms)"
  $name:pl: "Interwał sprawdzania nowej karty (ms)"
  $name:pt-BR: "Intervalo de verificação de nova aba (ms)"
  $name:ro: "Interval verificare filă nouă (ms)"
  $name:ru: "Интервал проверки новой вкладки (мс)"
  $name:sv: "Kontrollintervall för ny flik (ms)"
  $name:ta: "புதிய தாவல் சோதனை இடைவெளி (ms)"
  $name:th: "ช่วงเวลาตรวจสอบแท็บใหม่ (ms)"
  $name:tr: "Yeni sekme kontrol aralığı (ms)"
  $name:uk: "Інтервал перевірки нової вкладки (мс)"
  $name:vi: "Khoảng thời gian kiểm tra tab mới (ms)"
  $name:zh-CN: "新标签页轮询间隔 (ms)"
  $name:zh-TW: "新分頁輪詢間隔 (ms)"
  $description: How often to check for the newly created tab (1-200 ms). On slower PCs or high CPU load, raise to 20-30 ms to reduce CPU overhead.
  $description:ar: "معدل التحقق من علامة التبويب الجديدة (1-200 مللي ثانية). على الأجهزة الأبطأ أو المعالجات المشغولة ارفعه إلى 20-30 مللي ثانية لتقليل الحمل."
  $description:cs: "Jak často kontrolovat novou kartu (1-200 ms). Na pomalejších PC nebo při zátěži CPU zvyšte na 20-30 ms pro nižší zátěž."
  $description:da: "Hvor ofte der kontrolleres for ny fane (1-200 ms). På langsommere pc'er eller høj CPU-belastning kan 20-30 ms reducere belastningen."
  $description:de: "Prüfintervall für neue Tabs (1-200 ms). Auf langsameren PCs oder bei hoher CPU-Last auf 20-30 ms erhöhen, um CPU-Last zu senken."
  $description:el: "Συχνότητα ελέγχου νέας καρτέλας (1-200 ms). Σε πιο αργούς υπολογιστές αυξήστε σε 20-30 ms για λιγότερη χρήση CPU."
  $description:es: "Frecuencia de comprobación de nueva pestaña (1-200 ms). En PCs lentos o con CPU saturada, súbelo a 20-30 ms para reducir carga."
  $description:fr: "Fréquence de vérification du nouvel onglet (1-200 ms). Sur un PC lent ou CPU chargé, augmentez à 20-30 ms."
  $description:hi: "नए टैब की जाँच आवृत्ति (1-200 ms)। धीमे PC या अधिक CPU लोड पर लोड घटाने के लिए 20-30 ms करें।"
  $description:hr: "Učestalost provjere nove kartice (1-200 ms). Na sporijim računalima povećajte na 20-30 ms za manje opterećenje CPU-a."
  $description:hu: "Új lap ellenőrzési gyakorisága (1-200 ms). Lassabb PC-n vagy nagy CPU-terhelésnél növelje 20-30 ms-ra."
  $description:id: "Seberapa sering memeriksa tab baru (1-200 ms). Di PC lambat atau beban CPU tinggi, naikkan ke 20-30 ms."
  $description:it: "Frequenza controllo nuova scheda (1-200 ms). Su PC lenti o CPU occupata aumenta a 20-30 ms per ridurre il carico."
  $description:ja: "新しいタブの確認頻度 (1-200 ms)。低速 PC や高 CPU 負荷時は負荷軽減のため 20-30 ms に上げてください。"
  $description:ko: "새 탭 확인 주기 (1-200 ms). 느린 PC나 높은 CPU 부하에서는 20-30 ms로 올려 부하를 줄이세요."
  $description:nl: "Controle-interval nieuw tabblad (1-200 ms). Verhoog op tragere pc's of hoge CPU-belasting naar 20-30 ms."
  $description:pl: "Interwał sprawdzania nowej karty (1-200 ms). Na wolniejszych PC lub przy obciążonym CPU zwiększ do 20-30 ms."
  $description:pt-BR: "Frequência de verificação da nova aba (1-200 ms). Em PCs lentos ou CPU sobrecarregada, aumente para 20-30 ms."
  $description:ro: "Frecvența de verificare a filei noi (1-200 ms). Pe PC-uri lente sau CPU încărcat, mărește la 20-30 ms."
  $description:ru: "Интервал проверки новой вкладки (1-200 мс). На слабых ПК или при высокой нагрузке ЦП увеличьте до 20-30 мс."
  $description:sv: "Kontrollintervall för ny flik (1-200 ms). På långsammare datorer eller hög CPU-belastning, höj till 20-30 ms."
  $description:ta: "புதிய தாவல் சோதனை இடைவெளி (1-200 ms). மெதுவான PC-களில் CPU சுமையைக் குறைக்க 20-30 ms ஆக உயர்த்தவும்."
  $description:th: "ความถี่ตรวจแท็บใหม่ (1-200 ms) บนคอมพิวเตอร์ช้าหรือ CPU ทำงานหนัก ควรเพิ่มเป็น 20-30 ms"
  $description:tr: "Yeni sekmenin ne sıklıkla kontrol edileceği (1-200 ms). Yavaş işlemci/PC veya yüksek CPU yükünde yükü azaltmak için 20-30 ms yapabilirsiniz."
  $description:uk: "Інтервал перевірки нової вкладки (1-200 мс). На слабких ПК або при навантаженні ЦП збільште до 20-30 мс."
  $description:vi: "Tần suất kiểm tra tab mới (1-200 ms). Trên máy chậm hoặc CPU cao, tăng lên 20-30 ms để giảm tải."
  $description:zh-CN: "检查新标签页的频率（1-200 ms）。在较慢的电脑或高 CPU 负载下，可提高至 20-30 ms 以降低开销。"
  $description:zh-TW: "檢查新分頁的頻率（1-200 ms）。在較慢的電腦或高 CPU 負載下，可提高至 20-30 ms 以降低開銷。"
- pollTimeoutMs: 1500
  $name: New tab poll timeout (ms)
  $name:ar: "مهلة انتظار علامة التبويب الجديدة (مللي ثانية)"
  $name:cs: "Časový limit pro novou kartu (ms)"
  $name:da: "Timeout for ny fane (ms)"
  $name:de: "Zeitlimit für neuen Tab (ms)"
  $name:el: "Χρονικό όριο αναμονής νέας καρτέλας (ms)"
  $name:es: "Tiempo de espera de nueva pestaña (ms)"
  $name:fr: "Délai d'attente du nouvel onglet (ms)"
  $name:hi: "नया टैब समय-सीमा (ms)"
  $name:hr: "Vremensko ograničenje za novu karticu (ms)"
  $name:hu: "Új lap időtúllépése (ms)"
  $name:id: "Batas waktu pengecekan tab baru (ms)"
  $name:it: "Timeout controllo nuova scheda (ms)"
  $name:ja: "新しいタブの確認タイムアウト (ms)"
  $name:ko: "새 탭 확인 제한 시간 (ms)"
  $name:nl: "Time-out nieuw tabblad (ms)"
  $name:pl: "Limit czasu nowej karty (ms)"
  $name:pt-BR: "Tempo limite de nova aba (ms)"
  $name:ro: "Timp expirare filă nouă (ms)"
  $name:ru: "Таймаут ожидания новой вкладки (мс)"
  $name:sv: "Tidsgräns för ny flik (ms)"
  $name:ta: "புதிய தாவல் நேர வரம்பு (ms)"
  $name:th: "หมดเวลารอแท็บใหม่ (ms)"
  $name:tr: "Yeni sekme bekleme zaman aşımı (ms)"
  $name:uk: "Таймаут очікування нової вкладки (мс)"
  $name:vi: "Thời gian chờ tab mới (ms)"
  $name:zh-CN: "新标签页轮询超时 (ms)"
  $name:zh-TW: "新分頁輪詢逾時 (ms)"
  $description: Max wait for the new tab to register (100-5000 ms). For slower CPUs or older PCs, raise to 2500-3500 ms if tabs open as empty Home tabs.
  $description:ar: "الحد الأقصى لانتظار تسجيل التبويب الجديد (100-5000 مللي ثانية). للأجهزة أو المعالجات الأبطأ ارفعه إلى 2500-3500 إذا فُتح التبويب فارغاً."
  $description:cs: "Max. čekání na registraci nové karty (100-5000 ms). U pomalejších CPU nebo starších PC zvyšte na 2500-3500 ms."
  $description:da: "Maks. ventetid på registrering af ny fane (100-5000 ms). På langsommere CPU'er eller ældre pc'er, hæv til 2500-3500 ms."
  $description:de: "Max. Wartezeit auf Registrierung des neuen Tabs (100-5000 ms). Bei langsameren CPUs/älteren PCs auf 2500-3500 ms erhöhen."
  $description:el: "Μέγιστη αναμονή εγγραφής νέας καρτέλας (100-5000 ms). Σε πιο αργές CPU αυξήστε σε 2500-3500 ms."
  $description:es: "Espera máxima para registrar la nueva pestaña (100-5000 ms). En CPU lentas o PCs antiguos sube a 2500-3500 ms."
  $description:fr: "Attente max pour enregistrer le nouvel onglet (100-5000 ms). Sur un CPU lent ou ancien PC, montez à 2500-3500 ms."
  $description:hi: "नए टैब के पंजीकरण की अधिकतम प्रतीक्षा (100-5000 ms)। धीमे CPU या पुराने PC पर 2500-3500 ms बढ़ाएँ।"
  $description:hr: "Najdulje čekanje registracije nove kartice (100-5000 ms). Na sporijim CPU-ima povećajte na 2500-3500 ms."
  $description:hu: "Max. várakozás az új lap regisztrálására (100-5000 ms). Lassabb CPU/régebbi PC esetén emelje 2500-3500 ms-ra."
  $description:id: "Waktu tunggu maks agar tab baru terdaftar (100-5000 ms). Di CPU lambat atau PC lama, naikkan ke 2500-3500 ms."
  $description:it: "Attesa max per registrare la nuova scheda (100-5000 ms). Su CPU lente o PC datati aumenta a 2500-3500 ms."
  $description:ja: "新しいタブの登録待ち最大時間 (100-5000 ms)。低速 CPU や古い PC でホームのままになる場合は 2500-3500 ms に上げてください。"
  $description:ko: "새 탭 등록 최대 대기 시간 (100-5000 ms). 느린 CPU나 구형 PC에서 홈 탭으로 멈추면 2500-3500 ms로 올리세요."
  $description:nl: "Max. wachttijd voor registratie nieuw tabblad (100-5000 ms). Verhoog op tragere CPU's/oudere pc's naar 2500-3500 ms."
  $description:pl: "Maks. czas rejestracji nowej karty (100-5000 ms). Na wolniejszych CPU lub starszych PC zwiększ do 2500-3500 ms."
  $description:pt-BR: "Espera máx para registrar a nova aba (100-5000 ms). Em CPUs lentas ou PCs antigos, aumente para 2500-3500 ms."
  $description:ro: "Așteptare max pentru înregistrarea filei noi (100-5000 ms). Pe CPU lente sau PC-uri vechi, mărește la 2500-3500 ms."
  $description:ru: "Макс. ожидание регистрации новой вкладки (100-5000 мс). На слабых ЦП или старых ПК увеличьте до 2500-3500 мс."
  $description:sv: "Max väntetid för ny flik (100-5000 ms). På långsammare CPU eller äldre datorer, höj till 2500-3500 ms."
  $description:ta: "புதிய தாவல் பதிவாகக் காத்திருக்கும் அதிகபட்ச நேரம் (100-5000 ms). மெதுவான CPU/PC-களில் 2500-3500 ms ஆக உயர்த்தவும்."
  $description:th: "เวลารอแท็บใหม่ลงทะเบียนสูงสุด (100-5000 ms) บน CPU ช้าหรือ PC เก่าให้เพิ่มเป็น 2500-3500 ms"
  $description:tr: "Yeni sekmenin kaydedilmesi için maksimum bekleme (100-5000 ms). Yavaş işlemci veya eski PC'lerde sekme boş Giriş olarak kalıyorsa 2500-3500 ms yapın."
  $description:uk: "Макс. очікування реєстрації нової вкладки (100-5000 мс). На слабких ЦП або старих ПК збільште до 2500-3500 мс."
  $description:vi: "Chờ tối đa để tab mới đăng ký (100-5000 ms). Trên CPU yếu hoặc PC cũ, tăng lên 2500-3500 ms."
  $description:zh-CN: "等待新标签页注册的最长时间（100-5000 ms）。在较慢的 CPU 或旧电脑上，若停在主页可提高至 2500-3500 ms。"
  $description:zh-TW: "等待新分頁註冊的最長時間（100-5000 ms）。在較慢的 CPU 或舊電腦上，若停在首頁可提高至 2500-3500 ms。"
- busyWaitMs: 40
  $name: Pre-navigation wait (ms)
  $name:ar: "الانتظار قبل التنقل (مللي ثانية)"
  $name:cs: "Čekání před navigací (ms)"
  $name:da: "Ventetid før navigation (ms)"
  $name:de: "Wartezeit vor Navigation (ms)"
  $name:el: "Αναμονή πριν από την πλοήγηση (ms)"
  $name:es: "Espera previa a la navegación (ms)"
  $name:fr: "Attente avant navigation (ms)"
  $name:hi: "नेविगेशन से पहले प्रतीक्षा (ms)"
  $name:hr: "Čekanje prije navigacije (ms)"
  $name:hu: "Várakozás navigáció előtt (ms)"
  $name:id: "Tunggu sebelum navigasi (ms)"
  $name:it: "Attesa prima della navigazione (ms)"
  $name:ja: "移動前の待機時間 (ms)"
  $name:ko: "탐색 전 대기 시간 (ms)"
  $name:nl: "Wachttijd vóór navigatie (ms)"
  $name:pl: "Oczekiwanie przed nawigacją (ms)"
  $name:pt-BR: "Espera antes da navegação (ms)"
  $name:ro: "Așteptare înainte de navigare (ms)"
  $name:ru: "Ожидание перед переходом (мс)"
  $name:sv: "Väntetid före navigering (ms)"
  $name:ta: "வழிசெலுத்தலுக்கு முன் காத்திருப்பு (ms)"
  $name:th: "รอก่อนนำทาง (ms)"
  $name:tr: "Gezinme öncesi bekleme (ms)"
  $name:uk: "Очікування перед переходом (мс)"
  $name:vi: "Chờ trước khi điều hướng (ms)"
  $name:zh-CN: "导航前等待时间 (ms)"
  $name:zh-TW: "導覽前等待時間 (ms)"
  $description: Max wait for the new tab's initial Home load before navigating (0-500 ms). Increase to 100-150 ms on slower PCs/CPUs if navigation gets skipped.
  $description:ar: "الحد الأقصى لانتظار تحميل الرئيسية قبل التنقل (0-500 مللي ثانية). ارفعه إلى 100-150 على الأجهزة الأبطأ إن لم ينتقل التبويب."
  $description:cs: "Max. čekání na úvodní načtení Domovské stránky (0-500 ms). Na pomalejších PC/CPU zvyšte na 100-150 ms."
  $description:da: "Maks. ventetid på indledende Start-indlæsning (0-500 ms). Hæv til 100-150 ms på langsommere pc'er/CPU'er."
  $description:de: "Max. Wartezeit auf das Laden der Startseite vor Navigation (0-500 ms). Bei langsameren PCs/CPUs auf 100-150 ms erhöhen."
  $description:el: "Μέγιστη αναμονή φόρτωσης Αρχικής πριν από την πλοήγηση (0-500 ms). Σε πιο αργές CPU αυξήστε σε 100-150 ms."
  $description:es: "Espera máx de la carga inicial de Inicio (0-500 ms). En PCs/CPU lentos sube a 100-150 ms si falla la navegación."
  $description:fr: "Attente max du chargement initial de l'Accueil (0-500 ms). Sur un PC/CPU lent, montez à 100-150 ms."
  $description:hi: "नेविगेशन से पहले होम लोड की अधिकतम प्रतीक्षा (0-500 ms)। धीमे PC/CPU पर 100-150 ms बढ़ाएँ।"
  $description:hr: "Najdulje čekanje početnog učitavanja prije navigacije (0-500 ms). Na sporijim PC/CPU povećajte na 100-150 ms."
  $description:hu: "Max. várakozás a Kezdőlap betöltésére navigáció előtt (0-500 ms). Lassabb PC/CPU esetén emelje 100-150 ms-ra."
  $description:id: "Waktu tunggu maks pemuatan awal Beranda (0-500 ms). Naikkan ke 100-150 ms di PC/CPU lambat jika navigasi terlewat."
  $description:it: "Attesa max per il caricamento iniziale Home (0-500 ms). Su PC/CPU lenti aumenta a 100-150 ms se la navigazione fallisce."
  $description:ja: "移動前の初期ホーム読み込み最大待機 (0-500 ms)。低速 PC/CPU で移動がスキップされる場合は 100-150 ms に上げてください。"
  $description:ko: "이동 전 초기 홈 로드 최대 대기 (0-500 ms). 느린 PC/CPU에서 이동이 건너뛰어지면 100-150 ms로 올리세요."
  $description:nl: "Max. wachttijd voor laden startpagina vóór navigatie (0-500 ms). Verhoog op tragere pc's/CPU's naar 100-150 ms."
  $description:pl: "Maks. czas wczytania strony głównej przed nawigacją (0-500 ms). Na wolniejszych PC/CPU zwiększ do 100-150 ms."
  $description:pt-BR: "Espera máx do carregamento inicial antes de navegar (0-500 ms). Em PCs/CPUs lentos, aumente para 100-150 ms."
  $description:ro: "Așteptare max pentru încărcarea inițială (0-500 ms). Pe PC/CPU lente mărește la 100-150 ms dacă navigarea este ratată."
  $description:ru: "Макс. ожидание загрузки «Главной» перед переходом (0-500 мс). На слабых ПК/ЦП увеличьте до 100-150 мс."
  $description:sv: "Max väntetid för Start-laddning före navigering (0-500 ms). Höj till 100-150 ms på långsammare datorer/CPU."
  $description:ta: "வழிசெலுத்தும் முன் முகப்பு ஏற்றத்திற்கான அதிகபட்ச நேரம் (0-500 ms). மெதுவான PC/CPU-களில் 100-150 ms ஆக உயர்த்தவும்."
  $description:th: "เวลารอโหลดหน้าแรกก่อนนำทางสูงสุด (0-500 ms) บน PC/CPU ช้าควรเพิ่มเป็น 100-150 ms"
  $description:tr: "Gezinmeden önce yeni sekmenin ilk Giriş yüklemesi için maksimum bekleme (0-500 ms). Yavaş işlemci/PC'lerde yönlendirme atlanıyorsa 100-150 ms yapın."
  $description:uk: "Макс. очікування завантаження «Головної» перед переходом (0-500 мс). На слабких ПК/ЦП збільште до 100-150 мс."
  $description:vi: "Chờ tối đa tải Trang chủ ban đầu trước khi điều hướng (0-500 ms). Trên PC/CPU yếu tăng lên 100-150 ms."
  $description:zh-CN: "导航前等待初始主页加载的最长时间（0-500 ms）。在较慢的电脑/CPU 上，若跳转失败可提高至 100-150 ms。"
  $description:zh-TW: "導覽前等待初始首頁載入的最長時間（0-500 ms）。在較慢的電腦/CPU 上，若跳轉失敗可提高至 100-150 ms。"
- captureExternalWindows: false
  $name: Capture external Explorer windows (beta)
  $name:ar: "التقاط نوافذ المستكشف الخارجية (تجريبي)"
  $name:cs: "Zachytávat externí okna Průzkumníka (beta)"
  $name:da: "Opfang eksterne Stifinder-vinduer (beta)"
  $name:de: "Externe Explorer-Fenster abfangen (Beta)"
  $name:el: "Καταγραφή εξωτερικών παραθύρων Εξερεύνησης (beta)"
  $name:es: "Capturar ventanas externas del Explorador (beta)"
  $name:fr: "Capturer les fenêtres externes de l'Explorateur (bêta)"
  $name:hi: "बाहरी एक्सप्लोरर विंडो कैप्चर करें (बीटा)"
  $name:hr: "Hvataj vanjske prozore Istraživača (beta)"
  $name:hu: "Külső Fájlkezelő ablakok elfogása (béta)"
  $name:id: "Tangkap jendela Explorer eksternal (beta)"
  $name:it: "Cattura finestre esterne di Esplora file (beta)"
  $name:ja: "外部のエクスプローラー ウィンドウを検出 (ベータ)"
  $name:ko: "외부 탐색기 창 가로채기 (베타)"
  $name:nl: "Externe Verkenner-vensters opvangen (bèta)"
  $name:pl: "Przechwytuj zewnętrzne okna Eksploratora (beta)"
  $name:pt-BR: "Capturar janelas externas do Explorador (beta)"
  $name:ro: "Capturează ferestrele externe Explorer (beta)"
  $name:ru: "Перехватывать внешние окна Проводника (бета)"
  $name:sv: "Fånga externa Utforskaren-fönster (beta)"
  $name:ta: "வெளிப்புற கோப்பு உலாவி சாளரங்களைக் கைப்பற்று (பீட்டா)"
  $name:th: "ดักจับหน้าต่าง Explorer ภายนอก (เบต้า)"
  $name:tr: "Harici Gezgin pencerelerini yakala (beta)"
  $name:uk: "Перехоплювати зовнішні вікна Провідника (бета)"
  $name:vi: "Bắt cửa sổ Explorer bên ngoài (beta)"
  $name:zh-CN: "捕获外部资源管理器窗口（测试版）"
  $name:zh-TW: "擷取外部檔案總管視窗（測試版）"
  $description: Redirect newly opened File Explorer windows from docks or external launchers into tabs in an existing window. May cause a brief window flash.
  $description:ar: "إعادة توجيه نوافذ مستكشف الملفات المفتوحة من أشرطة Dock أو المشغلات الخارجية إلى علامات تبويب في نافذة موجودة. قد يسبب وميضاً سريعاً للنافذة."
  $description:cs: "Přesměruje nově otevřená okna Průzkumníka z docků nebo externích spouštěčů do karet v existujícím okně. Může způsobit krátké probliknutí okna."
  $description:da: "Omdiriger nyåbnede Stifinder-vinduer fra docks eller eksterne launchers til faner i et eksisterende vindue. Kan give et kort vinduesblink."
  $description:de: "Leitet neu geöffnete Explorer-Fenster von Docks oder externen Startern als Tabs in ein vorhandenes Fenster um. Kann ein kurzes Aufblitzen des Fensters verursachen."
  $description:el: "Ανακατευθύνει νέα παράθυρα Εξερεύνησης από docks ή εξωτερικές εφαρμογές σε καρτέλες υπάρχοντος παραθύρου. Μπορεί να προκαλέσει στιγμιαίο τρεμόπαιγμα."
  $description:es: "Redirige ventanas nuevas del Explorador abiertas desde docks o lanzadores externos a pestañas en una ventana existente. Puede causar un breve destello."
  $description:fr: "Redirige les nouvelles fenêtres de l'Explorateur ouvertes depuis un dock ou un lanceur externe vers des onglets d'une fenêtre existante. Peut provoquer un bref flash."
  $description:hi: "डॉक या बाहरी लॉन्चर से खुली नई फ़ाइल एक्सप्लोरर विंडो को मौजूदा विंडो के टैब में रीडायरेक्ट करता है। इससे विंडो थोड़ी देर के लिए चमक सकती है।"
  $description:hr: "Preusmjerava novo otvorene prozore Istraživača iz dockova ili vanjskih pokretača u kartice postojećeg prozora. Može uzrokovati kratko bljeskanje."
  $description:hu: "A dockokból vagy külső indítókból nyitott új Fájlkezelő ablakokat egy meglévő ablak lapjaira irányítja át. Rövid felvillanást okozhat."
  $description:id: "Mengalihkan jendela File Explorer baru dari dock atau peluncur eksternal ke tab di jendela yang sudah ada. Mungkin menyebabkan kilatan jendela singkat."
  $description:it: "Reindirizza le nuove finestre di Esplora file aperte da dock o launcher esterni in schede di una finestra esistente. Può causare un breve sfarfallio."
  $description:ja: "ドックや外部ランチャーから新しく開かれたエクスプローラー ウィンドウを既存ウィンドウのタブへ移動します。一瞬ウィンドウがちらつく場合があります。"
  $description:ko: "독이나 외부 런처에서 새로 열린 파일 탐색기 창을 기존 창의 탭으로 전환합니다. 창이 잠깐 깜빡일 수 있습니다."
  $description:nl: "Leidt nieuw geopende Verkenner-vensters vanuit docks of externe launchers om naar tabbladen in een bestaand venster. Kan kort flitsen."
  $description:pl: "Przekierowuje nowo otwarte okna Eksploratora z docków lub zewnętrznych programów do kart w istniejącym oknie. Może powodować krótkie mignięcie."
  $description:pt-BR: "Redireciona novas janelas do Explorador abertas por docks ou iniciadores externos para abas em uma janela existente. Pode causar um breve piscar."
  $description:ro: "Redirecționează ferestrele noi Explorer deschise din dock-uri sau lansatoare externe în filele unei ferestre existente. Poate provoca o scurtă sclipire."
  $description:ru: "Перенаправляет новые окна Проводника, открытые из доков или сторонних программ, во вкладки существующего окна. Может вызывать краткое мигание окна."
  $description:sv: "Omdirigerar nyöppnade Utforskaren-fönster från dockor eller externa startprogram till flikar i ett befintligt fönster. Kan orsaka en kort blinkning."
  $description:ta: "டாக்குகள் அல்லது வெளிப்புற செயலிகளிலிருந்து திறக்கப்படும் புதிய கோப்பு உலாவி சாளரங்களை ஏற்கனவே உள்ள சாளரத்தின் தாவல்களாக மாற்றும். சுருக்கமான மின்னல் ஏற்படலாம்."
  $description:th: "เปลี่ยนเส้นทางหน้าต่าง File Explorer ที่เปิดใหม่จาก dock หรือโปรแกรมภายนอกไปยังแท็บในหน้าต่างที่มีอยู่ อาจมีการกะพริบของหน้าต่างสั้นๆ"
  $description:tr: "Dock veya harici başlatıcılardan yeni açılan Dosya Gezgini pencerelerini mevcut penceredeki sekmelere yönlendirir. Pencerede kısa bir parlama olabilir."
  $description:uk: "Переспрямовує нові вікна Провідника, відкриті з доків або сторонніх програм, у вкладки наявного вікна. Може спричиняти коротке миготіння вікна."
  $description:vi: "Chuyển hướng cửa sổ File Explorer mới mở từ dock hoặc trình khởi chạy bên ngoài thành tab trong cửa sổ hiện có. Có thể gây nháy cửa sổ ngắn."
  $description:zh-CN: "将从 Dock 或外部启动器新打开的文件资源管理器窗口重定向到现有窗口的标签页中。可能会导致窗口短暂闪烁。"
  $description:zh-TW: "將從 Dock 或外部啟動器新開啟的檔案總管視窗重新導向至現有視窗的分頁中。可能會導致視窗短暫閃爍。"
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
- openZipAsTab: false
  $name: Open .zip archives in tabs
  $name:ar: "فتح أرشيفات zip في علامات تبويب"
  $name:cs: "Otevírat archivy .zip na kartách"
  $name:da: "Åbn .zip-arkiver i faner"
  $name:de: ".zip-Archive in Tabs öffnen"
  $name:el: "Άνοιγμα αρχείων .zip σε καρτέλες"
  $name:es: "Abrir archivos .zip en pestañas"
  $name:fr: "Ouvrir les archives .zip dans des onglets"
  $name:hi: ".zip आर्काइव टैब में खोलें"
  $name:hr: "Otvaraj .zip arhive u karticama"
  $name:hu: ".zip archívumok megnyitása lapon"
  $name:id: "Buka arsip .zip di tab"
  $name:it: "Apri gli archivi .zip nelle schede"
  $name:ja: ".zip アーカイブをタブで開く"
  $name:ko: ".zip 압축 파일을 탭에서 열기"
  $name:nl: ".zip-archieven in tabbladen openen"
  $name:pl: "Otwieraj archiwa .zip na kartach"
  $name:pt-BR: "Abrir arquivos .zip em abas"
  $name:ro: "Deschide arhivele .zip în file"
  $name:ru: "Открывать архивы .zip во вкладках"
  $name:sv: "Öppna .zip-arkiv i flikar"
  $name:ta: ".zip கோப்புகளைத் தாவல்களில் திறக்கவும்"
  $name:th: "เปิดไฟล์ .zip ในแท็บ"
  $name:tr: ".zip arşivlerini sekmede aç"
  $name:uk: "Відкривати архіви .zip у вкладках"
  $name:vi: "Mở tệp nén .zip trong tab"
  $name:zh-CN: "在标签页中打开 .zip 压缩包"
  $name:zh-TW: "在分頁中開啟 .zip 壓縮檔"
  $description: Treat .zip files like folders so Explorer opens them inside a tab.
  $description:ar: "التعامل مع ملفات zip كمجلدات لفتحها داخل علامة تبويب."
  $description:cs: "Zachází se soubory .zip jako se složkami a otevírá je na kartě."
  $description:da: "Behandl .zip-filer som mapper, så Stifinder åbner dem i en fane."
  $description:de: "Behandelt .zip-Dateien wie Ordner, sodass sie im Tab geöffnet werden."
  $description:el: "Χειρίζεται τα αρχεία .zip ως φακέλους ώστε να ανοίγουν σε καρτέλα."
  $description:es: "Trata los archivos .zip como carpetas para abrirlos en una pestaña."
  $description:fr: "Traite les fichiers .zip comme des dossiers pour les ouvrir dans un onglet."
  $description:hi: ".zip फ़ाइलों को फ़ोल्डर की तरह टैब के अंदर खोलता है।"
  $description:hr: "Tretira .zip datoteke kao mape kako bi se otvarale u kartici."
  $description:hu: "A .zip fájlokat mappaként kezeli, hogy lapon nyíljanak meg."
  $description:id: "Perlakukan file .zip seperti folder agar terbuka di dalam tab."
  $description:it: "Tratta i file .zip come cartelle per aprirli in una scheda."
  $description:ja: ".zip ファイルをフォルダーとして扱い、タブ内で開きます。"
  $description:ko: ".zip 파일을 폴더처럼 취급해 탭 안에서 엽니다."
  $description:nl: "Behandelt .zip-bestanden als mappen zodat ze in een tabblad openen."
  $description:pl: "Traktuje pliki .zip jak foldery, otwierając je na karcie."
  $description:pt-BR: "Trata arquivos .zip como pastas para abri-los dentro de uma aba."
  $description:ro: "Tratează fișierele .zip ca foldere pentru a le deschide într-o filă."
  $description:ru: "Открывает файлы .zip как папки внутри вкладки Проводника."
  $description:sv: "Behandlar .zip-filer som mappar så att de öppnas i en flik."
  $description:ta: ".zip கோப்புகளைக் கோப்புறைகளாகக் கருதி தாவலில் திறக்கும்."
  $description:th: "จัดการไฟล์ .zip เหมือนโฟลเดอร์เพื่อเปิดภายในแท็บ"
  $description:tr: ".zip dosyalarını klasör gibi işleyip sekme içinde açar."
  $description:uk: "Відкриває файли .zip як теки всередині вкладки Провідника."
  $description:vi: "Xử lý tệp .zip như thư mục để mở bên trong tab."
  $description:zh-CN: "将 .zip 文件视为文件夹，在标签页内打开。"
  $description:zh-TW: "將 .zip 檔案視為資料夾，在分頁內開啟。"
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
  $description: Holding Ctrl while double-clicking or middle-clicking forces opening a fresh tab copy even if already open.
  $description:ar: "الضغط على Ctrl أثناء النقر المزدوج أو الأوسط يفتح نسخة تبويب جديدة حتى لو كانت مفتوحة."
  $description:cs: "Podržením Ctrl při dvojkliku nebo středním kliku otevře novou kopii karty i když je již otevřená."
  $description:da: "Holder du Ctrl nede ved dobbeltklik eller midterklik, åbnes en ny fane selvom mappen er åben."
  $description:de: "Mit gedrückter Strg-Taste wird trotz bereits offenem Tab eine neue Kopie geöffnet."
  $description:el: "Κρατώντας Ctrl σε διπλό ή μεσαίο κλικ ανοίγει νέα καρτέλα ακόμα κι αν υπάρχει ήδη."
  $description:es: "Al mantener Ctrl durante doble clic o clic central se abre una nueva pestaña aunque ya esté abierta."
  $description:fr: "Maintenir Ctrl lors d'un double-clic ou clic molette ouvre un nouvel onglet même s'il existe déjà."
  $description:hi: "डबल-क्लिक या मध्य-क्लिक करते समय Ctrl दबाए रखने पर पहले से खुले होने के बावजूद नया टैब खुलता है।"
  $description:hr: "Držanjem Ctrl pri dvokliku ili srednjem kliku otvara novu kopiju kartice čak i ako je već otvorena."
  $description:hu: "Ctrl lenyomásával dupla vagy középső kattintáskor új lapnyitást kényszerít."
  $description:id: "Menahan Ctrl saat klik ganda atau klik tengah membuka salinan tab baru meski sudah terbuka."
  $description:it: "Tenendo premuto Ctrl durante doppio clic o clic centrale apre comunque una nuova scheda."
  $description:ja: "ダブルクリックまたは中クリック時に Ctrl を押していると、既に開いていても新しいタブを開きます。"
  $description:ko: "더블 클릭 또는 가운데 클릭 시 Ctrl을 누르고 있으면 이미 열려 있어도 새 탭으로 엽니다."
  $description:nl: "Door Ctrl ingedrukt te houden wordt altijd een nieuw tabblad geopend, ook als het al open staat."
  $description:pl: "Przytrzymanie Ctrl przy podwójnym lub środkowym kliku otwiera nową kartę mimo istniejącej."
  $description:pt-BR: "Segurar Ctrl no clique duplo ou do meio força abrir uma nova aba mesmo se já estiver aberta."
  $description:ro: "Menținerea Ctrl la dublu clic sau clic mijloc deschide o filă nouă chiar dacă există deja."
  $description:ru: "Удерживание Ctrl при двойном или среднем клике открывает новую копию вкладки даже если она уже открыта."
  $description:sv: "Att hålla Ctrl vid dubbelklick eller mittenklick tvingar fram en ny flik även om den redan är öppen."
  $description:ta: "இரட்டை அல்லது நடுக் கிளிக் செய்யும்போது Ctrl அழுத்திப் பிடித்தால் புதிய தாவலாகத் திறக்கும்."
  $description:th: "กด Ctrl ค้างขณะดับเบิลคลิกหรือคลิกกลางเพื่อเปิดแท็บใหม่แม้เปิดอยู่แล้ว"
  $description:tr: "Çift veya orta tık sırasında Ctrl basılı tutulduğunda sekme zaten açık olsa bile yeni kopya sekme açar."
  $description:uk: "Утримування Ctrl під час подвійного або середнього кліку відкриває нову копію вкладки."
  $description:vi: "Giữ Ctrl khi nhấp đúp hoặc nhấp giữa sẽ mở bản sao tab mới dù đã mở."
  $description:zh-CN: "双击或中键点击时按住 Ctrl，即使文件夹已打开也会强制打开新标签页。"
  $description:zh-TW: "雙擊或中鍵點擊時按住 Ctrl，即使資料夾已開啟也會強制開啟新分頁。"
- enableLogging: false
  $name: Enable debug logging
  $name:ar: "تمكين تسجيل التصحيح"
  $name:cs: "Povolit protokolování ladění"
  $name:da: "Aktivér fejlfindingslogning"
  $name:de: "Debug-Protokollierung aktivieren"
  $name:el: "Ενεργοποίηση καταγραφής σφαλμάτων"
  $name:es: "Habilitar registro de depuración"
  $name:fr: "Activer la journalisation de débogage"
  $name:hi: "डीबग लॉगिंग सक्षम करें"
  $name:hr: "Omogući zapisivanje otklanjanja pogrešaka"
  $name:hu: "Hibakeresési naplózás engedélyezése"
  $name:id: "Aktifkan pencatatan debug"
  $name:it: "Abilita registro di debug"
  $name:ja: "デバッグ ログを有効にする"
  $name:ko: "디버그 로깅 사용"
  $name:nl: "Foutopsporingslogboek inschakelen"
  $name:pl: "Włącz rejestrowanie debugowania"
  $name:pt-BR: "Ativar log de depuração"
  $name:ro: "Activează jurnalizarea de depanare"
  $name:ru: "Включить журнал отладки"
  $name:sv: "Aktivera felsökningsloggning"
  $name:ta: "பிழைத்திருத்தப் பதிவை இயக்கு"
  $name:th: "เปิดใช้งานการบันทึกดีบัก"
  $name:tr: "Hata ayıklama günlüğünü etkinleştir"
  $name:uk: "Увімкнути журнал налагодження"
  $name:vi: "Bật ghi nhật ký gỡ lỗi"
  $name:zh-CN: "启用调试日志"
  $name:zh-TW: "啟用除錯記錄"
  $description: Write diagnostic messages to the Windhawk log output.
  $description:ar: "كتابة رسائل التشخيص إلى سجل مخرجات Windhawk."
  $description:cs: "Zapisuje diagnostické zprávy do výstupu protokolu Windhawk."
  $description:da: "Skriv diagnostiske meddelelser til Windhawk-loggen."
  $description:de: "Schreibt Diagnosemeldungen in das Windhawk-Protokoll."
  $description:el: "Εγγραφή διαγνωστικών μηνυμάτων στο αρχείο καταγραφής του Windhawk."
  $description:es: "Escribe mensajes de diagnóstico en el registro de Windhawk."
  $description:fr: "Écrit des messages de diagnostic dans le journal Windhawk."
  $description:hi: "Windhawk लॉग आउटपुट में निदान संदेश लिखें।"
  $description:hr: "Zapisuje dijagnostičke poruke u izlaz Windhawk dnevnika."
  $description:hu: "Diagnosztikai üzeneteket ír a Windhawk naplókimenetére."
  $description:id: "Tulis pesan diagnostik ke output log Windhawk."
  $description:it: "Scrive i messaggi di diagnostica nel log di Windhawk."
  $description:ja: "診断メッセージを Windhawk のログ出力に書き込みます。"
  $description:ko: "진단 메시지를 Windhawk 로그 출력에 기록합니다."
  $description:nl: "Schrijft diagnostische berichten naar de Windhawk-loguitvoer."
  $description:pl: "Zapisuje komunikaty diagnostyczne w dzienniku Windhawk."
  $description:pt-BR: "Grava mensagens de diagnóstico no log do Windhawk."
  $description:ro: "Scrie mesajele de diagnosticare în jurnalul Windhawk."
  $description:ru: "Записывать диагностические сообщения в журнал Windhawk."
  $description:sv: "Skriver diagnostiska meddelanden till Windhawk-loggen."
  $description:ta: "நோய் கண்டறிதல் செய்திகளை Windhawk பதிவில் எழுதும்."
  $description:th: "เขียนข้อความวินิจฉัยไปยังเอาต์พุตบันทึกของ Windhawk"
  $description:tr: "Tanılama mesajlarını Windhawk günlük çıktısına yazar."
  $description:uk: "Записувати діагностичні повідомлення в журнал Windhawk."
  $description:vi: "Ghi thông báo chẩn đoán vào đầu ra nhật ký của Windhawk."
  $description:zh-CN: "将诊断消息写入 Windhawk 日志输出。"
  $description:zh-TW: "將診斷訊息寫入 Windhawk 記錄輸出。"
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shlobj.h>
#include <exdisp.h>
#include <shlwapi.h>
#include <servprov.h>
#include <uiautomation.h>
#include <string>
#include <vector>
#include <unordered_set>
#include <thread>
#include <atomic>
#include <mutex>
#include <algorithm>
#include <cwctype>

struct ModSettings {
    bool deduplicateTabs = true;
    std::wstring explorerDoubleClickMode = L"deduplicateonly";
    bool reuseHomeTab = true;
    bool shiftOpensNewWindow = true;
    std::wstring targetWindow = L"first";
    bool focusWindow = true;
    bool captureDesktop = true;
    bool doubleClickEmptyToGoUp = false;
    bool includeVirtualFolders = true;
    std::vector<std::wstring> excludedPaths;
    bool excludeSubfolders = false;
    int maxTabsPerWindow = 0;
    bool middleClickNewTab = false;
    bool middleClickOpenInBackground = true;
    bool middleClickCaptureDesktop = false;
    bool middleClickDeduplicate = true;
    bool middleClickUseNativeExplorer = false;
    int pollIntervalMs = 10;
    int pollTimeoutMs = 1500;
    int busyWaitMs = 40;
    bool captureExternalWindows = false;
    bool deduplicateAcrossWindows = false;
    bool preferSameMonitor = false;
    std::wstring pathFilterMode = L"exclude";
    bool openZipAsTab = false;
    bool ctrlBypassDeduplicate = false;
    bool enableLogging = false;
};

static HHOOK g_mouseHook = NULL;
static DWORD g_hookThreadId = 0;
static HANDLE g_hookThread = NULL;
static DWORD g_winEventThreadId = 0;
static HANDLE g_winEventThread = NULL;
static std::mutex g_winEventLifecycleMutex;
static std::atomic<bool> g_isHandling{false};
static std::atomic<bool> g_swallowNextMButtonUp{false};
static std::atomic<bool> g_captureDesktop{true};
static std::atomic<bool> g_middleClickNewTab{false};
static std::atomic<bool> g_middleClickCaptureDesktop{false};
static std::atomic<bool> g_middleClickUseNativeExplorer{false};
static std::atomic<bool> g_shiftOpensNewWindow{true};
static std::atomic<bool> g_captureExternalWindows{false};
static std::atomic<bool> g_openZipAsTab{false};
static std::atomic<bool> g_ctrlBypassDeduplicate{false};
static std::atomic<DWORD> g_allowNewWindowUntilTick{0};
static std::atomic<DWORD> g_lastLButtonUpTick{0};
static std::atomic<bool> g_lButtonDown{false};

static std::mutex g_handledExternalMutex;
static std::unordered_set<HWND> g_handledExternalHwnds;
static std::unordered_set<HWND> g_knownExplorerHwnds;

static std::mutex g_settingsMutex;
static ModSettings g_settings;

static DWORD g_lastClickTime = 0;
static POINT g_lastClickPos = {0, 0};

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

static std::wstring DecodeUrlPath(const std::wstring& url) {
    wchar_t buf[MAX_PATH * 4] = {};
    DWORD size = static_cast<DWORD>(std::size(buf));
    if (SUCCEEDED(PathCreateFromUrlW(url.c_str(), buf, &size, 0))) {
        return std::wstring(buf);
    }
    return url;
}

static std::wstring NormalizePath(const std::wstring& path) {
    if (path.empty()) return L"";
    std::wstring lower = ToLower(path);
    if (lower.find(L"20d04fe0-3aea-1069-a2d8-08002b30309d") != std::wstring::npos ||
        lower == L"shell:mycomputerfolder") {
        return L"mycomputer";
    }
    if (lower.rfind(L"::{", 0) == 0 || lower.rfind(L"shell:", 0) == 0) {
        return lower;
    }
    std::wstring decoded = path;
    if (lower.rfind(L"file:///", 0) == 0) {
        decoded = DecodeUrlPath(path);
    }
    wchar_t full[MAX_PATH * 2] = {};
    if (GetFullPathNameW(decoded.c_str(), static_cast<DWORD>(std::size(full)), full, NULL) > 0) {
        return ToLower(TrimTrailingSlashes(full));
    }
    return ToLower(TrimTrailingSlashes(decoded));
}

static bool IsVirtualShellFolder(const std::wstring& path) {
    if (path.empty()) return false;
    std::wstring lower = ToLower(path);
    return (lower.rfind(L"::{", 0) == 0 || lower.rfind(L"shell:", 0) == 0);
}

static bool IsZipFile(const std::wstring& path) {
    if (path.size() < 4) return false;
    return ToLower(path.substr(path.size() - 4)) == L".zip";
}

static bool IsFolderOrVirtualShellFolder(const std::wstring& path) {
    if (path.empty()) return false;
    if (IsVirtualShellFolder(path)) {
        return true;
    }
    DWORD attr = GetFileAttributesW(path.c_str());
    if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        return true;
    }
    if (g_openZipAsTab.load() && attr != INVALID_FILE_ATTRIBUTES && IsZipFile(path)) {
        return true;
    }
    return false;
}

static bool IsShortcutFile(const std::wstring& path) {
    if (path.size() < 4) return false;
    return ToLower(path.substr(path.size() - 4)) == L".lnk";
}

static std::wstring ResolveShortcutTarget(const std::wstring& lnkPath) {
    if (!IsShortcutFile(lnkPath)) return L"";

    IShellLinkW* pShellLink = NULL;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
                                IID_IShellLinkW, (void**)&pShellLink)) || !pShellLink) {
        return L"";
    }

    std::wstring resolved;
    IPersistFile* pPersistFile = NULL;
    if (SUCCEEDED(pShellLink->QueryInterface(IID_IPersistFile, (void**)&pPersistFile)) && pPersistFile) {
        if (SUCCEEDED(pPersistFile->Load(lnkPath.c_str(), STGM_READ))) {
            wchar_t targetBuf[MAX_PATH * 4] = {};
            if (SUCCEEDED(pShellLink->GetPath(targetBuf, static_cast<int>(std::size(targetBuf)), NULL, SLGP_RAWPATH)) &&
                targetBuf[0] != L'\0') {
                resolved = targetBuf;
            } else if (SUCCEEDED(pShellLink->GetPath(targetBuf, static_cast<int>(std::size(targetBuf)), NULL, SLGP_UNCPRIORITY)) &&
                       targetBuf[0] != L'\0') {
                resolved = targetBuf;
            }

            if (resolved.empty()) {
                PIDLIST_ABSOLUTE pidl = NULL;
                if (SUCCEEDED(pShellLink->GetIDList(&pidl)) && pidl) {
                    PWSTR parsingName = NULL;
                    if (SUCCEEDED(SHGetNameFromIDList(pidl, SIGDN_DESKTOPABSOLUTEPARSING, &parsingName)) && parsingName) {
                        resolved = parsingName;
                        CoTaskMemFree(parsingName);
                    }
                    CoTaskMemFree(pidl);
                }
            }
        }
        pPersistFile->Release();
    }
    pShellLink->Release();

    if (!resolved.empty() && resolved.find(L'%') != std::wstring::npos) {
        wchar_t expanded[MAX_PATH * 4] = {};
        DWORD len = ExpandEnvironmentStringsW(resolved.c_str(), expanded, static_cast<DWORD>(std::size(expanded)));
        if (len > 0 && len < std::size(expanded)) {
            resolved = expanded;
        }
    }

    return resolved;
}

static bool IsPathExcluded(const std::wstring& normalizedPath,
                           const std::vector<std::wstring>& excludedPaths,
                           bool excludeSubfolders) {
    if (normalizedPath.empty()) return false;
    for (const auto& ex : excludedPaths) {
        if (ex.empty()) continue;
        if (normalizedPath == ex) {
            return true;
        }
        if (excludeSubfolders &&
            normalizedPath.size() > ex.size() &&
            normalizedPath.compare(0, ex.size(), ex) == 0 &&
            normalizedPath[ex.size()] == L'\\') {
            return true;
        }
    }
    return false;
}

static std::wstring ConvertToNavigableTarget(const std::wstring& path) {
    std::wstring lower = ToLower(path);
    if (lower.find(L"20d04fe0-3aea-1069-a2d8-08002b30309d") != std::wstring::npos) {
        return L"shell:MyComputerFolder";
    }
    if (lower.rfind(L"::{", 0) == 0) {
        return L"shell:" + path;
    }
    return path;
}

static void LoadSettings() {
    ModSettings s;
    s.deduplicateTabs = Wh_GetIntSetting(L"deduplicateTabs") != 0;

    PCWSTR explorerMode = Wh_GetStringSetting(L"explorerDoubleClickMode");
    if (explorerMode && *explorerMode) {
        s.explorerDoubleClickMode = ToLower(explorerMode);
    }
    Wh_FreeStringSetting(explorerMode);
    if (s.explorerDoubleClickMode != L"newtab") {
        s.explorerDoubleClickMode = L"deduplicateonly";
    }

    s.reuseHomeTab = Wh_GetIntSetting(L"reuseHomeTab") != 0;
    s.shiftOpensNewWindow = Wh_GetIntSetting(L"shiftOpensNewWindow") != 0;

    PCWSTR targetWindow = Wh_GetStringSetting(L"targetWindow");
    if (targetWindow && *targetWindow) {
        s.targetWindow = ToLower(targetWindow);
    }
    Wh_FreeStringSetting(targetWindow);

    if (s.targetWindow != L"lastactive") {
        s.targetWindow = L"first";
    }

    s.focusWindow = Wh_GetIntSetting(L"focusWindow") != 0;
    s.captureDesktop = Wh_GetIntSetting(L"captureDesktop") != 0;
    s.doubleClickEmptyToGoUp = Wh_GetIntSetting(L"doubleClickEmptyToGoUp") != 0;
    s.includeVirtualFolders = Wh_GetIntSetting(L"includeVirtualFolders") != 0;

    for (int i = 0; ; i++) {
        PCWSTR rawPath = Wh_GetStringSetting(L"excludedPaths[%d]", i);
        if (!rawPath || !*rawPath) {
            Wh_FreeStringSetting(rawPath);
            break;
        }
        std::wstring normalized = NormalizePath(rawPath);
        if (!normalized.empty()) {
            s.excludedPaths.push_back(normalized);
        }
        Wh_FreeStringSetting(rawPath);
    }

    s.excludeSubfolders = Wh_GetIntSetting(L"excludeSubfolders") != 0;
    s.maxTabsPerWindow = std::clamp(Wh_GetIntSetting(L"maxTabsPerWindow"), 0, 100);
    s.middleClickNewTab = Wh_GetIntSetting(L"middleClickNewTab") != 0;
    s.middleClickOpenInBackground = Wh_GetIntSetting(L"middleClickOpenInBackground") != 0;
    s.middleClickCaptureDesktop = Wh_GetIntSetting(L"middleClickCaptureDesktop") != 0;
    s.middleClickDeduplicate = Wh_GetIntSetting(L"middleClickDeduplicate") != 0;
    s.middleClickUseNativeExplorer = Wh_GetIntSetting(L"middleClickUseNativeExplorer") != 0;

    s.pollIntervalMs = std::clamp(Wh_GetIntSetting(L"pollIntervalMs"), 1, 200);
    s.pollTimeoutMs = std::clamp(Wh_GetIntSetting(L"pollTimeoutMs"), 100, 5000);
    s.busyWaitMs = std::clamp(Wh_GetIntSetting(L"busyWaitMs"), 0, 500);
    s.captureExternalWindows = Wh_GetIntSetting(L"captureExternalWindows") != 0;
    s.deduplicateAcrossWindows = Wh_GetIntSetting(L"deduplicateAcrossWindows") != 0;
    s.preferSameMonitor = Wh_GetIntSetting(L"preferSameMonitor") != 0;

    PCWSTR filterMode = Wh_GetStringSetting(L"pathFilterMode");
    if (filterMode && *filterMode) {
        s.pathFilterMode = ToLower(filterMode);
    }
    Wh_FreeStringSetting(filterMode);
    if (s.pathFilterMode != L"include") {
        s.pathFilterMode = L"exclude";
    }

    s.openZipAsTab = Wh_GetIntSetting(L"openZipAsTab") != 0;
    s.ctrlBypassDeduplicate = Wh_GetIntSetting(L"ctrlBypassDeduplicate") != 0;
    s.enableLogging = Wh_GetIntSetting(L"enableLogging") != 0;

    g_captureDesktop.store(s.captureDesktop);
    g_middleClickNewTab.store(s.middleClickNewTab);
    g_middleClickCaptureDesktop.store(s.middleClickCaptureDesktop);
    g_middleClickUseNativeExplorer.store(s.middleClickUseNativeExplorer);
    g_shiftOpensNewWindow.store(s.shiftOpensNewWindow);
    g_captureExternalWindows.store(s.captureExternalWindows);
    g_openZipAsTab.store(s.openZipAsTab);
    g_ctrlBypassDeduplicate.store(s.ctrlBypassDeduplicate);
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(s);
    }
}

static bool IsPathBlockedByFilter(const std::wstring& normalizedPath, const ModSettings& settings) {
    bool matches = IsPathExcluded(normalizedPath, settings.excludedPaths, settings.excludeSubfolders);
    if (settings.pathFilterMode == L"include") {
        return !matches;
    }
    return matches;
}

static ModSettings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

static std::wstring GetWindowClassNameStr(HWND hwnd) {
    wchar_t cls[64] = {};
    GetClassNameW(hwnd, cls, 64);
    return cls;
}

static std::wstring BstrToWstring(BSTR b) {
    if (!b) return L"";
    return std::wstring(b, SysStringLen(b));
}

static void NavigateBrowserTo(IWebBrowser2* pBrowser, const std::wstring& navTarget) {
    if (!pBrowser || navTarget.empty()) return;
    VARIANT vUrl, vEmpty;
    VariantInit(&vUrl);
    VariantInit(&vEmpty);
    vUrl.vt = VT_BSTR;
    vUrl.bstrVal = SysAllocString(navTarget.c_str());
    pBrowser->Navigate2(&vUrl, &vEmpty, &vEmpty, &vEmpty, &vEmpty);
    VariantClear(&vUrl);
}

static std::wstring GetSelectedPathFromWebBrowser(IWebBrowser2* pBrowser) {
    if (!pBrowser) return L"";
    IDispatch* pDocDisp = NULL;
    if (FAILED(pBrowser->get_Document(&pDocDisp)) || !pDocDisp) return L"";

    IShellFolderViewDual* pFolderView = NULL;
    HRESULT hr = pDocDisp->QueryInterface(IID_IShellFolderViewDual, (void**)&pFolderView);
    pDocDisp->Release();
    if (FAILED(hr) || !pFolderView) return L"";

    FolderItems* pSelected = NULL;
    hr = pFolderView->SelectedItems(&pSelected);
    pFolderView->Release();
    if (FAILED(hr) || !pSelected) return L"";

    long count = 0;
    std::wstring result;
    if (SUCCEEDED(pSelected->get_Count(&count)) && count == 1) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = 0;
        FolderItem* pItem = NULL;
        if (SUCCEEDED(pSelected->Item(idx, &pItem)) && pItem) {
            BSTR pathBstr = NULL;
            if (SUCCEEDED(pItem->get_Path(&pathBstr)) && pathBstr) {
                result = BstrToWstring(pathBstr);
                SysFreeString(pathBstr);
            }
            pItem->Release();
        }
    }
    pSelected->Release();
    return result;
}

static std::wstring GetItemPathByNameFromWebBrowser(IWebBrowser2* pBrowser, const std::wstring& itemName) {
    if (!pBrowser || itemName.empty()) return L"";
    IDispatch* pDocDisp = NULL;
    if (FAILED(pBrowser->get_Document(&pDocDisp)) || !pDocDisp) return L"";

    IShellFolderViewDual* pFolderView = NULL;
    HRESULT hr = pDocDisp->QueryInterface(IID_IShellFolderViewDual, (void**)&pFolderView);
    pDocDisp->Release();
    if (FAILED(hr) || !pFolderView) return L"";

    Folder* pFolder = NULL;
    hr = pFolderView->get_Folder(&pFolder);
    pFolderView->Release();
    if (FAILED(hr) || !pFolder) return L"";

    std::wstring result;
    BSTR bName = SysAllocString(itemName.c_str());
    FolderItem* pItem = NULL;
    if (bName && SUCCEEDED(pFolder->ParseName(bName, &pItem)) && pItem) {
        BSTR pathBstr = NULL;
        if (SUCCEEDED(pItem->get_Path(&pathBstr)) && pathBstr) {
            result = BstrToWstring(pathBstr);
            SysFreeString(pathBstr);
        }
        pItem->Release();
    }
    if (bName) SysFreeString(bName);
    pFolder->Release();
    return result;
}

static std::wstring GetSelfPathFromWebBrowser(IWebBrowser2* pBrowser) {
    if (!pBrowser) return L"";
    IDispatch* pDocDisp = NULL;
    if (FAILED(pBrowser->get_Document(&pDocDisp)) || !pDocDisp) return L"";

    IShellFolderViewDual* pFolderView = NULL;
    HRESULT hr = pDocDisp->QueryInterface(IID_IShellFolderViewDual, (void**)&pFolderView);
    pDocDisp->Release();
    if (FAILED(hr) || !pFolderView) return L"";

    Folder* pFolder = NULL;
    hr = pFolderView->get_Folder(&pFolder);
    pFolderView->Release();
    if (FAILED(hr) || !pFolder) return L"";

    Folder2* pFolder2 = NULL;
    hr = pFolder->QueryInterface(IID_Folder2, (void**)&pFolder2);
    pFolder->Release();
    if (FAILED(hr) || !pFolder2) return L"";

    FolderItem* pSelf = NULL;
    std::wstring result;
    if (SUCCEEDED(pFolder2->get_Self(&pSelf)) && pSelf) {
        BSTR pathBstr = NULL;
        if (SUCCEEDED(pSelf->get_Path(&pathBstr)) && pathBstr) {
            result = BstrToWstring(pathBstr);
            SysFreeString(pathBstr);
        }
        pSelf->Release();
    }
    pFolder2->Release();
    return result;
}

static bool IsHomeTab(IWebBrowser2* pBrowser) {
    if (!pBrowser) return false;
    BSTR locUrl = NULL, locName = NULL;
    pBrowser->get_LocationURL(&locUrl);
    pBrowser->get_LocationName(&locName);
    std::wstring urlLower = ToLower(BstrToWstring(locUrl));
    std::wstring nameLower = ToLower(BstrToWstring(locName));
    if (locUrl) SysFreeString(locUrl);
    if (locName) SysFreeString(locName);

    std::wstring selfLower = ToLower(GetSelfPathFromWebBrowser(pBrowser));
    if (urlLower.find(L"f874310e-b6b7-47dc-bc84-b9e6b38f5903") != std::wstring::npos ||
        selfLower.find(L"f874310e-b6b7-47dc-bc84-b9e6b38f5903") != std::wstring::npos) {
        return true;
    }
    if (urlLower.empty() && selfLower.empty() &&
        (nameLower == L"giriş" || nameLower == L"home")) {
        return true;
    }
    return false;
}

static HWND GetUniqueTabKey(IWebBrowser2* pBrowser, HWND mainHwnd) {
    if (!pBrowser) return NULL;
    IServiceProvider* pSp = NULL;
    if (FAILED(pBrowser->QueryInterface(IID_IServiceProvider, (void**)&pSp)) || !pSp) {
        return NULL;
    }

    HWND key = NULL;
    IShellBrowser* pSb = NULL;
    if (SUCCEEDED(pSp->QueryService(SID_STopLevelBrowser, IID_IShellBrowser, (void**)&pSb)) && pSb) {
        HWND tabHwnd = NULL;
        if (SUCCEEDED(pSb->GetWindow(&tabHwnd)) && tabHwnd && tabHwnd != mainHwnd) {
            key = tabHwnd;
        } else {
            IShellView* pView = NULL;
            if (SUCCEEDED(pSb->QueryActiveShellView(&pView)) && pView) {
                HWND viewHwnd = NULL;
                if (SUCCEEDED(pView->GetWindow(&viewHwnd)) && viewHwnd) {
                    key = viewHwnd;
                }
                pView->Release();
            }
        }
        pSb->Release();
    }
    pSp->Release();
    return key;
}

static IWebBrowser2* FindBrowserForClick(IShellWindows* pShellWindows, HWND clickedRootHwnd, HWND clickedHwnd) {
    if (!pShellWindows || !clickedRootHwnd || !clickedHwnd) return NULL;
    long count = 0;
    if (FAILED(pShellWindows->get_Count(&count))) return NULL;

    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = i;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                SHANDLE_PTR hwnd = 0;
                if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == clickedRootHwnd) {
                    HWND tabKey = GetUniqueTabKey(pBrowser, clickedRootHwnd);
                    if (tabKey && (tabKey == clickedHwnd || IsChild(tabKey, clickedHwnd))) {
                        pDisp->Release();
                        return pBrowser;
                    }
                }
                pBrowser->Release();
            }
            pDisp->Release();
        }
    }
    return NULL;
}

static IWebBrowser2* FindDesktopBrowser(IShellWindows* pShellWindows) {
    if (!pShellWindows) return NULL;
    VARIANT empty;
    VariantInit(&empty);
    long hwndDesktop = 0;
    IDispatch* pDisp = NULL;
    if (SUCCEEDED(pShellWindows->FindWindowSW(&empty, &empty, SWC_DESKTOP, &hwndDesktop, SWFO_NEEDDISPATCH, &pDisp)) && pDisp) {
        IWebBrowser2* pBrowser = NULL;
        pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser);
        pDisp->Release();
        return pBrowser;
    }
    return NULL;
}

static std::wstring GetSelectedPathForSource(IShellWindows* pShellWindows, HWND clickedRootHwnd, bool isDesktopClick) {
    if (isDesktopClick) {
        IWebBrowser2* pBrowser = FindDesktopBrowser(pShellWindows);
        if (pBrowser) {
            std::wstring path = GetSelectedPathFromWebBrowser(pBrowser);
            pBrowser->Release();
            return path;
        }
        return L"";
    }

    long count = 0;
    if (FAILED(pShellWindows->get_Count(&count))) return L"";

    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = i;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                SHANDLE_PTR hwnd = 0;
                if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == clickedRootHwnd) {
                    std::wstring path = GetSelectedPathFromWebBrowser(pBrowser);
                    pBrowser->Release();
                    pDisp->Release();
                    if (!path.empty()) return path;
                } else {
                    pBrowser->Release();
                }
            }
            pDisp->Release();
        }
    }
    return L"";
}

static std::wstring GetItemNameAtPoint(IUIAutomation* pUia, POINT pt) {
    if (!pUia) return L"";
    IUIAutomationElement* pEl = NULL;
    if (FAILED(pUia->ElementFromPoint(pt, &pEl)) || !pEl) return L"";

    IUIAutomationTreeWalker* pWalker = NULL;
    pUia->get_ControlViewWalker(&pWalker);

    std::wstring result;
    IUIAutomationElement* pCur = pEl;
    pCur->AddRef();

    for (int depth = 0; depth < 4 && pCur; depth++) {
        CONTROLTYPEID ct = 0;
        if (SUCCEEDED(pCur->get_CurrentControlType(&ct)) && ct == UIA_ListItemControlTypeId) {
            BSTR name = NULL;
            if (SUCCEEDED(pCur->get_CurrentName(&name)) && name) {
                result = BstrToWstring(name);
                SysFreeString(name);
            }
            break;
        }
        IUIAutomationElement* pParent = NULL;
        if (pWalker && SUCCEEDED(pWalker->GetParentElement(pCur, &pParent)) && pParent) {
            pCur->Release();
            pCur = pParent;
        } else {
            break;
        }
    }

    if (pCur) pCur->Release();
    if (pWalker) pWalker->Release();
    pEl->Release();
    return result;
}

static HWND GetExistingExplorerHwnd(IShellWindows* pShellWindows, const std::wstring& targetMode,
                                    HWND clickedRootHwnd, bool isDesktopClick,
                                    HWND excludeHwnd = NULL,
                                    bool preferSameMonitor = false,
                                    bool hasRefPt = false,
                                    POINT refPt = {0, 0}) {
    long count = 0;
    if (FAILED(pShellWindows->get_Count(&count))) return NULL;

    HWND firstHwnd = NULL;
    HWND firstSameMonitorHwnd = NULL;
    HMONITOR targetMonitor = NULL;
    if (preferSameMonitor) {
        if (hasRefPt) {
            targetMonitor = MonitorFromPoint(refPt, MONITOR_DEFAULTTONEAREST);
        } else if (clickedRootHwnd) {
            targetMonitor = MonitorFromWindow(clickedRootHwnd, MONITOR_DEFAULTTONEAREST);
        }
    }

    std::unordered_set<HWND> explorerHwnds;
    std::unordered_set<HWND> sameMonitorHwnds;

    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = i;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                BSTR fullName = NULL;
                if (SUCCEEDED(pBrowser->get_FullName(&fullName)) && fullName) {
                    std::wstring fn = ToLower(BstrToWstring(fullName));
                    SysFreeString(fullName);
                    if (fn.size() >= 12 && fn.compare(fn.size() - 12, 12, L"explorer.exe") == 0) {
                        SHANDLE_PTR hwnd = 0;
                        if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && hwnd != 0) {
                            HWND candidate = reinterpret_cast<HWND>(hwnd);
                            if (excludeHwnd && candidate == excludeHwnd) {
                                pBrowser->Release();
                                pDisp->Release();
                                continue;
                            }
                            if (!firstHwnd) {
                                firstHwnd = candidate;
                                if (targetMode == L"first" && !preferSameMonitor) {
                                    pBrowser->Release();
                                    pDisp->Release();
                                    return firstHwnd;
                                }
                            }
                            explorerHwnds.insert(candidate);
                            if (targetMonitor &&
                                MonitorFromWindow(candidate, MONITOR_DEFAULTTONEAREST) == targetMonitor) {
                                if (!firstSameMonitorHwnd) {
                                    firstSameMonitorHwnd = candidate;
                                    if (targetMode == L"first") {
                                        pBrowser->Release();
                                        pDisp->Release();
                                        return firstSameMonitorHwnd;
                                    }
                                }
                                sameMonitorHwnds.insert(candidate);
                            }
                        }
                    }
                }
                pBrowser->Release();
            }
            pDisp->Release();
        }
    }

    if (explorerHwnds.empty()) return NULL;

    const auto& pool = (preferSameMonitor && !sameMonitorHwnds.empty()) ? sameMonitorHwnds : explorerHwnds;
    HWND fallback = (preferSameMonitor && firstSameMonitorHwnd) ? firstSameMonitorHwnd : firstHwnd;

    if (targetMode == L"lastactive") {
        if (!isDesktopClick && clickedRootHwnd && pool.find(clickedRootHwnd) != pool.end()) {
            return clickedRootHwnd;
        }
        for (HWND w = GetTopWindow(NULL); w != NULL; w = GetWindow(w, GW_HWNDNEXT)) {
            if (pool.find(w) != pool.end()) {
                return w;
            }
        }
    }

    return fallback;
}

static bool InvokeNewTabButton(IUIAutomation* pUia, HWND mainHwnd) {
    IUIAutomationElement* pRoot = NULL;
    if (FAILED(pUia->ElementFromHandle(mainHwnd, &pRoot)) || !pRoot) return false;

    VARIANT varAddId;
    VariantInit(&varAddId);
    varAddId.vt = VT_BSTR;
    varAddId.bstrVal = SysAllocString(L"AddButton");

    IUIAutomationCondition* pCond = NULL;
    IUIAutomationElement* pAddBtn = NULL;
    if (SUCCEEDED(pUia->CreatePropertyCondition(UIA_AutomationIdPropertyId, varAddId, &pCond)) && pCond) {
        pRoot->FindFirst(TreeScope_Descendants, pCond, &pAddBtn);
        pCond->Release();
    }
    VariantClear(&varAddId);

    if (!pAddBtn) {
        VARIANT varBtn;
        VariantInit(&varBtn);
        varBtn.vt = VT_I4;
        varBtn.lVal = UIA_ButtonControlTypeId;
        IUIAutomationCondition* pBtnCond = NULL;
        IUIAutomationElementArray* pBtns = NULL;
        if (SUCCEEDED(pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, varBtn, &pBtnCond)) && pBtnCond) {
            if (SUCCEEDED(pRoot->FindAll(TreeScope_Descendants, pBtnCond, &pBtns)) && pBtns) {
                int len = 0;
                pBtns->get_Length(&len);
                for (int i = 0; i < len; i++) {
                    IUIAutomationElement* pEl = NULL;
                    if (SUCCEEDED(pBtns->GetElement(i, &pEl)) && pEl) {
                        BSTR name = NULL, autoId = NULL;
                        pEl->get_CurrentName(&name);
                        pEl->get_CurrentAutomationId(&autoId);
                        std::wstring nameL = ToLower(BstrToWstring(name));
                        std::wstring idL = ToLower(BstrToWstring(autoId));
                        if (name) SysFreeString(name);
                        if (autoId) SysFreeString(autoId);

                        if (nameL.find(L"yeni sekme") != std::wstring::npos ||
                            nameL.find(L"add new tab") != std::wstring::npos ||
                            nameL.find(L"new tab") != std::wstring::npos ||
                            idL.find(L"add") != std::wstring::npos) {
                            pAddBtn = pEl;
                            break;
                        }
                        pEl->Release();
                    }
                }
                pBtns->Release();
            }
            pBtnCond->Release();
        }
    }

    bool invoked = false;
    if (pAddBtn) {
        IUIAutomationInvokePattern* pInvoke = NULL;
        if (SUCCEEDED(pAddBtn->GetCurrentPatternAs(UIA_InvokePatternId, IID_IUIAutomationInvokePattern, (void**)&pInvoke)) && pInvoke) {
            invoked = SUCCEEDED(pInvoke->Invoke());
            pInvoke->Release();
        }
        pAddBtn->Release();
    }
    pRoot->Release();
    return invoked;
}

static bool SelectTabElement(IUIAutomationElement* pTargetTab) {
    if (!pTargetTab) return false;
    bool switched = false;
    IUIAutomationSelectionItemPattern* pSel = NULL;
    if (SUCCEEDED(pTargetTab->GetCurrentPatternAs(UIA_SelectionItemPatternId, IID_IUIAutomationSelectionItemPattern, (void**)&pSel)) && pSel) {
        switched = SUCCEEDED(pSel->Select());
        pSel->Release();
    }
    if (!switched) {
        IUIAutomationInvokePattern* pInv = NULL;
        if (SUCCEEDED(pTargetTab->GetCurrentPatternAs(UIA_InvokePatternId, IID_IUIAutomationInvokePattern, (void**)&pInv)) && pInv) {
            switched = SUCCEEDED(pInv->Invoke());
            pInv->Release();
        }
    }
    if (!switched) {
        switched = SUCCEEDED(pTargetTab->SetFocus());
    }
    return switched;
}

static bool SelectTabByNameOrIndex(IUIAutomation* pUia, HWND mainHwnd, int matchingIndex,
                                   const std::wstring& matchingLocationName, const std::wstring& rawTargetPath) {
    IUIAutomationElement* pRoot = NULL;
    if (FAILED(pUia->ElementFromHandle(mainHwnd, &pRoot)) || !pRoot) return false;

    VARIANT varTab;
    VariantInit(&varTab);
    varTab.vt = VT_I4;
    varTab.lVal = UIA_TabItemControlTypeId;
    IUIAutomationCondition* pTabCond = NULL;
    IUIAutomationElementArray* pTabs = NULL;
    bool switched = false;

    if (SUCCEEDED(pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, varTab, &pTabCond)) && pTabCond) {
        if (SUCCEEDED(pRoot->FindAll(TreeScope_Descendants, pTabCond, &pTabs)) && pTabs) {
            int len = 0;
            pTabs->get_Length(&len);

            std::wstring folderName;
            std::wstring rawLower = ToLower(rawTargetPath);
            if (rawLower.find(L"20d04fe0-3aea-1069-a2d8-08002b30309d") != std::wstring::npos) {
                folderName = L"bu bilgisayar";
            } else if (!rawLower.empty() && rawLower.rfind(L"::{", 0) != 0) {
                std::wstring trimmed = TrimTrailingSlashes(rawTargetPath);
                size_t slash = trimmed.find_last_of(L"\\/");
                folderName = ToLower(slash != std::wstring::npos ? trimmed.substr(slash + 1) : trimmed);
            }

            std::wstring locLower = ToLower(matchingLocationName);
            IUIAutomationElement* pTargetTab = NULL;

            for (int i = 0; i < len && !pTargetTab; i++) {
                IUIAutomationElement* pEl = NULL;
                if (SUCCEEDED(pTabs->GetElement(i, &pEl)) && pEl) {
                    BSTR name = NULL;
                    pEl->get_CurrentName(&name);
                    std::wstring n = ToLower(BstrToWstring(name));
                    if (name) SysFreeString(name);

                    if ((!locLower.empty() && n == locLower) || (!folderName.empty() && n == folderName)) {
                        pTargetTab = pEl;
                        break;
                    }
                    pEl->Release();
                }
            }

            if (!pTargetTab && !folderName.empty()) {
                for (int i = 0; i < len; i++) {
                    IUIAutomationElement* pEl = NULL;
                    if (SUCCEEDED(pTabs->GetElement(i, &pEl)) && pEl) {
                        BSTR name = NULL;
                        pEl->get_CurrentName(&name);
                        std::wstring n = ToLower(BstrToWstring(name));
                        if (name) SysFreeString(name);

                        if (n.rfind(folderName, 0) == 0) {
                            pTargetTab = pEl;
                            break;
                        }
                        pEl->Release();
                    }
                }
            }

            if (!pTargetTab && matchingIndex >= 0 && matchingIndex < len) {
                pTabs->GetElement(matchingIndex, &pTargetTab);
            }

            if (pTargetTab) {
                switched = SelectTabElement(pTargetTab);
                pTargetTab->Release();
            }
            pTabs->Release();
        }
        pTabCond->Release();
    }
    pRoot->Release();
    return switched;
}

static IUIAutomationElement* GetCurrentlySelectedTabElement(IUIAutomation* pUia, HWND mainHwnd) {
    IUIAutomationElement* pRoot = NULL;
    if (FAILED(pUia->ElementFromHandle(mainHwnd, &pRoot)) || !pRoot) return NULL;

    VARIANT varTab;
    VariantInit(&varTab);
    varTab.vt = VT_I4;
    varTab.lVal = UIA_TabItemControlTypeId;
    IUIAutomationCondition* pTabCond = NULL;
    IUIAutomationElementArray* pTabs = NULL;
    IUIAutomationElement* pSelected = NULL;

    if (SUCCEEDED(pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, varTab, &pTabCond)) && pTabCond) {
        if (SUCCEEDED(pRoot->FindAll(TreeScope_Descendants, pTabCond, &pTabs)) && pTabs) {
            int len = 0;
            pTabs->get_Length(&len);
            for (int i = 0; i < len; i++) {
                IUIAutomationElement* pEl = NULL;
                if (SUCCEEDED(pTabs->GetElement(i, &pEl)) && pEl) {
                    IUIAutomationSelectionItemPattern* pSel = NULL;
                    if (SUCCEEDED(pEl->GetCurrentPatternAs(UIA_SelectionItemPatternId, IID_IUIAutomationSelectionItemPattern, (void**)&pSel)) && pSel) {
                        BOOL isSel = FALSE;
                        if (SUCCEEDED(pSel->get_CurrentIsSelected(&isSel)) && isSel) {
                            pSelected = pEl;
                            pSel->Release();
                            break;
                        }
                        pSel->Release();
                    }
                    pEl->Release();
                }
            }
            pTabs->Release();
        }
        pTabCond->Release();
    }
    pRoot->Release();
    return pSelected;
}

static bool SwitchToExistingTab(IShellWindows* pShellWindows, IUIAutomation* pUia, HWND mainHwnd,
                                const std::wstring& normalizedTarget, const std::wstring& rawTargetPath) {
    int matchingIndex = -1;
    std::wstring matchingLocationName;
    int tabIdx = 0;

    long count = 0;
    if (SUCCEEDED(pShellWindows->get_Count(&count))) {
        for (long i = 0; i < count; i++) {
            VARIANT idx;
            VariantInit(&idx);
            idx.vt = VT_I4;
            idx.lVal = i;
            IDispatch* pDisp = NULL;
            if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                IWebBrowser2* pBrowser = NULL;
                if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                    SHANDLE_PTR hwnd = 0;
                    if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == mainHwnd) {
                        BSTR locUrl = NULL, locName = NULL;
                        pBrowser->get_LocationURL(&locUrl);
                        pBrowser->get_LocationName(&locName);
                        std::wstring normUrl = NormalizePath(BstrToWstring(locUrl));
                        std::wstring normSelf = NormalizePath(GetSelfPathFromWebBrowser(pBrowser));
                        std::wstring nameStr = BstrToWstring(locName);
                        if (locUrl) SysFreeString(locUrl);
                        if (locName) SysFreeString(locName);

                        if ((!normUrl.empty() && normUrl == normalizedTarget) ||
                            (!normSelf.empty() && normSelf == normalizedTarget)) {
                            matchingIndex = tabIdx;
                            matchingLocationName = nameStr;
                            pBrowser->Release();
                            pDisp->Release();
                            break;
                        }
                        tabIdx++;
                    }
                    pBrowser->Release();
                }
                pDisp->Release();
            }
        }
    }

    if (matchingIndex < 0) return false;
    return SelectTabByNameOrIndex(pUia, mainHwnd, matchingIndex, matchingLocationName, rawTargetPath);
}

static void ForceForegroundWindow(HWND targetHwnd);

static HWND SwitchToExistingTabAcrossWindows(IShellWindows* pShellWindows, IUIAutomation* pUia,
                                             HWND excludeHwnd,
                                             const std::wstring& normalizedTarget,
                                             const std::wstring& rawTargetPath,
                                             bool focusWindow) {
    long count = 0;
    if (FAILED(pShellWindows->get_Count(&count))) return NULL;

    std::vector<HWND> windows;
    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = i;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                BSTR fullName = NULL;
                if (SUCCEEDED(pBrowser->get_FullName(&fullName)) && fullName) {
                    std::wstring fn = ToLower(BstrToWstring(fullName));
                    SysFreeString(fullName);
                    if (fn.size() >= 12 && fn.compare(fn.size() - 12, 12, L"explorer.exe") == 0) {
                        SHANDLE_PTR hwnd = 0;
                        if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && hwnd != 0) {
                            HWND candidate = reinterpret_cast<HWND>(hwnd);
                            if (candidate != excludeHwnd &&
                                std::find(windows.begin(), windows.end(), candidate) == windows.end()) {
                                windows.push_back(candidate);
                            }
                        }
                    }
                }
                pBrowser->Release();
            }
            pDisp->Release();
        }
    }

    for (HWND w : windows) {
        if (SwitchToExistingTab(pShellWindows, pUia, w, normalizedTarget, rawTargetPath)) {
            if (focusWindow) {
                ForceForegroundWindow(w);
            }
            return w;
        }
    }
    return NULL;
}

static bool ReuseOpenHomeTab(IShellWindows* pShellWindows, IUIAutomation* pUia, HWND mainHwnd,
                             const std::wstring& navTarget, bool switchToTab, bool enableLogging) {
    int tabIdx = 0;
    long count = 0;
    if (FAILED(pShellWindows->get_Count(&count))) return false;

    for (long i = 0; i < count; i++) {
        VARIANT idx;
        VariantInit(&idx);
        idx.vt = VT_I4;
        idx.lVal = i;
        IDispatch* pDisp = NULL;
        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
            IWebBrowser2* pBrowser = NULL;
            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                SHANDLE_PTR hwnd = 0;
                if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == mainHwnd) {
                    if (IsHomeTab(pBrowser)) {
                        BSTR locName = NULL;
                        pBrowser->get_LocationName(&locName);
                        std::wstring nameStr = BstrToWstring(locName);
                        if (locName) SysFreeString(locName);

                        if (enableLogging) {
                            Wh_Log(L"Reusing open Home tab (idx=%d) for: %s", tabIdx, navTarget.c_str());
                        }
                        if (switchToTab) {
                            SelectTabByNameOrIndex(pUia, mainHwnd, tabIdx, nameStr, L"");
                        }
                        NavigateBrowserTo(pBrowser, navTarget);
                        pBrowser->Release();
                        pDisp->Release();
                        return true;
                    }
                    tabIdx++;
                }
                pBrowser->Release();
            }
            pDisp->Release();
        }
    }
    return false;
}

static void NavigateUpOneLevel(IWebBrowser2* pBrowser, bool enableLogging) {
    if (!pBrowser) return;

    std::wstring currentNorm = NormalizePath(GetSelfPathFromWebBrowser(pBrowser));
    if (currentNorm.empty()) {
        if (enableLogging) {
            Wh_Log(L"Cannot go up: current folder path is empty (e.g. Home).");
        }
        return;
    }

    IDispatch* pDocDisp = NULL;
    if (FAILED(pBrowser->get_Document(&pDocDisp)) || !pDocDisp) return;

    IShellFolderViewDual* pFolderView = NULL;
    HRESULT hr = pDocDisp->QueryInterface(IID_IShellFolderViewDual, (void**)&pFolderView);
    pDocDisp->Release();
    if (FAILED(hr) || !pFolderView) return;

    Folder* pFolder = NULL;
    hr = pFolderView->get_Folder(&pFolder);
    pFolderView->Release();
    if (FAILED(hr) || !pFolder) return;

    Folder* pParent = NULL;
    hr = pFolder->get_ParentFolder(&pParent);
    pFolder->Release();
    if (FAILED(hr) || !pParent) return;

    Folder2* pParent2 = NULL;
    hr = pParent->QueryInterface(IID_Folder2, (void**)&pParent2);
    pParent->Release();
    if (FAILED(hr) || !pParent2) return;

    FolderItem* pSelf = NULL;
    std::wstring parentPath;
    if (SUCCEEDED(pParent2->get_Self(&pSelf)) && pSelf) {
        BSTR pathBstr = NULL;
        if (SUCCEEDED(pSelf->get_Path(&pathBstr)) && pathBstr) {
            parentPath = BstrToWstring(pathBstr);
            SysFreeString(pathBstr);
        }
        pSelf->Release();
    }
    pParent2->Release();

    std::wstring parentNorm = NormalizePath(parentPath);
    if (parentPath.empty() || parentNorm == currentNorm) {
        if (enableLogging) {
            Wh_Log(L"Cannot go up further from: %s", currentNorm.c_str());
        }
        return;
    }

    std::wstring navTarget = ConvertToNavigableTarget(parentPath);
    if (enableLogging) {
        Wh_Log(L"Navigating up to parent folder: %s", navTarget.c_str());
    }
    NavigateBrowserTo(pBrowser, navTarget);
}

static void ForceForegroundWindow(HWND targetHwnd) {
    if (!targetHwnd) return;
    if (IsIconic(targetHwnd)) {
        ShowWindow(targetHwnd, SW_RESTORE);
    }

    HWND fgHwnd = GetForegroundWindow();
    DWORD fgThread = fgHwnd ? GetWindowThreadProcessId(fgHwnd, NULL) : 0;
    DWORD curThread = GetCurrentThreadId();
    DWORD targetThread = GetWindowThreadProcessId(targetHwnd, NULL);

    bool attachedFg = false;
    bool attachedTarget = false;
    if (fgThread && fgThread != curThread) {
        attachedFg = AttachThreadInput(curThread, fgThread, TRUE) != 0;
    }
    if (targetThread && targetThread != curThread && targetThread != fgThread) {
        attachedTarget = AttachThreadInput(curThread, targetThread, TRUE) != 0;
    }

    BringWindowToTop(targetHwnd);
    SetForegroundWindow(targetHwnd);
    SetActiveWindow(targetHwnd);

    if (GetForegroundWindow() != targetHwnd) {
        SetWindowPos(targetHwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
        SetWindowPos(targetHwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
        SetForegroundWindow(targetHwnd);
    }

    if (attachedTarget) AttachThreadInput(curThread, targetThread, FALSE);
    if (attachedFg) AttachThreadInput(curThread, fgThread, FALSE);
}

static void LaunchNewExplorerWindow(IShellWindows* pShellWindows, const std::wstring& navTarget,
                                    bool focusNewWindow, const ModSettings& settings) {
    std::unordered_set<HWND> existingWindows;
    if (focusNewWindow && pShellWindows) {
        long count = 0;
        if (SUCCEEDED(pShellWindows->get_Count(&count))) {
            for (long i = 0; i < count; i++) {
                VARIANT idx;
                VariantInit(&idx);
                idx.vt = VT_I4;
                idx.lVal = i;
                IDispatch* pDisp = NULL;
                if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                    IWebBrowser2* pBrowser = NULL;
                    if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                        SHANDLE_PTR hwnd = 0;
                        if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && hwnd != 0) {
                            existingWindows.insert(reinterpret_cast<HWND>(hwnd));
                        }
                        pBrowser->Release();
                    }
                    pDisp->Release();
                }
            }
        }
    }

    if (focusNewWindow) {
        AllowSetForegroundWindow(ASFW_ANY);
    }
    g_allowNewWindowUntilTick.store(GetTickCount() + 2500);
    ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);

    if (!focusNewWindow || !pShellWindows) return;

    const int pollStepMs = 5;
    const int maxAttempts = 240; // max 1200 ms, returns immediately once found
    for (int attempt = 0; attempt < maxAttempts; attempt++) {
        Sleep(pollStepMs);
        HWND newHwnd = NULL;
        long count = 0;
        if (SUCCEEDED(pShellWindows->get_Count(&count))) {
            for (long i = 0; i < count; i++) {
                VARIANT idx;
                VariantInit(&idx);
                idx.vt = VT_I4;
                idx.lVal = i;
                IDispatch* pDisp = NULL;
                if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                    IWebBrowser2* pBrowser = NULL;
                    if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                        SHANDLE_PTR hwnd = 0;
                        if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && hwnd != 0) {
                            HWND candidate = reinterpret_cast<HWND>(hwnd);
                            if (existingWindows.find(candidate) == existingWindows.end()) {
                                newHwnd = candidate;
                                pBrowser->Release();
                                pDisp->Release();
                                break;
                            }
                        }
                        pBrowser->Release();
                    }
                    pDisp->Release();
                }
            }
        }
        if (newHwnd) {
            ForceForegroundWindow(newHwnd);
            if (settings.enableLogging) {
                Wh_Log(L"Focused new Explorer window HWND: %p (fg=%p)", newHwnd, GetForegroundWindow());
            }
            return;
        }
    }
}

static void OpenFolderInTabOrWindow(IShellWindows* pShellWindows, IUIAutomation* pUia,
                                    const ModSettings& settings, HWND clickedRootHwnd,
                                    bool isDesktopClick, const std::wstring& rawInputPath,
                                    bool isMiddleClick, bool shiftHeld,
                                    IWebBrowser2* pClickedBrowser,
                                    HWND excludeHwnd = NULL,
                                    bool ctrlHeld = false,
                                    bool hasRefPt = false,
                                    POINT refPt = {0, 0}) {
    std::wstring rawTargetPath = rawInputPath;
    if (IsShortcutFile(rawInputPath)) {
        std::wstring resolved = ResolveShortcutTarget(rawInputPath);
        if (!resolved.empty() && IsFolderOrVirtualShellFolder(resolved)) {
            if (settings.enableLogging) {
                Wh_Log(L"Resolved shortcut: %s -> %s", rawInputPath.c_str(), resolved.c_str());
            }
            rawTargetPath = resolved;
        } else {
            if (!isMiddleClick) {
                ShellExecuteW(NULL, L"open", rawInputPath.c_str(), NULL, NULL, SW_SHOWNORMAL);
            }
            return;
        }
    }

    bool isVirtual = IsVirtualShellFolder(rawTargetPath);
    std::wstring navTarget = ConvertToNavigableTarget(rawTargetPath);
    std::wstring normalizedTarget = NormalizePath(rawTargetPath);
    bool openInBackground = isMiddleClick && settings.middleClickOpenInBackground;
    bool focusNewWindow = settings.focusWindow && !openInBackground;

    if (!IsFolderOrVirtualShellFolder(rawTargetPath)) {
        if (!isMiddleClick) {
            DWORD attr = GetFileAttributesW(rawTargetPath.c_str());
            if (attr != INVALID_FILE_ATTRIBUTES && ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0)) {
                ShellExecuteW(NULL, L"open", rawTargetPath.c_str(), NULL, NULL, SW_SHOWNORMAL);
            }
        }
        return;
    }

    if (shiftHeld && settings.shiftOpensNewWindow) {
        if (settings.enableLogging) {
            Wh_Log(L"Shift held; opening in new window: %s", rawTargetPath.c_str());
        }
        LaunchNewExplorerWindow(pShellWindows, navTarget, focusNewWindow, settings);
        return;
    }

    if (isVirtual && !settings.includeVirtualFolders) {
        if (settings.enableLogging) {
            Wh_Log(L"Skipping virtual folder due to settings: %s", rawTargetPath.c_str());
        }
        LaunchNewExplorerWindow(pShellWindows, navTarget, focusNewWindow, settings);
        return;
    }

    if (IsPathBlockedByFilter(normalizedTarget, settings)) {
        if (settings.enableLogging) {
            Wh_Log(L"Path blocked by filter (mode=%s); opening in new window: %s",
                   settings.pathFilterMode.c_str(), rawTargetPath.c_str());
        }
        LaunchNewExplorerWindow(pShellWindows, navTarget, focusNewWindow, settings);
        return;
    }

    HWND mainHwnd = GetExistingExplorerHwnd(pShellWindows, settings.targetWindow, clickedRootHwnd,
                                            isDesktopClick, excludeHwnd, settings.preferSameMonitor,
                                            hasRefPt, refPt);
    if (!mainHwnd) {
        if (settings.enableLogging) {
            Wh_Log(L"No existing Explorer window found; opening new window.");
        }
        LaunchNewExplorerWindow(pShellWindows, navTarget, focusNewWindow, settings);
        return;
    }

    if (settings.enableLogging) {
        Wh_Log(L"Target Explorer HWND: %p (mode=%s, middle=%d, sameMon=%d)",
               mainHwnd, settings.targetWindow.c_str(), isMiddleClick ? 1 : 0,
               settings.preferSameMonitor ? 1 : 0);
    }

    bool bypassDedup = ctrlHeld && settings.ctrlBypassDeduplicate;
    bool deduplicate = !bypassDedup && (isMiddleClick ? settings.middleClickDeduplicate : settings.deduplicateTabs);

    if (deduplicate && settings.deduplicateAcrossWindows) {
        HWND matchedWin = SwitchToExistingTabAcrossWindows(pShellWindows, pUia, excludeHwnd,
                                                           normalizedTarget, rawTargetPath,
                                                           settings.focusWindow && !openInBackground);
        if (matchedWin) {
            if (settings.enableLogging) {
                Wh_Log(L"Switched to existing tab across windows (hwnd=%p) for: %s",
                       matchedWin, normalizedTarget.c_str());
            }
            return;
        }
    }

    if (settings.focusWindow && !openInBackground) {
        ShowWindow(mainHwnd, SW_RESTORE);
        SetForegroundWindow(mainHwnd);
        Sleep(15);
    }

    if (deduplicate && !settings.deduplicateAcrossWindows &&
        SwitchToExistingTab(pShellWindows, pUia, mainHwnd, normalizedTarget, rawTargetPath)) {
        if (settings.enableLogging) {
            Wh_Log(L"Switched to existing tab for: %s", normalizedTarget.c_str());
        }
        return;
    }

    if (!isDesktopClick && !isMiddleClick &&
        settings.explorerDoubleClickMode == L"deduplicateonly" &&
        pClickedBrowser) {
        if (settings.enableLogging) {
            Wh_Log(L"Navigating current tab in-place to: %s", navTarget.c_str());
        }
        NavigateBrowserTo(pClickedBrowser, navTarget);
        return;
    }

    if (!openInBackground && settings.reuseHomeTab &&
        ReuseOpenHomeTab(pShellWindows, pUia, mainHwnd, navTarget, true, settings.enableLogging)) {
        return;
    }

    std::unordered_set<HWND> existingTabKeys;
    int beforeCount = 0;

    long count = 0;
    if (SUCCEEDED(pShellWindows->get_Count(&count))) {
        for (long i = 0; i < count; i++) {
            VARIANT idx;
            VariantInit(&idx);
            idx.vt = VT_I4;
            idx.lVal = i;
            IDispatch* pDisp = NULL;
            if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                IWebBrowser2* pBrowser = NULL;
                if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                    SHANDLE_PTR hwnd = 0;
                    if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == mainHwnd) {
                        beforeCount++;
                        HWND tabKey = GetUniqueTabKey(pBrowser, mainHwnd);
                        if (tabKey) {
                            existingTabKeys.insert(tabKey);
                        }
                    }
                    pBrowser->Release();
                }
                pDisp->Release();
            }
        }
    }

    if (settings.maxTabsPerWindow > 0 && beforeCount >= settings.maxTabsPerWindow) {
        if (settings.enableLogging) {
            Wh_Log(L"Max tabs reached (%d >= %d); opening in new window.", beforeCount, settings.maxTabsPerWindow);
        }
        g_allowNewWindowUntilTick.store(GetTickCount() + 2500);
        ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);
        return;
    }

    IUIAutomationElement* pPrevSelectedTab = NULL;
    if (openInBackground) {
        pPrevSelectedTab = GetCurrentlySelectedTabElement(pUia, mainHwnd);
    }

    if (!InvokeNewTabButton(pUia, mainHwnd)) {
        if (pPrevSelectedTab) pPrevSelectedTab->Release();
        if (settings.enableLogging) {
            Wh_Log(L"Failed to invoke New Tab button; falling back to new window.");
        }
        g_allowNewWindowUntilTick.store(GetTickCount() + 2500);
        ShellExecuteW(NULL, L"open", L"explorer.exe", (L"\"" + navTarget + L"\"").c_str(), NULL, SW_SHOWNORMAL);
        return;
    }

    int maxAttempts = std::max(1, settings.pollTimeoutMs / settings.pollIntervalMs);
    IWebBrowser2* pNewTab = NULL;

    for (int attempt = 0; attempt < maxAttempts && !pNewTab; attempt++) {
        Sleep(settings.pollIntervalMs);
        int currentCount = 0;
        IWebBrowser2* pLastCandidate = NULL;

        if (SUCCEEDED(pShellWindows->get_Count(&count))) {
            for (long i = 0; i < count; i++) {
                VARIANT idx;
                VariantInit(&idx);
                idx.vt = VT_I4;
                idx.lVal = i;
                IDispatch* pDisp = NULL;
                if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                    IWebBrowser2* pBrowser = NULL;
                    if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                        SHANDLE_PTR hwnd = 0;
                        if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == mainHwnd) {
                            currentCount++;
                            HWND tabKey = GetUniqueTabKey(pBrowser, mainHwnd);
                            if (tabKey && existingTabKeys.find(tabKey) == existingTabKeys.end()) {
                                if (pNewTab) pNewTab->Release();
                                pNewTab = pBrowser;
                                pNewTab->AddRef();
                            } else if (!tabKey && currentCount > beforeCount) {
                                if (pLastCandidate) pLastCandidate->Release();
                                pLastCandidate = pBrowser;
                                pLastCandidate->AddRef();
                            }
                        }
                        pBrowser->Release();
                    }
                    pDisp->Release();
                }
            }
        }

        if (!pNewTab && currentCount > beforeCount && pLastCandidate) {
            pNewTab = pLastCandidate;
            pLastCandidate = NULL;
        }
        if (pLastCandidate) pLastCandidate->Release();
    }

    if (pNewTab) {
        if (openInBackground && pPrevSelectedTab) {
            SelectTabElement(pPrevSelectedTab);
        }
        if (settings.busyWaitMs > 0) {
            const int waitStep = 10;
            int maxWaitSteps = (settings.busyWaitMs + waitStep - 1) / waitStep;
            for (int w = 0; w < maxWaitSteps; w++) {
                VARIANT_BOOL busy = VARIANT_FALSE;
                if (SUCCEEDED(pNewTab->get_Busy(&busy)) && busy == VARIANT_FALSE) {
                    break;
                }
                Sleep(waitStep);
            }
        }
        if (settings.enableLogging) {
            Wh_Log(L"Navigating new tab to: %s", navTarget.c_str());
        }
        NavigateBrowserTo(pNewTab, navTarget);
        pNewTab->Release();
    } else if (settings.enableLogging) {
        Wh_Log(L"Timed out waiting for new tab (beforeCount=%d, timeout=%dms).",
               beforeCount, settings.pollTimeoutMs);
    }

    if (pPrevSelectedTab) pPrevSelectedTab->Release();
}

static void ProcessDoubleClick(HWND clickedRootHwnd, HWND clickedHwnd, POINT clickPt,
                               bool isDesktopClick, bool shiftHeld, bool ctrlHeld) {
    ModSettings settings = GetSettings();
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    IShellWindows* pShellWindows = NULL;
    IUIAutomation* pUia = NULL;

    if (SUCCEEDED(CoCreateInstance(CLSID_ShellWindows, NULL, CLSCTX_ALL, IID_IShellWindows, (void**)&pShellWindows)) && pShellWindows) {
        IWebBrowser2* pClickedBrowser = NULL;
        std::wstring rawTargetPath;

        if (!isDesktopClick) {
            pClickedBrowser = FindBrowserForClick(pShellWindows, clickedRootHwnd, clickedHwnd);
            if (pClickedBrowser) {
                rawTargetPath = GetSelectedPathFromWebBrowser(pClickedBrowser);
            } else {
                rawTargetPath = GetSelectedPathForSource(pShellWindows, clickedRootHwnd, false);
            }
        } else {
            rawTargetPath = GetSelectedPathForSource(pShellWindows, clickedRootHwnd, true);
        }

        if (rawTargetPath.empty()) {
            if (!isDesktopClick && settings.doubleClickEmptyToGoUp && pClickedBrowser) {
                NavigateUpOneLevel(pClickedBrowser, settings.enableLogging);
            }
        } else if (SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, NULL, CLSCTX_INPROC_SERVER, IID_IUIAutomation, (void**)&pUia)) && pUia) {
            if (settings.enableLogging) {
                Wh_Log(L"Double-click target: %s (desktop=%d, shift=%d, ctrl=%d)",
                       rawTargetPath.c_str(), isDesktopClick ? 1 : 0,
                       shiftHeld ? 1 : 0, ctrlHeld ? 1 : 0);
            }
            OpenFolderInTabOrWindow(pShellWindows, pUia, settings, clickedRootHwnd, isDesktopClick,
                                    rawTargetPath, false, shiftHeld, pClickedBrowser,
                                    NULL, ctrlHeld, true, clickPt);
            pUia->Release();
        }

        if (pClickedBrowser) {
            pClickedBrowser->Release();
        }
        pShellWindows->Release();
    }

    CoUninitialize();
    Sleep(80);
    g_isHandling.store(false);
}

static void ProcessMiddleClick(HWND clickedRootHwnd, HWND clickedHwnd, POINT clickPt,
                               bool isDesktopClick, bool ctrlHeld) {
    ModSettings settings = GetSettings();
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    IShellWindows* pShellWindows = NULL;
    IUIAutomation* pUia = NULL;

    if (SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, NULL, CLSCTX_INPROC_SERVER, IID_IUIAutomation, (void**)&pUia)) && pUia) {
        std::wstring itemName = GetItemNameAtPoint(pUia, clickPt);
        if (!itemName.empty()) {
            if (SUCCEEDED(CoCreateInstance(CLSID_ShellWindows, NULL, CLSCTX_ALL, IID_IShellWindows, (void**)&pShellWindows)) && pShellWindows) {
                IWebBrowser2* pSourceBrowser = isDesktopClick
                    ? FindDesktopBrowser(pShellWindows)
                    : FindBrowserForClick(pShellWindows, clickedRootHwnd, clickedHwnd);

                if (pSourceBrowser) {
                    std::wstring rawTargetPath = GetItemPathByNameFromWebBrowser(pSourceBrowser, itemName);
                    pSourceBrowser->Release();

                    if (!rawTargetPath.empty() &&
                        (IsFolderOrVirtualShellFolder(rawTargetPath) || IsShortcutFile(rawTargetPath))) {
                        if (settings.enableLogging) {
                            Wh_Log(L"Middle-click target: %s (desktop=%d, ctrl=%d)",
                                   rawTargetPath.c_str(), isDesktopClick ? 1 : 0, ctrlHeld ? 1 : 0);
                        }
                        OpenFolderInTabOrWindow(pShellWindows, pUia, settings, clickedRootHwnd, isDesktopClick,
                                                rawTargetPath, true, false, NULL,
                                                NULL, ctrlHeld, true, clickPt);
                    }
                }
                pShellWindows->Release();
            }
        }
        pUia->Release();
    }

    CoUninitialize();
    Sleep(80);
    g_isHandling.store(false);
}

static LRESULT CALLBACK MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0) {
        if (wParam == WM_LBUTTONDOWN) {
            g_lButtonDown.store(true);
        } else if (wParam == WM_LBUTTONUP) {
            g_lButtonDown.store(false);
            g_lastLButtonUpTick.store(GetTickCount());
        } else if (wParam == WM_MBUTTONUP && g_swallowNextMButtonUp.exchange(false)) {
            return 1;
        }
    }
    if (nCode >= 0 && !g_isHandling.load()) {
        MSLLHOOKSTRUCT* pStruct = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);

        if (wParam == WM_MBUTTONDOWN && g_middleClickNewTab.load()) {
            HWND hwnd = WindowFromPoint(pStruct->pt);
            std::wstring cls = GetWindowClassNameStr(hwnd);
            if (cls == L"SysListView32" || cls == L"DirectUIHWND") {
                HWND rootHwnd = GetAncestor(hwnd, GA_ROOT);
                std::wstring rootCls = GetWindowClassNameStr(rootHwnd);
                if (rootCls == L"CabinetWClass" || rootCls == L"Progman" || rootCls == L"WorkerW") {
                    bool isDesktopClick = (rootCls == L"Progman" || rootCls == L"WorkerW");
                    if (!isDesktopClick && g_middleClickUseNativeExplorer.load()) {
                        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
                    }
                    if (!isDesktopClick || g_middleClickCaptureDesktop.load()) {
                        bool ctrlHeld = g_ctrlBypassDeduplicate.load() && ((GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0);
                        g_isHandling.store(true);
                        g_swallowNextMButtonUp.store(true);
                        std::thread(ProcessMiddleClick, rootHwnd, hwnd, pStruct->pt, isDesktopClick, ctrlHeld).detach();
                        return 1;
                    }
                }
            }
        } else if (wParam == WM_LBUTTONDOWN) {
            DWORD now = GetTickCount();
            UINT dblTime = GetDoubleClickTime();
            int dx = abs(pStruct->pt.x - g_lastClickPos.x);
            int dy = abs(pStruct->pt.y - g_lastClickPos.y);

            if ((now - g_lastClickTime) <= dblTime && dx <= 4 && dy <= 4) {
                g_lastClickTime = 0;
                HWND hwnd = WindowFromPoint(pStruct->pt);
                std::wstring cls = GetWindowClassNameStr(hwnd);

                if (cls == L"SysListView32" || cls == L"DirectUIHWND") {
                    HWND rootHwnd = GetAncestor(hwnd, GA_ROOT);
                    std::wstring rootCls = GetWindowClassNameStr(rootHwnd);

                    if (rootCls == L"CabinetWClass" || rootCls == L"Progman" || rootCls == L"WorkerW") {
                        bool isDesktopClick = (rootCls == L"Progman" || rootCls == L"WorkerW");
                        if (isDesktopClick && !g_captureDesktop.load()) {
                            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
                        }
                        bool shiftHeld = g_shiftOpensNewWindow.load() && ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0);
                        bool ctrlHeld = g_ctrlBypassDeduplicate.load() && ((GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0);
                        g_isHandling.store(true);
                        std::thread(ProcessDoubleClick, rootHwnd, hwnd, pStruct->pt, isDesktopClick, shiftHeld, ctrlHeld).detach();
                        return 1;
                    }
                }
            } else {
                g_lastClickTime = now;
                g_lastClickPos = pStruct->pt;
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

static bool HasOtherExplorerWindow(HWND excludeHwnd) {
    HWND w = NULL;
    while ((w = FindWindowExW(NULL, w, L"CabinetWClass", NULL)) != NULL) {
        if (w != excludeHwnd && IsWindowVisible(w)) {
            return true;
        }
    }
    return false;
}

static void RestoreExternalWindow(HWND hwnd, bool focusWindow) {
    if (!IsWindow(hwnd)) return;
    ShowWindow(hwnd, SW_SHOW);
    if (focusWindow) {
        ForceForegroundWindow(hwnd);
    }
}

static void ProcessExternalExplorerWindow(HWND newHwnd) {
    ModSettings settings = GetSettings();
    bool shiftHeld = settings.shiftOpensNewWindow && ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0);
    DWORD nowTick = GetTickCount();
    DWORD lastUp = g_lastLButtonUpTick.load();
    bool looksLikeDraggedTab = g_lButtonDown.load() || (lastUp != 0 && (nowTick - lastUp) < 350);

    if (shiftHeld || looksLikeDraggedTab) {
        if (settings.enableLogging && looksLikeDraggedTab) {
            Wh_Log(L"Ignoring probable dragged-tab Explorer window %p", newHwnd);
        }
        RestoreExternalWindow(newHwnd, settings.focusWindow);
        std::lock_guard<std::mutex> lock(g_handledExternalMutex);
        g_handledExternalHwnds.erase(newHwnd);
        return;
    }

    POINT cursorPt = {0, 0};
    bool hasCursorPt = GetCursorPos(&cursorPt) != 0;

    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    bool redirected = false;

    IShellWindows* pShellWindows = NULL;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellWindows, NULL, CLSCTX_ALL, IID_IShellWindows, (void**)&pShellWindows)) && pShellWindows) {
        std::wstring rawTargetPath;
        bool isHome = false;
        int tabsInNewWindow = 0;
        bool foundWindow = false;

        int elapsedMs = 0;
        int attempt = 0;
        while (elapsedMs < 800 && IsWindow(newHwnd)) {
            tabsInNewWindow = 0;
            foundWindow = false;
            rawTargetPath.clear();
            isHome = false;

            long count = 0;
            if (SUCCEEDED(pShellWindows->get_Count(&count))) {
                for (long i = 0; i < count; i++) {
                    VARIANT idx;
                    VariantInit(&idx);
                    idx.vt = VT_I4;
                    idx.lVal = i;
                    IDispatch* pDisp = NULL;
                    if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                        IWebBrowser2* pBrowser = NULL;
                        if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                            SHANDLE_PTR hwnd = 0;
                            if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == newHwnd) {
                                foundWindow = true;
                                tabsInNewWindow++;
                                if (tabsInNewWindow == 1) {
                                    if (IsHomeTab(pBrowser)) {
                                        isHome = true;
                                    } else {
                                        std::wstring selfPath = GetSelfPathFromWebBrowser(pBrowser);
                                        if (!selfPath.empty()) {
                                            rawTargetPath = selfPath;
                                        } else {
                                            BSTR locUrl = NULL;
                                            if (SUCCEEDED(pBrowser->get_LocationURL(&locUrl)) && locUrl) {
                                                std::wstring url = BstrToWstring(locUrl);
                                                SysFreeString(locUrl);
                                                if (!url.empty()) {
                                                    rawTargetPath = url;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            pBrowser->Release();
                        }
                        pDisp->Release();
                    }
                }
            }

            if (foundWindow && (tabsInNewWindow > 1 || isHome || !rawTargetPath.empty())) {
                break;
            }
            int stepMs = (attempt < 30) ? 3 : 10;
            Sleep(stepMs);
            elapsedMs += stepMs;
            attempt++;
        }

        if (foundWindow && tabsInNewWindow == 1 && !isHome && !rawTargetPath.empty()) {
            bool isVirtual = IsVirtualShellFolder(rawTargetPath);
            std::wstring normalizedTarget = NormalizePath(rawTargetPath);
            HWND targetHwnd = GetExistingExplorerHwnd(pShellWindows, settings.targetWindow, NULL, true,
                                                      newHwnd, settings.preferSameMonitor, hasCursorPt, cursorPt);

            bool shouldRedirect = targetHwnd != NULL &&
                                  IsFolderOrVirtualShellFolder(rawTargetPath) &&
                                  (!isVirtual || settings.includeVirtualFolders) &&
                                  !IsPathBlockedByFilter(normalizedTarget, settings);

            if (shouldRedirect && settings.maxTabsPerWindow > 0) {
                int targetTabs = 0;
                long count = 0;
                if (SUCCEEDED(pShellWindows->get_Count(&count))) {
                    for (long i = 0; i < count; i++) {
                        VARIANT idx;
                        VariantInit(&idx);
                        idx.vt = VT_I4;
                        idx.lVal = i;
                        IDispatch* pDisp = NULL;
                        if (SUCCEEDED(pShellWindows->Item(idx, &pDisp)) && pDisp) {
                            IWebBrowser2* pBrowser = NULL;
                            if (SUCCEEDED(pDisp->QueryInterface(IID_IWebBrowser2, (void**)&pBrowser)) && pBrowser) {
                                SHANDLE_PTR hwnd = 0;
                                if (SUCCEEDED(pBrowser->get_HWND(&hwnd)) && reinterpret_cast<HWND>(hwnd) == targetHwnd) {
                                    targetTabs++;
                                }
                                pBrowser->Release();
                            }
                            pDisp->Release();
                        }
                    }
                }
                if (targetTabs >= settings.maxTabsPerWindow) {
                    shouldRedirect = false;
                }
            }

            if (shouldRedirect) {
                IUIAutomation* pUia = NULL;
                if (SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, NULL, CLSCTX_INPROC_SERVER, IID_IUIAutomation, (void**)&pUia)) && pUia) {
                    if (settings.enableLogging) {
                        Wh_Log(L"Redirecting external Explorer window %p (%s) into tab on %p",
                               newHwnd, rawTargetPath.c_str(), targetHwnd);
                    }
                    PostMessageW(newHwnd, WM_CLOSE, 0, 0);
                    redirected = true;
                    OpenFolderInTabOrWindow(pShellWindows, pUia, settings, NULL, true,
                                            rawTargetPath, false, false, NULL, newHwnd,
                                            false, hasCursorPt, cursorPt);
                    pUia->Release();
                }
            }
        }
        pShellWindows->Release();
    }

    if (!redirected) {
        RestoreExternalWindow(newHwnd, settings.focusWindow);
    }

    CoUninitialize();
    Sleep(80);
    {
        std::lock_guard<std::mutex> lock(g_handledExternalMutex);
        g_handledExternalHwnds.erase(newHwnd);
    }
}

static void SeedKnownExplorerWindows() {
    std::lock_guard<std::mutex> lock(g_handledExternalMutex);
    g_knownExplorerHwnds.clear();
    HWND w = NULL;
    while ((w = FindWindowExW(NULL, w, L"CabinetWClass", NULL)) != NULL) {
        g_knownExplorerHwnds.insert(w);
    }
}

static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                  LONG idObject, LONG idChild, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) {
        return;
    }
    if (event == EVENT_OBJECT_DESTROY) {
        std::lock_guard<std::mutex> lock(g_handledExternalMutex);
        g_knownExplorerHwnds.erase(hwnd);
        g_handledExternalHwnds.erase(hwnd);
        return;
    }
    if (event != EVENT_OBJECT_SHOW || !g_captureExternalWindows.load()) {
        return;
    }
    if (GetWindowClassNameStr(hwnd) != L"CabinetWClass") {
        return;
    }
    if (GetAncestor(hwnd, GA_ROOT) != hwnd) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_handledExternalMutex);
        if (g_knownExplorerHwnds.find(hwnd) != g_knownExplorerHwnds.end() ||
            g_handledExternalHwnds.find(hwnd) != g_handledExternalHwnds.end()) {
            return;
        }
        g_knownExplorerHwnds.insert(hwnd);
    }
    if (g_isHandling.load()) {
        return;
    }
    DWORD allowUntil = g_allowNewWindowUntilTick.load();
    if (allowUntil != 0 && static_cast<LONG>(GetTickCount() - allowUntil) < 0) {
        return;
    }
    if (!HasOtherExplorerWindow(hwnd)) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_handledExternalMutex);
        g_handledExternalHwnds.insert(hwnd);
    }

    ShowWindowAsync(hwnd, SW_HIDE);
    std::thread(ProcessExternalExplorerWindow, hwnd).detach();
}

static DWORD WINAPI WinEventThreadProc(LPVOID) {
    SeedKnownExplorerWindows();
    HWINEVENTHOOK hDestroyShowHook = SetWinEventHook(
        EVENT_OBJECT_DESTROY, EVENT_OBJECT_SHOW, NULL,
        WinEventProc, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNTHREAD);
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (hDestroyShowHook) {
        UnhookWinEvent(hDestroyShowHook);
    }
    std::lock_guard<std::mutex> lock(g_handledExternalMutex);
    g_knownExplorerHwnds.clear();
    return 0;
}

static void SyncWinEventThread() {
    std::lock_guard<std::mutex> lock(g_winEventLifecycleMutex);
    bool shouldRun = g_captureExternalWindows.load();
    if (shouldRun && !g_winEventThread) {
        g_winEventThread = CreateThread(NULL, 0, WinEventThreadProc, NULL, 0, &g_winEventThreadId);
    } else if (!shouldRun && g_winEventThread) {
        if (g_winEventThreadId != 0) {
            PostThreadMessageW(g_winEventThreadId, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_winEventThread, 3000);
        CloseHandle(g_winEventThread);
        g_winEventThread = NULL;
        g_winEventThreadId = 0;
    }
}

static void StopWinEventThread() {
    std::lock_guard<std::mutex> lock(g_winEventLifecycleMutex);
    if (g_winEventThread) {
        if (g_winEventThreadId != 0) {
            PostThreadMessageW(g_winEventThreadId, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_winEventThread, 3000);
        CloseHandle(g_winEventThread);
        g_winEventThread = NULL;
        g_winEventThreadId = 0;
    }
}

static DWORD WINAPI HookThreadProc(LPVOID) {
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc, GetModuleHandleW(NULL), 0);
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = NULL;
    }
    return 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_hookThread = CreateThread(NULL, 0, HookThreadProc, NULL, 0, &g_hookThreadId);
    SyncWinEventThread();
    return g_hookThread != NULL;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    SyncWinEventThread();
}

void Wh_ModUninit() {
    StopWinEventThread();
    if (g_hookThreadId != 0) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    }
    if (g_hookThread) {
        WaitForSingleObject(g_hookThread, 3000);
        CloseHandle(g_hookThread);
        g_hookThread = NULL;
    }
    g_hookThreadId = 0;
}
