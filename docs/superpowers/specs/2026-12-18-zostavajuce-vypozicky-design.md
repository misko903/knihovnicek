# Koľko e-výpožičiek ostáva – krátky návrh

Dátum: 2026-12-18 · Repo: https://github.com/misko903/knihovnicek

## Prečo

Knižnica dovoľuje len určitý počet e-výpožičiek naraz. Dnes sa to človek dozvie
až pri odmietnutom požičaní („Katalóg výpožičku neprijal (už ju máte alebo je
dosiahnutý limit?)“). misko903 chce v čítačke vidieť, koľko kníh si ešte môže
požičať.

## Čo sme zistili (katalog.tsk.sk, VKMR, 2026-12-18, prihlásený)

- Stránka požičania `<knižnica>/eborrow/<workId>` (len po prihlásení) obsahuje
  vetu „Je možné požičať si maximálne 10 dokumentov naraz.“ Limit je **naraz**,
  nie za mesiac. Čeština a angličtina nie sú overené, parser hľadá prvé číslo vo
  vete s „maxim…“ v paneli e-výpožičky.
- `<knižnica>/profile/borrowings/eborrowings` vypíše e-výpožičky ako tabuľky
  (Názov diela, Autor diela, Oddelenie, Od, Do, Stav). Aktívne majú stav
  „Požičané“, ostatné „Vrátené“. Zoradené od najnovšej, celkový počet je
  v `.pagination-info`.
- Palmknihy API o limite knižnice nič nevracia.

## Spôsoby

| Spôsob | Výhody a nevýhody | Rozhodnutie |
| --- | --- | --- |
| **A) Limit aj počet z katalógu** | presné pre danú knižnicu; treba heslo do knižnice a dve požiadavky | **vybrané (misko903)** |
| B) Limit z katalógu, počet z Palmknihy | o požiadavku menej; počíta aj iné knižnice a čerstvo vrátené knihy | zamietnuté |
| C) Limit zadaný ručne v Nastaveniach | bez siete; človek musí limit poznať, nesedí pri zmene | zamietnuté |

## Návrh

- **Kedy:** pri načítaní výpožičiek (Moje výpožičky, Stiahnuť nové výpožičky,
  sťahovanie pri spustení), v tej istej úlohe na pozadí so *Zrušiť*. Len ak je
  nastavený katalóg aj heslo do knižnice. Chyba katalógu neruší výpožičky
  z Palmknihy, počet sa len neukáže (zapíše sa do logu).
- **Limit** sa zistí raz (stránka požičania ľubovoľnej e-knihy z hľadania
  `*`) a uloží sa do nastavení spolu s adresou katalógu. Znova sa zisťuje po
  zmene adresy. **Počet požičaných** sa zisťuje zakaždým (len v pamäti).
- **Zobrazenie:** „ostáva 9 z 10“ pri *Moje výpožičky* na hlavnej obrazovke
  (spolu s „1 končí čoskoro“, ak treba), v nadpise výsledkov hľadania a
  v otázke pred požičaním. Po úspešnom požičaní sa počet zvýši o 1. Bez limitu
  (iná knižnica, veta chýba) sa ukáže „požičané: N“. Bez údajov sa neukáže nič.
- Texty SK, CS, EN. README v troch jazykoch: jedna veta o funkcii.

## Mimo

Zoznam e-výpožičiek z katalógu ako obrazovka, limity za mesiac, iné katalógy
ako Tritius.

## Overenie

Testy na PC na uložených stránkach (bez osobných údajov), build. Prihlásenie a
skutočné počty overí misko903 na čítačke.
