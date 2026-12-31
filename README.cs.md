# Knihovníček pro PocketBook

[Slovensky](README.md) · **Česky** · [English](README.en.md)

### 📚 Půjčujte si e-knihy z knihovny přímo ve čtečce PocketBook. Funguje se slovenskými i českými knihovnami!

Půjčujte si e-knihy ze **slovenských a českých knihoven** (přes Palmknihy)
a mějte je ve čtečce na jedno ťuknutí – bez počítače, bez kabelu, bez
přeposílání souborů. Výpůjčky se stáhnou do čtečky a otevírají se v běžné
čtečce PocketBooku.

> [!TIP]
> ### 🛒 Knihovníček najdete i v PB Community Market
> [**PB Community Market**](https://github.com/misko903/pocketbook-market) je neoficiální market aplikací pro čtečky PocketBook. Knihovníček
> a další aplikace z něj nainstalujete i aktualizujete **přímo ve čtečce**; počítač je potřeba jen jednou, k instalaci marketu.
>
> [**⬇ Stáhnout market**](https://github.com/misko903/pocketbook-market/releases/latest/download/market-pocketbook.zip) · [Všechny aplikace na webu](https://misko903.github.io/pocketbook-market/)

Knihovníček je samostatná aplikace pro čtečky **PocketBook** (firmware 6.x).
Nepotřebuje KOReader, server ani počítač: s Palmknihy komunikuje přímo ze čtečky.
Pokud používáte KOReader, existuje i [plugin Knihovníček pro KOReader](https://github.com/misko903/knihovnicek.koplugin). Plugin funguje i na **Kindlu** s jailbreakem a nainstalovaným KOReaderem – samostatná aplikace pro Kindle není potřeba.

Co umí:

- **Moje výpůjčky** – seznam aktuálních výpůjček z Palmknihy (s datem
  vypršení; pokud některá končí do 3 dnů, její název a datum ukáže už hlavní obrazovka, „+1“ znamená jednu další); ťuknutím knihu stáhnete nebo otevřete, podržením prstu na knize se ukáže nabídka (i smazání),
- **Hledat v knihovně** – najde e-knihy v katalogu vaší knihovny (systém Tritius, DaWinci nebo ARL) nebo na portálu Knihovny.cz
  a ťuknutím si knihu vypůjčíte; pak ji stáhnete jako ostatní výpůjčky,
- **Stáhnout nové výpůjčky** – stáhne všechny e-knihy, které ještě nemáte,
- **Smazat prošlé knihy** – smaže soubory výpůjček, kterým skončila lhůta,
- **Nastavení** – přihlášení do Palmknihy, adresa katalogu knihovny a složka pro knihy (i na SD kartě).

Čtečky s tlačítky: **Dopředu** a **Dozadu** listují seznamy i popis knihy, **Zpět** vrátí předchozí obrazovku,
**Domů** aplikaci zavře a **Menu** na hlavní obrazovce otevře nastavení.

Když při stahování vypadne Wi-Fi, aplikace to zkusí znovu, podle potřeby se připojí a pokračuje knihami, které ještě chybí.
Načítání, hledání i stahování lze kdykoli zrušit. Rozhraní je ve slovenštině,
češtině a angličtině podle jazyka čtečky. Od firmwaru 6.8 aplikace ztmavne spolu s tmavým režimem čtečky.

## Instalace

**Přes market:** nainstalujte si [PB Community Market](https://github.com/misko903/pocketbook-market), najděte v něm **Knihovníček** a nainstalujte ho ťuknutím.

**Bez marketu, přes počítač:**

1. Stáhněte `knihovnicek-pocketbook.zip` z [Releases](../../releases).
2. Připojte čtečku k počítači přes USB a obsah zipu rozbalte do **kořene**
   čtečky (složka `applications` se sloučí s existující). Přibude
   `applications/knihovnicek.app` a složka `applications/knihovnicek/`.
3. Odpojte čtečku a v nabídce **Aplikace** spusťte **knihovnicek** (po prvním
   spuštění a restartu se zobrazuje jako **Knihovníček** s ikonou).
4. Při prvním spuštění se aplikace zeptá na e-mail a heslo do Palmknihy a
   potom načte vaše výpůjčky.

Při prvním spuštění se Knihovníček zapíše do nabídky aplikací s vlastní ikonou
(do skupiny **Služby**, z Obecných se tam po aktualizaci jednou přesune; do souboru `system/config/desktop/view.json`, původní
soubor si uloží jako `view.json.knihovnicek.bak`). Ikona se ukáže po restartu čtečky;
stejně tak i nová ikona po aktualizaci aplikace.

## Nastavení

| Položka | Význam |
| --- | --- |
| E-mail (Palmknihy a městská knihovna) | e-mail, kterým se přihlašujete do Palmknihy i do městské knihovny |
| Heslo Palmknihy | heslo do účtu Palmknihy |
| Městská knihovna – katalog | nepovinné – výběr z ověřených knihoven nebo **Vlastní adresa…** katalogu Tritius nebo DaWinci (viz [Hledání v knihovně](#hledání-v-knihovně)) |
| Heslo do knihovny (většinou rodné číslo) | heslo, kterým se přihlašujete na webu knihovny – většinou rodné číslo; bez něj lze jen hledat, ne půjčovat |
| Číslo průkazu do knihovny | jen u knihoven se systémem DaWinci (viz [Půjčení v knihovnách s DaWinci](#půjčení-v-knihovnách-s-dawinci)) |
| Složka | kam se stahují knihy; výchozí `Knihovnicek` ve vnitřní paměti |
| Stahovat nové výpůjčky při spuštění | po spuštění se připojí k Wi-Fi a stáhne nové výpůjčky (výchozí vypnuto) |
| Mazat prošlé knihy při spuštění | po spuštění smaže soubory výpůjček, kterým skončila lhůta (výchozí vypnuto) |
| Kontrolovat aktualizace automaticky | jednou denně při spuštění zjistí, zda je nová verze, a nabídne její instalaci; nainstaluje jen verzi podepsanou autorem. Zároveň potichu obnoví seznam knihoven, pokud se změnil (výchozí zapnuto) |
| Obnovit seznam knihoven | stáhne nejnovější seznam hned, například když je automatická kontrola vypnutá |

Při změně složky se už stažené knihy nepřesouvají – zůstanou, kde jsou, a
z aplikace je lze dál otevírat i mazat.

Údaje se ukládají jako prostý text v `system/config/knihovnicek.cfg`
(stav výpůjček v `knihovnicek-books.json`). Záznam o činnosti (při
potížích ho pošlete) je v `system/knihovnicek.log`.

## Hledání v knihovně

> **Nastavení knihovny je nepovinné.** Knihovníček funguje i bez něj: stahuje, otevírá a maže
> výpůjčky z Palmknihy jako dosud. Knihovnu (katalog a heslo do knihovny) potřebujete jen tehdy,
> když chcete e-knihy vyhledávat a půjčovat přímo ve čtečce.

Pokud vaše knihovna používá katalog **Tritius** a půjčuje e-knihy z Palmknihy,
můžete si e-knihu najít a vypůjčit přímo ve čtečce:

1. V **Nastavení** ťukněte na **Městská knihovna – katalog** a vyberte svou knihovnu: přes
   **Najít podle města nebo názvu…** (stačí začátek, i bez diakritiky: „brn“) nebo podle krajů (jinou zadáte přes
   **Vlastní adresa…**, stačí i bez `https://`). Pak zadejte **Heslo do knihovny**.
   Do katalogu se přihlašuje stejným e-mailem jako do Palmknihy.
2. Na hlavní obrazovce ťukněte na **Hledat v knihovně** a zadejte název nebo autora.
   Příště tam najdete poslední hledání: ťuknutím hledání zopakujete, podržením ho upravíte.
3. Ťukněte na knihu – ukáže se obálka a popis – a potom na **Půjčit**. Aplikace počká, až
   se výpůjčka objeví v Palmknihy (asi minutu), stáhne ji a nabídne k otevření.
   Knihy, které už máte vypůjčené, jsou ve výsledcích označené.
4. Knihu, kterou si chcete půjčit jindy, si v detailu uložte přes **Uložit na později**. Najdete ji
   na hlavní obrazovce v seznamu **Na později**; po vypůjčení z něj sama zmizí. Seznam je jen
   ve čtečce (nejvýše 100 knih) a smaže ho **Zapomenout přihlášení**.

**Dva účty v jedné knihovně** (například pro dva členy rodiny): v **Nastavení** ťukněte na řádek s katalogem
knihovny a pak na **Další účet v této knihovně…**. Mezi účty přepínáte na hlavní obrazovce přes
**Moje knihovny**; hledá a půjčuje se na ten, který je vybraný. **Moje výpůjčky** ukazují knihy všech účtů
dohromady a u každé je napsáno, komu patří.

Zobrazují se jen e-knihy, které lze vypůjčit (audioknihy a tištěné knihy ne).

U **Moje výpůjčky**, ve výsledcích hledání a před půjčením aplikace ukáže, kolik e-knih máte
vypůjčeno z limitu knihovny (např. „vypůjčeno 1 z 10“). Limit i počet výpůjček zjišťuje z katalogu při stahování
výpůjček, proto potřebuje heslo do knihovny.
Knihovny s DaWinci limit v kontě neuvádějí; aplikace ho zná tam, kde ho knihovna zveřejnila na svém webu, jinak
ukáže jen počet („vypůjčeno: 1“).

**Moje výpůjčky** se otevřou hned, i bez internetu: ukážou seznam uložený ve čtečce, takže stažené knihy
otevřete kdykoli. Pokud je Wi-Fi zapnutá, seznam se při prvním otevření po spuštění aplikace obnoví; jinak ťukněte na
**Obnovit výpůjčky** (je u toho i čas poslední aktualizace).

Prošlou knihu si můžete **půjčit znovu**: podržte na ní prst a zvolte **Půjčit znovu**. Aplikace ji vyhledá podle názvu
ve vybrané knihovně a půjčíte si ji jako každou jinou. Pokud se nenajde, hledaný text můžete hned upravit.

U knihy vidíte i **formát** (EPUB nebo PDF). Před půjčením, i ve výsledcích hledání, je to nabídka
Palmknihy, u více formátů například „EPUB, PDF“; velikost souboru tehdy Palmknihy neuvádějí.
Po půjčení ukazuje seznam výpůjček formát a **velikost souboru**, který dostanete, ještě před stažením, například
„PDF 19,4 MB“. Formát výpůjčky určují Palmknihy, v aplikaci se vybrat nedá.

### Více knihoven

Máte průkaz do více knihoven? V **Nastavení** ťukněte na **Městská knihovna – katalog → Další knihovna…** a zadejte i její heslo. Na hlavní
obrazovce pak přibude **Moje knihovny**: ťuknutím knihovnu přepnete, podržením ji odeberete i s přihlášením. Každá má vlastní
heslo a číslo průkazu; jiné knihovně se neposílají. Hledá se vždy v té, která je vybraná, výpůjčky z Palmknihy jsou společné.

### Seznam knihoven

Seznam knihoven je uložený ve čtečce a funguje i bez internetu. Jednou denně se Knihovníček potichu podívá
na GitHub, zda není novější, a stáhne jen seznam podepsaný autorem. Nové knihovny tak přibývají
bez aktualizace aplikace. Na GitHub se přitom neposílají žádné údaje o vás ani o vaší knihovně.
Kontrolu vypnete v Nastavení přes **Kontrolovat aktualizace automaticky**.

**Proč je seznam podepsaný?** Určuje, na kterou adresu čtečka pošle vaše heslo do knihovny, a tím bývá
rodné číslo. Kdyby někdo ovládl účet projektu na GitHubu, mohl by do seznamu přidat falešnou knihovnu.
Bez soukromého klíče, který na GitHubu není, ji ale nepodepíše a čtečka takový seznam odmítne. Zůstane u
posledního ověřeného nebo vestavěného seznamu. Odmítne i starší seznam vydávaný za nový. Stejně jsou
podepsané i aktualizace aplikace.

### Otestované čtečky

| Čtečka | Model | Firmware |
| --- | --- | --- |
| PocketBook Verse Pro | PB634 | 6.10 |
| PocketBook Touch HD 3 | PB632 | 6.11 |
| PocketBook InkPad Color 3 | PB743K3 | 6.10 |
| PocketBook Verta | PB635 | 6.12 (zatím jen spuštění) |

Na jiných PocketBookách s firmwarem 6.x by měl Knihovníček fungovat také, jen to zatím nikdo
nepotvrdil. Pokud ho máte na jiné čtečce, napište nám do [Issues](../../issues), zda funguje.

Balíček je jeden pro všechny čtečky, správný program si při startu vybere sám. Sestavení pro čtečky s procesorem
RK3566 je potvrzené na čtečce Verta, na InkPad One a PocketBook Q ho zatím nikdo nevyzkoušel.

### Ověřené knihovny

Ověřené adresy (listopad a prosinec 2026). Název knihovny otevře její katalog. ✅ = otestováno i s aplikací ve čtečce; u ostatních je ověřeno jen to,
že se v katalogu dají najít e-knihy k vypůjčení. ⬇️ = knihovna e-knihy z Palmknihy půjčuje (podle jejího webu nebo
[mapy Palmknihy](https://www.google.com/maps/d/viewer?mid=1YKFK_m4r5N07AlbNmHoPjcTBkanUOqFu)), ale v jejím katalogu aplikace neumí hledat (chrání ho CAPTCHA nebo jiná kontrola; Vyškov bez přihlášení neukáže, co se dá půjčit): v Knihovníčku funguje **jen stahování**, půjčit je třeba na webu ([návod](#knihovny-s-captcha)).
🔍 = systém DaWinci: hledání je ověřené, **půjčení v aplikaci je zatím vyzkoušené jen v Městské knihovně v Bratislavě**, v této knihovně ještě ne (dejte nám vědět v [Issues](../../issues)). Viz [Půjčení v knihovnách s DaWinci](#půjčení-v-knihovnách-s-dawinci).
🌐 = systém ARL: aplikace v katalogu **hledá, ale půjčit zatím neumí**. Knihu si půjčte na webu knihovny, potom ji ve čtečce stáhnete ([postup](#půjčení-v-knihovnách-s-arl)).
🌐 u **Knihovny.cz** = společný portál českých knihoven: aplikace v něm **jen hledá**, půjčuje vám vaše knihovna ([postup](#hledání-na-knihovnycz)).
❔ = katalog je napojený na Palmknihy, ale hledání a půjčení v aplikaci zatím nikdo nevyzkoušel (dejte nám vědět v [Issues](../../issues)):

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovenské knihovny

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<details>
<summary>Zobrazit slovenské knihovny podle krajů</summary>

<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Knihovna</th><th align="left">Systém</th><th>Otestováno</th></tr>
<tr><td colspan="4" align="left" height="40"><b>Bratislavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://opac.mestskakniznica.sk">Mestská knižnica v Bratislave</a></td><td>DaWinci</td><td align="center">✅</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Petr%C5%BEalka.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Coat_of_Arms_of_Petr%C5%BEalka.svg/120px-Coat_of_Arms_of_Petr%C5%BEalka.svg.png" height="20" alt="Petržalka"></a></td><td><a href="https://petrzalka.tritius.sk">Knižnica Petržalka, Bratislava</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://www.library.sk/arl-ruz">Knižnica Ružinov, Bratislava</a></td><td>ARL</td><td align="center">🌐 <a href="https://www.library.sk/arl-ruz">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://starlib.tritius.sk">Staromestská knižnica, Bratislava</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://opac.kbnm.sk">Knižnica Bratislava-Nové Mesto</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Malacky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3d/Coat_of_Arms_of_Malacky.svg/120px-Coat_of_Arms_of_Malacky.svg.png" height="20" alt="Malacky"></a></td><td><a href="https://arl4.library.sk/arl-mal">Knižnica MCK, Malacky</a></td><td>ARL</td><td align="center">🌐 <a href="https://arl4.library.sk/arl-mal">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pezinok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/13/Coat_of_Arms_of_Pezinok.svg/120px-Coat_of_Arms_of_Pezinok.svg.png" height="20" alt="Pezinok"></a></td><td><a href="https://pezinok.tritius.sk">Malokarpatská knižnica v Pezinku</a></td><td>Tritius</td><td align="center"></td></tr>
<tr><td colspan="4" align="left" height="40"><b>Trnavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Trnava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b1/Coat_of_Arms_of_Trnava.svg/120px-Coat_of_Arms_of_Trnava.svg.png" height="20" alt="Trnava"></a></td><td><a href="https://ttkjf.dawinci.sk">Knižnica Juraja Fándlyho, Trnava</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Senica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Senica.svg/120px-Coat_of_Arms_of_Senica.svg.png" height="20" alt="Senica"></a></td><td><a href="https://sezk.dawinci.sk">Záhorská knižnica, Senica</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Trenčiansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f9/Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg/120px-Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg.png" height="20" alt="Trenčín"></a></td><td><a href="https://katalog.tsk.sk/library/vkmr">Verejná knižnica Michala Rešetku v Trenčíne</a></td><td>Tritius</td><td align="center">✅</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Prievidza.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_Arms_of_Prievidza.svg/120px-Coat_of_Arms_of_Prievidza.svg.png" height="20" alt="Prievidza"></a></td><td><a href="https://katalog.tsk.sk/library/hnkpd">Hornonitrianska knižnica v Prievidzi</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg.png" height="20" alt="Považská Bystrica"></a></td><td><a href="https://katalog.tsk.sk/library/kniznicapb">Považská knižnica v Považskej Bystrici</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png/120px-Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png" height="20" alt="Nové Mesto nad Váhom"></a></td><td><a href="https://nmnv.dawinci.sk">Mestská knižnica Ľ. V. Riznera, Nové Mesto nad Váhom</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Nitriansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nitra.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/05/Coat_of_Arms_of_Nitra.svg/120px-Coat_of_Arms_of_Nitra.svg.png" height="20" alt="Nitra"></a></td><td><a href="https://kkk.dawinci.sk">Krajská knižnica Karola Kmeťka, Nitra</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/17/Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg/120px-Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg.png" height="20" alt="Nové Zámky"></a></td><td><a href="https://nzkab.dawinci.sk">Knižnica Antona Bernoláka, Nové Zámky</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Levice.svg/120px-Coat_of_Arms_of_Levice.svg.png" height="20" alt="Levice"></a></td><td><a href="https://tklv.dawinci.sk">Tekovská knižnica, Levice</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg/120px-Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg.png" height="20" alt="Topoľčany"></a></td><td><a href="https://topolcany.dawinci.sk">Tribečská knižnica, Topoľčany</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Žilinský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C5%BDilina.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c3/Coat_of_Arms_of_%C5%BDilina.svg/120px-Coat_of_Arms_of_%C5%BDilina.svg.png" height="20" alt="Žilina"></a></td><td><a href="https://zsk.tritius.sk">Krajská knižnica v Žiline</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C4%8Cadca.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/79/Coat_of_Arms_of_%C4%8Cadca.svg/120px-Coat_of_Arms_of_%C4%8Cadca.svg.png" height="20" alt="Čadca"></a></td><td><a href="https://zsk.tritius.sk/library/cadca">Kysucká knižnica v Čadci</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/76/Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg/120px-Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg.png" height="20" alt="Dolný Kubín"></a></td><td><a href="https://zsk.tritius.sk/library/dolnykubin">Oravská knižnica, Dolný Kubín</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ru%C5%BEomberok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b9/Coat_of_Arms_of_Ru%C5%BEomberok.svg/120px-Coat_of_Arms_of_Ru%C5%BEomberok.svg.png" height="20" alt="Ružomberok"></a></td><td><a href="https://ruzomberok.tritius.sk">Mestská knižnica Ružomberok</a></td><td>Tritius</td><td align="center">⬇️ jen stahování</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Banskobystrický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg.png" height="20" alt="Banská Bystrica"></a></td><td><a href="https://vkmk.dawinci.sk">Verejná knižnica Mikuláša Kováča, Banská Bystrica</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Zvolen.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Zvolen.svg/120px-Coat_of_Arms_of_Zvolen.svg.png" height="20" alt="Zvolen"></a></td><td><a href="https://catalog.kskls.sk">Krajská knižnica Ľudovíta Štúra, Zvolen</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Lu%C4%8Denec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/8/89/Coat_of_Arms_of_Lu%C4%8Denec.svg/120px-Coat_of_Arms_of_Lu%C4%8Denec.svg.png" height="20" alt="Lučenec"></a></td><td><a href="https://nklc.dawinci.sk">Novohradská knižnica, Lučenec</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fd/Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg/120px-Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg.png" height="20" alt="Rimavská Sobota"></a></td><td><a href="https://opac.kmh.sk">Knižnica Mateja Hrebendu, Rimavská Sobota</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg/120px-Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg.png" height="20" alt="Veľký Krtíš"></a></td><td><a href="https://katalog.hnk-vk.sk">Hontiansko-novohradská knižnica A. H. Škultétyho, Veľký Krtíš</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5b/Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg/120px-Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg.png" height="20" alt="Kremnica"></a></td><td><a href="https://katalog.kjkk.sk">Knižnica Jána Kollára, Kremnica</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Prešovský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pre%C5%A1ov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4c/Coat_of_Arms_of_Pre%C5%A1ov.svg/120px-Coat_of_Arms_of_Pre%C5%A1ov.svg.png" height="20" alt="Prešov"></a></td><td><a href="https://kpoh.dawinci.sk">Krajská knižnica P. O. Hviezdoslava, Prešov</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Poprad.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/9b/Coat_of_Arms_of_Poprad.svg/120px-Coat_of_Arms_of_Poprad.svg.png" height="20" alt="Poprad"></a></td><td><a href="https://pppk.dawinci.sk">Podtatranská knižnica, Poprad</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bardejov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/de/Coat_of_Arms_of_Bardejov.svg/120px-Coat_of_Arms_of_Bardejov.svg.png" height="20" alt="Bardejov"></a></td><td><a href="https://bjkdg.dawinci.sk">Okresná knižnica Dávida Gutgesela, Bardejov</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levo%C4%8Da.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1c/Coat_of_Arms_of_Levo%C4%8Da.svg/120px-Coat_of_Arms_of_Levo%C4%8Da.svg.png" height="20" alt="Levoča"></a></td><td><a href="https://levoca.dawinci.sk">Knižnica Jána Henkela, Levoča</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Humenn%C3%A9.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/00/Coat_of_arms_of_Humenn%C3%A9.png/120px-Coat_of_arms_of_Humenn%C3%A9.png" height="20" alt="Humenné"></a></td><td><a href="https://hevk.dawinci.sk">Vihorlatská knižnica, Humenné</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg/120px-Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg.png" height="20" alt="Stará Ľubovňa"></a></td><td><a href="https://sllk.dawinci.sk">Ľubovnianska knižnica, Stará Ľubovňa</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Svidn%C3%ADk.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c7/Coat_of_Arms_of_Svidn%C3%ADk.svg/120px-Coat_of_Arms_of_Svidn%C3%ADk.svg.png" height="20" alt="Svidník"></a></td><td><a href="https://skpk.dawinci.sk">Podduklianska knižnica, Svidník</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5f/Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg/120px-Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg.png" height="20" alt="Vranov nad Topľou"></a></td><td><a href="https://vthk.dawinci.sk">Hornozemplínska knižnica, Vranov nad Topľou</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Košický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Igl%C3%B3.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coa_Slovakia_Town_Igl%C3%B3.svg/120px-Coa_Slovakia_Town_Igl%C3%B3.svg.png" height="20" alt="Spišská Nová Ves"></a></td><td><a href="https://snv.tritius.sk">Spišská knižnica, Spišská Nová Ves</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Michalovce.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Michalovce.svg/120px-Coat_of_Arms_of_Michalovce.svg.png" height="20" alt="Michalovce"></a></td><td><a href="https://michalovce.dawinci.sk">Zemplínska knižnica Gorazda Zvonického, Michalovce</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Trebi%C5%A1ov.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/66/Coat_of_arms_of_Trebi%C5%A1ov.png/120px-Coat_of_arms_of_Trebi%C5%A1ov.png" height="20" alt="Trebišov"></a></td><td><a href="https://trebisov.dawinci.sk">Zemplínska knižnica, Trebišov</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f7/Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg/120px-Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg.png" height="20" alt="Rožňava"></a></td><td><a href="https://roznava.dawinci.sk">Gemerská knižnica Pavla Dobšinského, Rožňava</a></td><td>DaWinci</td><td align="center">🔍 hledání</td></tr>
</table>

</details>

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> České knihovny

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<details>
<summary>Zobrazit české knihovny podle krajů</summary>

<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Knihovna</th><th align="left">Systém</th><th>Otestováno</th></tr>
<tr><td colspan="4" align="left" height="40"><b>Celá ČR</b></td></tr>
<tr><td></td><td><a href="https://www.knihovny.cz">Knihovny.cz (portál českých knihoven)</a></td><td>portál</td><td align="center">🌐 <a href="https://www.knihovny.cz">půjčit na webu</a></td></tr>
<tr><td colspan="4" align="left" height="40"><b>Hlavní město Praha</b></td></tr>
<tr><td></td><td><a href="https://knv.tritius.cz">Knihovna na Vinohradech, Praha</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/brezineves">Místní knihovna Praha-Březiněves</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/dchabry">Místní knihovna Praha-Dolní Chabry</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/hpocernice">Místní knihovna Praha-Horní Počernice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/kbely">Místní knihovna Praha-Kbely</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/kolovraty">Místní knihovna Praha-Kolovraty</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/letnany">Místní knihovna Praha-Letňany</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/radotin">Místní knihovna Praha-Radotín</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Jihočeský kraj</b></td></tr>
<tr><td></td><td><a href="https://blatna.tritius.cz">Městská knihovna Blatná</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg/120px-Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg.png" height="20" alt="České Budějovice"></a></td><td><a href="https://katalog.cbvk.cz/arl-cbvk">Jihočeská vědecká knihovna v Českých Budějovicích</a></td><td>ARL</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a7/CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg/120px-CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg.png" height="20" alt="Český Krumlov"></a></td><td><a href="https://ckrumlov.tritius.cz">Městská knihovna v Českém Krumlově</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mkdac.cz">Městská knihovna Dačice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jh.tritius.cz">Městská knihovna Jindřichův Hradec</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kardasova-recice.tritius.cz">Městská knihovna Kardašova Řečice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Milevsko_znak.png"><img src="https://upload.wikimedia.org/wikipedia/commons/2/24/Milevsko_znak.png" height="20" alt="Milevsko"></a></td><td><a href="https://katalog.knihmil.cz">Městská knihovna Milevsko</a></td><td>Koha</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jh.tritius.cz/library/novabystrice">Městská knihovna Nová Bystřice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knih-pi.cz">Městská knihovna Písek</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/sobeslav">Městská knihovna Soběslav</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/veselinl">Městská knihovna Veselí nad Lužnicí</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_Vimperk.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/90/CoA_Vimperk.png/120px-CoA_Vimperk.png" height="20" alt="Vimperk"></a></td><td><a href="https://vimperk.tritius.cz">Městská knihovna Vimperk</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://volary.knihovny.net">Knihovna Volary</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Volyn%C4%9B_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/98/Volyn%C4%9B_CoA.svg/120px-Volyn%C4%9B_CoA.svg.png" height="20" alt="Volyně"></a></td><td><a href="https://volyne.tritius.cz">Městská knihovna Volyně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/ckyne">Obecní knihovna Čkyně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/husinec">Obecní knihovna Husinec</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/lhenice">Obecní knihovna Lhenice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Vsemyslice_znak.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/15/Vsemyslice_znak.gif/120px-Vsemyslice_znak.gif" height="20" alt="Všemyslice"></a></td><td><a href="https://neznasov.knihovnybudejovicka.cz/arl-reg">Obecní knihovna Neznašov</a></td><td>ARL</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/stachy">Obecní knihovna Stachy</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/vacov">Obecní knihovna Vacov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/zdikov">Obecní knihovna ve Zdíkově</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Jihomoravský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Brno_%28znak%29.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Brno_%28znak%29.svg/120px-Brno_%28znak%29.svg.png" height="20" alt="Brno"></a></td><td><a href="https://katalog.kjm.cz/arl-kjm">Knihovna Jiřího Mahena v Brně</a></td><td>ARL</td><td align="center">🌐 <a href="https://katalog.kjm.cz/arl-kjm">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz">Městská knihovna Hodonín</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hustopece.tritius.cz">Městská knihovna Hustopeče</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz">Městská knihovna Kuřim</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://mikulov.tritius.cz">Městská knihovna Mikulov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://modrice.tritius.cz">Městská knihovna Modřice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b6/Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg/120px-Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg" height="20" alt="Moravský Krumlov"></a></td><td><a href="https://mkrumlov.tritius.cz">Městská knihovna Moravský Krumlov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.rousinov.cz">Městská knihovna Rousínov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://www.library.sk/arl-vy-p3">Městská knihovna ve Slavkově u Brna</a></td><td>ARL</td><td align="center">🌐 <a href="https://www.library.sk/arl-vy-p3">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://slapanice.tritius.cz">Městská knihovna Šlapanice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnatisnov.cz">Městská knihovna Tišnov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/ujezdubrna">Městská Jiráskova knihovna Újezd u Brna</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Vy%C5%A1kova.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d1/Znak_m%C4%9Bsta_Vy%C5%A1kova.svg/120px-Znak_m%C4%9Bsta_Vy%C5%A1kova.svg.png" height="20" alt="Vyškov"></a></td><td><a href="https://www.library.sk/arl-vy">Knihovna Karla Dvořáčka, Vyškov</a></td><td>ARL</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz">Městská knihovna Znojmo</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/zdanice">Městská knihovna Ždánice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/blazovice">Obecní knihovna Blažovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/branisovice">Obecní knihovna Branišovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/dobrinsko">Místní knihovna Dobřínsko</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/dolnibojanovice">Obecní knihovna Dolní Bojanovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/hrusovany">Místní knihovna Hrušovany u Brna</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/hysly">Obecní knihovna Hýsly</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/kanice">Obecní knihovna Kanice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/lelekovice">Obecní knihovna Lelekovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/lipov">Obecní knihovna Lipov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/litobratrice">Místní knihovna Litobratřice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/louka">Obecní knihovna Louka</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.lysice.cz">Obecní knihovna Lysice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/medlice">Knihovna Medlice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovna-mokra.cz">Obecní knihovna Mokrá</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/mutenice">Místní knihovna Mutěnice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/ostopovice">Obecní knihovna Ostopovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/popuvky">Obecní knihovna Popůvky</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/preskace">Místní knihovna v Přeskačích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/pribram">Obecní knihovna Příbram na Moravě</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/radejov">Obecní knihovna Radějov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jmk.tritius.cz/library/ratiskovice">Obecní knihovna Ratíškovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jmk.tritius.cz/library/rohatec">Obecní knihovna Rohatec</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/rozdrojovice">Obecní knihovna v Rozdrojovicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jmk.tritius.cz/library/strelice">Obecní knihovna Střelice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/svatoborice">Místní knihovna Svatobořice-Mistřín</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mestys-svitavka.cz">Obecní knihovna Svitávka</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/sardice">Obecní knihovna Šardice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/satov">Obecní knihovna Šatov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/serkovice">Obecní knihovna Šerkovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/troubsko">Obecní knihovna Poděbrad Troubsko</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/uhrice">Místní knihovna Uhřice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/zbraslav">Obecní knihovna Zbraslav</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Karlovarský kraj</b></td></tr>
<tr><td></td><td><a href="https://bochov.tritius.cz">Městská knihovna a infocentrum Bochov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mu-brezova.cz">Městská knihovna Březová</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnafl.tritius.cz">Městská knihovna Františkovy Lázně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnachodov.cz">Městská knihovna Chodov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td><a href="https://katalog.knihovnakv.cz">Krajská knihovna Karlovy Vary</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td><a href="https://mkkv.tritius.cz">Městská knihovna Karlovy Vary</a></td><td>Tritius</td><td align="center">⬇️ jen stahování</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Kraj Vysočina</b></td></tr>
<tr><td></td><td><a href="https://brtnice.tritius.cz">Městská knihovna Brtnice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/6d/Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png/120px-Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png" height="20" alt="Havlíčkův Brod"></a></td><td><a href="https://tritius.kkvysociny.cz">Krajská knihovna Vysočiny, Havlíčkův Brod</a></td><td>Tritius</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkv.tritius.cz/library/hrotovice">Městská knihovna Hrotovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://humpolec.tritius.cz">Městská knihovna Humpolec</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chotebor.tritius.cz">Knihovna Ignáta Herrmanna, Chotěboř</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jaromericenr.tritius.cz">Městská knihovna Jaroměřice nad Rokytnou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihled.cz">Městská knihovna Ledeč nad Sázavou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://mbud.tritius.cz">Městská knihovna Moravské Budějovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mks-namest.cz">Městská knihovna Náměšť nad Oslavou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pacov.tritius.cz">Městská knihovna Pacov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pelhrimov.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/Pelhrimov.gif/120px-Pelhrimov.gif" height="20" alt="Pelhřimov"></a></td><td><a href="https://tritius.knih-pe.cz">Městská knihovna Pelhřimov</a></td><td>Tritius</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Telc_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/2/20/Telc_CoA.png/120px-Telc_CoA.png" height="20" alt="Telč"></a></td><td><a href="https://mktelc.tritius.cz">Městská knihovna Telč</a></td><td>Tritius</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Trebic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c5/CoA_of_Trebic.svg/120px-CoA_of_Trebic.svg.png" height="20" alt="Třebíč"></a></td><td><a href="https://trebic.tritius.cz">Městská knihovna v Třebíči</a></td><td>Tritius</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnabites.cz">Městská knihovna Velká Bíteš</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://velkemezirici.tritius.cz">Městská knihovna Velké Meziříčí</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Královéhradecký kraj</b></td></tr>
<tr><td></td><td><a href="https://knihovnack.tritius.cz">Knihovna Břetislava Kafky, Červený Kostelec</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://ceskaskalice.tritius.cz">Knihovna Barunky Panklové, Česká Skalice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Dobru%C5%A1ka_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/57/Dobru%C5%A1ka_CoA_CZ.svg/120px-Dobru%C5%A1ka_CoA_CZ.svg.png" height="20" alt="Dobruška"></a></td><td><a href="https://dobruska.tritius.cz">Městská knihovna Dobruška</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kmhk.tritius.cz">Knihovna města Hradce Králové</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:N%C3%A1chod_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/62/N%C3%A1chod_CoA_CZ.svg/120px-N%C3%A1chod_CoA_CZ.svg.png" height="20" alt="Náchod"></a></td><td><a href="https://nachod.tritius.cz">Knihovna Náchod</a></td><td>Tritius</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://rychnov.tritius.cz/library/opocno">Městská knihovna Opočno</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://svobodanup.tritius.cz/library/svoboda">Městská knihovna Svoboda nad Úpou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://trutnov.tritius.cz">Městská knihovna Trutnov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://trebechovice.tritius.cz">Heldova městská knihovna Třebechovice pod Orebem</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://vrchlabi.tritius.cz">Městská knihovna Vrchlabí</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://vck.tritius.cz/library/zacler">Městská knihovna v Žacléři</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://trutnov.tritius.cz/library/batnovice">Obecní knihovna Batňovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Liberecký kraj</b></td></tr>
<tr><td></td><td><a href="https://cvikov.tritius.cz">Městská knihovna ve Cvikově</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovna-cl.cz">Městská knihovna Česká Lípa</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/jablonecko">Městská knihovna Jablonec nad Jizerou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Jilemnice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d8/Jilemnice_CoA_CZ.svg/120px-Jilemnice_CoA_CZ.svg.png" height="20" alt="Jilemnice"></a></td><td><a href="https://jilemnice.tritius.cz">Městská knihovna Jaroslava Havlíčka, Jilemnice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kamsenov.tritius.cz">Městská knihovna Kamenický Šenov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_Liberec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/01/Znak_Liberec.svg/120px-Znak_Liberec.svg.png" height="20" alt="Liberec"></a></td><td><a href="https://ipac.kvkli.cz/arl-li">Krajská vědecká knihovna v Liberci</a></td><td>ARL</td><td align="center">🌐 <a href="https://ipac.kvkli.cz/arl-li">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nov%C3%BD_Bor_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/38/Nov%C3%BD_Bor_CoA_CZ.svg/120px-Nov%C3%BD_Bor_CoA_CZ.svg.png" height="20" alt="Nový Bor"></a></td><td><a href="https://novybor.tritius.cz">Knihovna Vladislava Jindry, Nový Bor</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/rokytnice">Městská knihovna Rokytnice nad Jizerou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz">Městská knihovna Semily</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovna-cl.cz/library/strazpr">Městská knihovna Stráž pod Ralskem</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://lck.tritius.cz/library/tanvald">Městská knihovna Tanvald</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/vysoke">Městská knihovna Vysoké nad Jizerou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/kostalov">Obecní knihovna v Košťálově</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://oldrichov.kniholib.cz/arl-lir">Obecní knihovna Oldřichov v Hájích</a></td><td>ARL</td><td align="center">🌐 <a href="https://oldrichov.kniholib.cz/arl-lir">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/ponikla">Místní knihovna Poniklá</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/slana">Místní knihovna ve Slané</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://svijany.kniholib.cz/arl-lir">Místní knihovna ve Svijanech</a></td><td>ARL</td><td align="center">🌐 <a href="https://svijany.kniholib.cz/arl-lir">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/tatobity">Obecní knihovna v Tatobitech</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/valterice">Místní knihovna ve Valteřicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Moravskoslezský kraj</b></td></tr>
<tr><td></td><td><a href="https://bilovec.tritius.cz">Městská knihovna Bílovec</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Cesky_Tesin_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d2/Cesky_Tesin_CoA.png/120px-Cesky_Tesin_CoA.png" height="20" alt="Český Těšín"></a></td><td><a href="https://ceskytesin.tritius.cz">Městská knihovna Český Těšín</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://fmi.tritius.cz">Městská knihovna Frýdek-Místek</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://klimkovice.tritius.cz">Městská knihovna Klimkovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://koprivnice.tritius.cz">Městská knihovna Kopřivnice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnanj.tritius.cz">Městská knihovna Nový Jičín</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Opava_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f4/Opava_CoA.svg/120px-Opava_CoA.svg.png" height="20" alt="Opava"></a></td><td><a href="https://kpbo.tritius.cz">Knihovna Petra Bezruče v Opavě</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://orlova.tritius.cz">Městská knihovna Orlová</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Ostrava_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a1/Ostrava_CoA_CZ.svg/120px-Ostrava_CoA_CZ.svg.png" height="20" alt="Ostrava"></a></td><td><a href="https://tritius.kmo.cz">Knihovna města Ostravy</a></td><td>Tritius</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribor.tritius.cz">Městská knihovna Příbor</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://studenka.tritius.cz">Městská knihovna Studénka</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://senov.tritius.cz">Knihovna a Šenovské muzeum, Šenov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_T%C5%99inec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1f/Coat_of_arms_of_T%C5%99inec.svg/120px-Coat_of_arms_of_T%C5%99inec.svg.png" height="20" alt="Třinec"></a></td><td><a href="https://tritius.knihovnatrinec.cz">Knihovna Třinec</a></td><td>Tritius</td><td align="center">✅</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://smk.tritius.cz/library/vitkov">Městská knihovna Vítkov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://smk.tritius.cz/library/bolatice">Místní knihovna Bolatice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://holasovice.tritius.cz">Místní knihovna Pavla Křížkovského Holasovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnanj.tritius.cz/library/vresina">Obecní knihovna Vřesina</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Olomoucký kraj</b></td></tr>
<tr><td></td><td><a href="https://lipnik.tritius.cz">Městská knihovna Lipník nad Bečvou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Litovel.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fa/Znak_m%C4%9Bsta_Litovel.png/120px-Znak_m%C4%9Bsta_Litovel.png" height="20" alt="Litovel"></a></td><td><a href="https://litovel.tritius.cz">Městská knihovna Litovel</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/53/Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg/120px-Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg.png" height="20" alt="Olomouc"></a></td><td><a href="https://tritius.kmol.cz">Knihovna města Olomouce</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnaprerov.cz">Městská knihovna v Přerově</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sternberk.tritius.cz">Městská knihovna Šternberk</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/belkovice">Obecní knihovna Bělkovice-Lašťany</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/bystrocice">Obecní knihovna Bystročice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Grygov">Knihovna Grygov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Hlubocky">Obecní knihovna Hlubočky</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Hlusovice">Místní knihovna Hlušovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Charvaty">Obecní knihovna Charváty</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/kokory">Obecní knihovna Kokory</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/lutin">Obecní knihovna Lutín</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Mrsklesy">Obecní knihovna Mrsklesy</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Stepanov">Knihovna Štěpánov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/tesetice">Místní knihovna Těšetice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Trsice">Místní knihovna Tršice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Tynec">Místní knihovna Velký Týnec</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://vsechovice.tritius.cz">Místní knihovna Všechovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Pardubický kraj</b></td></tr>
<tr><td></td><td><a href="https://tritius.booksy.cz/library/brezova">Městská knihovna Březová nad Svitavou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pardubice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/0e/Pardubice_CoA_CZ.svg/120px-Pardubice_CoA_CZ.svg.png" height="20" alt="Pardubice"></a></td><td><a href="https://kkpce.tritius.cz">Krajská knihovna v Pardubicích</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prelouc.tritius.cz">Městská knihovna Přelouč</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.booksy.cz">Městská knihovna ve Svitavách</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/choltice">Knihovna městyse Choltice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.jevicko.cz/library/Jaromerice">Obecní knihovna Jaroměřice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/moravany">Obecní knihovna Moravany</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/opatovicenl">Obecní knihovna Opatovice nad Labem</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/recany">Obecní knihovna Řečany nad Labem</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Plzeňský kraj</b></td></tr>
<tr><td></td><td><a href="https://blovice.tritius.cz">Městská knihovna Blovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://domazlice.tritius.cz">Městská knihovna B. Němcové, Domažlice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://horazdovice.tritius.cz">Městská knihovna Horažďovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/91/Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif/120px-Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif" height="20" alt="Horní Bříza"></a></td><td><a href="https://hornibriza.tritius.cz">Městská knihovna Horní Bříza</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.kaznejov.cz">Městská knihovna Kaznějov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://klatovy.tritius.cz">Městská knihovna Klatovy</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnakralovice.cz">Městská knihovna v Kralovicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.plzen.eu">Knihovna města Plzně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://blovice.tritius.cz/library/spaleneporici">Městská knihovna Spálené Poříčí</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://susice.tritius.cz">Městská knihovna Sušice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://horazdovice.tritius.cz/library/hejna">Místní knihovna Hejná</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://plk.tritius.cz/library/zihle">Obecní knihovna Žihle</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Středočeský kraj</b></td></tr>
<tr><td></td><td><a href="https://benesov.tritius.cz">Městská knihovna Benešov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://brandysnl.tritius.cz">Knihovna E. Petišky, Brandýs nad Labem</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://online.knihovnacaslav.cz">Městská knihovna Čáslav</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://celakovice.tritius.cz">Městská knihovna Čelákovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://dobris.tritius.cz">Městská knihovna Dobříš</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://horovice.tritius.cz">Knihovna Ivana Slavíka, Hořovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td><a href="https://mkkl.tritius.cz">Městská knihovna Kladno</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td><a href="https://ipac.svkkl.cz/arl-kl">Středočeská vědecká knihovna v Kladně</a></td><td>ARL</td><td align="center">🌐 <a href="https://ipac.svkkl.cz/arl-kl">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovna-klecany.cz">Městská knihovna Klecany</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kol%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/12/Kol%C3%ADn.svg/120px-Kol%C3%ADn.svg.png" height="20" alt="Kolín"></a></td><td><a href="https://kolin.tritius.cz">Městská knihovna Kolín</a></td><td>Tritius</td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kralupy.tritius.cz">Městská knihovna Kralupy nad Vltavou</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz">Knihovna Kutná Hora</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:M%C4%9Bln%C3%ADk_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7f/M%C4%9Bln%C3%ADk_CoA_CZ.svg/120px-M%C4%9Bln%C3%ADk_CoA_CZ.svg.png" height="20" alt="Mělník"></a></td><td><a href="https://melnik.tritius.cz">Městská knihovna Mělník</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://milovice.tritius.cz">Městská knihovna Milovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.mnisek.cz">Městská knihovna Mníšek pod Brdy</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nymburk_CoA_CZ.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Nymburk_CoA_CZ.jpg/120px-Nymburk_CoA_CZ.jpg" height="20" alt="Nymburk"></a></td><td><a href="https://tritius.knihovnanymburk.cz">Městská knihovna Nymburk</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3c/Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif/120px-Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif" height="20" alt="Poděbrady"></a></td><td><a href="https://tritius.knihovnapodebrady.cz">Městská knihovna Poděbrady</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz">Knihovna Jana Drdy, Příbram</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://ic.tremsinsko.cz">Městská knihovna Rožmitál pod Třemšínem</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius-knihovna.ricany.cz">Husova knihovna Říčany</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZE_Sedl%C4%8Dany_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/CZE_Sedl%C4%8Dany_COA.svg/120px-CZE_Sedl%C4%8Dany_COA.svg.png" height="20" alt="Sedlčany"></a></td><td><a href="https://sedlcany.tritius.cz">Městská knihovna Sedlčany</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/budimerice">Obecní knihovna v Budiměřicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://benesov.tritius.cz/library/cercany">Obecní knihovna Čerčany</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/davle">Místní knihovna Davle</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz/library/dbrezany">Obecní knihovna Dolní Břežany</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz/library/hradistko">Obecní knihovna Hradištko</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/kamenice">Kulturní centrum Kamenice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/mcely">Obecní lidová knihovna Mcely</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/nelahozeves">Místní knihovna Nelahozeves</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/psary">Obecní knihovna Psáry</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/ratenice">Obecní knihovna Ratenice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/sibrina">Obecní knihovna Sibřina</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz/library/suchomasty">Obecní knihovna Suchomasty</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/velkyosek">Obecní knihovna Velký Osek</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/veltruby">Obecní knihovna Veltruby</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Ústecký kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:B%C3%ADlina_m%C4%9Bsto_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/B%C3%ADlina_m%C4%9Bsto_znak.png/120px-B%C3%ADlina_m%C4%9Bsto_znak.png" height="20" alt="Bílina"></a></td><td><a href="https://tritius.knihovnabilina.cz">Městská knihovna Bílina</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg/120px-Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg" height="20" alt="Děčín"></a></td><td><a href="https://decin.tritius.cz">Městská knihovna Děčín</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/chabarovice">Městská knihovna Chabařovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/chlumec">Městská knihovna Chlumec</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:ChomutovCoA.PNG"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1e/ChomutovCoA.PNG/120px-ChomutovCoA.PNG" height="20" alt="Chomutov"></a></td><td><a href="https://chomutovskaknihovna.tritius.cz">Chomutovská knihovna</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:J%C3%ADlov%C3%A9_Herb.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/65/J%C3%ADlov%C3%A9_Herb.svg/120px-J%C3%ADlov%C3%A9_Herb.svg.png" height="20" alt="Jílové"></a></td><td><a href="https://jilove.tritius.cz">Městská knihovna Jílové</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnakadan.cz">Městská knihovna Kadaň</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://usk.tritius.cz/library/libochovice">Městská knihovna Libochovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Most_CoA.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Most_CoA.gif/120px-Most_CoA.gif" height="20" alt="Most"></a></td><td><a href="https://most.tritius.cz">Městská knihovna Most</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://rumburk.tritius.cz">Městská knihovna Rumburk</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Teplice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/08/CoA_of_Teplice.svg/120px-CoA_of_Teplice.svg.png" height="20" alt="Teplice"></a></td><td><a href="https://tritius.knihovna-teplice.cz">Regionální knihovna Teplice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/trmice">Městská knihovna Trmice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/ff/CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg/120px-CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg.png" height="20" alt="Ústí nad Labem"></a></td><td><a href="https://tritius.knihovnauk.cz">Knihovna Ústeckého kraje, Ústí nad Labem</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vejprty">Městská knihovna Vejprty</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/bilence">Obecní knihovna Bílence</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/blatno">Obecní knihovna v Blatně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/bolebor">Obecní knihovna Boleboř</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/brezno">Místní veřejná knihovna Březno</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/cernovice">Obecní knihovna Černovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/sebestian">Obecní knihovna Hora Svatého Šebestiána</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/chbany">Obecní knihovna ve Chbanech</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/kalek">Obecní knihovna v Kalku</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/kovarska">Obecní knihovna Kovářská</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/hamry">Obecní knihovna v Kryštofových Hamrech</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/krimov">Obecní knihovna v Křimově</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/libedice">Obecní knihovna v Libědicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/malebrezno">Místní knihovna v Malém Březně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/malecov">Místní knihovna Malečov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/malkov">Místní veřejná knihovna Málkov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/mastov">Obecní knihovna v Mašťově</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/medenec">Místní lidová knihovna Měděnec</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/misto">Obecní knihovna v Místě</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/okounov">Obecní knihovna v Okounově</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/perstejn">Obecní knihovna v Perštejně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/pesvice">Obecní knihovna Pesvice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/petipsy">Obecní lidová knihovna v Pětipsech</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/petrovice">Místní knihovna v Petrovicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/podlesice">Obecní knihovna v Podlesicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/povrly">Obecní knihovna v Povrlech</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/prestanov">Obecní knihovna v Přestanově</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/racetice">Obecní knihovna v Račeticích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/radonice">Obecní knihovna Radonice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/rehlovice">Veřejná knihovna Řehlovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/sporice">Obecní knihovna v obci Spořice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/strupcice">Obecní knihovna ve Strupčicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/telnice">Obecní knihovna Telnice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/tisa">Obecní knihovna v Tisé</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/udlice">Obecní knihovna v Údlicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/velkebrezno">Obecní knihovna ve Velkém Březně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/velkechvojno">Obecní knihovna ve Velkém Chvojně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vilemov">Obecní knihovna Vilémov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vrskman">Místní veřejná knihovna Vrskmaň</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vsehrdy">Obecní knihovna ve Všehrdech</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vsestudy">Obecní knihovna ve Všestudech</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vysokapec">Obecní knihovna ve Vysoké Peci</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Zlínský kraj</b></td></tr>
<tr><td></td><td><a href="https://knihovna.muzeumbojkovska.cz/library/mestskaknihovna">Městská knihovna v Bojkovicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://mkbph.tritius.cz">Městská knihovna Bystřice pod Hostýnem</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.holesov.info">Městská knihovna Holešov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihy.knihovnahulin.cz">Městská knihovna v Hulíně</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kromeriz.tritius.cz">Knihovna Kroměřížska, Kroměříž</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://morkovice.tritius.cz">Městská knihovna v Morkovicích</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:UH_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4d/UH_znak.png/120px-UH_znak.png" height="20" alt="Uherské Hradiště"></a></td><td><a href="https://knihovnabbb.tritius.cz">Knihovna BBB, Uherské Hradiště</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.ub.cz">Knihovna Františka Kožíka, Uherský Brod</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/borsice">Místní knihovna Boršice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/buchlovice">Místní knihovna Buchlovice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/dolninemci">Místní knihovna Dolní Němčí</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/mistrice">Místní knihovna Mistřice</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/orechov">Místní knihovna Ořechov</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/salas">Místní knihovna Salaš</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/tucapy">Místní lidová knihovna Tučapy</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/velehrad">Místní knihovna Velehrad</a></td><td>Tritius</td><td align="center">❔ nevyzkoušeno</td></tr>
</table>

</details>

Všechny tyto knihovny jsou přímo v menu (podle krajů); u ⬇️ aplikace otevře hledání e-knih v prohlížeči čtečky, nebo ukáže adresu a QR kód pro mobil. Adresa jiné knihovny s katalogem Tritius vypadá podobně (např. `https://tritius.<knihovna>.cz`
nebo `…/library/<kód>`); pokud vám funguje, dejte vědět a přidáme ji sem.

<details>
<summary>Další katalogy Tritius (bez e-knih k vypůjčení)</summary>

V těchto katalozích se 30. 11. 2026 nenašly žádné e-knihy, které by šlo vypůjčit. Pokud to knihovna změní, lze je zadat přes **Vlastní adresa…**.

**<a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovenské knihovny**

| Knihovna | Adresa |
| --- | --- |
| CTK v Myjave | `https://katalog.tsk.sk/library/ctk` |
| GMAB v Trenčíne | `https://katalog.tsk.sk/library/gmab` |
| HNM v Prievidzi | `https://katalog.tsk.sk/library/hnm` |
| Hvezdáreň v Partizánskom | `https://katalog.tsk.sk/library/hvezdaren` |
| POS v Považskej Bystrici | `https://katalog.tsk.sk/library/pospb` |
| RKC v Prievidzi | `https://katalog.tsk.sk/library/rkc` |
| TN osvetové stredisko | `https://katalog.tsk.sk/library/tnos` |
| Trenčianske múzeum | `https://katalog.tsk.sk/library/muzeumtn` |
| VM v Považskej Bystrici | `https://katalog.tsk.sk/library/muzeumpb` |
| Verejná knižnica Jána Bocatia, Košice | `https://vkjb.tritius.sk` |
| Liptovská knižnica, Liptovský Mikuláš | `https://zsk.tritius.sk/library/liptovskymikulas` |
| Turčianska knižnica v Martine | `https://zsk.tritius.sk/library/martin` |
| Súborný katalóg Žilinského kraja | `https://zsk.tritius.sk/library/skzsk` |

**<a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> České knihovny**

| Knihovna | Adresa |
| --- | --- |
| Obecní knihovna Bocanovice | `https://tritius.knihovnatrinec.cz/library/Obk_bocanovice` |
| Bukovec | `https://tritius.knihovnatrinec.cz/library/bukovec` |
| Dolní Lomná | `https://tritius.knihovnatrinec.cz/library/dolnilomna` |
| Dolní Tošanovice | `https://tritius.knihovnatrinec.cz/library/dolnitosanovic` |
| Hnojník | `https://tritius.knihovnatrinec.cz/library/hnojnik` |
| Horní Lomná | `https://tritius.knihovnatrinec.cz/library/hornilomna` |
| Horní Tošanovice | `https://tritius.knihovnatrinec.cz/library/hornitosanovice` |
| Hrádek | `https://tritius.knihovnatrinec.cz/library/hradek` |
| Komorní Lhotka | `https://tritius.knihovnatrinec.cz/library/komornilhotka` |
| Košařiska | `https://tritius.knihovnatrinec.cz/library/kosariska` |
| Milíkov | `https://tritius.knihovnatrinec.cz/library/milikov` |
| Mosty u Jablunkova | `https://tritius.knihovnatrinec.cz/library/mosty` |
| Návsí | `https://tritius.knihovnatrinec.cz/library/navsi` |
| Nýdek | `https://tritius.knihovnatrinec.cz/library/nydek` |
| Písek | `https://tritius.knihovnatrinec.cz/library/pisek` |
| Ropice | `https://tritius.knihovnatrinec.cz/library/ropice` |
| Řeka | `https://tritius.knihovnatrinec.cz/library/reka` |
| Smilovice | `https://tritius.knihovnatrinec.cz/library/smilovice` |
| Střítež | `https://tritius.knihovnatrinec.cz/library/stritez` |
| Třanovice | `https://tritius.knihovnatrinec.cz/library/tranovice` |
| Vělopolí | `https://tritius.knihovnatrinec.cz/library/velopoli` |
| Vendryně | `https://tritius.knihovnatrinec.cz/library/vendryne` |
| Souborný katalog Třinecka | `https://tritius.knihovnatrinec.cz/library/skat` |
| Výměnné soubory | `https://tritius.knihovnatrinec.cz/library/region` |

</details>

### Jak najít adresu své knihovny

Pokud vaše knihovna není v menu, adresu jejího katalogu zjistíte takto:

1. Na webu knihovny otevřete **on-line katalog** (odkaz bývá nazván „Katalog“,
   „On-line katalog“ nebo „Vyhledávání“).
2. Ověřte, že jde o **Tritius** nebo **DaWinci**; po zadání adresy to zkontroluje i Knihovníček. Tritius má
   na kartě prohlížeče napsáno „Katalog Tritius | …“ a v patičce stránky „© Tritius Solutions“, DaWinci
   mívá v adrese `dawinci.sk` nebo `?fn=`. Katalogy ARL fungují jen ty,
   které jsou v menu; jiné (např. Clavius, KOHA, Verbis/Portaro)
   Knihovníček neumí.
3. Zkopírujte adresu z řádku prohlížeče:
   - pokud obsahuje `/library/<kód>`, stačí po kód, např. `https://katalog.tsk.sk/library/vkmr`,
   - jinak stačí začátek, např. `https://tritius.knihovnatrinec.cz`.

   Zbytek adresy (např. `/search?q=…` nebo `/detail/…`) Knihovníček odstraní sám, `https://` není potřeba.
4. Ověřte, že knihovna půjčuje e-knihy z Palmknihy: vyhledejte v katalogu např. `palmknihy`.
   U e-knih, které lze vypůjčit, je tlačítko **Půjčit E-knihu**. Pokud tam není,
   Knihovníček v tomto katalogu nic k vypůjčení nenajde.
5. V Knihovníčku zvolte **Nastavení → Městská knihovna – katalog → Vlastní adresa…**, zadejte adresu
   a pak **Heslo do knihovny** (přihlašuje se stejným e-mailem jako do Palmknihy,
   u systému DaWinci [číslem průkazu](#půjčení-v-knihovnách-s-dawinci)).

Pokud vám jiná knihovna funguje, napište nám ji v [Issues](../../issues) a přidáme ji do menu.

## Jak se půjčují e-knihy

E-knihu si můžete vypůjčit i přímo na webu své knihovny – Knihovníček
pak výpůjčku stáhne do čtečky. Návod na registraci a půjčování e-knih
(včetně propojení knihovního účtu s Palmknihy) najdete na webu vaší knihovny.

### Půjčení v knihovnách s DaWinci

Do těchto knihoven se nepřihlašuje e-mailem, ale **číslem průkazu**. Když takovou knihovnu vyberete,
v Nastavení přibude řádek **Číslo průkazu do knihovny**; zadejte ho tak, jako na webu knihovny
(v Trnavě i s předponou 3707), a pod ním **Heslo do knihovny**.

Řada z nich si za e-knihu účtuje **poplatek** a výpůjčku nelze vrátit dřív. Knihovníček proto
před půjčením ukáže upozornění knihovny a půjčí až po potvrzení. Pokud knihovna odpoví jinak,
než aplikace zná, ukáže její odpověď; pak se nejdřív podívejte do **Mých výpůjček**.

Mestská knižnica v Bratislavě žádá u každé e-knihy i souhlas s podmínkami Palmknih. Aplikace je ukáže
a knihu objedná až po ťuknutí na **Souhlasím a půjčit**. Když knihovna půjčení odmítne (třeba kvůli blokovanému
průkazu), uvidíte její důvod.

V ostatních knihovnách s DaWinci se aplikace po první půjčené a stažené knize jednou zeptá, zda nám dáte vědět, že to funguje.
**Dát vědět** ukáže QR kód a tlačítko do prohlížeče na formulář s vyplněnou knihovnou a čtečkou; sama aplikace nic neodesílá.

### Půjčení v knihovnách s ARL

V knihovnách se značkou 🌐 (Ružinov, Malacky, Knihovna Jiřího Mahena v Brně, Liberec, Středočeská vědecká knihovna v Kladně, Oldřichov v Hájích, Svijany a Slavkov u Brna) najdete e-knihy přímo ve čtečce, půjčit je však aplikace zatím neumí:

1. V Knihovníčku si knihu vyhledejte. Tlačítko **Půjčit** ukáže adresu, kde se kniha půjčuje, QR kód pro mobil a tlačítko **Otevřít v prohlížeči** pro prohlížeč čtečky.
2. V mobilu nebo počítači se přihlaste a půjčení potvrďte. Pokud se kniha neukáže, vyhledejte ji v katalogu a zvolte **Půjčit si e-knihu / Požičať si e-knihu**.
3. V Knihovníčku ťukněte na **Stáhnout nové výpůjčky**.

**Beta:** odkaz přímo na půjčení knihy zatím nevyzkoušel žádný čtenář s kontem v těchto knihovnách. Pokud ho máte, napište nám do [Issues](../../issues), zda se po přihlášení ukázala správná kniha.

Heslo do knihovny aplikace v tomto případě nepotřebuje.

### Hledání na Knihovny.cz

Portál [Knihovny.cz](https://www.knihovny.cz) hledá najednou ve všech zapojených českých knihovnách. Aplikace z něj ukazuje jen e-knihy z Palmknihy, které některá z nich půjčuje. Hodí se, když katalog vaší knihovny v aplikaci nefunguje:

1. V nastavení vyberte **Městská knihovna – katalog → Knihovny.cz (celá ČR)** a knihu vyhledejte. Tlačítko **Půjčit** ukáže adresu její stránky, QR kód pro mobil a tlačítko **Otevřít v prohlížeči**.
2. Otevřete ji v mobilu nebo počítači, vyberte svou knihovnu a knihu si v jejím katalogu půjčte. Musíte být jejím čtenářem a ona musí knihu nabízet.
3. V Knihovníčku ťukněte na **Stáhnout nové výpůjčky**.

Souborný katalog ČR (CASLIN) v aplikaci není: eviduje fondy knihoven, ne výpůjčky z Palmknih.

### Knihovny s CAPTCHA

Některé katalogy Tritius chtějí při hledání ověřit, že nejste robot (stránka „Human Verification“
s lampou a posuvníkem). Ověřit se musí člověk, proto v nich Knihovníček sám nehledá ani nepůjčuje.
Podobnou kontrolu mají katalogy ARL knihoven Neznašov a České Budějovice a katalog knihovny Milevsko (systém Koha) („Making sure you're not a bot!“), v prohlížeči proběhne sama.
Výpůjčky z nich ale stáhne:

1. Vyberte svou knihovnu a v **Hledat v knihovně** ťukněte na **Hledat v prohlížeči**: výsledky se otevřou v prohlížeči
   čtečky (zatím nevyzkoušeno na čtečce). Nebo katalog otevřete v mobilu či počítači, QR kód je na téže obrazovce. Ověření vyřešte.
2. Přihlaste se a u e-knihy ťukněte na **Půjčit E-knihu**. E-mail v knihovně musí být stejný
   jako v Palmknihy.
3. V Knihovníčku ťukněte na **Stáhnout nové výpůjčky**. Výpůjčka se v Palmknihy objeví asi za minutu.

V Nastavení stačí e-mail a heslo do Palmknihy. Knihovnu vybrat můžete (aplikace vám pak připomene její adresu),
ale nemusíte; heslo do knihovny není potřeba.

Týká se to knihoven označených ⬇️ v [tabulce](#ověřené-knihovny) (stav v prosinci 2026). CAPTCHA mají i katalogy
knihoven Nepomuk, Černovice u Tábora a Britské centrum Pardubice; u nich jsme
nezjistili, zda e-knihy z Palmknihy půjčují.

## Omezení

Aplikace zatím:

- běží na PocketBookách s firmwarem 6.x (viz [Otestované čtečky](#otestované-čtečky)),
- pracuje jen s e-knihami (audioknihy přeskakuje),
- hledá jen v katalozích Tritius, DaWinci, ARL a na portálu Knihovny.cz (v ARL a na Knihovny.cz neumí půjčovat; tam neumí ani zjistit, kolik e-knih máte právě vypůjčených),
- neumí pracovat s katalogy Tritius chráněnými ověřením „Human Verification“ (CAPTCHA) –
  viz [Knihovny s CAPTCHA](#knihovny-s-captcha).

Aktivní výpůjčku, jejíž soubor smažete, aplikace skryje až do vypršení lhůty,
takže se už sama nestahuje. Znovu ji stáhnete přes **Moje výpůjčky** → **Stáhnout znovu smazané**.

## Původ a poděkování

Komunikace s Palmknihy vychází z projektu [Neknihy](https://github.com/thalman/neknihy),
který vytvořil **Tomáš Halman** ([@thalman](https://github.com/thalman)), přes fork
[Neknihy NextGen](https://github.com/misko903/neknihy) a plugin
[knihovnicek.koplugin](https://github.com/misko903/knihovnicek.koplugin) (autor: misko903).

Ikony: [Material Design Icons](https://pictogrammers.com/library/mdi/) (Pictogrammers,
Apache 2.0, viz `third_party/MDI-LICENSE`). JSON: [cJSON](https://github.com/DaveGamble/cJSON) (MIT).
Rozbalení aktualizace: [miniz](https://github.com/richgel999/miniz) (MIT).
Ověření podpisů: [Monocypher](https://monocypher.org) (CC0).

Znaky měst: [Wikimedia Commons](https://commons.wikimedia.org) (většinou volné dílo; znaky Uherského Hradiště a [Českého Krumlova](https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg) [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/)).

## Vývoj

Logika nezávislá na čtečce (`src/core`) se testuje na počítači:

```bash
cmake -B build && cmake --build build && ./build/ktests
```

Na Windows bez kompilátoru: `python tools/hosttest.py` (potřebuje `pip install ziglang`).

Aplikace pro čtečku se kompiluje v GitHub Actions oficiálním
[PocketBook SDK](https://github.com/pocketbook/SDK_6.3.0) (větev 6.5, toolchain B288).
Pro čtečky s RK3566 PocketBook SDK nevydal, jejich program sestavuje běžný překladač podle `cmake/rk3566.cmake`.
Vydání vznikne pushnutím tagu `vX.Y.Z`. Seznam knihoven se mění bez vydání, viz [docs/kniznice.md](docs/kniznice.md) (slovensky).

## Licence

GPL-3.0 (viz [LICENSE](LICENSE)).
