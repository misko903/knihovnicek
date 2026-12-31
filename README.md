# Knihovníček pre PocketBook

**Slovensky** · [Česky](README.cs.md) · [English](README.en.md)

### 📚 Požičiavajte si e-knihy z knižnice rovno v čítačke PocketBook. Funguje so slovenskými aj českými knižnicami!

Požičiavajte si e-knihy zo **slovenských a českých knižníc** (cez Palmknihy)
a majte ich v čítačke na jedno ťuknutie – bez počítača, bez kábla, bez
preposielania súborov. Výpožičky sa stiahnu do čítačky a otvárajú sa v bežnej
čítačke PocketBooku.

> [!TIP]
> ### 🛒 Knihovníček nájdete aj v PB Community Market
> [**PB Community Market**](https://github.com/misko903/pocketbook-market#po-slovensky) je neoficiálny market appiek pre čítačky PocketBook. Knihovníček
> a ďalšie appky z neho nainštalujete aj aktualizujete **priamo v čítačke**; počítač treba len raz, na inštaláciu marketu.
>
> [**⬇ Stiahnuť market**](https://github.com/misko903/pocketbook-market/releases/latest/download/market-pocketbook.zip) · [Všetky appky na webe](https://misko903.github.io/pocketbook-market/)

Knihovníček je samostatná aplikácia pre čítačky **PocketBook** (firmvér 6.x).
Nepotrebuje KOReader, server ani počítač: s Palmknihy komunikuje priamo z čítačky.
Ak používate KOReader, je tu aj [plugin Knihovníček pre KOReader](https://github.com/misko903/knihovnicek.koplugin). Plugin funguje aj na **Kindle** s jailbreakom a nainštalovaným KOReaderom – samostatná aplikácia pre Kindle nie je potrebná.

Čo vie:

- **Moje výpožičky** – zoznam aktuálnych výpožičiek z Palmknihy (s dátumom
  vypršania; ak niektorá končí do 3 dní, jej názov a dátum ukáže už hlavná obrazovka, „+1“ znamená jednu ďalšiu); ťuknutím knihu stiahnete alebo otvoríte, podržaním prsta na knihe sa ukáže menu (aj zmazanie),
- **Vyhľadať v knižnici** – nájde e-knihy v katalógu vašej knižnice (systém Tritius, DaWinci alebo ARL) alebo na českom portáli Knihovny.cz
  a ťuknutím si knihu požičiate; potom ju stiahnete ako ostatné výpožičky,
- **Stiahnuť nové výpožičky** – stiahne všetky e-knihy, ktoré ešte nemáte,
- **Zmazať prepadnuté knihy** – zmaže súbory výpožičiek, ktorým skončila lehota,
- **Nastavenia** – prihlásenie do Palmknihy, adresa katalógu knižnice a priečinok na knihy (aj na SD karte).

Čítačky s tlačidlami: **Dopredu** a **Dozadu** listujú zoznamy aj popis knihy, **Späť** vráti predošlú obrazovku,
**Domov** aplikáciu zatvorí a **Menu** na hlavnej obrazovke otvorí nastavenia.

Keď pri sťahovaní vypadne Wi-Fi, aplikácia to skúsi znova, podľa potreby sa pripojí a pokračuje knihami, ktoré ešte chýbajú.
Načítavanie, hľadanie aj sťahovanie sa dá kedykoľvek zrušiť. Rozhranie je v slovenčine,
češtine a angličtine podľa jazyka čítačky. Od firmvéru 6.8 sa aplikácia stmaví spolu s tmavým režimom čítačky.

## Inštalácia

**Cez market:** nainštalujte si [PB Community Market](https://github.com/misko903/pocketbook-market#po-slovensky), nájdite v ňom **Knihovníček** a nainštalujte ho ťuknutím.

**Bez marketu, cez počítač:**

1. Stiahnite `knihovnicek-pocketbook.zip` z [Releases](../../releases).
2. Pripojte čítačku k počítaču cez USB a obsah zipu rozbaľte do **koreňa**
   čítačky (priečinok `applications` sa zlúči s existujúcim). Pribudne
   `applications/knihovnicek.app` a priečinok `applications/knihovnicek/`.
3. Odpojte čítačku a v menu **Aplikácie** spustite **knihovnicek** (po prvom
   spustení a reštarte sa zobrazuje ako **Knihovníček** s ikonou).
4. Pri prvom spustení sa aplikácia opýta na e-mail a heslo do Palmknihy a
   potom načíta vaše výpožičky.

Pri prvom spustení sa Knihovníček zapíše do menu aplikácií s vlastnou ikonou
(do skupiny **Služby**, zo Všeobecných sa tam po aktualizácii raz presunie; do súboru `system/config/desktop/view.json`, pôvodný
súbor si uloží ako `view.json.knihovnicek.bak`). Ikona sa ukáže po reštarte čítačky;
rovnako aj nová ikona po aktualizácii aplikácie.

## Nastavenie

| Položka | Význam |
| --- | --- |
| E-mail (Palmknihy a mestská knižnica) | e-mail, ktorým sa prihlasujete do Palmknihy aj do mestskej knižnice |
| Heslo Palmknihy | heslo do účtu Palmknihy |
| Mestská knižnica – katalóg | nepovinné – výber z overených knižníc alebo **Vlastná adresa…** katalógu Tritius alebo DaWinci (pozri [Vyhľadávanie v knižnici](#vyhľadávanie-v-knižnici)) |
| Heslo do knižnice (väčšinou rodné číslo) | heslo, ktorým sa prihlasujete na webe knižnice – väčšinou rodné číslo; bez neho sa dá len hľadať, nie požičať |
| Číslo preukazu do knižnice | len pri knižniciach so systémom DaWinci (pozri [Požičanie v knižniciach s DaWinci](#požičanie-v-knižniciach-s-dawinci)) |
| Priečinok | kam sa sťahujú knihy; predvolene `Knihovnicek` vo vnútornej pamäti |
| Sťahovať nové výpožičky pri spustení | po spustení sa pripojí na Wi-Fi a stiahne nové výpožičky (predvolene vypnuté) |
| Mazať prepadnuté knihy pri spustení | po spustení zmaže súbory výpožičiek, ktorým skončila lehota (predvolene vypnuté) |
| Kontrolovať aktualizácie automaticky | raz denne pri spustení zistí, či je nová verzia, a ponúkne jej inštaláciu; nainštaluje len verziu podpísanú autorom. Zároveň potichu obnoví zoznam knižníc, ak sa zmenil (predvolene zapnuté) |
| Obnoviť zoznam knižníc | stiahne najnovší zoznam hneď, napríklad keď je automatická kontrola vypnutá |

Pri zmene priečinka sa už stiahnuté knihy nepresúvajú – zostanú tam, kde sú, a
dajú sa z aplikácie ďalej otvárať aj mazať.

Údaje sa ukladajú ako obyčajný text v `system/config/knihovnicek.cfg`
(stav výpožičiek v `knihovnicek-books.json`). Záznam o činnosti (pri
problémoch ho pošlite) je v `system/knihovnicek.log`.

## Vyhľadávanie v knižnici

> **Nastavenie knižnice je nepovinné.** Knihovníček funguje aj bez neho: sťahuje, otvára a maže
> výpožičky z Palmknihy ako doteraz. Knižnicu (katalóg a heslo do knižnice) potrebujete len vtedy,
> ak chcete e-knihy vyhľadávať a požičiavať priamo v čítačke.

Ak vaša knižnica používa katalóg **Tritius** a požičiava e-knihy z Palmknihy,
môžete si e-knihu nájsť a požičať priamo v čítačke:

1. V **Nastaveniach** ťuknite na **Mestská knižnica – katalóg** a vyberte svoju knižnicu: cez
   **Nájsť podľa mesta alebo názvu…** (stačí začiatok, aj bez diakritiky: „zil“) alebo podľa krajov (inú zadáte cez
   **Vlastná adresa…**, stačí aj bez `https://`). Potom zadajte **Heslo do knižnice**.
   Do katalógu sa prihlasuje rovnakým e-mailom ako do Palmknihy.
2. Na hlavnej obrazovke ťuknite na **Vyhľadať v knižnici** a zadajte názov alebo autora.
   Nabudúce tam nájdete posledné hľadania: ťuknutím hľadanie zopakujete, podržaním ho upravíte.
3. Ťuknite na knihu – ukáže sa obálka a popis – a potom na **Požičať**. Aplikácia počká, kým
   sa výpožička objaví v Palmknihy (asi minútu), stiahne ju a ponúkne na otvorenie.
   Knihy, ktoré už máte požičané, sú vo výsledkoch označené.
4. Knihu, ktorú si chcete požičať inokedy, si v detaile uložte cez **Uložiť na neskôr**. Nájdete ju
   na hlavnej obrazovke v zozname **Na neskôr**; po požičaní z neho sama zmizne. Zoznam je len
   v čítačke (najviac 100 kníh) a vymaže ho **Zabudnúť prihlásenie**.

**Dva účty v jednej knižnici** (napríklad pre dvoch členov rodiny): v **Nastaveniach** ťuknite na
**Mestská knižnica – katalóg** a potom na **Ďalší účet v tejto knižnici…**. Medzi účtami prepínate na hlavnej
obrazovke cez **Moje knižnice**; hľadá a požičiava sa na ten, ktorý je vybraný. **Moje výpožičky** ukazujú
knihy všetkých účtov spolu a pri každej je napísané, komu patrí.

Zobrazujú sa len e-knihy, ktoré sa dajú požičať (audioknihy a tlačené knihy nie).

Pri **Moje výpožičky**, vo výsledkoch hľadania a pred požičaním aplikácia ukáže, koľko e-kníh máte
požičaných z limitu knižnice (napr. „požičané 1 z 10“). Limit aj počet výpožičiek zisťuje z katalógu pri sťahovaní
výpožičiek, preto potrebuje heslo do knižnice.
Knižnice s DaWinci limit v konte neuvádzajú; aplikácia ho pozná tam, kde ho knižnica zverejnila na svojom webe, inak
ukáže len počet („požičané: 1“).

**Moje výpožičky** sa otvoria hneď, aj bez internetu: ukážu zoznam uložený v čítačke, takže stiahnuté knihy
otvoríte kedykoľvek. Ak je Wi-Fi zapnutá, zoznam sa pri prvom otvorení po spustení aplikácie obnoví; inak ťuknite na
**Obnoviť výpožičky** (je pri tom aj čas poslednej aktualizácie).

Prepadnutú knihu si môžete **požičať znova**: podržte na nej prst a zvoľte **Požičať znova**. Aplikácia ju vyhľadá podľa názvu
vo vybranej knižnici a požičiate si ju ako každú inú. Ak sa nenájde, hľadaný text môžete hneď upraviť.

Pri knihe vidíte aj **formát** (EPUB alebo PDF). Pred požičaním, aj vo výsledkoch hľadania, je to ponuka
Palmknihy, pri viacerých formátoch napríklad „EPUB, PDF“; veľkosť súboru vtedy Palmknihy neuvádzajú. Po požičaní ukazuje zoznam výpožičiek formát a **veľkosť súboru**, ktorý dostanete, ešte pred stiahnutím,
napríklad „PDF 19,4 MB“. Formát výpožičky určujú Palmknihy, v aplikácii sa vybrať nedá.

### Viac knižníc

Máte preukaz do viacerých knižníc? V **Nastaveniach** ťuknite na **Mestská knižnica – katalóg → Ďalšia knižnica…** a zadajte aj jej heslo. Na hlavnej
obrazovke potom pribudne **Moje knižnice**: ťuknutím knižnicu prepnete, podržaním ju odoberiete aj s prihlásením. Každá má vlastné
heslo a číslo preukazu; inej knižnici sa neposielajú. Hľadá sa vždy v tej, ktorá je vybraná, výpožičky z Palmknihy sú spoločné.

### Zoznam knižníc

Zoznam knižníc je uložený v čítačke a funguje aj bez internetu. Raz denne sa Knihovníček potichu pozrie
na GitHub, či nie je novší, a stiahne len zoznam podpísaný autorom. Nové knižnice tak pribúdajú
bez aktualizácie aplikácie. Na GitHub sa pritom neposielajú žiadne údaje o vás ani o vašej knižnici.
Kontrolu vypnete v Nastaveniach cez **Kontrolovať aktualizácie automaticky**.

**Prečo je zoznam podpísaný?** Určuje, na ktorú adresu čítačka pošle vaše heslo do knižnice, a tým býva
rodné číslo. Keby niekto ovládol účet projektu na GitHube, mohol by do zoznamu pridať falošnú knižnicu.
Bez súkromného kľúča, ktorý na GitHube nie je, ju však nepodpíše a čítačka taký zoznam odmietne. Ostane pri
poslednom overenom alebo zabudovanom zozname. Odmietne aj starší zoznam vydávaný za nový. Rovnako sú
podpísané aj aktualizácie aplikácie.

### Otestované čítačky

| Čítačka | Model | Firmvér |
| --- | --- | --- |
| PocketBook Verse Pro | PB634 | 6.10 |
| PocketBook Touch HD 3 | PB632 | 6.11 |
| PocketBook InkPad Color 3 | PB743K3 | 6.10 |
| PocketBook Verta | PB635 | 6.12 (zatiaľ len spustenie) |

Na iných PocketBookoch s firmvérom 6.x by mal Knihovníček fungovať tiež, len to zatiaľ nikto
nepotvrdil. Ak ho máte na inej čítačke, napíšte nám do [Issues](../../issues), či funguje.

Balík je jeden pre všetky čítačky, správny program si pri štarte vyberie sám. Zostavenie pre čítačky s procesorom
RK3566 je potvrdené na čítačke Verta, na InkPad One a PocketBook Q ho zatiaľ nikto nevyskúšal.

### Overené knižnice

Overené adresy (november a december 2026). Názov knižnice otvorí jej katalóg. ✅ = otestované aj s aplikáciou v čítačke; pri ostatných je overené len to,
že sa v katalógu dajú nájsť e-knihy na požičanie. ⬇️ = knižnica e-knihy z Palmknihy požičiava (podľa jej webu alebo
[mapy Palmknihy](https://www.google.com/maps/d/viewer?mid=1YKFK_m4r5N07AlbNmHoPjcTBkanUOqFu)), ale v jej katalógu aplikácia nevie hľadať (chráni ho CAPTCHA alebo iná kontrola; Vyškov bez prihlásenia neukáže, čo sa dá požičať): v Knihovníčku funguje **len sťahovanie**, požičať treba na webe ([návod](#knižnice-s-captcha)).
🔍 = systém DaWinci: hľadanie je overené, **požičanie v aplikácii je zatiaľ vyskúšané len v Mestskej knižnici v Bratislave**, v tejto knižnici ešte nie (dajte nám vedieť v [Issues](../../issues)). Pozri [Požičanie v knižniciach s DaWinci](#požičanie-v-knižniciach-s-dawinci).
🌐 = systém ARL: aplikácia v katalógu **hľadá, ale požičať zatiaľ nevie**. Knihu si požičajte na webe knižnice, potom ju v čítačke stiahnete ([postup](#požičanie-v-knižniciach-s-arl)).
🌐 pri **Knihovny.cz** = spoločný portál českých knižníc: aplikácia v ňom **len hľadá**, požičiava vám vaša knižnica ([postup](#hľadanie-na-knihovnycz)).
❔ = katalóg je napojený na Palmknihy, ale hľadanie a požičanie v aplikácii zatiaľ nikto nevyskúšal (dajte nám vedieť v [Issues](../../issues)):

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovenské knižnice

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<details>
<summary>Zobraziť slovenské knižnice podľa krajov</summary>

<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Knižnica</th><th align="left">Systém</th><th>Otestované</th></tr>
<tr><td colspan="4" align="left" height="40"><b>Bratislavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://opac.mestskakniznica.sk">Mestská knižnica v Bratislave</a></td><td>DaWinci</td><td align="center">✅</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Petr%C5%BEalka.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Coat_of_Arms_of_Petr%C5%BEalka.svg/120px-Coat_of_Arms_of_Petr%C5%BEalka.svg.png" height="20" alt="Petržalka"></a></td><td><a href="https://petrzalka.tritius.sk">Knižnica Petržalka, Bratislava</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://www.library.sk/arl-ruz">Knižnica Ružinov, Bratislava</a></td><td>ARL</td><td align="center">🌐 <a href="https://www.library.sk/arl-ruz">požičať na webe</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://starlib.tritius.sk">Staromestská knižnica, Bratislava</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://opac.kbnm.sk">Knižnica Bratislava-Nové Mesto</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Malacky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3d/Coat_of_Arms_of_Malacky.svg/120px-Coat_of_Arms_of_Malacky.svg.png" height="20" alt="Malacky"></a></td><td><a href="https://arl4.library.sk/arl-mal">Knižnica MCK, Malacky</a></td><td>ARL</td><td align="center">🌐 <a href="https://arl4.library.sk/arl-mal">požičať na webe</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pezinok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/13/Coat_of_Arms_of_Pezinok.svg/120px-Coat_of_Arms_of_Pezinok.svg.png" height="20" alt="Pezinok"></a></td><td><a href="https://pezinok.tritius.sk">Malokarpatská knižnica v Pezinku</a></td><td>Tritius</td><td align="center"></td></tr>
<tr><td colspan="4" align="left" height="40"><b>Trnavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Trnava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b1/Coat_of_Arms_of_Trnava.svg/120px-Coat_of_Arms_of_Trnava.svg.png" height="20" alt="Trnava"></a></td><td><a href="https://ttkjf.dawinci.sk">Knižnica Juraja Fándlyho, Trnava</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Senica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Senica.svg/120px-Coat_of_Arms_of_Senica.svg.png" height="20" alt="Senica"></a></td><td><a href="https://sezk.dawinci.sk">Záhorská knižnica, Senica</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Trenčiansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f9/Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg/120px-Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg.png" height="20" alt="Trenčín"></a></td><td><a href="https://katalog.tsk.sk/library/vkmr">Verejná knižnica Michala Rešetku v Trenčíne</a></td><td>Tritius</td><td align="center">✅</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Prievidza.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_Arms_of_Prievidza.svg/120px-Coat_of_Arms_of_Prievidza.svg.png" height="20" alt="Prievidza"></a></td><td><a href="https://katalog.tsk.sk/library/hnkpd">Hornonitrianska knižnica v Prievidzi</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg.png" height="20" alt="Považská Bystrica"></a></td><td><a href="https://katalog.tsk.sk/library/kniznicapb">Považská knižnica v Považskej Bystrici</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png/120px-Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png" height="20" alt="Nové Mesto nad Váhom"></a></td><td><a href="https://nmnv.dawinci.sk">Mestská knižnica Ľ. V. Riznera, Nové Mesto nad Váhom</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Nitriansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nitra.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/05/Coat_of_Arms_of_Nitra.svg/120px-Coat_of_Arms_of_Nitra.svg.png" height="20" alt="Nitra"></a></td><td><a href="https://kkk.dawinci.sk">Krajská knižnica Karola Kmeťka, Nitra</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/17/Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg/120px-Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg.png" height="20" alt="Nové Zámky"></a></td><td><a href="https://nzkab.dawinci.sk">Knižnica Antona Bernoláka, Nové Zámky</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Levice.svg/120px-Coat_of_Arms_of_Levice.svg.png" height="20" alt="Levice"></a></td><td><a href="https://tklv.dawinci.sk">Tekovská knižnica, Levice</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg/120px-Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg.png" height="20" alt="Topoľčany"></a></td><td><a href="https://topolcany.dawinci.sk">Tribečská knižnica, Topoľčany</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Žilinský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C5%BDilina.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c3/Coat_of_Arms_of_%C5%BDilina.svg/120px-Coat_of_Arms_of_%C5%BDilina.svg.png" height="20" alt="Žilina"></a></td><td><a href="https://zsk.tritius.sk">Krajská knižnica v Žiline</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C4%8Cadca.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/79/Coat_of_Arms_of_%C4%8Cadca.svg/120px-Coat_of_Arms_of_%C4%8Cadca.svg.png" height="20" alt="Čadca"></a></td><td><a href="https://zsk.tritius.sk/library/cadca">Kysucká knižnica v Čadci</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/76/Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg/120px-Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg.png" height="20" alt="Dolný Kubín"></a></td><td><a href="https://zsk.tritius.sk/library/dolnykubin">Oravská knižnica, Dolný Kubín</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ru%C5%BEomberok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b9/Coat_of_Arms_of_Ru%C5%BEomberok.svg/120px-Coat_of_Arms_of_Ru%C5%BEomberok.svg.png" height="20" alt="Ružomberok"></a></td><td><a href="https://ruzomberok.tritius.sk">Mestská knižnica Ružomberok</a></td><td>Tritius</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Banskobystrický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg.png" height="20" alt="Banská Bystrica"></a></td><td><a href="https://vkmk.dawinci.sk">Verejná knižnica Mikuláša Kováča, Banská Bystrica</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Zvolen.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Zvolen.svg/120px-Coat_of_Arms_of_Zvolen.svg.png" height="20" alt="Zvolen"></a></td><td><a href="https://catalog.kskls.sk">Krajská knižnica Ľudovíta Štúra, Zvolen</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Lu%C4%8Denec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/8/89/Coat_of_Arms_of_Lu%C4%8Denec.svg/120px-Coat_of_Arms_of_Lu%C4%8Denec.svg.png" height="20" alt="Lučenec"></a></td><td><a href="https://nklc.dawinci.sk">Novohradská knižnica, Lučenec</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fd/Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg/120px-Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg.png" height="20" alt="Rimavská Sobota"></a></td><td><a href="https://opac.kmh.sk">Knižnica Mateja Hrebendu, Rimavská Sobota</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg/120px-Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg.png" height="20" alt="Veľký Krtíš"></a></td><td><a href="https://katalog.hnk-vk.sk">Hontiansko-novohradská knižnica A. H. Škultétyho, Veľký Krtíš</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5b/Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg/120px-Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg.png" height="20" alt="Kremnica"></a></td><td><a href="https://katalog.kjkk.sk">Knižnica Jána Kollára, Kremnica</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Prešovský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pre%C5%A1ov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4c/Coat_of_Arms_of_Pre%C5%A1ov.svg/120px-Coat_of_Arms_of_Pre%C5%A1ov.svg.png" height="20" alt="Prešov"></a></td><td><a href="https://kpoh.dawinci.sk">Krajská knižnica P. O. Hviezdoslava, Prešov</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Poprad.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/9b/Coat_of_Arms_of_Poprad.svg/120px-Coat_of_Arms_of_Poprad.svg.png" height="20" alt="Poprad"></a></td><td><a href="https://pppk.dawinci.sk">Podtatranská knižnica, Poprad</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bardejov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/de/Coat_of_Arms_of_Bardejov.svg/120px-Coat_of_Arms_of_Bardejov.svg.png" height="20" alt="Bardejov"></a></td><td><a href="https://bjkdg.dawinci.sk">Okresná knižnica Dávida Gutgesela, Bardejov</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levo%C4%8Da.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1c/Coat_of_Arms_of_Levo%C4%8Da.svg/120px-Coat_of_Arms_of_Levo%C4%8Da.svg.png" height="20" alt="Levoča"></a></td><td><a href="https://levoca.dawinci.sk">Knižnica Jána Henkela, Levoča</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Humenn%C3%A9.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/00/Coat_of_arms_of_Humenn%C3%A9.png/120px-Coat_of_arms_of_Humenn%C3%A9.png" height="20" alt="Humenné"></a></td><td><a href="https://hevk.dawinci.sk">Vihorlatská knižnica, Humenné</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg/120px-Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg.png" height="20" alt="Stará Ľubovňa"></a></td><td><a href="https://sllk.dawinci.sk">Ľubovnianska knižnica, Stará Ľubovňa</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Svidn%C3%ADk.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c7/Coat_of_Arms_of_Svidn%C3%ADk.svg/120px-Coat_of_Arms_of_Svidn%C3%ADk.svg.png" height="20" alt="Svidník"></a></td><td><a href="https://skpk.dawinci.sk">Podduklianska knižnica, Svidník</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5f/Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg/120px-Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg.png" height="20" alt="Vranov nad Topľou"></a></td><td><a href="https://vthk.dawinci.sk">Hornozemplínska knižnica, Vranov nad Topľou</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Košický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Igl%C3%B3.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coa_Slovakia_Town_Igl%C3%B3.svg/120px-Coa_Slovakia_Town_Igl%C3%B3.svg.png" height="20" alt="Spišská Nová Ves"></a></td><td><a href="https://snv.tritius.sk">Spišská knižnica, Spišská Nová Ves</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Michalovce.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Michalovce.svg/120px-Coat_of_Arms_of_Michalovce.svg.png" height="20" alt="Michalovce"></a></td><td><a href="https://michalovce.dawinci.sk">Zemplínska knižnica Gorazda Zvonického, Michalovce</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Trebi%C5%A1ov.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/66/Coat_of_arms_of_Trebi%C5%A1ov.png/120px-Coat_of_arms_of_Trebi%C5%A1ov.png" height="20" alt="Trebišov"></a></td><td><a href="https://trebisov.dawinci.sk">Zemplínska knižnica, Trebišov</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f7/Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg/120px-Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg.png" height="20" alt="Rožňava"></a></td><td><a href="https://roznava.dawinci.sk">Gemerská knižnica Pavla Dobšinského, Rožňava</a></td><td>DaWinci</td><td align="center">🔍 hľadanie</td></tr>
</table>

</details>

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> České knižnice

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<details>
<summary>Zobraziť české knižnice podľa krajov</summary>

<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Knižnica</th><th align="left">Systém</th><th>Otestované</th></tr>
<tr><td colspan="4" align="left" height="40"><b>Celá ČR</b></td></tr>
<tr><td></td><td><a href="https://www.knihovny.cz">Knihovny.cz (portál českých knižníc)</a></td><td>portál</td><td align="center">🌐 <a href="https://www.knihovny.cz">požičať na webe</a></td></tr>
<tr><td colspan="4" align="left" height="40"><b>Hlavní město Praha</b></td></tr>
<tr><td></td><td><a href="https://knv.tritius.cz">Knihovna na Vinohradech, Praha</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/brezineves">Místní knihovna Praha-Březiněves</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/dchabry">Místní knihovna Praha-Dolní Chabry</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/hpocernice">Místní knihovna Praha-Horní Počernice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/kbely">Místní knihovna Praha-Kbely</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/kolovraty">Místní knihovna Praha-Kolovraty</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/letnany">Místní knihovna Praha-Letňany</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/radotin">Místní knihovna Praha-Radotín</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Jihočeský kraj</b></td></tr>
<tr><td></td><td><a href="https://blatna.tritius.cz">Městská knihovna Blatná</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg/120px-Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg.png" height="20" alt="České Budějovice"></a></td><td><a href="https://katalog.cbvk.cz/arl-cbvk">Jihočeská vědecká knihovna v Českých Budějovicích</a></td><td>ARL</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a7/CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg/120px-CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg.png" height="20" alt="Český Krumlov"></a></td><td><a href="https://ckrumlov.tritius.cz">Městská knihovna v Českém Krumlově</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mkdac.cz">Městská knihovna Dačice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jh.tritius.cz">Městská knihovna Jindřichův Hradec</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kardasova-recice.tritius.cz">Městská knihovna Kardašova Řečice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Milevsko_znak.png"><img src="https://upload.wikimedia.org/wikipedia/commons/2/24/Milevsko_znak.png" height="20" alt="Milevsko"></a></td><td><a href="https://katalog.knihmil.cz">Městská knihovna Milevsko</a></td><td>Koha</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jh.tritius.cz/library/novabystrice">Městská knihovna Nová Bystřice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knih-pi.cz">Městská knihovna Písek</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/sobeslav">Městská knihovna Soběslav</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/veselinl">Městská knihovna Veselí nad Lužnicí</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_Vimperk.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/90/CoA_Vimperk.png/120px-CoA_Vimperk.png" height="20" alt="Vimperk"></a></td><td><a href="https://vimperk.tritius.cz">Městská knihovna Vimperk</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://volary.knihovny.net">Knihovna Volary</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Volyn%C4%9B_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/98/Volyn%C4%9B_CoA.svg/120px-Volyn%C4%9B_CoA.svg.png" height="20" alt="Volyně"></a></td><td><a href="https://volyne.tritius.cz">Městská knihovna Volyně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/ckyne">Obecní knihovna Čkyně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/husinec">Obecní knihovna Husinec</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/lhenice">Obecní knihovna Lhenice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Vsemyslice_znak.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/15/Vsemyslice_znak.gif/120px-Vsemyslice_znak.gif" height="20" alt="Všemyslice"></a></td><td><a href="https://neznasov.knihovnybudejovicka.cz/arl-reg">Obecní knihovna Neznašov</a></td><td>ARL</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/stachy">Obecní knihovna Stachy</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/vacov">Obecní knihovna Vacov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/zdikov">Obecní knihovna ve Zdíkově</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Jihomoravský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Brno_%28znak%29.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Brno_%28znak%29.svg/120px-Brno_%28znak%29.svg.png" height="20" alt="Brno"></a></td><td><a href="https://katalog.kjm.cz/arl-kjm">Knihovna Jiřího Mahena v Brně</a></td><td>ARL</td><td align="center">🌐 <a href="https://katalog.kjm.cz/arl-kjm">požičať na webe</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz">Městská knihovna Hodonín</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hustopece.tritius.cz">Městská knihovna Hustopeče</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz">Městská knihovna Kuřim</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://mikulov.tritius.cz">Městská knihovna Mikulov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://modrice.tritius.cz">Městská knihovna Modřice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b6/Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg/120px-Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg" height="20" alt="Moravský Krumlov"></a></td><td><a href="https://mkrumlov.tritius.cz">Městská knihovna Moravský Krumlov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.rousinov.cz">Městská knihovna Rousínov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://www.library.sk/arl-vy-p3">Městská knihovna ve Slavkově u Brna</a></td><td>ARL</td><td align="center">🌐 <a href="https://www.library.sk/arl-vy-p3">požičať na webe</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://slapanice.tritius.cz">Městská knihovna Šlapanice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnatisnov.cz">Městská knihovna Tišnov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/ujezdubrna">Městská Jiráskova knihovna Újezd u Brna</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Vy%C5%A1kova.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d1/Znak_m%C4%9Bsta_Vy%C5%A1kova.svg/120px-Znak_m%C4%9Bsta_Vy%C5%A1kova.svg.png" height="20" alt="Vyškov"></a></td><td><a href="https://www.library.sk/arl-vy">Knihovna Karla Dvořáčka, Vyškov</a></td><td>ARL</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz">Městská knihovna Znojmo</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/zdanice">Městská knihovna Ždánice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/blazovice">Obecní knihovna Blažovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/branisovice">Obecní knihovna Branišovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/dobrinsko">Místní knihovna Dobřínsko</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/dolnibojanovice">Obecní knihovna Dolní Bojanovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/hrusovany">Místní knihovna Hrušovany u Brna</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/hysly">Obecní knihovna Hýsly</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/kanice">Obecní knihovna Kanice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/lelekovice">Obecní knihovna Lelekovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/lipov">Obecní knihovna Lipov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/litobratrice">Místní knihovna Litobratřice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/louka">Obecní knihovna Louka</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.lysice.cz">Obecní knihovna Lysice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/medlice">Knihovna Medlice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovna-mokra.cz">Obecní knihovna Mokrá</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/mutenice">Místní knihovna Mutěnice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/ostopovice">Obecní knihovna Ostopovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/popuvky">Obecní knihovna Popůvky</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/preskace">Místní knihovna v Přeskačích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/pribram">Obecní knihovna Příbram na Moravě</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/radejov">Obecní knihovna Radějov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jmk.tritius.cz/library/ratiskovice">Obecní knihovna Ratíškovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jmk.tritius.cz/library/rohatec">Obecní knihovna Rohatec</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/rozdrojovice">Obecní knihovna v Rozdrojovicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jmk.tritius.cz/library/strelice">Obecní knihovna Střelice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/svatoborice">Místní knihovna Svatobořice-Mistřín</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mestys-svitavka.cz">Obecní knihovna Svitávka</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/sardice">Obecní knihovna Šardice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/satov">Obecní knihovna Šatov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/serkovice">Obecní knihovna Šerkovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/troubsko">Obecní knihovna Poděbrad Troubsko</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/uhrice">Místní knihovna Uhřice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/zbraslav">Obecní knihovna Zbraslav</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Karlovarský kraj</b></td></tr>
<tr><td></td><td><a href="https://bochov.tritius.cz">Městská knihovna a infocentrum Bochov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mu-brezova.cz">Městská knihovna Březová</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnafl.tritius.cz">Městská knihovna Františkovy Lázně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnachodov.cz">Městská knihovna Chodov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td><a href="https://katalog.knihovnakv.cz">Krajská knihovna Karlovy Vary</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td><a href="https://mkkv.tritius.cz">Městská knihovna Karlovy Vary</a></td><td>Tritius</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Kraj Vysočina</b></td></tr>
<tr><td></td><td><a href="https://brtnice.tritius.cz">Městská knihovna Brtnice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/6d/Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png/120px-Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png" height="20" alt="Havlíčkův Brod"></a></td><td><a href="https://tritius.kkvysociny.cz">Krajská knihovna Vysočiny, Havlíčkův Brod</a></td><td>Tritius</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkv.tritius.cz/library/hrotovice">Městská knihovna Hrotovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://humpolec.tritius.cz">Městská knihovna Humpolec</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chotebor.tritius.cz">Knihovna Ignáta Herrmanna, Chotěboř</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jaromericenr.tritius.cz">Městská knihovna Jaroměřice nad Rokytnou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihled.cz">Městská knihovna Ledeč nad Sázavou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://mbud.tritius.cz">Městská knihovna Moravské Budějovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mks-namest.cz">Městská knihovna Náměšť nad Oslavou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pacov.tritius.cz">Městská knihovna Pacov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pelhrimov.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/Pelhrimov.gif/120px-Pelhrimov.gif" height="20" alt="Pelhřimov"></a></td><td><a href="https://tritius.knih-pe.cz">Městská knihovna Pelhřimov</a></td><td>Tritius</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Telc_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/2/20/Telc_CoA.png/120px-Telc_CoA.png" height="20" alt="Telč"></a></td><td><a href="https://mktelc.tritius.cz">Městská knihovna Telč</a></td><td>Tritius</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Trebic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c5/CoA_of_Trebic.svg/120px-CoA_of_Trebic.svg.png" height="20" alt="Třebíč"></a></td><td><a href="https://trebic.tritius.cz">Městská knihovna v Třebíči</a></td><td>Tritius</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnabites.cz">Městská knihovna Velká Bíteš</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://velkemezirici.tritius.cz">Městská knihovna Velké Meziříčí</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Královéhradecký kraj</b></td></tr>
<tr><td></td><td><a href="https://knihovnack.tritius.cz">Knihovna Břetislava Kafky, Červený Kostelec</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://ceskaskalice.tritius.cz">Knihovna Barunky Panklové, Česká Skalice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Dobru%C5%A1ka_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/57/Dobru%C5%A1ka_CoA_CZ.svg/120px-Dobru%C5%A1ka_CoA_CZ.svg.png" height="20" alt="Dobruška"></a></td><td><a href="https://dobruska.tritius.cz">Městská knihovna Dobruška</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kmhk.tritius.cz">Knihovna města Hradce Králové</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:N%C3%A1chod_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/62/N%C3%A1chod_CoA_CZ.svg/120px-N%C3%A1chod_CoA_CZ.svg.png" height="20" alt="Náchod"></a></td><td><a href="https://nachod.tritius.cz">Knihovna Náchod</a></td><td>Tritius</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://rychnov.tritius.cz/library/opocno">Městská knihovna Opočno</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://svobodanup.tritius.cz/library/svoboda">Městská knihovna Svoboda nad Úpou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://trutnov.tritius.cz">Městská knihovna Trutnov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://trebechovice.tritius.cz">Heldova městská knihovna Třebechovice pod Orebem</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://vrchlabi.tritius.cz">Městská knihovna Vrchlabí</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://vck.tritius.cz/library/zacler">Městská knihovna v Žacléři</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://trutnov.tritius.cz/library/batnovice">Obecní knihovna Batňovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Liberecký kraj</b></td></tr>
<tr><td></td><td><a href="https://cvikov.tritius.cz">Městská knihovna ve Cvikově</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovna-cl.cz">Městská knihovna Česká Lípa</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/jablonecko">Městská knihovna Jablonec nad Jizerou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Jilemnice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d8/Jilemnice_CoA_CZ.svg/120px-Jilemnice_CoA_CZ.svg.png" height="20" alt="Jilemnice"></a></td><td><a href="https://jilemnice.tritius.cz">Městská knihovna Jaroslava Havlíčka, Jilemnice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kamsenov.tritius.cz">Městská knihovna Kamenický Šenov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_Liberec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/01/Znak_Liberec.svg/120px-Znak_Liberec.svg.png" height="20" alt="Liberec"></a></td><td><a href="https://ipac.kvkli.cz/arl-li">Krajská vědecká knihovna v Liberci</a></td><td>ARL</td><td align="center">🌐 <a href="https://ipac.kvkli.cz/arl-li">požičať na webe</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nov%C3%BD_Bor_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/38/Nov%C3%BD_Bor_CoA_CZ.svg/120px-Nov%C3%BD_Bor_CoA_CZ.svg.png" height="20" alt="Nový Bor"></a></td><td><a href="https://novybor.tritius.cz">Knihovna Vladislava Jindry, Nový Bor</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/rokytnice">Městská knihovna Rokytnice nad Jizerou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz">Městská knihovna Semily</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovna-cl.cz/library/strazpr">Městská knihovna Stráž pod Ralskem</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://lck.tritius.cz/library/tanvald">Městská knihovna Tanvald</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/vysoke">Městská knihovna Vysoké nad Jizerou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/kostalov">Obecní knihovna v Košťálově</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://oldrichov.kniholib.cz/arl-lir">Obecní knihovna Oldřichov v Hájích</a></td><td>ARL</td><td align="center">🌐 <a href="https://oldrichov.kniholib.cz/arl-lir">požičať na webe</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/ponikla">Místní knihovna Poniklá</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/slana">Místní knihovna ve Slané</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://svijany.kniholib.cz/arl-lir">Místní knihovna ve Svijanech</a></td><td>ARL</td><td align="center">🌐 <a href="https://svijany.kniholib.cz/arl-lir">požičať na webe</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/tatobity">Obecní knihovna v Tatobitech</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/valterice">Místní knihovna ve Valteřicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Moravskoslezský kraj</b></td></tr>
<tr><td></td><td><a href="https://bilovec.tritius.cz">Městská knihovna Bílovec</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Cesky_Tesin_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d2/Cesky_Tesin_CoA.png/120px-Cesky_Tesin_CoA.png" height="20" alt="Český Těšín"></a></td><td><a href="https://ceskytesin.tritius.cz">Městská knihovna Český Těšín</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://fmi.tritius.cz">Městská knihovna Frýdek-Místek</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://klimkovice.tritius.cz">Městská knihovna Klimkovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://koprivnice.tritius.cz">Městská knihovna Kopřivnice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnanj.tritius.cz">Městská knihovna Nový Jičín</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Opava_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f4/Opava_CoA.svg/120px-Opava_CoA.svg.png" height="20" alt="Opava"></a></td><td><a href="https://kpbo.tritius.cz">Knihovna Petra Bezruče v Opavě</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://orlova.tritius.cz">Městská knihovna Orlová</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Ostrava_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a1/Ostrava_CoA_CZ.svg/120px-Ostrava_CoA_CZ.svg.png" height="20" alt="Ostrava"></a></td><td><a href="https://tritius.kmo.cz">Knihovna města Ostravy</a></td><td>Tritius</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribor.tritius.cz">Městská knihovna Příbor</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://studenka.tritius.cz">Městská knihovna Studénka</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://senov.tritius.cz">Knihovna a Šenovské muzeum, Šenov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_T%C5%99inec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1f/Coat_of_arms_of_T%C5%99inec.svg/120px-Coat_of_arms_of_T%C5%99inec.svg.png" height="20" alt="Třinec"></a></td><td><a href="https://tritius.knihovnatrinec.cz">Knihovna Třinec</a></td><td>Tritius</td><td align="center">✅</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://smk.tritius.cz/library/vitkov">Městská knihovna Vítkov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://smk.tritius.cz/library/bolatice">Místní knihovna Bolatice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://holasovice.tritius.cz">Místní knihovna Pavla Křížkovského Holasovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnanj.tritius.cz/library/vresina">Obecní knihovna Vřesina</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Olomoucký kraj</b></td></tr>
<tr><td></td><td><a href="https://lipnik.tritius.cz">Městská knihovna Lipník nad Bečvou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Litovel.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fa/Znak_m%C4%9Bsta_Litovel.png/120px-Znak_m%C4%9Bsta_Litovel.png" height="20" alt="Litovel"></a></td><td><a href="https://litovel.tritius.cz">Městská knihovna Litovel</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/53/Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg/120px-Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg.png" height="20" alt="Olomouc"></a></td><td><a href="https://tritius.kmol.cz">Knihovna města Olomouce</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnaprerov.cz">Městská knihovna v Přerově</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sternberk.tritius.cz">Městská knihovna Šternberk</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/belkovice">Obecní knihovna Bělkovice-Lašťany</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/bystrocice">Obecní knihovna Bystročice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Grygov">Knihovna Grygov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Hlubocky">Obecní knihovna Hlubočky</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Hlusovice">Místní knihovna Hlušovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Charvaty">Obecní knihovna Charváty</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/kokory">Obecní knihovna Kokory</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/lutin">Obecní knihovna Lutín</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Mrsklesy">Obecní knihovna Mrsklesy</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Stepanov">Knihovna Štěpánov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/tesetice">Místní knihovna Těšetice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Trsice">Místní knihovna Tršice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Tynec">Místní knihovna Velký Týnec</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://vsechovice.tritius.cz">Místní knihovna Všechovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Pardubický kraj</b></td></tr>
<tr><td></td><td><a href="https://tritius.booksy.cz/library/brezova">Městská knihovna Březová nad Svitavou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pardubice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/0e/Pardubice_CoA_CZ.svg/120px-Pardubice_CoA_CZ.svg.png" height="20" alt="Pardubice"></a></td><td><a href="https://kkpce.tritius.cz">Krajská knihovna v Pardubicích</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prelouc.tritius.cz">Městská knihovna Přelouč</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.booksy.cz">Městská knihovna ve Svitavách</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/choltice">Knihovna městyse Choltice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.jevicko.cz/library/Jaromerice">Obecní knihovna Jaroměřice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/moravany">Obecní knihovna Moravany</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/opatovicenl">Obecní knihovna Opatovice nad Labem</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/recany">Obecní knihovna Řečany nad Labem</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Plzeňský kraj</b></td></tr>
<tr><td></td><td><a href="https://blovice.tritius.cz">Městská knihovna Blovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://domazlice.tritius.cz">Městská knihovna B. Němcové, Domažlice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://horazdovice.tritius.cz">Městská knihovna Horažďovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/91/Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif/120px-Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif" height="20" alt="Horní Bříza"></a></td><td><a href="https://hornibriza.tritius.cz">Městská knihovna Horní Bříza</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.kaznejov.cz">Městská knihovna Kaznějov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://klatovy.tritius.cz">Městská knihovna Klatovy</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnakralovice.cz">Městská knihovna v Kralovicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.plzen.eu">Knihovna města Plzně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://blovice.tritius.cz/library/spaleneporici">Městská knihovna Spálené Poříčí</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://susice.tritius.cz">Městská knihovna Sušice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://horazdovice.tritius.cz/library/hejna">Místní knihovna Hejná</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://plk.tritius.cz/library/zihle">Obecní knihovna Žihle</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Středočeský kraj</b></td></tr>
<tr><td></td><td><a href="https://benesov.tritius.cz">Městská knihovna Benešov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://brandysnl.tritius.cz">Knihovna E. Petišky, Brandýs nad Labem</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://online.knihovnacaslav.cz">Městská knihovna Čáslav</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://celakovice.tritius.cz">Městská knihovna Čelákovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://dobris.tritius.cz">Městská knihovna Dobříš</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://horovice.tritius.cz">Knihovna Ivana Slavíka, Hořovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td><a href="https://mkkl.tritius.cz">Městská knihovna Kladno</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td><a href="https://ipac.svkkl.cz/arl-kl">Středočeská vědecká knihovna v Kladně</a></td><td>ARL</td><td align="center">🌐 <a href="https://ipac.svkkl.cz/arl-kl">požičať na webe</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovna-klecany.cz">Městská knihovna Klecany</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kol%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/12/Kol%C3%ADn.svg/120px-Kol%C3%ADn.svg.png" height="20" alt="Kolín"></a></td><td><a href="https://kolin.tritius.cz">Městská knihovna Kolín</a></td><td>Tritius</td><td align="center">⬇️ len sťahovanie</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kralupy.tritius.cz">Městská knihovna Kralupy nad Vltavou</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz">Knihovna Kutná Hora</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:M%C4%9Bln%C3%ADk_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7f/M%C4%9Bln%C3%ADk_CoA_CZ.svg/120px-M%C4%9Bln%C3%ADk_CoA_CZ.svg.png" height="20" alt="Mělník"></a></td><td><a href="https://melnik.tritius.cz">Městská knihovna Mělník</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://milovice.tritius.cz">Městská knihovna Milovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.mnisek.cz">Městská knihovna Mníšek pod Brdy</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nymburk_CoA_CZ.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Nymburk_CoA_CZ.jpg/120px-Nymburk_CoA_CZ.jpg" height="20" alt="Nymburk"></a></td><td><a href="https://tritius.knihovnanymburk.cz">Městská knihovna Nymburk</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3c/Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif/120px-Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif" height="20" alt="Poděbrady"></a></td><td><a href="https://tritius.knihovnapodebrady.cz">Městská knihovna Poděbrady</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz">Knihovna Jana Drdy, Příbram</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://ic.tremsinsko.cz">Městská knihovna Rožmitál pod Třemšínem</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius-knihovna.ricany.cz">Husova knihovna Říčany</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZE_Sedl%C4%8Dany_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/CZE_Sedl%C4%8Dany_COA.svg/120px-CZE_Sedl%C4%8Dany_COA.svg.png" height="20" alt="Sedlčany"></a></td><td><a href="https://sedlcany.tritius.cz">Městská knihovna Sedlčany</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/budimerice">Obecní knihovna v Budiměřicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://benesov.tritius.cz/library/cercany">Obecní knihovna Čerčany</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/davle">Místní knihovna Davle</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz/library/dbrezany">Obecní knihovna Dolní Břežany</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz/library/hradistko">Obecní knihovna Hradištko</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/kamenice">Kulturní centrum Kamenice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/mcely">Obecní lidová knihovna Mcely</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/nelahozeves">Místní knihovna Nelahozeves</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/psary">Obecní knihovna Psáry</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/ratenice">Obecní knihovna Ratenice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/sibrina">Obecní knihovna Sibřina</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz/library/suchomasty">Obecní knihovna Suchomasty</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/velkyosek">Obecní knihovna Velký Osek</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/veltruby">Obecní knihovna Veltruby</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Ústecký kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:B%C3%ADlina_m%C4%9Bsto_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/B%C3%ADlina_m%C4%9Bsto_znak.png/120px-B%C3%ADlina_m%C4%9Bsto_znak.png" height="20" alt="Bílina"></a></td><td><a href="https://tritius.knihovnabilina.cz">Městská knihovna Bílina</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg/120px-Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg" height="20" alt="Děčín"></a></td><td><a href="https://decin.tritius.cz">Městská knihovna Děčín</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/chabarovice">Městská knihovna Chabařovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/chlumec">Městská knihovna Chlumec</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:ChomutovCoA.PNG"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1e/ChomutovCoA.PNG/120px-ChomutovCoA.PNG" height="20" alt="Chomutov"></a></td><td><a href="https://chomutovskaknihovna.tritius.cz">Chomutovská knihovna</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:J%C3%ADlov%C3%A9_Herb.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/65/J%C3%ADlov%C3%A9_Herb.svg/120px-J%C3%ADlov%C3%A9_Herb.svg.png" height="20" alt="Jílové"></a></td><td><a href="https://jilove.tritius.cz">Městská knihovna Jílové</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnakadan.cz">Městská knihovna Kadaň</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://usk.tritius.cz/library/libochovice">Městská knihovna Libochovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Most_CoA.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Most_CoA.gif/120px-Most_CoA.gif" height="20" alt="Most"></a></td><td><a href="https://most.tritius.cz">Městská knihovna Most</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://rumburk.tritius.cz">Městská knihovna Rumburk</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Teplice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/08/CoA_of_Teplice.svg/120px-CoA_of_Teplice.svg.png" height="20" alt="Teplice"></a></td><td><a href="https://tritius.knihovna-teplice.cz">Regionální knihovna Teplice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/trmice">Městská knihovna Trmice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/ff/CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg/120px-CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg.png" height="20" alt="Ústí nad Labem"></a></td><td><a href="https://tritius.knihovnauk.cz">Knihovna Ústeckého kraje, Ústí nad Labem</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vejprty">Městská knihovna Vejprty</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/bilence">Obecní knihovna Bílence</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/blatno">Obecní knihovna v Blatně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/bolebor">Obecní knihovna Boleboř</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/brezno">Místní veřejná knihovna Březno</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/cernovice">Obecní knihovna Černovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/sebestian">Obecní knihovna Hora Svatého Šebestiána</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/chbany">Obecní knihovna ve Chbanech</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/kalek">Obecní knihovna v Kalku</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/kovarska">Obecní knihovna Kovářská</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/hamry">Obecní knihovna v Kryštofových Hamrech</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/krimov">Obecní knihovna v Křimově</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/libedice">Obecní knihovna v Libědicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/malebrezno">Místní knihovna v Malém Březně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/malecov">Místní knihovna Malečov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/malkov">Místní veřejná knihovna Málkov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/mastov">Obecní knihovna v Mašťově</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/medenec">Místní lidová knihovna Měděnec</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/misto">Obecní knihovna v Místě</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/okounov">Obecní knihovna v Okounově</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/perstejn">Obecní knihovna v Perštejně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/pesvice">Obecní knihovna Pesvice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/petipsy">Obecní lidová knihovna v Pětipsech</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/petrovice">Místní knihovna v Petrovicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/podlesice">Obecní knihovna v Podlesicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/povrly">Obecní knihovna v Povrlech</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/prestanov">Obecní knihovna v Přestanově</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/racetice">Obecní knihovna v Račeticích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/radonice">Obecní knihovna Radonice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/rehlovice">Veřejná knihovna Řehlovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/sporice">Obecní knihovna v obci Spořice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/strupcice">Obecní knihovna ve Strupčicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/telnice">Obecní knihovna Telnice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/tisa">Obecní knihovna v Tisé</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/udlice">Obecní knihovna v Údlicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/velkebrezno">Obecní knihovna ve Velkém Březně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/velkechvojno">Obecní knihovna ve Velkém Chvojně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vilemov">Obecní knihovna Vilémov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vrskman">Místní veřejná knihovna Vrskmaň</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vsehrdy">Obecní knihovna ve Všehrdech</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vsestudy">Obecní knihovna ve Všestudech</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vysokapec">Obecní knihovna ve Vysoké Peci</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Zlínský kraj</b></td></tr>
<tr><td></td><td><a href="https://knihovna.muzeumbojkovska.cz/library/mestskaknihovna">Městská knihovna v Bojkovicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://mkbph.tritius.cz">Městská knihovna Bystřice pod Hostýnem</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.holesov.info">Městská knihovna Holešov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihy.knihovnahulin.cz">Městská knihovna v Hulíně</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kromeriz.tritius.cz">Knihovna Kroměřížska, Kroměříž</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://morkovice.tritius.cz">Městská knihovna v Morkovicích</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:UH_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4d/UH_znak.png/120px-UH_znak.png" height="20" alt="Uherské Hradiště"></a></td><td><a href="https://knihovnabbb.tritius.cz">Knihovna BBB, Uherské Hradiště</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.ub.cz">Knihovna Františka Kožíka, Uherský Brod</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/borsice">Místní knihovna Boršice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/buchlovice">Místní knihovna Buchlovice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/dolninemci">Místní knihovna Dolní Němčí</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/mistrice">Místní knihovna Mistřice</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/orechov">Místní knihovna Ořechov</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/salas">Místní knihovna Salaš</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/tucapy">Místní lidová knihovna Tučapy</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/velehrad">Místní knihovna Velehrad</a></td><td>Tritius</td><td align="center">❔ nevyskúšané</td></tr>
</table>

</details>

Všetky tieto knižnice sú priamo v menu (podľa krajov); pri ⬇️ aplikácia otvorí hľadanie e-kníh v prehliadači čítačky, alebo ukáže adresu a QR kód pre mobil. Adresa inej knižnice s katalógom Tritius vyzerá podobne (napr. `https://katalog.<knižnica>.sk`
alebo `…/library/<kód>`); ak vám funguje, dajte vedieť a pridáme ju sem.

<details>
<summary>Ďalšie katalógy Tritius (bez e-kníh na požičanie)</summary>

V týchto katalógoch sa 30. 11. 2026 nenašli žiadne e-knihy, ktoré by sa dali požičať. Ak to knižnica zmení, dajú sa zadať cez **Vlastná adresa…**.

**<a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovenské knižnice**

| Knižnica | Adresa |
| --- | --- |
| CTK v Myjave | `https://katalog.tsk.sk/library/ctk` |
| GMAB v Trenčíne | `https://katalog.tsk.sk/library/gmab` |
| HNM v Prievidzi | `https://katalog.tsk.sk/library/hnm` |
| Hvezdáreň v Partizánskom | `https://katalog.tsk.sk/library/hvezdaren` |
| POS v Považskej Bystrici | `https://katalog.tsk.sk/library/pospb` |
| RKC v Prievidzi | `https://katalog.tsk.sk/library/rkc` |
| TN osvetové stredisko | `https://katalog.tsk.sk/library/tnos` |
| Trenčianske múzeum | `https://katalog.tsk.sk/library/muzeumtn` |
| VM v Považskej Bystrici | `https://katalog.tsk.sk/library/muzeumpb` |
| Verejná knižnica Jána Bocatia, Košice | `https://vkjb.tritius.sk` |
| Liptovská knižnica, Liptovský Mikuláš | `https://zsk.tritius.sk/library/liptovskymikulas` |
| Turčianska knižnica v Martine | `https://zsk.tritius.sk/library/martin` |
| Súborný katalóg Žilinského kraja | `https://zsk.tritius.sk/library/skzsk` |

**<a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> České knižnice**

| Knižnica | Adresa |
| --- | --- |
| Obecní knihovna Bocanovice | `https://tritius.knihovnatrinec.cz/library/Obk_bocanovice` |
| Bukovec | `https://tritius.knihovnatrinec.cz/library/bukovec` |
| Dolní Lomná | `https://tritius.knihovnatrinec.cz/library/dolnilomna` |
| Dolní Tošanovice | `https://tritius.knihovnatrinec.cz/library/dolnitosanovic` |
| Hnojník | `https://tritius.knihovnatrinec.cz/library/hnojnik` |
| Horní Lomná | `https://tritius.knihovnatrinec.cz/library/hornilomna` |
| Horní Tošanovice | `https://tritius.knihovnatrinec.cz/library/hornitosanovice` |
| Hrádek | `https://tritius.knihovnatrinec.cz/library/hradek` |
| Komorní Lhotka | `https://tritius.knihovnatrinec.cz/library/komornilhotka` |
| Košařiska | `https://tritius.knihovnatrinec.cz/library/kosariska` |
| Milíkov | `https://tritius.knihovnatrinec.cz/library/milikov` |
| Mosty u Jablunkova | `https://tritius.knihovnatrinec.cz/library/mosty` |
| Návsí | `https://tritius.knihovnatrinec.cz/library/navsi` |
| Nýdek | `https://tritius.knihovnatrinec.cz/library/nydek` |
| Písek | `https://tritius.knihovnatrinec.cz/library/pisek` |
| Ropice | `https://tritius.knihovnatrinec.cz/library/ropice` |
| Řeka | `https://tritius.knihovnatrinec.cz/library/reka` |
| Smilovice | `https://tritius.knihovnatrinec.cz/library/smilovice` |
| Střítež | `https://tritius.knihovnatrinec.cz/library/stritez` |
| Třanovice | `https://tritius.knihovnatrinec.cz/library/tranovice` |
| Vělopolí | `https://tritius.knihovnatrinec.cz/library/velopoli` |
| Vendryně | `https://tritius.knihovnatrinec.cz/library/vendryne` |
| Souborný katalog Třinecka | `https://tritius.knihovnatrinec.cz/library/skat` |
| Výměnné soubory | `https://tritius.knihovnatrinec.cz/library/region` |

</details>

### Ako nájsť adresu svojej knižnice

Ak vaša knižnica nie je v menu, adresu jej katalógu zistíte takto:

1. Na webovej stránke knižnice otvorte **on-line katalóg** (odkaz býva nazvaný „Katalóg“,
   „On-line katalóg“ alebo „Vyhľadávanie“).
2. Overte, že je to **Tritius** alebo **DaWinci**; po zadaní adresy to skontroluje aj Knihovníček. Tritius má
   na karte prehliadača napísané „Katalóg Tritius | …“ a v pätičke stránky „© Tritius Solutions“, DaWinci
   máva v adrese `dawinci.sk` alebo `?fn=`. Katalógy ARL fungujú len tie,
   ktoré sú v menu; iné (napr. Clavius, KOHA, Verbis/Portaro)
   Knihovníček nevie.
3. Skopírujte adresu z riadku prehliadača:
   - ak obsahuje `/library/<kód>`, stačí po kód, napr. `https://katalog.tsk.sk/library/vkmr`,
   - inak stačí začiatok, napr. `https://tritius.knihovnatrinec.cz`.

   Zvyšok adresy (napr. `/search?q=…` alebo `/detail/…`) Knihovníček odstráni sám, `https://` netreba.
4. Overte, že knižnica požičiava e-knihy z Palmknihy: vyhľadajte v katalógu napr. `palmknihy`.
   Pri e-knihách, ktoré sa dajú požičať, je tlačidlo **Požičať E-knihu**. Ak tam nie je,
   Knihovníček v tomto katalógu nič na požičanie nenájde.
5. V Knihovníčku zvoľte **Nastavenia → Mestská knižnica – katalóg → Vlastná adresa…**, zadajte adresu
   a potom **Heslo do knižnice** (prihlasuje sa rovnakým e-mailom ako do Palmknihy,
   pri systéme DaWinci [číslom preukazu](#požičanie-v-knižniciach-s-dawinci)).

Ak vám iná knižnica funguje, napíšte nám ju v [Issues](../../issues) a pridáme ju do menu.

## Ako sa požičiavajú e-knihy

E-knihu si môžete požičať aj priamo na webovej stránke svojej knižnice – Knihovníček
potom výpožičku stiahne do čítačky. Návod na registráciu a požičiavanie
e-kníh (vrátane prepojenia knižničného účtu s Palmknihy) nájdete na webovej
stránke vašej knižnice.

### Požičanie v knižniciach s DaWinci

Do týchto knižníc sa neprihlasuje e-mailom, ale **číslom preukazu**. Keď takú knižnicu vyberiete,
v Nastaveniach pribudne riadok **Číslo preukazu do knižnice**; zadajte ho tak, ako na webe knižnice
(v Trnave aj s predponou 3707), a pod ním **Heslo do knižnice**.

Viaceré z nich si za e-knihu účtujú **poplatok** a výpožička sa nedá vrátiť skôr. Knihovníček preto
pred požičaním ukáže upozornenie knižnice a požičia až po potvrdení. Ak knižnica odpovie inak,
než aplikácia pozná, ukáže jej odpoveď; vtedy si najprv pozrite **Moje výpožičky**.

Mestská knižnica v Bratislave žiada pri každej e-knihe aj súhlas s podmienkami Palmknihy. Aplikácia ich ukáže
a knihu objedná až po ťuknutí na **Súhlasím a požičať**. Ak knižnica požičanie odmietne (napríklad pre blokovaný
preukaz), uvidíte jej dôvod.

V ostatných knižniciach s DaWinci sa aplikácia po prvej požičanej a stiahnutej knihe raz opýta, či nám dáte vedieť, že to funguje.
**Dať vedieť** ukáže QR kód a tlačidlo do prehliadača na formulár s vyplnenou knižnicou a čítačkou; sama aplikácia nič neodosiela.

### Požičanie v knižniciach s ARL

V knižniciach so značkou 🌐 (Ružinov, Malacky, Knihovna Jiřího Mahena v Brne, Liberec, Středočeská vědecká knihovna v Kladne, Oldřichov v Hájích, Svijany a Slavkov u Brna) nájdete e-knihy priamo v čítačke, požičať ich však aplikácia zatiaľ nevie:

1. V Knihovníčku si knihu vyhľadajte. Tlačidlo **Požičať** ukáže adresu, kde sa kniha požičiava, QR kód pre mobil a tlačidlo **Otvoriť v prehliadači** pre prehliadač čítačky.
2. V mobile alebo počítači sa prihláste a požičanie potvrďte. Ak sa kniha neukáže, vyhľadajte ju v katalógu a zvoľte **Požičať si e-knihu / Půjčit si e-knihu**.
3. V Knihovníčku ťuknite na **Stiahnuť nové výpožičky**.

Heslo do knižnice aplikácia v tomto prípade nepotrebuje.

**Beta:** odkaz priamo na požičanie knihy zatiaľ nevyskúšal žiadny čitateľ s kontom v týchto knižniciach. Ak ho máte, napíšte nám do [Issues](../../issues), či sa po prihlásení ukázala správna kniha.

### Hľadanie na Knihovny.cz

Portál [Knihovny.cz](https://www.knihovny.cz) hľadá naraz vo všetkých zapojených českých knižniciach. Aplikácia z neho ukazuje len e-knihy z Palmknihy, ktoré niektorá z nich požičiava. Hodí sa, keď katalóg vašej českej knižnice v aplikácii nefunguje:

1. V nastaveniach vyberte **Mestská knižnica – katalóg → Knihovny.cz (celá ČR)** a knihu vyhľadajte. Tlačidlo **Požičať** ukáže adresu jej stránky, QR kód pre mobil a tlačidlo **Otvoriť v prehliadači**.
2. Otvorte ju v mobile alebo počítači, vyberte svoju knižnicu a knihu si v jej katalógu požičajte. Musíte byť jej čitateľom a ona musí knihu ponúkať.
3. V Knihovníčku ťuknite na **Stiahnuť nové výpožičky**.

Súborný katalóg ČR (CASLIN) v aplikácii nie je: eviduje fondy knižníc, nie výpožičky z Palmknihy.

### Knižnice s CAPTCHA

Niektoré katalógy Tritius chcú pri hľadaní overiť, že nie ste robot (stránka „Human Verification“
s lampou a posuvníkom). Overiť sa musí človek, preto v nich Knihovníček sám nevyhľadáva ani nepožičiava.
Podobnú kontrolu majú katalógy ARL knižníc Neznašov a České Budějovice a katalóg knižnice Milevsko (systém Koha) („Making sure you're not a bot!“), v prehliadači prebehne sama.
Výpožičky z nich však stiahne:

1. Vyberte svoju knižnicu a v **Vyhľadať v knižnici** ťuknite na **Hľadať v prehliadači**: výsledky sa otvoria v prehliadači
   čítačky (zatiaľ nevyskúšané na čítačke). Alebo katalóg otvorte v mobile či počítači, QR kód je na tej istej obrazovke. Overenie vyriešte.
2. Prihláste sa a pri e-knihe ťuknite na **Požičať E-knihu**. E-mail v knižnici musí byť rovnaký
   ako v Palmknihy.
3. V Knihovníčku ťuknite na **Stiahnuť nové výpožičky**. Výpožička sa v Palmknihy objaví asi o minútu.

V Nastaveniach stačí e-mail a heslo do Palmknihy. Knižnicu vybrať môžete (aplikácia vám potom pripomenie jej adresu),
ale nemusíte; heslo do knižnice netreba.

Týka sa to knižníc označených ⬇️ v [tabuľke](#overené-knižnice) (stav v decembri 2026). CAPTCHA majú aj katalógy
knižníc Nepomuk, Černovice u Tábora a Britské centrum Pardubice; pri nich sme
nezistili, či e-knihy z Palmknihy požičiavajú.

## Obmedzenia

Aplikácia zatiaľ:

- beží na PocketBookoch s firmvérom 6.x (pozri [Otestované čítačky](#otestované-čítačky)),
- pracuje len s e-knihami (audioknihy preskakuje),
- vyhľadáva len v katalógoch Tritius, DaWinci, ARL a na portáli Knihovny.cz (v ARL a na Knihovny.cz nevie požičiavať; tam nevie ani zistiť, koľko e-kníh máte práve požičaných),
- nevie pracovať s katalógmi Tritius chránenými overením „Human Verification“ (CAPTCHA) –
  pozri [Knižnice s CAPTCHA](#knižnice-s-captcha).

Aktívnu výpožičku, ktorej súbor zmažete, aplikácia skryje až do vypršania lehoty,
takže sa už sama nesťahuje. Znova ju stiahnete cez **Moje výpožičky** → **Stiahnuť znova zmazané**.

## Pôvod a poďakovanie

Komunikácia s Palmknihy vychádza z projektu [Neknihy](https://github.com/thalman/neknihy),
ktorý vytvoril **Tomáš Halman** ([@thalman](https://github.com/thalman)), cez fork
[Neknihy NextGen](https://github.com/misko903/neknihy) a plugin
[knihovnicek.koplugin](https://github.com/misko903/knihovnicek.koplugin) (autor: misko903).

Ikony: [Material Design Icons](https://pictogrammers.com/library/mdi/) (Pictogrammers,
Apache 2.0, pozri `third_party/MDI-LICENSE`). JSON: [cJSON](https://github.com/DaveGamble/cJSON) (MIT).
Rozbalenie aktualizácie: [miniz](https://github.com/richgel999/miniz) (MIT).
Overenie podpisov: [Monocypher](https://monocypher.org) (CC0).

Erby miest: [Wikimedia Commons](https://commons.wikimedia.org) (väčšinou voľné dielo; erby Uherského Hradišťa a [Českého Krumlova](https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg) [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/)).

## Vývoj

Logika bez závislosti na čítačke (`src/core`) sa testuje na počítači:

```bash
cmake -B build && cmake --build build && ./build/ktests
```

Na Windows bez kompilátora: `python tools/hosttest.py` (potrebuje `pip install ziglang`).

Aplikácia pre čítačku sa kompiluje v GitHub Actions oficiálnym
[PocketBook SDK](https://github.com/pocketbook/SDK_6.3.0) (vetva 6.5, toolchain B288).
Pre čítačky s RK3566 PocketBook SDK nevydal, ich program zostavuje bežný prekladač podľa `cmake/rk3566.cmake`.
Vydanie vznikne pushnutím tagu `vX.Y.Z`. Zoznam knižníc sa mení bez vydania, pozri [docs/kniznice.md](docs/kniznice.md).

## Licencia

GPL-3.0 (pozri [LICENSE](LICENSE)).
