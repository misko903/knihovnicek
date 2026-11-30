# Vyhľadávanie a požičiavanie z katalógu knižnice – návrh

Dátum: 2026-11-30 · Repo: https://github.com/misko903/knihovnicek

## Prečo

Plugin [knihovnicek.koplugin](https://github.com/misko903/knihovnicek.koplugin)
vie e-knihu v katalógu knižnice nielen nájsť, ale aj rovno požičať. Požičaná
kniha sa potom objaví vo výpožičkách Palmknihy a stiahne sa. Aplikácia pre
PocketBook vie zatiaľ len sťahovať výpožičky, ktoré si človek urobil inde
(na webe knižnice). Pôvodný návrh vyhľadávanie nechal „na ďalšiu verziu“
(`2026-11-29-pocketbook-app-design.md`, *Mimo prvej verzie*). Touto zmenou sa
celý postup, teda nájsť, požičať, stiahnuť a čítať, dá urobiť v čítačke
bez počítača.

## Ciele

- **Vyhľadať v knižnici**: hľadanie e-kníh v katalógu **Tritius**. Na Tritiuse
  beží katalog.tsk.sk (knižnice Trenčianskeho kraja), tritius.knihovnatrinec.cz
  (Knihovna Třinec) a ďalšie české a slovenské knižnice.
- Zoznam výsledkov (názov, autori) so stránkovaním. Ťuknutím na knihu sa
  ponúkne **Požičať**.
- Po úspešnom požičaní ponúknuť stiahnutie nových výpožičiek (existujúca
  funkcia *Stiahnuť nové výpožičky*).
- **Adresa katalógu sa zadáva ručne** (požiadavka misko903). Overené adresy
  budú v README (SK, CS, EN).
- Texty v slovenčine, češtine a angličtine.

## Mimo tejto verzie

- Mestská knižnica v Bratislave (systém DaWinci, v neknihy len hľadanie).
- Audioknihy (aplikácia ich ani nesťahuje), tlačené knihy.
- Ukladanie histórie hľadaní, obálky kníh vo výsledkoch, detail knihy.

## Čo by bol neúspech, aj keby to „fungovalo“

- Pri hľadaní alebo požičiavaní zamrzne obrazovka bez hlásenia a nedá sa to
  zrušiť. Platí rovnaké pravidlo ako pri načítavaní výpožičiek: busy obrazovka
  s tlačidlom *Zrušiť*.
- Výsledky plné tlačených kníh, ktoré sa požičať nedajú.
- Hlásenie „Požičané“, hoci katalóg výpožičku neprijal (napr. vypršalo
  prihlásenie alebo knihu už má človek požičanú).
- Heslo do katalógu niekde v logu (`knihovnicek.log`, curl debug).
- Zhoršenie toho, čo už funguje (Palmknihy, sťahovanie, aktualizácie), napr.
  zmenou správania HTTP klienta pre existujúce volania.

## Spôsoby, ktoré sme zvažovali

| Spôsob | Výhody a nevýhody | Rozhodnutie |
| --- | --- | --- |
| **A) Preniesť `nk_katalog.lua` do C++** (parsovanie v `src/core`, sieť v `src/net`) | overené správanie z pluginu, parsovanie sa dá testovať na PC; treba doplniť cookies a vypínanie presmerovaní do `Http` | **vybrané** (jediný rozumný, misko903 súhlasil) |
| B) Len hľadanie, požičiava sa na webe knižnice | menej kódu, netreba heslo do katalógu; slabšie ako plugin a bez počítača sa kniha požičať nedá | zamietnuté |
| C) Hľadanie cez server (neknihy) | čítačka by potrebovala server, porušuje zásadu „bez servera a počítača“ | zamietnuté |

## Čo sme zistili o Tritiuse (overené 2026-11-30)

Oba katalógy (TSK aj Třinec) sú ten istý systém, majú rovnaké HTML a správanie:

- **Adresa knižnice** je buď koreň (`https://tritius.knihovnatrinec.cz`, hlavná
  knižnica v Třinci), alebo `/library/<kód>/` (`https://katalog.tsk.sk/library/vkmr`,
  pobočky v Třinci, napr. `/library/hradek/`).
- **Anti-bot**: požiadavka bez cookie `AuthToken` sa presmeruje na
  `…/i-am-not-a-robot?returnUrl=…` (alebo `i-am-a-robot`). Token sa získa
  z `GET <host>/jsapi/pow/token` (`{"token": "<uuid>"}`) a uloží sa do cookie
  `AuthToken`. Nie je tam žiadny proof of work.
- **Hľadanie** (bez prihlásenia): `GET <knižnica>/search?q=…&field=0&area=…&allsrc=on&pageSize=…&page=…`.
  Výsledok je `div.result[data-work-id]`, počet je v `.pagination-info`
  („z celkem 104“, „z celkom …“, „of …“). Pozor: v Třinci jedna kombinácia
  parametrov raz vrátila HTTP 400 a jednoduchá `search?q=…` fungovala. Staviteľ
  overí presnú sadu parametrov na oboch katalógoch.
- **E-knihy**: záznam, ktorý sa dá požičať, má odkaz `href="…/eborrow/<workId>…"`
  a často aj `palmknihy.cz/…`. TSK VKMR má oblasť „len e-knihy“ `area=701`,
  Třinec takú oblasť nemá (`<select name="area">` ponúka oddelenia a pobočky).
- **Prihlásenie**: formulár `POST /process-login` (vždy z koreňa hostiteľa)
  s poľami `wd` (kód knižnice; v koreni Třinca prázdny `""`, v TSK `vkmr`),
  `target_url`, `username`, `password`, `_csrf`. Pole `username` je podľa
  katalógu „Číslo čtenáře, nebo e-mail“. `_csrf` je v `<input>` alebo `<meta>`
  na stránkach katalógu a je viazaný na cookie `JSESSIONID`. Úspech sa pozná
  podľa presmerovania, ktoré nevedie na `login` ani `error`.
- **Požičanie**: `POST <knižnica>/request-eborrow` s `workId`, `providerId=-1`,
  `agree=on`, `_csrf`. Úspech je presmerovanie na `…eborrow-success…`.
  Presmerovanie na `login` znamená, že vypršalo prihlásenie: raz sa prihlásiť
  znova a skúsiť to ešte raz.

## Ako to bude postavené

### Časti kódu

- `src/core/katalog.{h,cpp}`: čistý C++ bez siete, testovateľný na PC
  (`tests/test_katalog.cpp` s uloženými HTML ukážkami z oboch katalógov):
  - `parseCatalogUrl(text)` → hostiteľ (`https://host`) a cesta knižnice
    (`""` alebo `/library/<kód>`), kód knižnice pre `wd`. Toleruje chýbajúce
    `https://`, koncové `/`, medzery a zvyšok cesty za `/library/<kód>/`
    (napr. skopírovanú adresu stránky vyhľadávania). Neplatná adresa vráti chybu.
  - `findCsrf(html)`, `isBotCheck(location)`, parsovanie výsledkov
    (`parseSearch` → celkový počet a záznamy: workId, názov, autori bez
    duplikátov, vydanie, `ebook`, `audiobook`, `palmId`), ako `nk_katalog.lua`.
  - filter: preč audioknihy a záznamy bez možnosti e-výpožičky.
- `src/net/http.{h,cpp}`: rozšírenie existujúceho klienta, **predvolené
  správanie existujúcich volaní sa nemení**:
  - voliteľná cookie session pre jeden objekt `Http` (napr. curl cookie engine
    `CURLOPT_COOKIEFILE ""` na zdieľanom handle alebo vlastný jar) a možnosť
    nastaviť cookie (`AuthToken`),
  - voliteľne nenasledovať presmerovania a vrátiť `Location`.
