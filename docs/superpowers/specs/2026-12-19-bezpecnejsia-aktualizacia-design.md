# Bezpečnejšia aktualizácia – krátky návrh

Dátum: 2026-12-19 · Repo: https://github.com/misko903/knihovnicek

## Prečo

Aktualizácia prepíše program bez zálohy a kontroluje len hlavičku ELF a veľkosť.
Keď sa stiahnutie poškodí alebo sa nová verzia nespustí, používateľ musí čítačku
pripojiť k počítaču. Chybné vydanie by zasiahlo všetkých naraz.

## Spôsoby

- **A. Návrat pri druhom ťuknutí (zvolené).** Spúšťací skript vráti zálohu, keď sa
  nová verzia pri prvom štarte nepotvrdila. Zachytí aj pád pri štarte; prvé ťuknutie
  zlyhá.
- **B. Skript počká na koniec programu.** Návrat hneď, ale mení spôsob spúšťania
  (skript ostáva rodičom programu), čo je riziko na rôznych firmvéroch.
- **C. Skúšobné spustenie pred výmenou.** Nezachytí pád pri kreslení obrazovky.

## Návrh

**SHA256.** GitHub API vracia pri súbore `digest` („sha256:…“). Po stiahnutí sa
porovná; keď nesedí, súbor sa zmaže a stará verzia ostane. Bez `digest` platí
doterajšia kontrola a zapíše sa to do logu. Chráni pred poškodeným stiahnutím, nie
pred napadnutým účtom (na to je podpis, samostatná úloha).

**Návrat.** Súbory v `applications/knihovnicek/`:

| Súbor | Význam |
| --- | --- |
| `knihovnicek.old` | záloha predošlého programu |
| `update.pending` | verzia, ktorá sa ešte nepotvrdila |
| `update.tried` | skript ju už raz spustil |
| `update.failed` | verzia, ktorú skript vrátil späť |

1. Aktualizácia zapíše `update.pending`, odloží program do `.old` a dá na jeho miesto nový.
2. Skript pri prvom štarte vytvorí `update.tried`. Keď tam už je, vráti `.old`
   a `update.pending` premenuje na `update.failed`.
3. Program po nakreslení prvej obrazovky zmaže značky aj zálohu, ale len keď jeho
   verzia je tá v `update.pending` (čítačka niekedy do reštartu spúšťa starý program;
   ten len zmaže `update.tried`).
4. Vrátená verzia oznámi, čo sa stalo, a chybnú verziu už sama neponúkne
   (`update_skip`). Ručná kontrola ju ponúkne.
5. Keď program chýba (vypnutie uprostred výmeny), skript obnoví `.old`.

Aplikácia vymení spúšťací skript, keď sa líši od jej vlastného.

## Obmedzenia

- Chráni až od druhej aktualizácie: prvú inštaluje v0.3.0, ktorá zálohu nerobí.
- Pády po prvej obrazovke nerieši.

## Overenie

Testy: SHA256, `digest`, stavy aktualizácie, skript spustený cez `sh` v dočasnom
priečinku. Na čítačke pred vydaním: dobrá a zámerne pokazená aktualizácia.
