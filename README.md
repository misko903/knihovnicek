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

## Otestované čítačky

| Čítačka | Model | Firmvér |
| --- | --- | --- |
| PocketBook Verse Pro | PB634 | 6.10 |
| PocketBook Touch HD 3 | PB632 | 6.11 |

Na iných PocketBookoch s firmvérom 6.x by mal Knihovníček fungovať tiež, len to zatiaľ nikto
nepotvrdil. Ak ho máte na inej čítačke, napíšte nám do [Issues](../../issues), či funguje.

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
súbor si uloží ako `view.json.knihovnicek.bak`). Ikona sa ukáže po reštarte čítačky.

## Nastavenie

| Položka | Význam |
| --- | --- |
| E-mail (Palmknihy a mestská knižnica) | e-mail, ktorým sa prihlasujete do Palmknihy aj do mestskej knižnice |
| Heslo Palmknihy | heslo do účtu Palmknihy |
| Mestská knižnica – katalóg | nepovinné – výber z overených knižníc alebo **Vlastná adresa…** katalógu Tritius (pozri [Vyhľadávanie v knižnici](#vyhľadávanie-v-knižnici)) |
| Heslo do knižnice (väčšinou rodné číslo) | heslo, ktorým sa prihlasujete na webe knižnice – väčšinou rodné číslo; bez neho sa dá len hľadať, nie požičať |
| Priečinok | kam sa sťahujú knihy; predvolene `Knihovnicek` vo vnútornej pamäti |
| Sťahovať nové výpožičky pri spustení | po spustení sa pripojí na Wi-Fi a stiahne nové výpožičky (predvolene vypnuté) |
| Mazať prepadnuté knihy pri spustení | po spustení zmaže súbory výpožičiek, ktorým skončila lehota (predvolene vypnuté) |
| Kontrolovať aktualizácie automaticky | raz denne pri spustení zistí, či je nová verzia, a ponúkne jej inštaláciu (predvolene zapnuté) |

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
3. Ťuknite na knihu – ukáže sa obálka a popis – a potom na **Požičať**. Následne aplikácia ponúkne stiahnutie nových
   výpožičiek (nová výpožička sa v Palmknihy niekedy objaví až o chvíľu).

Zobrazujú sa len e-knihy, ktoré sa dajú požičať (audioknihy a tlačené knihy nie).

Pri **Moje výpožičky**, vo výsledkoch hľadania a pred požičaním aplikácia ukáže, koľko e-kníh máte
požičaných z limitu knižnice (napr. „požičané 1 z 10“). Limit aj počet výpožičiek zisťuje z katalógu pri sťahovaní
výpožičiek, preto potrebuje heslo do knižnice.

Overené adresy (november 2026). ✅ = otestované aj s aplikáciou v čítačke; pri ostatných je overené len to,
že sa v katalógu dajú nájsť e-knihy na požičanie:

| Knižnica / Knihovna / Library | Adresa / Address | Otestované |
| --- | --- | :---: |
| Verejná knižnica Michala Rešetku v Trenčíne | `https://katalog.tsk.sk/library/vkmr` | ✅ |
| Hornonitrianska knižnica v Prievidzi | `https://katalog.tsk.sk/library/hnkpd` |  |
| Považská knižnica v Považskej Bystrici | `https://katalog.tsk.sk/library/kniznicapb` |  |
| Knižnica Petržalka, Bratislava | `https://petrzalka.tritius.sk` |  |
| Spišská knižnica, Spišská Nová Ves | `https://snv.tritius.sk` |  |
| Chomutovská knihovna | `https://chomutovskaknihovna.tritius.cz` |  |
| Městská knihovna Děčín | `https://decin.tritius.cz` |  |
| Krajská knihovna Karlovy Vary | `https://katalog.knihovnakv.cz` |  |
| Městská knihovna Most | `https://most.tritius.cz` |  |
| Knihovna města Olomouce | `https://tritius.kmol.cz` |  |
| Krajská knihovna v Pardubicích | `https://kkpce.tritius.cz` |  |
| Knihovna Třinec | `https://tritius.knihovnatrinec.cz` | ✅ |
| Knihovna BBB, Uherské Hradiště | `https://knihovnabbb.tritius.cz` |  |
| Knihovna Ústeckého kraje, Ústí nad Labem | `https://tritius.knihovnauk.cz` |  |

Tieto knižnice sú priamo v menu. Adresa inej knižnice s katalógom Tritius vyzerá podobne (napr. `https://katalog.<knižnica>.sk`
alebo `…/library/<kód>`); ak vám funguje, dajte vedieť a pridáme ju sem.

<details>
<summary>Ďalšie katalógy Tritius (bez e-kníh na požičanie)</summary>

V týchto katalógoch sa 30. 11. 2026 nenašli žiadne e-knihy, ktoré by sa dali požičať. Ak to knižnica zmení, dajú sa zadať cez **Vlastná adresa…**.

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
| Krajská knižnica v Žiline | `https://zsk.tritius.sk` |
| Kysucká knižnica v Čadci | `https://zsk.tritius.sk/library/cadca` |
| Liptovská knižnica, Liptovský Mikuláš | `https://zsk.tritius.sk/library/liptovskymikulas` |
| Oravská knižnica, Dolný Kubín | `https://zsk.tritius.sk/library/dolnykubin` |
| Turčianska knižnica v Martine | `https://zsk.tritius.sk/library/martin` |
| Súborný katalóg Žilinského kraja | `https://zsk.tritius.sk/library/skzsk` |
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
2. Overte, že je to **Tritius**: na karte prehliadača je napísané „Katalóg Tritius | …“
   a v pätičke stránky „© Tritius Solutions“. Iné katalógy (napr. Clavius, KOHA, DaWinci,
   ARL, Verbis/Portaro) Knihovníček nevie.
3. Skopírujte adresu z riadku prehliadača:
   - ak obsahuje `/library/<kód>`, stačí po kód, napr. `https://katalog.tsk.sk/library/vkmr`,
   - inak stačí začiatok, napr. `https://tritius.knihovnatrinec.cz`.

   Zvyšok adresy (napr. `/search?q=…` alebo `/detail/…`) Knihovníček odstráni sám, `https://` netreba.
4. Overte, že knižnica požičiava e-knihy z Palmknihy: vyhľadajte v katalógu napr. `palmknihy`.
   Pri e-knihách, ktoré sa dajú požičať, je tlačidlo **Požičať E-knihu**. Ak tam nie je,
   Knihovníček v tomto katalógu nič na požičanie nenájde.
5. V Knihovníčku zvoľte **Nastavenia → Mestská knižnica – katalóg → Vlastná adresa…**, zadajte adresu
   a potom **Heslo do knižnice** (prihlasuje sa rovnakým e-mailom ako do Palmknihy).

Ak vám iná knižnica funguje, napíšte nám ju v [Issues](../../issues) a pridáme ju do menu.

## Ako sa požičiavajú e-knihy

E-knihu si môžete požičať aj priamo na webovej stránke svojej knižnice – Knihovníček
potom výpožičku stiahne do čítačky. Návod na registráciu a požičiavanie
e-kníh (vrátane prepojenia knižničného účtu s Palmknihy) nájdete na webovej
stránke vašej knižnice.

## Obmedzenia

Aplikácia zatiaľ:

- beží na PocketBookoch s firmvérom 6.x (pozri [Otestované čítačky](#otestované-čítačky)),
- pracuje len s e-knihami (audioknihy preskakuje),
- vyhľadáva len v katalógoch Tritius (nie napr. v Mestskej knižnici v Bratislave),
- nevie pracovať s katalógmi Tritius chránenými overením „Human Verification“ (CAPTCHA) –
  napr. Knihovna města Ostravy a Krajská knihovna Vysočiny.

Aktívnu výpožičku, ktorej súbor zmažete, aplikácia skryje až do vypršania lehoty,
takže sa už sama nesťahuje. Znova ju stiahnete cez **Moje výpožičky** → **Stiahnuť znova zmazané**.

## Pôvod a poďakovanie

Komunikácia s Palmknihy vychádza z projektu [Neknihy](https://github.com/thalman/neknihy),
ktorý vytvoril **Tomáš Halman** ([@thalman](https://github.com/thalman)), cez fork
[Neknihy NextGen](https://github.com/misko903/neknihy) a plugin
[knihovnicek.koplugin](https://github.com/misko903/knihovnicek.koplugin) (autor: misko903).

Ikony: [Material Design Icons](https://pictogrammers.com/library/mdi/) (Pictogrammers,
Apache 2.0, pozri `third_party/MDI-LICENSE`). JSON: [cJSON](https://github.com/DaveGamble/cJSON) (MIT).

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
