# Pohodlnejšie hľadanie a požičiavanie – krátky návrh

Dátum: 2026-12-19 · Repo: https://github.com/misko903/knihovnicek

## Prečo

Písanie na e-inku je pomalé a pred požičaním vidno len názov knihy. Dve samostatné
zmeny v tomto poradí: história hľadania, potom detail knihy.

## História hľadania

- **Vyhľadať v knižnici** ukáže obrazovku: Nové hľadanie, posledné výrazy, Vymazať históriu.
  Kým je história prázdna, otvorí sa rovno klávesnica.
- Ťuknutie na výraz hľadá, podržanie ho otvorí na úpravu. Z výsledkov sa Späť vracia sem.
- Posledných 8 výrazov, najnovší hore, bez opakovania (veľkosť písmen ASCII sa nerozlišuje).
- Len v čítačke, v `knihovnicek.cfg` (`search_history`). Odhlásenie ju vymaže.

## Detail knihy

Ťuknutie na výsledok otvorí obrazovku: obálka, názov, autor, vydavateľ, kľúčové slová,
stav výpožičiek, tlačidlo Požičať (bez ďalšej otázky). Obálka je na
`https://core.palmknihy.cz/api/books/<palmId>/cover/400` (JPEG, verejná); doplní sa po
texte a jej chyba nič neblokuje.

Doplnené po skúške na čítačke: pod obálkou je popis knihy z verejnej stránky
`https://www.palmknihy.cz/kniha/<palmId>` (pole `description` v JSON-LD). Dlhší popis má strany,
ťuknutie naň listuje. Bez popisu sa dá požičať rovnako.

## Spôsoby (detail)

- **A. Obrazovka s obálkou (zvolené).** Údaje už sú vo výsledkoch, pribudne len obrázok.
- **B. Viac textu v dnešnej otázke.** Najmenej práce, bez obálky.
- **C. Aj anotácia z katalógu.** Stránky kníh chráni kontrola robotov (Trenčín, Třinec),
  neoverené, či tam anotácia je; každý detail by bol ďalšia požiadavka.

## Mimo návrhu

Predčasné vrátenie: e-výpožička sa podľa knižníc vrátiť skôr nedá, končí sama po 31 dňoch.
