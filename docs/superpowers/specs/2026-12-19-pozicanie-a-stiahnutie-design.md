# Od požičania rovno k čítaniu – krátky návrh

Dátum: 2026-12-19 · Repo: https://github.com/misko903/knihovnicek

## Prečo

Nová výpožička sa v Palmknihy objaví asi minútu po požičaní v katalógu (namerané 59 a 66 s).
Dovtedy „Stiahnuť nové výpožičky“ nič nenájde a treba to skúšať znova. Aplikácia navyše ponúka
Požičať aj pri knihe, ktorá je už požičaná.

## Po požičaní

- Aplikácia sa Palmknihy pýta každých 10 s, najviac 3 minúty, s jedným prihlásením. Dá sa zrušiť.
- Keď sa kniha objaví, stiahne ju a ponúkne Otvoriť alebo Neskôr.
- Po zrušení alebo uplynutí času výpožička ostáva; tlačidlo v detaile čaká znova.

## Požičané knihy

- Vo výsledkoch „Požičané“, v detaile namiesto Požičať tlačidlo Otvoriť, Stiahnuť alebo Moje výpožičky.
- Čo je požičané, určuje zoznam e-výpožičiek v katalógu (sťahuje sa už kvôli limitu).
- Číslo knihy v katalógu a v Palmknihy sa nezhoduje. Súbor sa priradí pri požičaní: nová výpožička
  s rovnakým názvom, alebo jediná nová. Inak podľa názvu, ak je taký práve jeden. Pri neistote
  sa otvoria Moje výpožičky, nikdy nie iná kniha.

## Spôsoby (čo je požičané)

- **A. Zoznam výpožičiek z katalógu (zvolené).** Presný, bez ďalšej požiadavky.
- **B. Porovnať názov a autora.** Mýli sa pri rôznych vydaniach.

## Obmedzenie

Bez hesla do knižnice alebo pred prvým načítaním výpožičiek sa označenie neukáže.
