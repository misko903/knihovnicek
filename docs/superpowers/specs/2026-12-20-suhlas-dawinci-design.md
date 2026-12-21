# Súhlas s podmienkami pri požičaní v DaWinci – krátky návrh

Dátum: 2026-12-20 · Repo: https://github.com/misko903/knihovnicek

## Prečo

V Mestskej knižnici v Bratislave kliknutie na „Požičať e-knihu“ ešte nepožičia: po prihlásení otvorí okno
„Palmknihy.cz“ s podmienkami. Až po zaškrtnutí **Súhlasím** pribudne tlačidlo **Odoslať**. Aplikácia tento krok nepozná,
vypíše text okna a „Nie je isté, či sa kniha požičala“. Požičať sa tam teda nedá.

## Čo uvidí čitateľ

1. **Požičať** a potvrdenie knihy ako doteraz.
2. Ak knižnica otvorí okno s podmienkami, aplikácia ukáže ich text aj s adresou a tlačidlá **Súhlasím a požičať** /
   **Zrušiť**. Pri **Zrušiť** sa súhlas ani objednávka neodošle.
3. Po súhlase aplikácia objednávku odošle, vždy len raz.
4. Výsledok:
   - **Požičané** – čakanie na knihu v Palmknihy a stiahnutie ako doteraz.
   - **Odmietnuté** – dôvod od knižnice a „Kniha sa nepožičala.“
   - **Neznáma odpoveď, HTTP 504, výpadok siete, zrušenie po odoslaní** – text odpovede, ak nejaký je, a „Nie je isté, či sa
     kniha požičala. Pozrite Moje výpožičky.“ Nič sa neopakuje.

V knižniciach, kde sa požičiava jedným kliknutím, sa nič nemení.

## Čo katalóg robí (overené 2026-12-20 na webe s blokovaným preukazom)

Každý krok je POST s `dwcall=ajax`; `fo` je prvok, `aa` akcia. Predpona polí závisí od stránky
(`fmRFframeDiv21__` v zozname výsledkov), preto sa vždy číta z odpovede.

| Krok | `fo` | `aa` |
| --- | --- | --- |
| otvoriť okno | `anRecordEbooks` | `imgRecordEbooksClickAjax` |
| zaškrtnúť súhlas | `<predpona>checkTerms` | `checkTermsChangeAjax` |
| odoslať | `<predpona>btnSend` | `btnSendClickNFAjax` |

Pri druhom a treťom kroku sa posiela aj `<predpona>txtAreaTerms` (text podmienok) a `<predpona>checkTerms` (prázdna hodnota),
ako to robí formulár v prehliadači.

Odmietnutie príde až po odoslaní: „Ľutujeme, ale objednávku e-knihy nie je možné uskutočniť z dôvodu blokovania vašej
čitateľskej karty. …“

## Pravidlá

- Okno sa rozpozná podľa obsahu: pole `checkTerms` so známou akciou a text `txtAreaTerms`. Nie podľa adresy knižnice.
- Po zaškrtnutí musí odpoveď obsahovať `btnSend` so známou akciou. Inak sa neodošle nič a aplikácia ukáže odpoveď knižnice.
- Keď sa okno otvorí, objednávka sa počíta za odoslanú až tretím krokom; chyba pri zaškrtnutí znamená, že sa nepožičalo nič.
- Keď zlyhá už prvé kliknutie (504, výpadok siete), výsledok je neistý: aplikácia nevie, či knižnica nepožičiava hneď.
- Ak medzitým vyprší prihlásenie, treba ťuknúť na Požičať znova; súhlas sa sám neopakuje.
- Za odmietnutie sa považuje len text „nie je možné uskutočniť“; za úspech len doterajšie slová o úspechu. Všetko ostatné je neisté.
- Do záznamu ide HTTP kód, výsledok a text odpovede; heslo ani číslo preukazu nie.

## Spôsoby

- **A. Rozpoznať okno v odpovedi (zvolené).** Funguje v každej knižnici s rovnakým oknom. V Bratislave sú dve potvrdenia
  za sebou: kniha a podmienky.
- **B. Pravidlo len pre adresu Bratislavy.** Jedno potvrdenie, ale keby knižnica okno zrušila, prvé kliknutie by požičalo
  bez potvrdenia.
- **C. Len QR kód na web ako pri ARL.** Najmenej práce, ale požičať v čítačke by sa nedalo.

## Testy

Rozpoznanie okna, súhlasu, odmietnutia a neznámej odpovede z HTML skutočného okna (bez osobných údajov); falošný HTTP server
overí poradie požiadaviek, že bez súhlasu sa nič neodošle a že po 504 sa odoslanie nezopakuje.

## Otvorené

- Znenie úspešnej odpovede nepoznáme. Kým ho niekto neuvidí, úspešné požičanie sa môže ukázať ako neisté; kniha
  sa potom stiahne cez **Moje výpožičky**. Bratislava dovtedy ostáva v README ako 🔍.
- Okno má skryté miesto pre ďalší krok (`divWrapStep1`, `btnNoEmail`), možno pre čitateľa bez e-mailu. Aplikácia ho
  nevypĺňa, len ukáže text okna.
