# Zoznam knižníc z GitHubu – krátky návrh

Dátum: 2026-12-20 · Repo: https://github.com/misko903/knihovnicek

## Prečo

Zoznam knižníc je zabudovaný v programe, takže každá nová adresa alebo oprava znamená novú verziu
aplikácie. Má sa dať zmeniť bez vydania. Čítačka si ho uloží a bežne nepotrebuje internet.

## Správanie (schválené 2026-12-20)

- Celý zoznam je jeden súbor v repozitári. Čítačka používa uloženú kópiu aj bez internetu.
- Najviac raz denne, spolu s kontrolou aktualizácií, sa aplikácia potichu spýta na novší zoznam
  a stiahne ho, len ak sa zmenil. Výsledok ani chybu neukazuje, iba zapíše do záznamu.
- Vypnuté **Kontrolovať aktualizácie automaticky** vypne aj túto kontrolu. Vtedy (a kedykoľvek)
  pomôže **Obnoviť zoznam knižníc** v Nastaveniach, ktoré výsledok oznámi.
- Zabudovaný zoznam zostáva pre prvé spustenie a pre prípad, že uložený je poškodený, zle podpísaný
  alebo starší.
- Knižnica, ktorá zo zoznamu zmizne, zostane čitateľovi nastavená.
- README (sk, cs, en) kontrolu raz denne spomína.

## Bezpečnosť

Zoznam určuje, kam sa pošle heslo čitateľa. Je preto podpísaný rovnakými kľúčmi ako aktualizácie.
Podpísané je aj poradové číslo, aby sa starý zoznam nedal vydávať za nový.

## Hranice

- Knižnica v systéme, ktorý aplikácia nepozná, stále potrebuje novú verziu. Položku s neznámym
  systémom aplikácia preskočí, okrem tých, ktoré sa len sťahujú (`webOnly`).
- Tabuľka knižníc v README sa naďalej upravuje ručne.
- Vlastná adresa funguje ako doteraz.

## Spôsoby

1. **Jeden podpísaný súbor v repozitári (vybrané).** Malý (asi 10 kB), funguje bez internetu, mení sa
   naraz. Treba ho po úprave podpísať.
2. Súbor pre každú knižnicu, stiahnutý pri výbere. Menej dát, ale hľadanie podľa mesta by potrebovalo
   internet alebo aj tak celý zoznam.
3. Jedno stiahnutie a obnova iba ručne. Jednoduchšie, ale opravy by sa k väčšine čitateľov nedostali.

## Rozhodnutia autora návrhu (nie používateľa)

- Súbor je `assets/kniznice.json`, podpis `assets/kniznice.json.minisig`, sťahujú sa z vetvy `main`.
- Najprv sa stiahne len podpis (asi 300 B). Číslo v ňom povie, či treba aj zoznam.
- V čítačke sú oba súbory v `system/config` a podpis sa overí pri každom spustení.
