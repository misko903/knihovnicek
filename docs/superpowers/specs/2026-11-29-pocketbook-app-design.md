# Knihovníček pre PocketBook – návrh

Dátum: 2026-11-29 · Repo: https://github.com/misko903/knihovnicek

## Prečo

Plugin [knihovnicek.koplugin](https://github.com/misko903/knihovnicek.koplugin)
funguje len v KOReaderi. Väčšina majiteľov PocketBookov KOReader nemá a
inštalovať ho nechce. Táto aplikácia im dá to isté priamo v PocketBooku:
vypožičané e-knihy z Palmknihy sa stiahnu do čítačky a otvoria sa v bežnej
čítačke PocketBooku.

## Ciele (prvá verzia)

- Samostatná natívna aplikácia `knihovnicek.app` v menu aplikácií PocketBooku.
- Prihlásenie do Palmknihy (e-mail a heslo cez systémovú klávesnicu).
- **Moje výpožičky**: zoznam s názvom, autorom, stavom (stiahnutá / nestiahnutá /
  prepadnutá) a dátumom vypršania. Ťuknutím na knihu sa dá stiahnuť, otvoriť alebo zmazať.
- **Stiahnuť nové výpožičky**: stiahne všetky, ktoré v čítačke ešte nie sú.
- **Zmazať prepadnuté knihy**: na požiadanie.
- **Nastavenia**: e-mail, heslo, priečinok pre knihy. Priečinok si používateľ
  vyberie sám, predvolený je `/mnt/ext1/Knihovnicek/` (požiadavka misko903).
- Rozhranie v slovenčine, češtine a angličtine podľa jazyka čítačky.
- Testované na PocketBook Verse Pro (PB634, firmvér 6.x). Cieľom sú všetky
  PocketBooky s firmvérom 6.x.

## Mimo prvej verzie

- Vyhľadávanie a požičiavanie z katalógu tsk.sk (príde v ďalšej verzii; návrh:
  `2026-11-30-katalog-search-design.md`).
- Samoaktualizácia a automatické mazanie prepadnutých kníh na pozadí.
- Audioknihy (rovnako ako v plugine sa preskakujú).
- Staré čítačky s firmvérom 5.x (prípadne neskôr ako samostatný build).

## Čo by bol neúspech, aj keby to „fungovalo“

- Aplikácia, ktorá zamrzne alebo ukáže prázdnu obrazovku, kým sa načítavajú
  výpožičky (Palmknihy obnovuje výpožičky aj 1–2 minúty). Počas čakania musí
  byť vidno hlásenie.
- Stiahnuté knihy sa neobjavia v knižnici PocketBooku.
- Zmazanie aktívnej výpožičky, po ktorom ju „Stiahnuť nové“ hneď stiahne znova
  (plugin si ju pamätá ako „zmazanú“ až do vypršania, toto správanie zostáva).

## Obmedzenia

- Natívny kód v C++14 (GCC 6.3 zo SDK), knižnica InkView.
- Kompilácia cez oficiálne SDK `pocketbook/SDK_6.3.0`, vetva `6.5`, toolchain
  `SDK-B288` (ARM, firmvér 6.x).
- Na sieť sa používa `libcurl` z čítačky (SDK má hlavičky). Wi-Fi zapína systém
  (`NetConnect`).
- Na čítačke sa dá testovať len ručne (misko903 nahrá build a pošle výsledok).
  Preto musí byť všetko, čo sa dá, testovateľné aj na PC.

## Spôsoby, ktoré sme zvažovali

| Spôsob | Výhody a nevýhody | Rozhodnutie |
| --- | --- | --- |
| **A) Natívna aplikácia C++ / InkView** | vyzerá ako súčasť čítačky, má HTTPS cez libcurl; najviac kódu, slabá dokumentácia SDK | **vybrané** (misko903) |
| B) Shell skript `.app` s `curl` | málo kódu; firmvér často nemá curl s HTTPS, takmer žiadne rozhranie | zamietnuté |
| C) Prenosný KOReader ako „aplikácia“ | pre ľudí bez KOReaderu nemá zmysel | zamietnuté |

## Ako to bude postavené

### Časti kódu