- `src/net/katalog_client.{h,cpp}`: `login`, `search(query, page)`,
  `borrow(workId)` s jedným opakovaním anti-bot kontroly a jedným opakovaním
  prihlásenia, ako v pluginu. Zrušenie a priebeh cez existujúce `Task`/`setCancel`.
- `src/ui/app.cpp`: nové obrazovky a položky (nižšie).
- `src/core/settings`: nové kľúče (nižšie); staré súbory nastavení sa načítajú
  bez chyby.
- `src/core/i18n_texts.inc`: nové texty v SK, CS a EN (prevziať z `nk_i18n.lua`,
  kde existujú: `search`, `searching`, `no_results`, `results`, `borrow_q`,
  `borrowing`, `borrowed`, `cannot_borrow`, `bad_cat_login`, …).
- Chyby (`errorText`): bot check, zlé prihlásenie do katalógu, neplatná adresa,
  HTTP chyba majú zrozumiteľný text.

### Nastavenia (moje rozhodnutia)

Pribudnú dve položky pod *Heslo* (Palmknihy):

- **Mestská knižnica – katalóg**: menu s overenými knižnicami (`knownCatalogs()`, tie isté
  ako v README) a položkou **Vlastná adresa…** (požiadavka misko903). Vlastná
  adresa je text z klávesnice, pri uložení sa znormalizuje (`parseCatalogUrl`).
  Neplatná adresa sa neuloží a zobrazí sa hlásenie s príkladom. V nastaveniach
  sa ukazuje názov knižnice, pri vlastnej adrese adresa.
- Do katalógu sa prihlasuje **rovnakým e-mailom ako do Palmknihy** (misko903:
  „sú vždy rovnaké“). Položka e-mailu sa preto volá **E-mail (Palmknihy a
  katalóg)** a samostatné meno do katalógu nie je.
- **Heslo do knižnice (väčšinou rodné číslo)**: zobrazuje sa ako `••••••`.

### Obrazovky (moje rozhodnutia)

```
Knihovníček
 ├ Moje výpožičky
 ├ Vyhľadať v knižnici     → klávesnica (predvyplnené posledné hľadanie)
 │                          → Výsledky (N): názov / autori, „Predchádzajúca“, „Ďalšia strana“
 │                          → ťuk na knihu: „Požičať <názov>?“ Požičať / Zrušiť
 │                          → „Požičané“ + Stiahnuť nové výpožičky / Neskôr
 ├ Stiahnuť nové výpožičky
 ├ Zmazať prepadnuté knihy
 ├ Nastavenia              → E-mail (Palmknihy a mestská knižnica), …, Mestská knižnica – katalóg, Heslo do knižnice
 └ O aplikácii
```

- *Vyhľadať v knižnici* je vidno vždy. Bez adresy katalógu sa po ťuknutí
  objaví hlásenie s odkazom do Nastavení (v README sú adresy).
- Hľadanie nepotrebuje prihlásenie. Pri *Požičať* bez hesla do katalógu sa
  objaví hlásenie (ako `no_cat_login` v plugine).
- Výpožička sa v Palmknihy nemusí objaviť hneď. Ak *Stiahnuť nové výpožičky*
  po požičaní nič nenájde, zobrazí sa „Nová výpožička sa v Palmknihy ešte
  neobjavila, skúste *Stiahnuť nové výpožičky* o chvíľu“, nie len „nič nové“
  (rozhodnutie staviteľa).
- *Zrušiť* počas požičania, keď už bola požiadavka `request-eborrow` odoslaná:
  zobrazí sa „Nie je isté, či sa kniha požičala. Pozrite *Moje výpožičky*.“,
  nie „Zrušené“ (rozhodnutie staviteľa).
- Hľadanie a požičanie bežia na pozadí cez existujúce `run(...)` s busy
  obrazovkou a *Zrušiť*.
