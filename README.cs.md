# Knihovníček pro PocketBook

[Slovensky](README.md) · **Česky** · [English](README.en.md)

### 📚 Půjčujte si e-knihy z knihovny přímo ve čtečce PocketBook. Funguje se slovenskými i českými knihovnami!

Půjčujte si e-knihy ze **slovenských a českých knihoven** (přes Palmknihy)
a mějte je ve čtečce na jedno ťuknutí – bez počítače, bez kabelu, bez
přeposílání souborů. Výpůjčky se stáhnou do čtečky a otevírají se v běžné
čtečce PocketBooku.

Knihovníček je samostatná aplikace pro čtečky **PocketBook** (firmware 6.x).
Nepotřebuje KOReader, server ani počítač: s Palmknihy komunikuje přímo ze čtečky.
Pokud používáte KOReader, existuje i [plugin Knihovníček pro KOReader](https://github.com/misko903/knihovnicek.koplugin). Plugin funguje i na **Kindlu** s jailbreakem a nainstalovaným KOReaderem – samostatná aplikace pro Kindle není potřeba.

Co umí:

- **Moje výpůjčky** – seznam aktuálních výpůjček z Palmknihy (s datem
  vypršení; výpůjčky, které končí do 3 dnů, ukáže už na hlavní obrazovce); ťuknutím knihu stáhnete nebo otevřete, podržením prstu na knize se ukáže nabídka (i smazání),
- **Hledat v knihovně** – najde e-knihy v katalogu vaší knihovny (systém Tritius, DaWinci nebo ARL) nebo na portálu Knihovny.cz
  a ťuknutím si knihu vypůjčíte; pak ji stáhnete jako ostatní výpůjčky,
- **Stáhnout nové výpůjčky** – stáhne všechny e-knihy, které ještě nemáte,
- **Smazat prošlé knihy** – smaže soubory výpůjček, kterým skončila lhůta,
- **Nastavení** – přihlášení do Palmknihy, adresa katalogu knihovny a složka pro knihy (i na SD kartě).

Když při stahování vypadne Wi-Fi, aplikace to zkusí znovu, podle potřeby se připojí a pokračuje knihami, které ještě chybí.
Načítání, hledání i stahování lze kdykoli zrušit. Rozhraní je ve slovenštině,
češtině a angličtině podle jazyka čtečky.

## Instalace

1. Stáhněte `knihovnicek-pocketbook.zip` z [Releases](../../releases).
2. Připojte čtečku k počítači přes USB a obsah zipu rozbalte do **kořene**
   čtečky (složka `applications` se sloučí s existující). Přibude
   `applications/knihovnicek.app` a složka `applications/knihovnicek/`.
3. Odpojte čtečku a v nabídce **Aplikace** spusťte **knihovnicek** (po prvním
   spuštění a restartu se zobrazuje jako **Knihovníček** s ikonou).
4. Při prvním spuštění se aplikace zeptá na e-mail a heslo do Palmknihy a
   potom načte vaše výpůjčky.

Při prvním spuštění se Knihovníček zapíše do nabídky aplikací s vlastní ikonou
(mezi aplikace PocketBooku; do souboru `system/config/desktop/view.json`, původní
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

Zobrazují se jen e-knihy, které lze vypůjčit (audioknihy a tištěné knihy ne).

U **Moje výpůjčky**, ve výsledcích hledání a před půjčením aplikace ukáže, kolik e-knih máte
vypůjčeno z limitu knihovny (např. „vypůjčeno 1 z 10“). Limit i počet výpůjček zjišťuje z katalogu při stahování
výpůjček, proto potřebuje heslo do knihovny.

**Moje výpůjčky** se otevřou hned, i bez internetu: ukážou seznam uložený ve čtečce, takže stažené knihy
otevřete kdykoli. Pokud je Wi-Fi zapnutá, seznam se při prvním otevření po spuštění aplikace obnoví; jinak ťukněte na
**Obnovit výpůjčky** (je u toho i čas poslední aktualizace).

U knihy vidíte i **formát** (EPUB nebo PDF). Před půjčením je to nabídka Palmknihy, u více formátů například „EPUB, PDF“.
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

Na jiných PocketBookách s firmwarem 6.x by měl Knihovníček fungovat také, jen to zatím nikdo
nepotvrdil. Pokud ho máte na jiné čtečce, napište nám do [Issues](../../issues), zda funguje.

### Ověřené knihovny

Ověřené adresy (listopad a prosinec 2026). ✅ = otestováno i s aplikací ve čtečce; u ostatních je ověřeno jen to,
že se v katalogu dají najít e-knihy k vypůjčení. ⬇️ = knihovna e-knihy z Palmknihy půjčuje (podle jejího webu nebo
[mapy Palmknihy](https://www.google.com/maps/d/viewer?mid=1YKFK_m4r5N07AlbNmHoPjcTBkanUOqFu)), ale v jejím katalogu aplikace neumí hledat (chrání ho CAPTCHA nebo jiná kontrola; Vyškov bez přihlášení neukáže, co se dá půjčit): v Knihovníčku funguje **jen stahování**, půjčit je třeba na webu ([návod](#knihovny-s-captcha)).
🔍 = systém DaWinci: hledání je ověřené, **půjčení v aplikaci zatím nikdo nevyzkoušel** (dejte nám vědět v [Issues](../../issues)). Viz [Půjčení v knihovnách s DaWinci](#půjčení-v-knihovnách-s-dawinci).
🌐 = systém ARL: aplikace v katalogu **hledá, ale půjčit zatím neumí**. Knihu si půjčte na webu knihovny, potom ji ve čtečce stáhnete ([postup](#půjčení-v-knihovnách-s-arl)).
🌐 u **Knihovny.cz** = společný portál českých knihoven: aplikace v něm **jen hledá**, půjčuje vám vaše knihovna ([postup](#hledání-na-knihovnycz)).
❔ = katalog je napojený na Palmknihy, ale hledání a půjčení v aplikaci zatím nikdo nevyzkoušel (dejte nám vědět v [Issues](../../issues)):

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovenské knihovny

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Knihovna</th><th align="left">Systém</th><th align="left">Adresa</th><th>Otestováno</th></tr>
<tr><td colspan="5" align="left" height="40"><b>Bratislavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td>Mestská knižnica v Bratislave</td><td>DaWinci</td><td><code>https://opac.mestskakniznica.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Petr%C5%BEalka.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Coat_of_Arms_of_Petr%C5%BEalka.svg/120px-Coat_of_Arms_of_Petr%C5%BEalka.svg.png" height="20" alt="Petržalka"></a></td><td>Knižnica Petržalka, Bratislava</td><td>Tritius</td><td><code>https://petrzalka.tritius.sk</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td>Knižnica Ružinov, Bratislava</td><td>ARL</td><td><code>https://www.library.sk/arl-ruz</code></td><td align="center">🌐 <a href="https://www.library.sk/arl-ruz">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td>Staromestská knižnica, Bratislava</td><td>Tritius</td><td><code>https://starlib.tritius.sk</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td>Knižnica Bratislava-Nové Mesto</td><td>DaWinci</td><td><code>https://opac.kbnm.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Malacky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3d/Coat_of_Arms_of_Malacky.svg/120px-Coat_of_Arms_of_Malacky.svg.png" height="20" alt="Malacky"></a></td><td>Knižnica MCK, Malacky</td><td>ARL</td><td><code>https://arl4.library.sk/arl-mal</code></td><td align="center">🌐 <a href="https://arl4.library.sk/arl-mal">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pezinok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/13/Coat_of_Arms_of_Pezinok.svg/120px-Coat_of_Arms_of_Pezinok.svg.png" height="20" alt="Pezinok"></a></td><td>Malokarpatská knižnica v Pezinku</td><td>Tritius</td><td><code>https://pezinok.tritius.sk</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Trnavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Trnava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b1/Coat_of_Arms_of_Trnava.svg/120px-Coat_of_Arms_of_Trnava.svg.png" height="20" alt="Trnava"></a></td><td>Knižnica Juraja Fándlyho, Trnava</td><td>DaWinci</td><td><code>https://ttkjf.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Senica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Senica.svg/120px-Coat_of_Arms_of_Senica.svg.png" height="20" alt="Senica"></a></td><td>Záhorská knižnica, Senica</td><td>DaWinci</td><td><code>https://sezk.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Trenčiansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f9/Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg/120px-Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg.png" height="20" alt="Trenčín"></a></td><td>Verejná knižnica Michala Rešetku v Trenčíne</td><td>Tritius</td><td><code>https://katalog.tsk.sk/library/vkmr</code></td><td align="center">✅</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Prievidza.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_Arms_of_Prievidza.svg/120px-Coat_of_Arms_of_Prievidza.svg.png" height="20" alt="Prievidza"></a></td><td>Hornonitrianska knižnica v Prievidzi</td><td>Tritius</td><td><code>https://katalog.tsk.sk/library/hnkpd</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg.png" height="20" alt="Považská Bystrica"></a></td><td>Považská knižnica v Považskej Bystrici</td><td>Tritius</td><td><code>https://katalog.tsk.sk/library/kniznicapb</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png/120px-Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png" height="20" alt="Nové Mesto nad Váhom"></a></td><td>Mestská knižnica Ľ. V. Riznera, Nové Mesto nad Váhom</td><td>DaWinci</td><td><code>https://nmnv.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Nitriansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nitra.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/05/Coat_of_Arms_of_Nitra.svg/120px-Coat_of_Arms_of_Nitra.svg.png" height="20" alt="Nitra"></a></td><td>Krajská knižnica Karola Kmeťka, Nitra</td><td>DaWinci</td><td><code>https://kkk.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/17/Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg/120px-Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg.png" height="20" alt="Nové Zámky"></a></td><td>Knižnica Antona Bernoláka, Nové Zámky</td><td>DaWinci</td><td><code>https://nzkab.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Levice.svg/120px-Coat_of_Arms_of_Levice.svg.png" height="20" alt="Levice"></a></td><td>Tekovská knižnica, Levice</td><td>DaWinci</td><td><code>https://tklv.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg/120px-Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg.png" height="20" alt="Topoľčany"></a></td><td>Tribečská knižnica, Topoľčany</td><td>DaWinci</td><td><code>https://topolcany.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Žilinský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C5%BDilina.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c3/Coat_of_Arms_of_%C5%BDilina.svg/120px-Coat_of_Arms_of_%C5%BDilina.svg.png" height="20" alt="Žilina"></a></td><td>Krajská knižnica v Žiline</td><td>Tritius</td><td><code>https://zsk.tritius.sk</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C4%8Cadca.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/79/Coat_of_Arms_of_%C4%8Cadca.svg/120px-Coat_of_Arms_of_%C4%8Cadca.svg.png" height="20" alt="Čadca"></a></td><td>Kysucká knižnica v Čadci</td><td>Tritius</td><td><code>https://zsk.tritius.sk/library/cadca</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/76/Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg/120px-Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg.png" height="20" alt="Dolný Kubín"></a></td><td>Oravská knižnica, Dolný Kubín</td><td>Tritius</td><td><code>https://zsk.tritius.sk/library/dolnykubin</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ru%C5%BEomberok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b9/Coat_of_Arms_of_Ru%C5%BEomberok.svg/120px-Coat_of_Arms_of_Ru%C5%BEomberok.svg.png" height="20" alt="Ružomberok"></a></td><td>Mestská knižnica Ružomberok</td><td>Tritius</td><td><code>https://ruzomberok.tritius.sk</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Banskobystrický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg.png" height="20" alt="Banská Bystrica"></a></td><td>Verejná knižnica Mikuláša Kováča, Banská Bystrica</td><td>DaWinci</td><td><code>https://vkmk.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Zvolen.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Zvolen.svg/120px-Coat_of_Arms_of_Zvolen.svg.png" height="20" alt="Zvolen"></a></td><td>Krajská knižnica Ľudovíta Štúra, Zvolen</td><td>DaWinci</td><td><code>https://catalog.kskls.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Lu%C4%8Denec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/8/89/Coat_of_Arms_of_Lu%C4%8Denec.svg/120px-Coat_of_Arms_of_Lu%C4%8Denec.svg.png" height="20" alt="Lučenec"></a></td><td>Novohradská knižnica, Lučenec</td><td>DaWinci</td><td><code>https://nklc.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fd/Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg/120px-Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg.png" height="20" alt="Rimavská Sobota"></a></td><td>Knižnica Mateja Hrebendu, Rimavská Sobota</td><td>DaWinci</td><td><code>https://opac.kmh.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg/120px-Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg.png" height="20" alt="Veľký Krtíš"></a></td><td>Hontiansko-novohradská knižnica A. H. Škultétyho, Veľký Krtíš</td><td>DaWinci</td><td><code>https://katalog.hnk-vk.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5b/Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg/120px-Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg.png" height="20" alt="Kremnica"></a></td><td>Knižnica Jána Kollára, Kremnica</td><td>DaWinci</td><td><code>https://katalog.kjkk.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Prešovský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pre%C5%A1ov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4c/Coat_of_Arms_of_Pre%C5%A1ov.svg/120px-Coat_of_Arms_of_Pre%C5%A1ov.svg.png" height="20" alt="Prešov"></a></td><td>Krajská knižnica P. O. Hviezdoslava, Prešov</td><td>DaWinci</td><td><code>https://kpoh.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Poprad.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/9b/Coat_of_Arms_of_Poprad.svg/120px-Coat_of_Arms_of_Poprad.svg.png" height="20" alt="Poprad"></a></td><td>Podtatranská knižnica, Poprad</td><td>DaWinci</td><td><code>https://pppk.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bardejov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/de/Coat_of_Arms_of_Bardejov.svg/120px-Coat_of_Arms_of_Bardejov.svg.png" height="20" alt="Bardejov"></a></td><td>Okresná knižnica Dávida Gutgesela, Bardejov</td><td>DaWinci</td><td><code>https://bjkdg.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levo%C4%8Da.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1c/Coat_of_Arms_of_Levo%C4%8Da.svg/120px-Coat_of_Arms_of_Levo%C4%8Da.svg.png" height="20" alt="Levoča"></a></td><td>Knižnica Jána Henkela, Levoča</td><td>DaWinci</td><td><code>https://levoca.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Humenn%C3%A9.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/00/Coat_of_arms_of_Humenn%C3%A9.png/120px-Coat_of_arms_of_Humenn%C3%A9.png" height="20" alt="Humenné"></a></td><td>Vihorlatská knižnica, Humenné</td><td>DaWinci</td><td><code>https://hevk.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg/120px-Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg.png" height="20" alt="Stará Ľubovňa"></a></td><td>Ľubovnianska knižnica, Stará Ľubovňa</td><td>DaWinci</td><td><code>https://sllk.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Svidn%C3%ADk.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c7/Coat_of_Arms_of_Svidn%C3%ADk.svg/120px-Coat_of_Arms_of_Svidn%C3%ADk.svg.png" height="20" alt="Svidník"></a></td><td>Podduklianska knižnica, Svidník</td><td>DaWinci</td><td><code>https://skpk.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5f/Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg/120px-Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg.png" height="20" alt="Vranov nad Topľou"></a></td><td>Hornozemplínska knižnica, Vranov nad Topľou</td><td>DaWinci</td><td><code>https://vthk.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Košický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Igl%C3%B3.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coa_Slovakia_Town_Igl%C3%B3.svg/120px-Coa_Slovakia_Town_Igl%C3%B3.svg.png" height="20" alt="Spišská Nová Ves"></a></td><td>Spišská knižnica, Spišská Nová Ves</td><td>Tritius</td><td><code>https://snv.tritius.sk</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Michalovce.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Michalovce.svg/120px-Coat_of_Arms_of_Michalovce.svg.png" height="20" alt="Michalovce"></a></td><td>Zemplínska knižnica Gorazda Zvonického, Michalovce</td><td>DaWinci</td><td><code>https://michalovce.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Trebi%C5%A1ov.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/66/Coat_of_arms_of_Trebi%C5%A1ov.png/120px-Coat_of_arms_of_Trebi%C5%A1ov.png" height="20" alt="Trebišov"></a></td><td>Zemplínska knižnica, Trebišov</td><td>DaWinci</td><td><code>https://trebisov.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f7/Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg/120px-Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg.png" height="20" alt="Rožňava"></a></td><td>Gemerská knižnica Pavla Dobšinského, Rožňava</td><td>DaWinci</td><td><code>https://roznava.dawinci.sk</code></td><td align="center">🔍 půjčení nevyzkoušené</td></tr>
</table>

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> České knihovny

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<details>
<summary>Zobrazit české knihovny podle krajů</summary>

<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Knihovna</th><th align="left">Systém</th><th align="left">Adresa</th><th>Otestováno</th></tr>
<tr><td colspan="5" align="left" height="40"><b>Celá ČR</b></td></tr>
<tr><td></td><td>Knihovny.cz (portál českých knihoven)</td><td>portál</td><td><code>https://www.knihovny.cz</code></td><td align="center">🌐 <a href="https://www.knihovny.cz">půjčit na webu</a></td></tr>
<tr><td colspan="5" align="left" height="40"><b>Hlavní město Praha</b></td></tr>
<tr><td></td><td>Knihovna na Vinohradech, Praha</td><td>Tritius</td><td><code>https://knv.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Březiněves</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/brezineves</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Dolní Chabry</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/dchabry</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Horní Počernice</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/hpocernice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Kbely</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/kbely</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Kolovraty</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/kolovraty</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Letňany</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/letnany</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Radotín</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/radotin</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Jihočeský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Blatná</td><td>Tritius</td><td><code>https://blatna.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg/120px-Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg.png" height="20" alt="České Budějovice"></a></td><td>Jihočeská vědecká knihovna v Českých Budějovicích</td><td>ARL</td><td><code>https://katalog.cbvk.cz/arl-cbvk</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a7/CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg/120px-CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg.png" height="20" alt="Český Krumlov"></a></td><td>Městská knihovna v Českém Krumlově</td><td>Tritius</td><td><code>https://ckrumlov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Dačice</td><td>Tritius</td><td><code>https://knihovna.mkdac.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Jindřichův Hradec</td><td>Tritius</td><td><code>https://jh.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kardašova Řečice</td><td>Tritius</td><td><code>https://kardasova-recice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Milevsko_znak.png"><img src="https://upload.wikimedia.org/wikipedia/commons/2/24/Milevsko_znak.png" height="20" alt="Milevsko"></a></td><td>Městská knihovna Milevsko</td><td>Koha</td><td><code>https://katalog.knihmil.cz</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Nová Bystřice</td><td>Tritius</td><td><code>https://jh.tritius.cz/library/novabystrice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Písek</td><td>Tritius</td><td><code>https://tritius.knih-pi.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Soběslav</td><td>Tritius</td><td><code>https://jck.tritius.cz/library/sobeslav</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Veselí nad Lužnicí</td><td>Tritius</td><td><code>https://jck.tritius.cz/library/veselinl</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_Vimperk.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/90/CoA_Vimperk.png/120px-CoA_Vimperk.png" height="20" alt="Vimperk"></a></td><td>Městská knihovna Vimperk</td><td>Tritius</td><td><code>https://vimperk.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Volary</td><td>Tritius</td><td><code>https://volary.knihovny.net</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Volyn%C4%9B_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/98/Volyn%C4%9B_CoA.svg/120px-Volyn%C4%9B_CoA.svg.png" height="20" alt="Volyně"></a></td><td>Městská knihovna Volyně</td><td>Tritius</td><td><code>https://volyne.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Čkyně</td><td>Tritius</td><td><code>https://prachatice.tritius.cz/library/ckyne</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Husinec</td><td>Tritius</td><td><code>https://prachatice.tritius.cz/library/husinec</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lhenice</td><td>Tritius</td><td><code>https://jck.tritius.cz/library/lhenice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Vsemyslice_znak.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/15/Vsemyslice_znak.gif/120px-Vsemyslice_znak.gif" height="20" alt="Všemyslice"></a></td><td>Obecní knihovna Neznašov</td><td>ARL</td><td><code>https://neznasov.knihovnybudejovicka.cz/arl-reg</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Stachy</td><td>Tritius</td><td><code>https://jck.tritius.cz/library/stachy</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Vacov</td><td>Tritius</td><td><code>https://prachatice.tritius.cz/library/vacov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Zdíkově</td><td>Tritius</td><td><code>https://prachatice.tritius.cz/library/zdikov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Jihomoravský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Brno_%28znak%29.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Brno_%28znak%29.svg/120px-Brno_%28znak%29.svg.png" height="20" alt="Brno"></a></td><td>Knihovna Jiřího Mahena v Brně</td><td>ARL</td><td><code>https://katalog.kjm.cz/arl-kjm</code></td><td align="center">🌐 <a href="https://katalog.kjm.cz/arl-kjm">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Hodonín</td><td>Tritius</td><td><code>https://hodonin.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Hustopeče</td><td>Tritius</td><td><code>https://hustopece.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kuřim</td><td>Tritius</td><td><code>https://kurim.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Mikulov</td><td>Tritius</td><td><code>https://mikulov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Modřice</td><td>Tritius</td><td><code>https://modrice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b6/Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg/120px-Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg" height="20" alt="Moravský Krumlov"></a></td><td>Městská knihovna Moravský Krumlov</td><td>Tritius</td><td><code>https://mkrumlov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Rousínov</td><td>Tritius</td><td><code>https://knihovna.rousinov.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna ve Slavkově u Brna</td><td>ARL</td><td><code>https://www.library.sk/arl-vy-p3</code></td><td align="center">🌐 <a href="https://www.library.sk/arl-vy-p3">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Šlapanice</td><td>Tritius</td><td><code>https://slapanice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Tišnov</td><td>Tritius</td><td><code>https://katalog.knihovnatisnov.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská Jiráskova knihovna Újezd u Brna</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/ujezdubrna</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Vy%C5%A1kova.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d1/Znak_m%C4%9Bsta_Vy%C5%A1kova.svg/120px-Znak_m%C4%9Bsta_Vy%C5%A1kova.svg.png" height="20" alt="Vyškov"></a></td><td>Knihovna Karla Dvořáčka, Vyškov</td><td>ARL</td><td><code>https://www.library.sk/arl-vy</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Znojmo</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Ždánice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/zdanice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Blažovice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/blazovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Branišovice</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/branisovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Dobřínsko</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/dobrinsko</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Dolní Bojanovice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/dolnibojanovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Hrušovany u Brna</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/hrusovany</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Hýsly</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/hysly</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Kanice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/kanice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lelekovice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/lelekovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lipov</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/lipov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Litobratřice</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/litobratrice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Louka</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/louka</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lysice</td><td>Tritius</td><td><code>https://knihovna.lysice.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Medlice</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/medlice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Mokrá</td><td>Tritius</td><td><code>https://katalog.knihovna-mokra.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Mutěnice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/mutenice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Ostopovice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/ostopovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Popůvky</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/popuvky</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna v Přeskačích</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/preskace</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Příbram na Moravě</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/pribram</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Radějov</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/radejov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Ratíškovice</td><td>Tritius</td><td><code>https://jmk.tritius.cz/library/ratiskovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Rohatec</td><td>Tritius</td><td><code>https://jmk.tritius.cz/library/rohatec</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Rozdrojovicích</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/rozdrojovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Střelice</td><td>Tritius</td><td><code>https://jmk.tritius.cz/library/strelice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Svatobořice-Mistřín</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/svatoborice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Svitávka</td><td>Tritius</td><td><code>https://knihovna.mestys-svitavka.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Šardice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/sardice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Šatov</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/satov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Šerkovice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/serkovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Poděbrad Troubsko</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/troubsko</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Uhřice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/uhrice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Zbraslav</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/zbraslav</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Karlovarský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna a infocentrum Bochov</td><td>Tritius</td><td><code>https://bochov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Březová</td><td>Tritius</td><td><code>https://knihovna.mu-brezova.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Františkovy Lázně</td><td>Tritius</td><td><code>https://knihovnafl.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Chodov</td><td>Tritius</td><td><code>https://tritius.knihovnachodov.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td>Krajská knihovna Karlovy Vary</td><td>Tritius</td><td><code>https://katalog.knihovnakv.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td>Městská knihovna Karlovy Vary</td><td>Tritius</td><td><code>https://mkkv.tritius.cz</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Kraj Vysočina</b></td></tr>
<tr><td></td><td>Městská knihovna Brtnice</td><td>Tritius</td><td><code>https://brtnice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/6d/Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png/120px-Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png" height="20" alt="Havlíčkův Brod"></a></td><td>Krajská knihovna Vysočiny, Havlíčkův Brod</td><td>Tritius</td><td><code>https://tritius.kkvysociny.cz</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Hrotovice</td><td>Tritius</td><td><code>https://kkv.tritius.cz/library/hrotovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Humpolec</td><td>Tritius</td><td><code>https://humpolec.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Ignáta Herrmanna, Chotěboř</td><td>Tritius</td><td><code>https://chotebor.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Jaroměřice nad Rokytnou</td><td>Tritius</td><td><code>https://jaromericenr.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Ledeč nad Sázavou</td><td>Tritius</td><td><code>https://tritius.knihled.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Moravské Budějovice</td><td>Tritius</td><td><code>https://mbud.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Náměšť nad Oslavou</td><td>Tritius</td><td><code>https://knihovna.mks-namest.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Pacov</td><td>Tritius</td><td><code>https://pacov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pelhrimov.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/Pelhrimov.gif/120px-Pelhrimov.gif" height="20" alt="Pelhřimov"></a></td><td>Městská knihovna Pelhřimov</td><td>Tritius</td><td><code>https://tritius.knih-pe.cz</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Telc_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/2/20/Telc_CoA.png/120px-Telc_CoA.png" height="20" alt="Telč"></a></td><td>Městská knihovna Telč</td><td>Tritius</td><td><code>https://mktelc.tritius.cz</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Trebic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c5/CoA_of_Trebic.svg/120px-CoA_of_Trebic.svg.png" height="20" alt="Třebíč"></a></td><td>Městská knihovna v Třebíči</td><td>Tritius</td><td><code>https://trebic.tritius.cz</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Velká Bíteš</td><td>Tritius</td><td><code>https://katalog.knihovnabites.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Velké Meziříčí</td><td>Tritius</td><td><code>https://velkemezirici.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Královéhradecký kraj</b></td></tr>
<tr><td></td><td>Knihovna Břetislava Kafky, Červený Kostelec</td><td>Tritius</td><td><code>https://knihovnack.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Barunky Panklové, Česká Skalice</td><td>Tritius</td><td><code>https://ceskaskalice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Dobru%C5%A1ka_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/57/Dobru%C5%A1ka_CoA_CZ.svg/120px-Dobru%C5%A1ka_CoA_CZ.svg.png" height="20" alt="Dobruška"></a></td><td>Městská knihovna Dobruška</td><td>Tritius</td><td><code>https://dobruska.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Knihovna města Hradce Králové</td><td>Tritius</td><td><code>https://kmhk.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:N%C3%A1chod_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/62/N%C3%A1chod_CoA_CZ.svg/120px-N%C3%A1chod_CoA_CZ.svg.png" height="20" alt="Náchod"></a></td><td>Knihovna Náchod</td><td>Tritius</td><td><code>https://nachod.tritius.cz</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Opočno</td><td>Tritius</td><td><code>https://rychnov.tritius.cz/library/opocno</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Svoboda nad Úpou</td><td>Tritius</td><td><code>https://svobodanup.tritius.cz/library/svoboda</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Trutnov</td><td>Tritius</td><td><code>https://trutnov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Heldova městská knihovna Třebechovice pod Orebem</td><td>Tritius</td><td><code>https://trebechovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Vrchlabí</td><td>Tritius</td><td><code>https://vrchlabi.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Žacléři</td><td>Tritius</td><td><code>https://vck.tritius.cz/library/zacler</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Batňovice</td><td>Tritius</td><td><code>https://trutnov.tritius.cz/library/batnovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Liberecký kraj</b></td></tr>
<tr><td></td><td>Městská knihovna ve Cvikově</td><td>Tritius</td><td><code>https://cvikov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Česká Lípa</td><td>Tritius</td><td><code>https://tritius.knihovna-cl.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Jablonec nad Jizerou</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/jablonecko</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Jilemnice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d8/Jilemnice_CoA_CZ.svg/120px-Jilemnice_CoA_CZ.svg.png" height="20" alt="Jilemnice"></a></td><td>Městská knihovna Jaroslava Havlíčka, Jilemnice</td><td>Tritius</td><td><code>https://jilemnice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kamenický Šenov</td><td>Tritius</td><td><code>https://kamsenov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_Liberec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/01/Znak_Liberec.svg/120px-Znak_Liberec.svg.png" height="20" alt="Liberec"></a></td><td>Krajská vědecká knihovna v Liberci</td><td>ARL</td><td><code>https://ipac.kvkli.cz/arl-li</code></td><td align="center">🌐 <a href="https://ipac.kvkli.cz/arl-li">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nov%C3%BD_Bor_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/38/Nov%C3%BD_Bor_CoA_CZ.svg/120px-Nov%C3%BD_Bor_CoA_CZ.svg.png" height="20" alt="Nový Bor"></a></td><td>Knihovna Vladislava Jindry, Nový Bor</td><td>Tritius</td><td><code>https://novybor.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Rokytnice nad Jizerou</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/rokytnice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Semily</td><td>Tritius</td><td><code>https://semily.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Stráž pod Ralskem</td><td>Tritius</td><td><code>https://tritius.knihovna-cl.cz/library/strazpr</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Tanvald</td><td>Tritius</td><td><code>https://lck.tritius.cz/library/tanvald</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Vysoké nad Jizerou</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/vysoke</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Košťálově</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/kostalov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Oldřichov v Hájích</td><td>ARL</td><td><code>https://oldrichov.kniholib.cz/arl-lir</code></td><td align="center">🌐 <a href="https://oldrichov.kniholib.cz/arl-lir">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Poniklá</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/ponikla</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna ve Slané</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/slana</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna ve Svijanech</td><td>ARL</td><td><code>https://svijany.kniholib.cz/arl-lir</code></td><td align="center">🌐 <a href="https://svijany.kniholib.cz/arl-lir">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Tatobitech</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/tatobity</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna ve Valteřicích</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/valterice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Moravskoslezský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Bílovec</td><td>Tritius</td><td><code>https://bilovec.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Cesky_Tesin_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d2/Cesky_Tesin_CoA.png/120px-Cesky_Tesin_CoA.png" height="20" alt="Český Těšín"></a></td><td>Městská knihovna Český Těšín</td><td>Tritius</td><td><code>https://ceskytesin.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Frýdek-Místek</td><td>Tritius</td><td><code>https://fmi.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Klimkovice</td><td>Tritius</td><td><code>https://klimkovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kopřivnice</td><td>Tritius</td><td><code>https://koprivnice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Nový Jičín</td><td>Tritius</td><td><code>https://knihovnanj.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Opava_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f4/Opava_CoA.svg/120px-Opava_CoA.svg.png" height="20" alt="Opava"></a></td><td>Knihovna Petra Bezruče v Opavě</td><td>Tritius</td><td><code>https://kpbo.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Orlová</td><td>Tritius</td><td><code>https://orlova.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Ostrava_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a1/Ostrava_CoA_CZ.svg/120px-Ostrava_CoA_CZ.svg.png" height="20" alt="Ostrava"></a></td><td>Knihovna města Ostravy</td><td>Tritius</td><td><code>https://tritius.kmo.cz</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Příbor</td><td>Tritius</td><td><code>https://pribor.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Studénka</td><td>Tritius</td><td><code>https://studenka.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna a Šenovské muzeum, Šenov</td><td>Tritius</td><td><code>https://senov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_T%C5%99inec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1f/Coat_of_arms_of_T%C5%99inec.svg/120px-Coat_of_arms_of_T%C5%99inec.svg.png" height="20" alt="Třinec"></a></td><td>Knihovna Třinec</td><td>Tritius</td><td><code>https://tritius.knihovnatrinec.cz</code></td><td align="center">✅</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Vítkov</td><td>Tritius</td><td><code>https://smk.tritius.cz/library/vitkov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Bolatice</td><td>Tritius</td><td><code>https://smk.tritius.cz/library/bolatice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Pavla Křížkovského Holasovice</td><td>Tritius</td><td><code>https://holasovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Vřesina</td><td>Tritius</td><td><code>https://knihovnanj.tritius.cz/library/vresina</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Olomoucký kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Lipník nad Bečvou</td><td>Tritius</td><td><code>https://lipnik.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Litovel.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fa/Znak_m%C4%9Bsta_Litovel.png/120px-Znak_m%C4%9Bsta_Litovel.png" height="20" alt="Litovel"></a></td><td>Městská knihovna Litovel</td><td>Tritius</td><td><code>https://litovel.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/53/Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg/120px-Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg.png" height="20" alt="Olomouc"></a></td><td>Knihovna města Olomouce</td><td>Tritius</td><td><code>https://tritius.kmol.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Přerově</td><td>Tritius</td><td><code>https://tritius.knihovnaprerov.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Šternberk</td><td>Tritius</td><td><code>https://sternberk.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Bělkovice-Lašťany</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/belkovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Bystročice</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/bystrocice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Grygov</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Grygov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Hlubočky</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Hlubocky</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Hlušovice</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Hlusovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Charváty</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Charvaty</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Kokory</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/kokory</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lutín</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/lutin</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Mrsklesy</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Mrsklesy</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Štěpánov</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Stepanov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Těšetice</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/tesetice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Tršice</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Trsice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Velký Týnec</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Tynec</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Všechovice</td><td>Tritius</td><td><code>https://vsechovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Pardubický kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Březová nad Svitavou</td><td>Tritius</td><td><code>https://tritius.booksy.cz/library/brezova</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pardubice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/0e/Pardubice_CoA_CZ.svg/120px-Pardubice_CoA_CZ.svg.png" height="20" alt="Pardubice"></a></td><td>Krajská knihovna v Pardubicích</td><td>Tritius</td><td><code>https://kkpce.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Přelouč</td><td>Tritius</td><td><code>https://prelouc.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna ve Svitavách</td><td>Tritius</td><td><code>https://tritius.booksy.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna městyse Choltice</td><td>Tritius</td><td><code>https://kkpce.tritius.cz/library/choltice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Jaroměřice</td><td>Tritius</td><td><code>https://knihovna.jevicko.cz/library/Jaromerice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Moravany</td><td>Tritius</td><td><code>https://kkpce.tritius.cz/library/moravany</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Opatovice nad Labem</td><td>Tritius</td><td><code>https://kkpce.tritius.cz/library/opatovicenl</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Řečany nad Labem</td><td>Tritius</td><td><code>https://kkpce.tritius.cz/library/recany</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Plzeňský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Blovice</td><td>Tritius</td><td><code>https://blovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna B. Němcové, Domažlice</td><td>Tritius</td><td><code>https://domazlice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Horažďovice</td><td>Tritius</td><td><code>https://horazdovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/91/Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif/120px-Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif" height="20" alt="Horní Bříza"></a></td><td>Městská knihovna Horní Bříza</td><td>Tritius</td><td><code>https://hornibriza.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kaznějov</td><td>Tritius</td><td><code>https://tritius.kaznejov.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Klatovy</td><td>Tritius</td><td><code>https://klatovy.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Kralovicích</td><td>Tritius</td><td><code>https://tritius.knihovnakralovice.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna města Plzně</td><td>Tritius</td><td><code>https://tritius.plzen.eu</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Spálené Poříčí</td><td>Tritius</td><td><code>https://blovice.tritius.cz/library/spaleneporici</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Sušice</td><td>Tritius</td><td><code>https://susice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Hejná</td><td>Tritius</td><td><code>https://horazdovice.tritius.cz/library/hejna</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Žihle</td><td>Tritius</td><td><code>https://plk.tritius.cz/library/zihle</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Středočeský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Benešov</td><td>Tritius</td><td><code>https://benesov.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna E. Petišky, Brandýs nad Labem</td><td>Tritius</td><td><code>https://brandysnl.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Čáslav</td><td>Tritius</td><td><code>https://online.knihovnacaslav.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Čelákovice</td><td>Tritius</td><td><code>https://celakovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Dobříš</td><td>Tritius</td><td><code>https://dobris.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Ivana Slavíka, Hořovice</td><td>Tritius</td><td><code>https://horovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td>Městská knihovna Kladno</td><td>Tritius</td><td><code>https://mkkl.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td>Středočeská vědecká knihovna v Kladně</td><td>ARL</td><td><code>https://ipac.svkkl.cz/arl-kl</code></td><td align="center">🌐 <a href="https://ipac.svkkl.cz/arl-kl">půjčit na webu</a></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Klecany</td><td>Tritius</td><td><code>https://katalog.knihovna-klecany.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kol%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/12/Kol%C3%ADn.svg/120px-Kol%C3%ADn.svg.png" height="20" alt="Kolín"></a></td><td>Městská knihovna Kolín</td><td>Tritius</td><td><code>https://kolin.tritius.cz</code></td><td align="center">⬇️ jen stahování</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kralupy nad Vltavou</td><td>Tritius</td><td><code>https://kralupy.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Kutná Hora</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:M%C4%9Bln%C3%ADk_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7f/M%C4%9Bln%C3%ADk_CoA_CZ.svg/120px-M%C4%9Bln%C3%ADk_CoA_CZ.svg.png" height="20" alt="Mělník"></a></td><td>Městská knihovna Mělník</td><td>Tritius</td><td><code>https://melnik.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Milovice</td><td>Tritius</td><td><code>https://milovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Mníšek pod Brdy</td><td>Tritius</td><td><code>https://katalog.mnisek.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nymburk_CoA_CZ.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Nymburk_CoA_CZ.jpg/120px-Nymburk_CoA_CZ.jpg" height="20" alt="Nymburk"></a></td><td>Městská knihovna Nymburk</td><td>Tritius</td><td><code>https://tritius.knihovnanymburk.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3c/Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif/120px-Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif" height="20" alt="Poděbrady"></a></td><td>Městská knihovna Poděbrady</td><td>Tritius</td><td><code>https://tritius.knihovnapodebrady.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Jana Drdy, Příbram</td><td>Tritius</td><td><code>https://pribram.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Rožmitál pod Třemšínem</td><td>Tritius</td><td><code>https://ic.tremsinsko.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Husova knihovna Říčany</td><td>Tritius</td><td><code>https://tritius-knihovna.ricany.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZE_Sedl%C4%8Dany_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/CZE_Sedl%C4%8Dany_COA.svg/120px-CZE_Sedl%C4%8Dany_COA.svg.png" height="20" alt="Sedlčany"></a></td><td>Městská knihovna Sedlčany</td><td>Tritius</td><td><code>https://sedlcany.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Budiměřicích</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/budimerice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Čerčany</td><td>Tritius</td><td><code>https://benesov.tritius.cz/library/cercany</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Davle</td><td>Tritius</td><td><code>https://sck.tritius.cz/library/davle</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Dolní Břežany</td><td>Tritius</td><td><code>https://pribram.tritius.cz/library/dbrezany</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Hradištko</td><td>Tritius</td><td><code>https://pribram.tritius.cz/library/hradistko</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Kulturní centrum Kamenice</td><td>Tritius</td><td><code>https://sck.tritius.cz/library/kamenice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní lidová knihovna Mcely</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/mcely</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Nelahozeves</td><td>Tritius</td><td><code>https://sck.tritius.cz/library/nelahozeves</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Psáry</td><td>Tritius</td><td><code>https://sck.tritius.cz/library/psary</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Ratenice</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/ratenice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Sibřina</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/sibrina</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Suchomasty</td><td>Tritius</td><td><code>https://pribram.tritius.cz/library/suchomasty</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Velký Osek</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/velkyosek</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Veltruby</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/veltruby</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Ústecký kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:B%C3%ADlina_m%C4%9Bsto_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/B%C3%ADlina_m%C4%9Bsto_znak.png/120px-B%C3%ADlina_m%C4%9Bsto_znak.png" height="20" alt="Bílina"></a></td><td>Městská knihovna Bílina</td><td>Tritius</td><td><code>https://tritius.knihovnabilina.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg/120px-Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg" height="20" alt="Děčín"></a></td><td>Městská knihovna Děčín</td><td>Tritius</td><td><code>https://decin.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Chabařovice</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/chabarovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Chlumec</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/chlumec</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:ChomutovCoA.PNG"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1e/ChomutovCoA.PNG/120px-ChomutovCoA.PNG" height="20" alt="Chomutov"></a></td><td>Chomutovská knihovna</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:J%C3%ADlov%C3%A9_Herb.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/65/J%C3%ADlov%C3%A9_Herb.svg/120px-J%C3%ADlov%C3%A9_Herb.svg.png" height="20" alt="Jílové"></a></td><td>Městská knihovna Jílové</td><td>Tritius</td><td><code>https://jilove.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kadaň</td><td>Tritius</td><td><code>https://tritius.knihovnakadan.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Libochovice</td><td>Tritius</td><td><code>https://usk.tritius.cz/library/libochovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Most_CoA.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Most_CoA.gif/120px-Most_CoA.gif" height="20" alt="Most"></a></td><td>Městská knihovna Most</td><td>Tritius</td><td><code>https://most.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Rumburk</td><td>Tritius</td><td><code>https://rumburk.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Teplice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/08/CoA_of_Teplice.svg/120px-CoA_of_Teplice.svg.png" height="20" alt="Teplice"></a></td><td>Regionální knihovna Teplice</td><td>Tritius</td><td><code>https://tritius.knihovna-teplice.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Trmice</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/trmice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/ff/CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg/120px-CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg.png" height="20" alt="Ústí nad Labem"></a></td><td>Knihovna Ústeckého kraje, Ústí nad Labem</td><td>Tritius</td><td><code>https://tritius.knihovnauk.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Vejprty</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vejprty</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Bílence</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/bilence</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Blatně</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/blatno</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Boleboř</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/bolebor</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní veřejná knihovna Březno</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/brezno</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Černovice</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/cernovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Hora Svatého Šebestiána</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/sebestian</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Chbanech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/chbany</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Kalku</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/kalek</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Kovářská</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/kovarska</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Kryštofových Hamrech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/hamry</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Křimově</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/krimov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Libědicích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/libedice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna v Malém Březně</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/malebrezno</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Malečov</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/malecov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní veřejná knihovna Málkov</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/malkov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Mašťově</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/mastov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní lidová knihovna Měděnec</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/medenec</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Místě</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/misto</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Okounově</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/okounov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Perštejně</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/perstejn</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Pesvice</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/pesvice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní lidová knihovna v Pětipsech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/petipsy</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna v Petrovicích</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/petrovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Podlesicích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/podlesice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Povrlech</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/povrly</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Přestanově</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/prestanov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Račeticích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/racetice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Radonice</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/radonice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Veřejná knihovna Řehlovice</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/rehlovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v obci Spořice</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/sporice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Strupčicích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/strupcice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Telnice</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/telnice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Tisé</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/tisa</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Údlicích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/udlice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Velkém Březně</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/velkebrezno</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Velkém Chvojně</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/velkechvojno</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Vilémov</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vilemov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní veřejná knihovna Vrskmaň</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vrskman</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Všehrdech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vsehrdy</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Všestudech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vsestudy</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Vysoké Peci</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vysokapec</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Zlínský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna v Bojkovicích</td><td>Tritius</td><td><code>https://knihovna.muzeumbojkovska.cz/library/mestskaknihovna</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Bystřice pod Hostýnem</td><td>Tritius</td><td><code>https://mkbph.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Holešov</td><td>Tritius</td><td><code>https://tritius.holesov.info</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Hulíně</td><td>Tritius</td><td><code>https://knihy.knihovnahulin.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Kroměřížska, Kroměříž</td><td>Tritius</td><td><code>https://kromeriz.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Morkovicích</td><td>Tritius</td><td><code>https://morkovice.tritius.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:UH_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4d/UH_znak.png/120px-UH_znak.png" height="20" alt="Uherské Hradiště"></a></td><td>Knihovna BBB, Uherské Hradiště</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Františka Kožíka, Uherský Brod</td><td>Tritius</td><td><code>https://tritius.ub.cz</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Boršice</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/borsice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Buchlovice</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/buchlovice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Dolní Němčí</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/dolninemci</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Mistřice</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/mistrice</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Ořechov</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/orechov</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Salaš</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/salas</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní lidová knihovna Tučapy</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/tucapy</code></td><td align="center">❔ nevyzkoušeno</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Velehrad</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/velehrad</code></td><td align="center">❔ nevyzkoušeno</td></tr>
</table>

</details>

Všechny tyto knihovny jsou přímo v menu (podle krajů); u ⬇️ aplikace místo hledání ukáže adresu a QR kód, kde si knihu půjčit. Adresa jiné knihovny s katalogem Tritius vypadá podobně (např. `https://tritius.<knihovna>.cz`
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

### Půjčení v knihovnách s ARL

V knihovnách se značkou 🌐 (Ružinov, Malacky, Knihovna Jiřího Mahena v Brně, Liberec, Středočeská vědecká knihovna v Kladně, Oldřichov v Hájích, Svijany a Slavkov u Brna) najdete e-knihy přímo ve čtečce, půjčit je však aplikace zatím neumí:

1. V Knihovníčku si knihu vyhledejte. Tlačítko **Půjčit** ukáže adresu, kde se kniha půjčuje, a QR kód, kterým ji otevřete v mobilu.
2. V mobilu nebo počítači se přihlaste a půjčení potvrďte. Pokud se kniha neukáže, vyhledejte ji v katalogu a zvolte **Půjčit si e-knihu / Požičať si e-knihu**.
3. V Knihovníčku ťukněte na **Stáhnout nové výpůjčky**.

**Beta:** odkaz přímo na půjčení knihy zatím nevyzkoušel žádný čtenář s kontem v těchto knihovnách. Pokud ho máte, napište nám do [Issues](../../issues), zda se po přihlášení ukázala správná kniha.

Heslo do knihovny aplikace v tomto případě nepotřebuje.

### Hledání na Knihovny.cz

Portál [Knihovny.cz](https://www.knihovny.cz) hledá najednou ve všech zapojených českých knihovnách. Aplikace z něj ukazuje jen e-knihy z Palmknihy, které některá z nich půjčuje. Hodí se, když katalog vaší knihovny v aplikaci nefunguje:

1. V nastavení vyberte **Městská knihovna – katalog → Knihovny.cz (celá ČR)** a knihu vyhledejte. Tlačítko **Půjčit** ukáže adresu její stránky i QR kód pro mobil.
2. Otevřete ji v mobilu nebo počítači, vyberte svou knihovnu a knihu si v jejím katalogu půjčte. Musíte být jejím čtenářem a ona musí knihu nabízet.
3. V Knihovníčku ťukněte na **Stáhnout nové výpůjčky**.

Souborný katalog ČR (CASLIN) v aplikaci není: eviduje fondy knihoven, ne výpůjčky z Palmknih.

### Knihovny s CAPTCHA

Některé katalogy Tritius chtějí při hledání ověřit, že nejste robot (stránka „Human Verification“
s lampou a posuvníkem). Čtečka ji neumí zobrazit, proto v nich Knihovníček nehledá ani nepůjčuje.
Podobnou kontrolu mají katalogy ARL knihoven Neznašov a České Budějovice a katalog knihovny Milevsko (systém Koha) („Making sure you're not a bot!“), v prohlížeči proběhne sama.
Výpůjčky z nich ale stáhne:

1. V mobilu nebo počítači otevřete katalog své knihovny a ověření vyřešte.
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
- hledá jen v katalozích Tritius, DaWinci, ARL a na portálu Knihovny.cz (v ARL a na Knihovny.cz neumí půjčovat; tam ani v DaWinci neumí zjistit, kolik e-knih máte právě vypůjčených),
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
Vydání vznikne pushnutím tagu `vX.Y.Z`. Seznam knihoven se mění bez vydání, viz [docs/kniznice.md](docs/kniznice.md) (slovensky).

## Licence

GPL-3.0 (viz [LICENSE](LICENSE)).