- `src/core/`: čistý C++ bez InkView a bez siete, testovateľný na PC:
  - spracovanie odpovedí Palmknihy (login → token, `/rents/?refresh` →
    zoznam, `/v3/books/file/<palm_id>/<variant>/` → URL súboru),
  - parsovanie dátumu `end_time` (ISO 8601 s časovou zónou), `safeName`,
    parsovanie query stringu, prípona podľa `Content-Type` alebo `Content-Disposition`,
  - stav výpožičiek: `new` / `ok` / `deleted`, rovnaké pravidlá ako v plugine
    (`booksToDownload`, `deleteBook`, `cleanExpired`),
  - texty v troch jazykoch (prevzaté z `nk_i18n.lua`).
- `src/net/`: HTTP cez libcurl (JSON požiadavky, sťahovanie do `.part` a
  premenovanie).
- `src/ui/`: obrazovky v InkView (hlavné menu, zoznam výpožičiek, dialóg knihy,
  nastavenia, hlásenie „Načítavam…“ a priebeh sťahovania).
- `third_party/cJSON`: na spracovanie JSON.

API Palmknihy je rovnaké ako v `nk_palmknihy.lua` (BASE
`https://prodapp.palmknihy.cz`, hlavička `Authorization: Bearer <token>`,
`cdn.palmknihy.cz` URL z parametra `url`).

### Kam sa čo ukladá (moje rozhodnutia)

- Knihy: predvolene `/mnt/ext1/Knihovnicek/` (koreň vnútornej pamäte), aby ich
  knižnica PocketBooku sama našla. V **Nastavenia → Priečinok** sa vyberá
  systémovým výberom priečinka (`OpenDirectorySelector` v InkView), takže
  sa dá zvoliť aj SD karta (`/mnt/ext2/...`). Ak vybraný priečinok neexistuje
  alebo sa doň nedá zapisovať, aplikácia to oznámi a nechá pôvodný.
  Pri zmene priečinka sa už stiahnuté knihy nepresúvajú: každá výpožička si
  pamätá svoj priečinok (ako `book.dir` v plugine), takže sa dá stále otvoriť aj
  zmazať a nové knihy idú do nového priečinka.
- Nastavenia: `/mnt/ext1/system/config/knihovnicek.cfg` (obyčajný text, ako v plugine).
- Stav výpožičiek: `/mnt/ext1/system/config/knihovnicek-books.json`.

### Obrazovky (moje rozhodnutia)

```
Knihovníček
 ├ Moje výpožičky          → zoznam → ťuk na knihu: Stiahnuť / Otvoriť / Zmazať
 ├ Stiahnuť nové výpožičky
 ├ Zmazať prepadnuté knihy
 ├ Nastavenia              → E-mail, Heslo, Priečinok (výber priečinka, ukazuje aktuálny)
 └ O aplikácii             → verzia, odkaz na repo
```

Pri prvom spustení bez e-mailu a hesla sa aplikácia rovno opýta na prihlásenie.
„Otvoriť“ spustí systémovú čítačku PocketBooku pre daný súbor.

### Build a vydanie

- CMake + toolchain súbor zo SDK.
- GitHub Actions: pri každom pushi skompiluje a spustí testy `src/core` na PC
  (Linux, g++) a skompiluje `knihovnicek.app` cez SDK (SDK sa sťahuje s
  `--depth 1`, uloží sa do cache).
- Pri tagu `v*` vytvorí Release so zip súborom: `applications/knihovnicek.app` (+ README).
  Inštalácia: rozbaliť do koreňa čítačky (pripojenej cez USB).

## Riziká, ktoré má rozhodnúť staviteľ (pri skúšaní na čítačke)

- **Certifikáty HTTPS:** nie je isté, kde má firmvér CA certifikáty pre
  libcurl. Najprv sa skúsia systémové; ak zlyhajú, aplikácia pribalí
  `cacert.pem` vedľa seba.
- **Ktorý libcurl firmvér obsahuje** (SDK má variant `openssl` aj `nspr`):
  linkuje sa dynamicky proti tomu, ktorý je na čítačke. Overí sa na prvom builde.
- Presné volania InkView pre zoznam, klávesnicu a otvorenie knihy sa overia na
  ukážkach v SDK.

## Prvý míľnik na čítačke

Ešte pred celým rozhraním sa vydá „sonda“: aplikácia, ktorá sa spustí, zapne
Wi-Fi, prihlási sa do Palmknihy a ukáže počet výpožičiek alebo chybu. Tým sa
overí build, libcurl, certifikáty aj sieť, kým sa postaví zvyšok.
