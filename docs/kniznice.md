# Zoznam knižníc

Knižnice, ktoré ponúkajú Nastavenia, sú v `assets/kniznice.json`. Kópia je zabudovaná v aplikácii
(`src/core/libraries_data.inc`), novšiu si čítačka raz denne stiahne z vetvy `main`.

## Položka

| Pole | Význam |
| --- | --- |
| `name` | názov, ako sa ukáže v menu |
| `url` | adresa katalógu: `https`, malé písmená, bez lomky na konci |
| `system` | `tritius`, `dawinci`, `arl` alebo `portal`; musí sedieť s adresou |
| `town` | nepovinné mesto, keď ho názov nemá v základnom tvare („v Žiline“); slúži na hľadanie |
| `webOnly` | nepovinné `true`: na webe knižnice treba požičať, aplikácia len sťahuje |
| `eloanLimit` | nepovinné, len pri `dawinci`: koľko e-kníh môže mať čitateľ požičaných **naraz** (1 až 99) |

`eloanLimit` je len informácia pre čitateľa („požičané 1 z 3“), nič neblokuje. Zapíšte ho, iba keď ho knižnica uvádza
na svojom webe. Mesačný limit ani počet výpožičiek zadarmo sem nepatria. Ostatné systémy uvádzajú limit v katalógu.

Limity zistené 22. 12. 2026:

