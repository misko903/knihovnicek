# Knihovníček pre PocketBook

**Slovensky** · [Česky](README.cs.md) · [English](README.en.md)

### 📚 Požičiavajte si e-knihy z knižnice rovno v čítačke PocketBook. Funguje so slovenskými aj českými knižnicami!

Požičiavajte si e-knihy zo **slovenských a českých knižníc** (cez Palmknihy)
a majte ich v čítačke na jedno ťuknutie – bez počítača, bez kábla, bez
preposielania súborov. Výpožičky sa stiahnu do čítačky a otvárajú sa v bežnej
čítačke PocketBooku.

Knihovníček je samostatná aplikácia pre čítačky **PocketBook** (firmvér 6.x).
Nepotrebuje KOReader, server ani počítač: s Palmknihy komunikuje priamo z čítačky.
Ak používate KOReader, je tu aj [plugin Knihovníček pre KOReader](https://github.com/misko903/knihovnicek.koplugin).

Čo vie:

- **Moje výpožičky** – zoznam aktuálnych výpožičiek z Palmknihy (s dátumom
  vypršania; výpožičky, ktoré končia do 3 dní, ukáže už na hlavnej obrazovke); ťuknutím knihu stiahnete, otvoríte alebo zmažete,
- **Stiahnuť nové výpožičky** – stiahne všetky e-knihy, ktoré ešte nemáte,
- **Zmazať prepadnuté knihy** – zmaže súbory výpožičiek, ktorým skončila lehota,
- **Nastavenia** – prihlásenie do Palmknihy a priečinok na knihy (aj na SD karte).

Načítavanie aj sťahovanie sa dá kedykoľvek zrušiť. Rozhranie je v slovenčine,
češtine a angličtine podľa jazyka čítačky.

## Inštalácia

1. Stiahnite `knihovnicek-pocketbook.zip` z [Releases](../../releases).
2. Pripojte čítačku k počítaču cez USB a obsah zipu rozbaľte do **koreňa**
   čítačky (priečinok `applications` sa zlúči s existujúcim). Pribudne
   `applications/knihovnicek.app` a priečinok `applications/knihovnicek/`.
3. Odpojte čítačku a v menu **Aplikácie** spustite **knihovnicek** (po prvom
   spustení a reštarte sa zobrazuje ako **Knihovníček** s ikonou).
4. Pri prvom spustení sa aplikácia opýta na e-mail a heslo do Palmknihy a
   potom stiahne vaše výpožičky.

Pri prvom spustení sa Knihovníček zapíše do menu aplikácií s vlastnou ikonou
(medzi aplikácie PocketBooku; do súboru `system/config/desktop/view.json`, pôvodný
súbor si uloží ako `view.json.knihovnicek.bak`). Ikona sa ukáže po reštarte čítačky.

## Nastavenie

| Položka | Význam |
| --- | --- |
| E-mail / heslo Palmknihy | prihlásenie do účtu Palmknihy |
| Priečinok | kam sa sťahujú knihy; predvolene `Knihovnicek` vo vnútornej pamäti |
| Sťahovať nové výpožičky pri spustení | po spustení sa pripojí na Wi-Fi a stiahne nové výpožičky (predvolene zapnuté) |
| Mazať prepadnuté knihy pri spustení | po spustení zmaže súbory výpožičiek, ktorým skončila lehota (predvolene vypnuté) |
| Kontrolovať aktualizácie automaticky | raz denne pri spustení zistí, či je nová verzia, a ponúkne jej inštaláciu (predvolene zapnuté) |

Pri zmene priečinka sa už stiahnuté knihy nepresúvajú – zostanú tam, kde sú, a
dajú sa z aplikácie ďalej otvárať aj mazať.

Údaje sa ukladajú ako obyčajný text v `system/config/knihovnicek.cfg`
(stav výpožičiek v `knihovnicek-books.json`). Záznam o činnosti (pri
problémoch ho pošlite) je v `system/knihovnicek.log`.

## Ako sa požičiavajú e-knihy

E-knihu si môžete požičať priamo na webovej stránke svojej knižnice – Knihovníček
potom výpožičku stiahne do čítačky. Návod na registráciu a požičiavanie
e-kníh (vrátane prepojenia knižničného účtu s Palmknihy) nájdete na webovej
stránke vašej knižnice.

## Obmedzenia

Aplikácia zatiaľ:

- beží na PocketBookoch s firmvérom 6.x (vyskúšané na PocketBook Verse Pro),
- pracuje len s e-knihami (audioknihy preskakuje),
- nevie vyhľadávať v katalógu knižnice (to vie [plugin pre KOReader](https://github.com/misko903/knihovnicek.koplugin)).

Aktívnu výpožičku, ktorej súbor zmažete, aplikácia skryje až do vypršania lehoty,
takže sa už nesťahuje znova.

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