- *Späť* z výsledkov vedie na hlavnú obrazovku. Výsledky sa po požičaní
  nemenia.
- Klient katalógu (session, cookies, prihlásenie) žije, kým beží aplikácia
  alebo kým sa nezmení adresa, meno či heslo. Ďalšie hľadanie a požičanie sa
  tak zbytočne neprihlasujú znova.

### Filtrovanie e-kníh (moje rozhodnutie)

Pri ručnej adrese nevieme kód oblasti e-kníh. Hľadá sa preto v celom
katalógu (`area` celý fond) a výsledky sa filtrujú podľa odkazu `eborrow`.
Výnimkou je známa oblasť pre `katalog.tsk.sk/library/vkmr` (`701`), ako
v plugine. Na rozdiel od pluginu sa podľa `eborrow` filtruje vždy, aj pri
oblasti `701`, aby sa nikdy neukázal záznam, ktorý sa požičať nedá
(rozhodnutie staviteľa, z kontroly návrhu). Stránka má 100 záznamov (ako v plugine). Na stránke tak môže
zostať málo e-kníh alebo žiadna. Vtedy sa zobrazí „Na tejto strane nie sú
e-knihy“ a ponúkne sa *Ďalšia strana*, prázdne výsledky sa nehlásia ako
„nič sa nenašlo“, kým existujú ďalšie strany.

### README

Do všetkých troch README pribudne sekcia o vyhľadávaní a tabuľka overených
adries (TSK: kódy knižníc z `nk_katalog.lua` ako `https://katalog.tsk.sk/library/<kód>`;
Třinec: `https://tritius.knihovnatrinec.cz` a pobočky `…/library/<kód>`, ak
požičiavajú e-knihy). Pribudne aj poznámka, že do katalógu sa prihlasuje
rovnakým e-mailom ako do Palmknihy.

## Čo zostáva na staviteľa

- Presná sada parametrov hľadania, ktorá funguje na oboch katalógoch (pozor na
  HTTP 400 v Třinci), a hodnota `area` pre „celý fond“ (`-1` v TSK).
- Či `/jsapi/pow/token` a `/process-login` sú vždy na koreni hostiteľa (v TSK
  aj Třinci áno).
- Spôsob cookies v `Http` (curl cookie engine alebo vlastný), pokiaľ sa nemení
  správanie existujúcich volaní.
- Rozloženie obrazovky výsledkov v rámci existujúceho `Pager`/`Row`.
- Ikona pre *Vyhľadať v knižnici* z existujúcich MDI ikon (`tools/gen_icons.py`).

## Overenie

- Testy na PC (`tools/hosttest.py`): `parseCatalogUrl`, `findCsrf`, parsovanie
  výsledkov TSK aj Třinca (uložené HTML), filter e-kníh, nastavenia
  (spätná kompatibilita), i18n kľúče vo všetkých jazykoch.
- Hľadanie v oboch katalógoch overí staviteľ aj priamo proti živým stránkam
  (je verejné, netreba konto). Odtiaľ sú aj uložené HTML ukážky.
- Prihlásenie a požičanie sa na PC overiť nedajú (staviteľ nemá konto).
  Úspech a chyby sa preto rozpoznávajú podľa pluginu, ktorý je overený na TSK.
  Na čítačke testuje:
  - **TSK**: misko903 (vlastné konto). Hľadanie, požičanie jednej knihy,
    zrušenie počas hľadania, zlé heslo do katalógu, neplatná adresa.
  - **Třinec**: testerka (vlastné konto, prihlásenie číslom čitateľa alebo
    e-mailom). Hľadanie a požičanie jednej knihy.
- Kvôli testom na diaľku sa do `knihovnicek.log` zapisuje priebeh prihlásenia a
  požičania: HTTP kód a adresa presmerovania (bez query stringu). Heslo,
  `_csrf`, `AuthToken` ani `JSESSIONID` sa nezapisujú nikdy, ani do curl debug
  výstupu.