| Knižnica | Naraz | Zdroj |
| --- | --- | --- |
| Mestská knižnica v Bratislave | 3 | [mestskakniznica.sk](https://www.mestskakniznica.sk/sluzby/citanie/e-knihy-a-e-casopisy/palmknihy) |
| Bratislava-Nové Mesto | 4 | [kbnm.sk](https://kbnm.sk/e-knihy-a-audioknihy/) |
| Lučenec | 4 | [nklc.sk](https://www.nklc.sk/e-knihy.html) |
| Prešov | 3 e-knihy (a 3 audioknihy) | [kniznica-poh.sk](https://www.kniznica-poh.sk/index.php/o-nas/sluzby-kniznice/e-knihy) |
| Poprad | 4 | [kniznicapp.sk](https://www.kniznicapp.sk/index.php/zbierky-a-katalogy/e-knihy) |
| Levoča | 3 | [kniznicalevoca.sk](https://www.kniznicalevoca.sk/e-knihy) |
| Svidník | 3 (stránka je z roku 2020) | [podduklianskakniznica.sk](https://podduklianskakniznica.sk/index.php/e-knihy) |
| Vranov nad Topľou | 3 e-knihy (audioknihy 5) | [kniznicavranov.sk](https://kniznicavranov.sk/e-knihy) |
| Michalovce | 3 | [zkgz.sk](https://www.zkgz.sk/page.html?p=a681487c9584177b192f49d60f28504a) |

Limity zistené 24. 12. 2026:

| Knižnica | Naraz | Zdroj |
| --- | --- | --- |
| Trnava | 2 | [kniznicatrnava.sk](https://www.kniznicatrnava.sk/sk/kniznicny-a-vypozicny-poriadok) (poriadok od 1. 1. 2026, čl. 19) |
| Nitra | 2 | [krajskakniznicanitra.sk](https://www.krajskakniznicanitra.sk/images/Dokumenty/2025-KaV_poriadok.pdf) (poriadok od 1. 7. 2025, čl. X) |
| Nové Zámky | 2 | [abkniznica.sk](https://abkniznica.sk/manual-k-e-kniham-a-audiokniham/) |
| Levice | 3 | [kniznicalevice.sk](https://www.kniznicalevice.sk/o-nas/novinky/clanok-sluzba-elektronicke-knihy-e-knihy) |
| Stará Ľubovňa | 4 e-knihy a audioknihy spolu („na 31 dní“) | [kniznicasl.sk](https://www.kniznicasl.sk/sluzby-2/sluzby/e-knihy/) |
| Trebišov | 3 (stránka je z roku 2022) | [kniznicatv.sk](https://kniznicatv.sk/palmknihy-e-knihy/) |

V kraji sú najprv mestské a väčšie knižnice, potom obecné, obe skupiny podľa abecedy miest: menu ukazuje 10 knižníc
naraz, ďalšie cez **Ďalšie knižnice…**.

Knižnicu s iným systémom aplikácia vynechá, pokiaľ nie je `webOnly`. Ak je v zozname chyba (napríklad
opakovaná adresa), aplikácia odmietne celý zoznam, lebo určuje, kam sa pošle heslo čitateľa.

## Zmena zoznamu

Vydanie aplikácie netreba.

1. Upravte `assets/kniznice.json` a zvýšte `serial` o 1.
2. Podpíšte ho. Skript zoznam skontroluje, spustí testy, ukáže zmeny a vypýta si heslo ku kľúču:

   ```powershell
   pwsh tools/sign_libraries.ps1
   ```

3. Zapíšte do gitu zoznam, podpis aj `src/core/libraries_data.inc` a dostaňte ich do vetvy `main`.

Čítačky zmenu dostanú pri najbližšej dennej kontrole. Po podpise súbor už nemeňte, inak podpis nesedí
a čítačky ostanú pri doterajšom zozname. Tabuľky knižníc v README sa upravujú ručne vo všetkých troch
jazykoch; či sedia so zoznamom, skontroluje `python tools/check_readme.py` (beží aj v CI).

## Čo je overené

- **2026-11-30** (Dobruška, Nový Bor a Vimperk 2026-12-19): hľadanie bez prihlásenia nájde e-knihy,
  ktoré sa dajú požičať.
- **2026-12-24:** Staromestská, Pezinok, Žilina, Čadca a Dolný Kubín: hľadanie „palmknihy“ v prehliadači bez prihlásenia
  ukáže tlačidlo „Požičať e-knihu“ (2026-11-30 sa v posledných troch nenašla žiadna e-kniha). V aplikácii ani samotné
  požičanie nikto neskúšal. Katalógy púšťajú len pripojenia z Česka, Slovenska, Poľska, Rakúska a Nemecka, inde
  odpovedia HTTP 403.
- **Hľadanie nevyskúšané:** české knižnice pridané 2026-12-19 z mapy Palmknihy. Ich katalógy ponúkajú zdroj
  „Palmknihy“, ale e-knihy na požičanie v nich overené nie sú: Bílina, Český Krumlov, Český Těšín, Horní Bříza, Jilemnice,
  Jílové, Kladno, Litovel, Mělník, Moravský Krumlov, Nymburk, Opava, Poděbrady, Sedlčany, Teplice a Volyně.
- **Pridané 2026-12-20:** 244 českých katalógov Tritius z mapy Palmknihy (v README majú ❔). Adresy sú z adresára
  [Knihovny.cz](https://www.knihovny.cz); názov katalógu sedí s knižnicou a ponúka zdroj „Palmknihy“. E-knihy na
  požičanie sa bez prihlásenia našli len v 14, v ostatných hľadanie nikto neskúšal (majú ľahkú kontrolu robotov).
  Navyše Malé Březno (Tritius) a ARL: Oldřichov v Hájích, Svijany a Slavkov u Brna, kde hľadanie bez prihlásenia e-knihy
  našlo. Adresy na požičanie v ARL sa zhodujú s odkazmi katalógov, požičanie nikto neskúšal.
- **`webOnly`:** katalóg je za CAPTCHA (`/challenge`, 2026-12-19), ale web knižnice alebo
  [mapa Palmknihy](https://www.google.com/maps/d/viewer?mid=1YKFK_m4r5N07AlbNmHoPjcTBkanUOqFu) uvádza, že e-knihy
  požičiava. Ďalej Neznašov a České Budějovice (kontrola robotov), Vyškov (čo sa dá požičať, ukáže až po
  prihlásení) a Milevsko (VuFind nad Kohou, ktorý aplikácia nepozná, tiež s kontrolou robotov).
- **ARL:** aplikácia v ňom len hľadá.
