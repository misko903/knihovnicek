# Podpisovanie aktualizácií

Čítačka nainštaluje len aktualizáciu podpísanú jedným z dvoch kľúčov, ktorých verejné časti sú
v `src/core/update_keys.inc`. Súkromné kľúče nie sú na GitHube, takže ani ten, kto by ovládol účet,
nemôže používateľom podstrčiť vlastný program. Podpisuje sa nástrojom
[minisign](https://jedisct1.github.io/minisign/); podpísané je aj číslo verzie, aby sa starý
program nedal vydávať za nový.

## Príprava (iba raz)

1. Nainštalujte minisign a otvorte nové okno PowerShellu:

   ```powershell
   winget install jedisct1.minisign
   ```

2. Vytvorte hlavný kľúč. Zvoľte si silné heslo a uložte ho do správcu hesiel:

   ```powershell
   New-Item -ItemType Directory -Force "$HOME\.minisign"; minisign -G -E -p "$HOME\.minisign\knihovnicek-ed25519.pub" -s "$HOME\.minisign\knihovnicek-ed25519.key"
   ```

3. Vytvorte záložný kľúč rovno na USB kľúči (tu `F:`), s iným heslom:

   ```powershell
   minisign -G -E -p "F:\knihovnicek-zaloha.pub" -s "F:\knihovnicek-zaloha.key"
   ```

   USB odložte mimo počítača.

4. Do `src/core/update_keys.inc` pridajte druhý riadok z oboch súborov `.pub`, každý v úvodzovkách
   a s čiarkou na konci: `"RW…",`. Verejné časti nie sú tajné.

Voľba `-E` je dôležitá: minisign 2 bez nej vytvorí kľúč v novom formáte (SLH-DSA), ktorý aplikácia
nevie overiť. Verejný kľúč v správnom formáte sa začína na `RW`.

Súbory `.key` a heslá nikomu neposielajte a nedávajte ich do repozitára.

## Vydanie verzie

1. Zlúčte zmeny do `main` a vytvorte značku, napr. `v0.4.0`. GitHub zostaví verziu ako **koncept**,
   ktorý používatelia nevidia.
2. Podpíšte ju a zverejnite:

   ```powershell
   pwsh tools/sign_release.ps1 v0.4.0
   ```

   Skript ukáže zmeny od poslednej verzie, overí súbory, pri každom si vypýta heslo ku kľúču,
   nahrá podpisy a po potvrdení verziu zverejní.
   Do popisu verzie pritom doplní vetu, že na inštaláciu stačí zip.
   Nepodpisujte zmeny, ktoré nepoznáte.

Vydáva sa jeden `knihovnicek-pocketbook.zip` pre všetky čítačky. Sú v ňom programy pre oba procesory
(Allwinner aj RK3566) a aplikácia si z neho pri aktualizácii vyberie ten svoj. Samostatné
`knihovnicek.bin` a `knihovnicek-rk3566.bin` potrebujú len verzie do 0.8.2, ktoré zip ešte
rozbaliť nevedia. Keď sa prestanú prikladať, tieto verzie už aktualizáciu nenájdu a treba ich
aktualizovať ručne cez USB.

Koncept nezverejňujte ručne na GitHube: čítačky by nepodpísanú verziu ponúkli a odmietli.

## Zoznam knižníc

Rovnakými kľúčmi sa podpisuje aj zoznam knižníc (`tools/sign_libraries.ps1`), lebo určuje, kam čítačka
pošle heslo do knižnice. Postup je v [kniznice.md](kniznice.md).

## Keď sa kľúč stratí alebo prezradí

- **Stratený hlavný kľúč:** podpíšte záložným (`-Key F:\knihovnicek-zaloha.key`) verziu, v ktorej je
  stratený kľúč nahradený novým.
- **Prezradený kľúč:** to isté, čo najskôr. Čítačky so starou verziou mu budú veriť až do aktualizácie.
- **Stratené oba:** používatelia musia novú verziu nahrať ručne cez USB.

## Overenie na počítači

```powershell
minisign -V -P "RW…verejný kľúč…" -m knihovnicek-pocketbook.zip
```
