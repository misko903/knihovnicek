# Knihovníček pre PocketBook

**Slovensky** · [Česky](README.cs.md) · [English](README.en.md)

### 📚 Požičiavajte si e-knihy z knižnice rovno v čítačke PocketBook. Funguje so slovenskými aj českými knižnicami!

Požičiavajte si e-knihy zo **slovenských a českých knižníc** (cez Palmknihy)
a majte ich v čítačke na jedno ťuknutie – bez počítača, bez kábla, bez
preposielania súborov. Výpožičky sa stiahnu do čítačky a otvárajú sa v bežnej
čítačke PocketBooku.

Knihovníček je samostatná aplikácia pre čítačky **PocketBook** (firmvér 6.x).
Nepotrebuje KOReader, server ani počítač: s Palmknihy komunikuje priamo z čítačky.
Ak používate KOReader, je tu aj [plugin Knihovníček pre KOReader](https://github.com/misko903/knihovnicek.koplugin). Plugin funguje aj na **Kindle** s jailbreakom a nainštalovaným KOReaderom – samostatná aplikácia pre Kindle nie je potrebná.

Čo vie:

- **Moje výpožičky** – zoznam aktuálnych výpožičiek z Palmknihy (s dátumom
  vypršania; výpožičky, ktoré končia do 3 dní, ukáže už na hlavnej obrazovke); ťuknutím knihu stiahnete alebo otvoríte, podržaním prsta na knihe sa ukáže menu (aj zmazanie),
- **Vyhľadať v knižnici** – nájde e-knihy v katalógu vašej knižnice (systém Tritius)
  a ťuknutím si knihu požičiate; potom ju stiahnete ako ostatné výpožičky,
- **Stiahnuť nové výpožičky** – stiahne všetky e-knihy, ktoré ešte nemáte,
- **Zmazať prepadnuté knihy** – zmaže súbory výpožičiek, ktorým skončila lehota,
- **Nastavenia** – prihlásenie do Palmknihy, adresa katalógu knižnice a priečinok na knihy (aj na SD karte).

Načítavanie, hľadanie aj sťahovanie sa dá kedykoľvek zrušiť. Rozhranie je v slovenčine,
češtine a angličtine podľa jazyka čítačky.

## Inštalácia

1. Stiahnite `knihovnicek-pocketbook.zip` z [Releases](../../releases).
2. Pripojte čítačku k počítaču cez USB a obsah zipu rozbaľte do **koreňa**
   čítačky (priečinok `applications` sa zlúči s existujúcim). Pribudne
   `applications/knihovnicek.app` a priečinok `applications/knihovnicek/`.
3. Odpojte čítačku a v menu **Aplikácie** spustite **knihovnicek** (po prvom
   spustení a reštarte sa zobrazuje ako **Knihovníček** s ikonou).
4. Pri prvom spustení sa aplikácia opýta na e-mail a heslo do Palmknihy a
   potom načíta vaše výpožičky.

Pri prvom spustení sa Knihovníček zapíše do menu aplikácií s vlastnou ikonou
(medzi aplikácie PocketBooku; do súboru `system/config/desktop/view.json`, pôvodný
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
| Kontrolovať aktualizácie automaticky | raz denne pri spustení zistí, či je nová verzia, a ponúkne jej inštaláciu; nainštaluje len verziu podpísanú autorom (predvolene zapnuté) |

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

1. V **Nastaveniach** ťuknite na **Mestská knižnica – katalóg** a vyberte svoju knižnicu (inú zadáte cez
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

Zobrazujú sa len e-knihy, ktoré sa dajú požičať (audioknihy a tlačené knihy nie).

Pri **Moje výpožičky**, vo výsledkoch hľadania a pred požičaním aplikácia ukáže, koľko e-kníh máte
požičaných z limitu knižnice (napr. „požičané 1 z 10“). Limit aj počet výpožičiek zisťuje z katalógu pri sťahovaní
výpožičiek, preto potrebuje heslo do knižnice.

### Otestované čítačky

| Čítačka | Model | Firmvér |
| --- | --- | --- |
| PocketBook Verse Pro | PB634 | 6.10 |
| PocketBook Touch HD 3 | PB632 | 6.11 |

Na iných PocketBookoch s firmvérom 6.x by mal Knihovníček fungovať tiež, len to zatiaľ nikto
nepotvrdil. Ak ho máte na inej čítačke, napíšte nám do [Issues](../../issues), či funguje.

### Overené knižnice

Overené adresy (november a december 2026). ✅ = otestované aj s aplikáciou v čítačke; pri ostatných je overené len to,
že sa v katalógu dajú nájsť e-knihy na požičanie. ⬇️ = knižnica e-knihy z Palmknihy požičiava (podľa jej webu alebo
[mapy Palmknihy](https://www.google.com/maps/d/viewer?mid=1YKFK_m4r5N07AlbNmHoPjcTBkanUOqFu)), ale v jej katalógu aplikácia nevie hľadať (chráni ho CAPTCHA,
v Ružinove a Malackách je systém ARL): v Knihovníčku funguje **len sťahovanie**, požičať treba na webe ([návod](#knižnice-s-captcha)).
🔍 = systém DaWinci: hľadanie je overené, **požičanie v aplikácii zatiaľ nikto nevyskúšal** (dajte nám vedieť v [Issues](../../issues)). Pozri [Požičanie v knižniciach s DaWinci](#požičanie-v-knižniciach-s-dawinci).
❔ = katalóg je napojený na Palmknihy, ale hľadanie a požičanie v aplikácii zatiaľ nikto nevyskúšal (dajte nám vedieť v [Issues](../../issues)):

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovenské knižnice

| &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Knižnica / Knihovna / Library | Adresa / Address | Otestované |
| :---: | --- | --- | :---: |
|  | <h3>Bratislavský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/40px-Coat_of_Arms_of_Bratislava.svg.png" height="24" alt="Bratislava"></a> | Mestská knižnica v Bratislave | `https://opac.mestskakniznica.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Petr%C5%BEalka.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Coat_of_Arms_of_Petr%C5%BEalka.svg/40px-Coat_of_Arms_of_Petr%C5%BEalka.svg.png" height="24" alt="Petržalka"></a> | Knižnica Petržalka, Bratislava | `https://petrzalka.tritius.sk` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/40px-Coat_of_Arms_of_Bratislava.svg.png" height="24" alt="Bratislava"></a> | Knižnica Ružinov, Bratislava | `https://www.library.sk/arl-ruz` | ⬇️ len sťahovanie |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/40px-Coat_of_Arms_of_Bratislava.svg.png" height="24" alt="Bratislava"></a> | Staromestská knižnica, Bratislava | `https://starlib.tritius.sk` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/40px-Coat_of_Arms_of_Bratislava.svg.png" height="24" alt="Bratislava"></a> | Knižnica Bratislava-Nové Mesto | `https://opac.kbnm.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Malacky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3d/Coat_of_Arms_of_Malacky.svg/40px-Coat_of_Arms_of_Malacky.svg.png" height="24" alt="Malacky"></a> | Knižnica MCK, Malacky | `https://arl4.library.sk/arl-mal` | ⬇️ len sťahovanie |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pezinok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/13/Coat_of_Arms_of_Pezinok.svg/40px-Coat_of_Arms_of_Pezinok.svg.png" height="24" alt="Pezinok"></a> | Malokarpatská knižnica v Pezinku | `https://pezinok.tritius.sk` | ❔ nevyskúšané |
|  | <h3>Trnavský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Trnava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b1/Coat_of_Arms_of_Trnava.svg/40px-Coat_of_Arms_of_Trnava.svg.png" height="24" alt="Trnava"></a> | Knižnica Juraja Fándlyho, Trnava | `https://ttkjf.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Senica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Senica.svg/40px-Coat_of_Arms_of_Senica.svg.png" height="24" alt="Senica"></a> | Záhorská knižnica, Senica | `https://sezk.dawinci.sk` | 🔍 požičanie nevyskúšané |
|  | <h3>Trenčiansky kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f9/Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg/40px-Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg.png" height="24" alt="Trenčín"></a> | Verejná knižnica Michala Rešetku v Trenčíne | `https://katalog.tsk.sk/library/vkmr` | ✅ |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Prievidza.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_Arms_of_Prievidza.svg/40px-Coat_of_Arms_of_Prievidza.svg.png" height="24" alt="Prievidza"></a> | Hornonitrianska knižnica v Prievidzi | `https://katalog.tsk.sk/library/hnkpd` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg/40px-Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg.png" height="24" alt="Považská Bystrica"></a> | Považská knižnica v Považskej Bystrici | `https://katalog.tsk.sk/library/kniznicapb` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png/20px-Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png" height="24" alt="Nové Mesto nad Váhom"></a> | Mestská knižnica Ľ. V. Riznera, Nové Mesto nad Váhom | `https://nmnv.dawinci.sk` | 🔍 požičanie nevyskúšané |
|  | <h3>Nitriansky kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nitra.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/05/Coat_of_Arms_of_Nitra.svg/40px-Coat_of_Arms_of_Nitra.svg.png" height="24" alt="Nitra"></a> | Krajská knižnica Karola Kmeťka, Nitra | `https://kkk.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/17/Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg/40px-Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg.png" height="24" alt="Nové Zámky"></a> | Knižnica Antona Bernoláka, Nové Zámky | `https://nzkab.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Levice.svg/40px-Coat_of_Arms_of_Levice.svg.png" height="24" alt="Levice"></a> | Tekovská knižnica, Levice | `https://tklv.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg/40px-Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg.png" height="24" alt="Topoľčany"></a> | Tribečská knižnica, Topoľčany | `https://topolcany.dawinci.sk` | 🔍 požičanie nevyskúšané |
|  | <h3>Žilinský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C5%BDilina.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c3/Coat_of_Arms_of_%C5%BDilina.svg/40px-Coat_of_Arms_of_%C5%BDilina.svg.png" height="24" alt="Žilina"></a> | Krajská knižnica v Žiline | `https://zsk.tritius.sk` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C4%8Cadca.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/79/Coat_of_Arms_of_%C4%8Cadca.svg/40px-Coat_of_Arms_of_%C4%8Cadca.svg.png" height="24" alt="Čadca"></a> | Kysucká knižnica v Čadci | `https://zsk.tritius.sk/library/cadca` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/76/Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg/40px-Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg.png" height="24" alt="Dolný Kubín"></a> | Oravská knižnica, Dolný Kubín | `https://zsk.tritius.sk/library/dolnykubin` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ru%C5%BEomberok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b9/Coat_of_Arms_of_Ru%C5%BEomberok.svg/40px-Coat_of_Arms_of_Ru%C5%BEomberok.svg.png" height="24" alt="Ružomberok"></a> | Mestská knižnica Ružomberok | `https://ruzomberok.tritius.sk` | ⬇️ len sťahovanie |
|  | <h3>Banskobystrický kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg/40px-Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg.png" height="24" alt="Banská Bystrica"></a> | Verejná knižnica Mikuláša Kováča, Banská Bystrica | `https://vkmk.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Zvolen.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Zvolen.svg/40px-Coat_of_Arms_of_Zvolen.svg.png" height="24" alt="Zvolen"></a> | Krajská knižnica Ľudovíta Štúra, Zvolen | `https://catalog.kskls.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Lu%C4%8Denec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/8/89/Coat_of_Arms_of_Lu%C4%8Denec.svg/40px-Coat_of_Arms_of_Lu%C4%8Denec.svg.png" height="24" alt="Lučenec"></a> | Novohradská knižnica, Lučenec | `https://nklc.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fd/Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg/40px-Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg.png" height="24" alt="Rimavská Sobota"></a> | Knižnica Mateja Hrebendu, Rimavská Sobota | `https://opac.kmh.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg/40px-Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg.png" height="24" alt="Veľký Krtíš"></a> | Hontiansko-novohradská knižnica A. H. Škultétyho, Veľký Krtíš | `https://katalog.hnk-vk.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5b/Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg/40px-Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg.png" height="24" alt="Kremnica"></a> | Knižnica Jána Kollára, Kremnica | `https://katalog.kjkk.sk` | 🔍 požičanie nevyskúšané |
|  | <h3>Prešovský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pre%C5%A1ov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4c/Coat_of_Arms_of_Pre%C5%A1ov.svg/40px-Coat_of_Arms_of_Pre%C5%A1ov.svg.png" height="24" alt="Prešov"></a> | Krajská knižnica P. O. Hviezdoslava, Prešov | `https://kpoh.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Poprad.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/9b/Coat_of_Arms_of_Poprad.svg/40px-Coat_of_Arms_of_Poprad.svg.png" height="24" alt="Poprad"></a> | Podtatranská knižnica, Poprad | `https://pppk.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bardejov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/de/Coat_of_Arms_of_Bardejov.svg/40px-Coat_of_Arms_of_Bardejov.svg.png" height="24" alt="Bardejov"></a> | Okresná knižnica Dávida Gutgesela, Bardejov | `https://bjkdg.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levo%C4%8Da.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1c/Coat_of_Arms_of_Levo%C4%8Da.svg/40px-Coat_of_Arms_of_Levo%C4%8Da.svg.png" height="24" alt="Levoča"></a> | Knižnica Jána Henkela, Levoča | `https://levoca.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Humenn%C3%A9.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/00/Coat_of_arms_of_Humenn%C3%A9.png/20px-Coat_of_arms_of_Humenn%C3%A9.png" height="24" alt="Humenné"></a> | Vihorlatská knižnica, Humenné | `https://hevk.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg/40px-Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg.png" height="24" alt="Stará Ľubovňa"></a> | Ľubovnianska knižnica, Stará Ľubovňa | `https://sllk.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Svidn%C3%ADk.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c7/Coat_of_Arms_of_Svidn%C3%ADk.svg/40px-Coat_of_Arms_of_Svidn%C3%ADk.svg.png" height="24" alt="Svidník"></a> | Podduklianska knižnica, Svidník | `https://skpk.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5f/Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg/40px-Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg.png" height="24" alt="Vranov nad Topľou"></a> | Hornozemplínska knižnica, Vranov nad Topľou | `https://vthk.dawinci.sk` | 🔍 požičanie nevyskúšané |
|  | <h3>Košický kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Igl%C3%B3.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coa_Slovakia_Town_Igl%C3%B3.svg/40px-Coa_Slovakia_Town_Igl%C3%B3.svg.png" height="24" alt="Spišská Nová Ves"></a> | Spišská knižnica, Spišská Nová Ves | `https://snv.tritius.sk` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Michalovce.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Michalovce.svg/40px-Coat_of_Arms_of_Michalovce.svg.png" height="24" alt="Michalovce"></a> | Zemplínska knižnica Gorazda Zvonického, Michalovce | `https://michalovce.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Trebi%C5%A1ov.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/66/Coat_of_arms_of_Trebi%C5%A1ov.png/20px-Coat_of_arms_of_Trebi%C5%A1ov.png" height="24" alt="Trebišov"></a> | Zemplínska knižnica, Trebišov | `https://trebisov.dawinci.sk` | 🔍 požičanie nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f7/Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg/40px-Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg.png" height="24" alt="Rožňava"></a> | Gemerská knižnica Pavla Dobšinského, Rožňava | `https://roznava.dawinci.sk` | 🔍 požičanie nevyskúšané |

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> České knižnice

| &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Knižnica / Knihovna / Library | Adresa / Address | Otestované |
| :---: | --- | --- | :---: |
|  | <h3>Jihočeský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a7/CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg/40px-CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg.png" height="24" alt="Český Krumlov"></a> | Městská knihovna v Českém Krumlově | `https://ckrumlov.tritius.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:CoA_Vimperk.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/90/CoA_Vimperk.png/40px-CoA_Vimperk.png" height="24" alt="Vimperk"></a> | Městská knihovna Vimperk | `https://vimperk.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Volyn%C4%9B_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/98/Volyn%C4%9B_CoA.svg/40px-Volyn%C4%9B_CoA.svg.png" height="24" alt="Volyně"></a> | Městská knihovna Volyně | `https://volyne.tritius.cz` | ❔ nevyskúšané |
|  | <h3>Jihomoravský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b6/Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg/40px-Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg" height="24" alt="Moravský Krumlov"></a> | Městská knihovna Moravský Krumlov | `https://mkrumlov.tritius.cz` | ❔ nevyskúšané |
|  | <h3>Karlovarský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/40px-Karlovy_Vary_COA.svg.png" height="24" alt="Karlovy Vary"></a> | Krajská knihovna Karlovy Vary | `https://katalog.knihovnakv.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/40px-Karlovy_Vary_COA.svg.png" height="24" alt="Karlovy Vary"></a> | Městská knihovna Karlovy Vary | `https://mkkv.tritius.cz` | ⬇️ len sťahovanie |
|  | <h3>Kraj Vysočina</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/6d/Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png/40px-Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png" height="24" alt="Havlíčkův Brod"></a> | Krajská knihovna Vysočiny, Havlíčkův Brod | `https://tritius.kkvysociny.cz` | ⬇️ len sťahovanie |
| <a href="https://commons.wikimedia.org/wiki/File:Pelhrimov.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/Pelhrimov.gif/40px-Pelhrimov.gif" height="24" alt="Pelhřimov"></a> | Městská knihovna Pelhřimov | `https://tritius.knih-pe.cz` | ⬇️ len sťahovanie |
| <a href="https://commons.wikimedia.org/wiki/File:Telc_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/2/20/Telc_CoA.png/40px-Telc_CoA.png" height="24" alt="Telč"></a> | Městská knihovna Telč | `https://mktelc.tritius.cz` | ⬇️ len sťahovanie |
| <a href="https://commons.wikimedia.org/wiki/File:CoA_of_Trebic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c5/CoA_of_Trebic.svg/40px-CoA_of_Trebic.svg.png" height="24" alt="Třebíč"></a> | Městská knihovna v Třebíči | `https://trebic.tritius.cz` | ⬇️ len sťahovanie |
|  | <h3>Královéhradecký kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Dobru%C5%A1ka_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/57/Dobru%C5%A1ka_CoA_CZ.svg/40px-Dobru%C5%A1ka_CoA_CZ.svg.png" height="24" alt="Dobruška"></a> | Městská knihovna Dobruška | `https://dobruska.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:N%C3%A1chod_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/62/N%C3%A1chod_CoA_CZ.svg/40px-N%C3%A1chod_CoA_CZ.svg.png" height="24" alt="Náchod"></a> | Knihovna Náchod | `https://nachod.tritius.cz` | ⬇️ len sťahovanie |
|  | <h3>Liberecký kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Jilemnice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d8/Jilemnice_CoA_CZ.svg/40px-Jilemnice_CoA_CZ.svg.png" height="24" alt="Jilemnice"></a> | Městská knihovna Jaroslava Havlíčka, Jilemnice | `https://jilemnice.tritius.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Nov%C3%BD_Bor_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/38/Nov%C3%BD_Bor_CoA_CZ.svg/40px-Nov%C3%BD_Bor_CoA_CZ.svg.png" height="24" alt="Nový Bor"></a> | Knihovna Vladislava Jindry, Nový Bor | `https://novybor.tritius.cz` |  |
|  | <h3>Moravskoslezský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Cesky_Tesin_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d2/Cesky_Tesin_CoA.png/40px-Cesky_Tesin_CoA.png" height="24" alt="Český Těšín"></a> | Městská knihovna Český Těšín | `https://ceskytesin.tritius.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Opava_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f4/Opava_CoA.svg/40px-Opava_CoA.svg.png" height="24" alt="Opava"></a> | Knihovna Petra Bezruče v Opavě | `https://kpbo.tritius.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Ostrava_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a1/Ostrava_CoA_CZ.svg/40px-Ostrava_CoA_CZ.svg.png" height="24" alt="Ostrava"></a> | Knihovna města Ostravy | `https://tritius.kmo.cz` | ⬇️ len sťahovanie |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_T%C5%99inec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1f/Coat_of_arms_of_T%C5%99inec.svg/40px-Coat_of_arms_of_T%C5%99inec.svg.png" height="24" alt="Třinec"></a> | Knihovna Třinec | `https://tritius.knihovnatrinec.cz` | ✅ |
|  | <h3>Olomoucký kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Litovel.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fa/Znak_m%C4%9Bsta_Litovel.png/40px-Znak_m%C4%9Bsta_Litovel.png" height="24" alt="Litovel"></a> | Městská knihovna Litovel | `https://litovel.tritius.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/53/Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg/40px-Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg.png" height="24" alt="Olomouc"></a> | Knihovna města Olomouce | `https://tritius.kmol.cz` |  |
|  | <h3>Pardubický kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Pardubice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/0e/Pardubice_CoA_CZ.svg/40px-Pardubice_CoA_CZ.svg.png" height="24" alt="Pardubice"></a> | Krajská knihovna v Pardubicích | `https://kkpce.tritius.cz` |  |
|  | <h3>Plzeňský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/91/Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif/40px-Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif" height="24" alt="Horní Bříza"></a> | Městská knihovna Horní Bříza | `https://hornibriza.tritius.cz` | ❔ nevyskúšané |
|  | <h3>Středočeský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/40px-Kladno_CoA.png" height="24" alt="Kladno"></a> | Městská knihovna Kladno | `https://mkkl.tritius.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Kol%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/12/Kol%C3%ADn.svg/40px-Kol%C3%ADn.svg.png" height="24" alt="Kolín"></a> | Městská knihovna Kolín | `https://kolin.tritius.cz` | ⬇️ len sťahovanie |
| <a href="https://commons.wikimedia.org/wiki/File:M%C4%9Bln%C3%ADk_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7f/M%C4%9Bln%C3%ADk_CoA_CZ.svg/40px-M%C4%9Bln%C3%ADk_CoA_CZ.svg.png" height="24" alt="Mělník"></a> | Městská knihovna Mělník | `https://melnik.tritius.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Nymburk_CoA_CZ.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Nymburk_CoA_CZ.jpg/40px-Nymburk_CoA_CZ.jpg" height="24" alt="Nymburk"></a> | Městská knihovna Nymburk | `https://tritius.knihovnanymburk.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3c/Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif/40px-Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif" height="24" alt="Poděbrady"></a> | Městská knihovna Poděbrady | `https://tritius.knihovnapodebrady.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:CZE_Sedl%C4%8Dany_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/CZE_Sedl%C4%8Dany_COA.svg/40px-CZE_Sedl%C4%8Dany_COA.svg.png" height="24" alt="Sedlčany"></a> | Městská knihovna Sedlčany | `https://sedlcany.tritius.cz` | ❔ nevyskúšané |
|  | <h3>Ústecký kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:B%C3%ADlina_m%C4%9Bsto_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/B%C3%ADlina_m%C4%9Bsto_znak.png/40px-B%C3%ADlina_m%C4%9Bsto_znak.png" height="24" alt="Bílina"></a> | Městská knihovna Bílina | `https://tritius.knihovnabilina.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:ChomutovCoA.PNG"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1e/ChomutovCoA.PNG/40px-ChomutovCoA.PNG" height="24" alt="Chomutov"></a> | Chomutovská knihovna | `https://chomutovskaknihovna.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg/40px-Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg" height="24" alt="Děčín"></a> | Městská knihovna Děčín | `https://decin.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:J%C3%ADlov%C3%A9_Herb.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/65/J%C3%ADlov%C3%A9_Herb.svg/40px-J%C3%ADlov%C3%A9_Herb.svg.png" height="24" alt="Jílové"></a> | Městská knihovna Jílové | `https://jilove.tritius.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:Most_CoA.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Most_CoA.gif/40px-Most_CoA.gif" height="24" alt="Most"></a> | Městská knihovna Most | `https://most.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:CoA_of_Teplice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/08/CoA_of_Teplice.svg/40px-CoA_of_Teplice.svg.png" height="24" alt="Teplice"></a> | Regionální knihovna Teplice | `https://tritius.knihovna-teplice.cz` | ❔ nevyskúšané |
| <a href="https://commons.wikimedia.org/wiki/File:CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/ff/CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg/40px-CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg.png" height="24" alt="Ústí nad Labem"></a> | Knihovna Ústeckého kraje, Ústí nad Labem | `https://tritius.knihovnauk.cz` |  |
|  | <h3>Zlínský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:UH_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4d/UH_znak.png/40px-UH_znak.png" height="24" alt="Uherské Hradiště"></a> | Knihovna BBB, Uherské Hradiště | `https://knihovnabbb.tritius.cz` |  |

Všetky tieto knižnice sú priamo v menu (podľa krajov); pri ⬇️ aplikácia namiesto hľadania ukáže adresu, kde si knihu požičať. Adresa inej knižnice s katalógom Tritius vyzerá podobne (napr. `https://katalog.<knižnica>.sk`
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
   máva v adrese `dawinci.sk` alebo `?fn=`. Iné katalógy (napr. Clavius, KOHA, ARL, Verbis/Portaro)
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

### Knižnice s CAPTCHA

*Rovnaký postup platí pre Knižnicu Ružinov a Knižnicu MCK Malacky; tie CAPTCHA nemajú, ale ich systém ARL Knihovníček nepozná.*

Niektoré katalógy Tritius chcú pri hľadaní overiť, že nie ste robot (stránka „Human Verification“
s lampou a posuvníkom). Čítačka ju nevie zobraziť, preto v nich Knihovníček nevyhľadáva ani nepožičiava.
Výpožičky z nich však stiahne:

1. V mobile alebo počítači otvorte katalóg svojej knižnice a overenie vyriešte.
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
- vyhľadáva len v katalógoch Tritius a DaWinci (v druhých nevie zistiť, koľko e-kníh máte práve požičaných),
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
Vydanie vznikne pushnutím tagu `vX.Y.Z`.

## Licencia

GPL-3.0 (pozri [LICENSE](LICENSE)).
