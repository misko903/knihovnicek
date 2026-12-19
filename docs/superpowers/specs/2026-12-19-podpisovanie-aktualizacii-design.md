# Podpisovanie aktualizácií – krátky návrh

Dátum: 2026-12-19 · Repo: https://github.com/misko903/knihovnicek · Podnet: @BrtnikFM v PR 4

## Prečo

Kontrolný súčet aktualizácie pochádza z GitHubu. Kto by ovládol účet, vymení program aj súčet.

## Čo sa mení

- Program je podpísaný cez minisign; aplikácia pozná hlavný a záložný verejný kľúč.
- Podpísaná poznámka je `knihovnicek.bin <verzia>`, starý program sa teda nedá vydávať za nový.
- Bez platného podpisu sa nič nenainštaluje a ostáva súčasná verzia.
- Vydanie vzniká ako koncept; zverejní ho až podpisovací skript na počítači autora.
- Doplnok, ktorý vytvára vydania, je pripnutý na presný commit.

## Spôsoby (súkromný kľúč)

- **A. Na počítači autora, chránený heslom, záložný mimo neho (zvolené).** Vydanie má krok navyše.
- **B. Uložený na GitHube.** Bez práce navyše, ale pri ovládnutí účtu nepomôže.

## Čo to nerieši

Verzie do v0.3.0 podpis nekontrolujú, prvú ručnú inštaláciu čítačka neoverí a podpis nepomôže,
ak autor podpíše škodlivú zmenu zdrojového kódu.
