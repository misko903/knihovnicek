# Knihovníček for PocketBook

[Slovensky](README.md) · [Česky](README.cs.md) · **English**

### 📚 Borrow e-books from your library right on your PocketBook. Works with Slovak and Czech libraries!

Borrow e-books from **Slovak and Czech libraries** (via Palmknihy) and have
them on your e-reader with a single tap – no computer, no cable, no copying
files around. Loans are downloaded to the e-reader and open in PocketBook's
own reader.

Knihovníček is a standalone application for **PocketBook** e-readers (firmware 6.x).
It needs no KOReader, server or computer: it talks to Palmknihy directly from the e-reader.
If you use KOReader, there is also the [Knihovníček plugin for KOReader](https://github.com/misko903/knihovnicek.koplugin). The plugin also works on a jailbroken **Kindle** with KOReader installed, so there is no separate Kindle app.

What it does:

- **My loans** – your current Palmknihy loans (with their expiry date; loans ending within 3 days are shown on the main screen); tap a
  book to download or open it, hold your finger on it for a menu (including delete),
- **Search the library** – finds e-books in your library's catalogue (Tritius)
  and borrows one with a tap; you then download it like your other loans,
- **Download new loans** – downloads every e-book you do not have yet,
- **Delete expired books** – deletes the files of loans that have expired,
- **Settings** – Palmknihy login, the library catalogue address and the folder for books (also on an SD card).

Loading, searching and downloading can be cancelled at any time. The interface is in
Slovak, Czech and English, following the language of the e-reader.

## Installation

1. Download `knihovnicek-pocketbook.zip` from [Releases](../../releases).
2. Connect the e-reader over USB and unzip the archive into the **root** of
   the e-reader (the `applications` folder merges with the existing one). This
   adds `applications/knihovnicek.app` and the folder `applications/knihovnicek/`.
3. Disconnect the e-reader and start **knihovnicek** from **Applications** (after
   the first start and a restart it shows as **Knihovníček** with its icon).
4. On the first start it asks for your Palmknihy e-mail and password and then
   loads your loans.

On the first start Knihovníček adds itself to the applications menu with its own
icon (among the PocketBook applications; in `system/config/desktop/view.json`, the
original file is kept as `view.json.knihovnicek.bak`). The icon appears after
restarting the e-reader; so does a new icon after the application is updated.

## Settings

| Item | Meaning |
| --- | --- |
| E-mail (Palmknihy and city library) | the e-mail you use for Palmknihy and for your city library |
| Palmknihy password | your Palmknihy account password |
| City library – catalogue | optional – pick one of the verified libraries or a **Custom address…** of a Tritius or DaWinci catalogue (see [Searching the library](#searching-the-library)) |
| Library password (usually your birth number) | the password you use on the library's website – usually your birth number; without it you can search but not borrow |
| Library card number | only for DaWinci libraries (see [Borrowing from DaWinci libraries](#borrowing-from-dawinci-libraries)) |
| Folder | where books are downloaded; `Knihovnicek` in the internal memory by default |
| Download new loans at start | after start it connects to Wi-Fi and downloads new loans (off by default) |
| Delete expired books at start | after start it deletes the files of expired loans (off by default) |
| Check for updates automatically | once a day at start it looks for a new version and offers to install it; only a version signed by the author is installed (on by default) |

Changing the folder does not move books you already have – they stay where they
are and can still be opened and deleted from the application.

The data is stored as plain text in `system/config/knihovnicek.cfg`
(the state of loans in `knihovnicek-books.json`). An activity log (please
send it when reporting a problem) is in `system/knihovnicek.log`.

## Searching the library

> **Setting a library is optional.** Knihovníček works without it: it downloads, opens and deletes
> your Palmknihy loans as before. You only need the library (catalogue and library password) to
> search for and borrow e-books right on the e-reader.

If your library uses the **Tritius** catalogue and lends Palmknihy e-books, you can
find and borrow an e-book right on the e-reader:

1. In **Settings**, tap **City library – catalogue** and pick your library (another one can be typed
   via **Custom address…**, `https://` may be left out). Then enter the **Library password**. The catalogue login uses the same e-mail as Palmknihy.
2. On the main screen, tap **Search the library** and enter a title or an author.
   Next time it lists your recent searches: tap one to repeat it, hold it to edit it.
3. Tap a book to see its cover and description, then tap **Borrow**. The application waits
   until the loan appears in Palmknihy (about a minute), downloads it and offers to open it.
   Books you have already borrowed are marked in the results.
4. To borrow a book another time, tap **Save for later** in its detail. You will find it in the list
   **For later** on the main screen; once borrowed, it leaves the list. The list is kept only in the
   reader (100 books at most) and **Forget login** deletes it.

Only e-books that can be borrowed are shown (no audiobooks or printed books).

At **My loans**, in the search results and before borrowing, the application shows how many
e-books you have borrowed out of the library's limit (e.g. “borrowed 1 of 10”). It reads the limit and your loans from the catalogue when
it downloads loans, so it needs the library password.

### Tested e-readers

| E-reader | Model | Firmware |
| --- | --- | --- |
| PocketBook Verse Pro | PB634 | 6.10 |
| PocketBook Touch HD 3 | PB632 | 6.11 |

Knihovníček should also work on other PocketBooks with firmware 6.x, but nobody has confirmed it yet.
If you have it on another e-reader, let us know in [Issues](../../issues) whether it works.

### Verified libraries

Verified addresses (November and December 2026). ✅ = also tested with the application on an e-reader; for the others we only
checked that the catalogue lists e-books to borrow. ⬇️ = the library lends Palmknihy e-books (according to its website or the
[Palmknihy map](https://www.google.com/maps/d/viewer?mid=1YKFK_m4r5N07AlbNmHoPjcTBkanUOqFu)), but the application cannot search its catalogue (protected by a CAPTCHA;
Ružinov and Malacky use the ARL system): Knihovníček can **only download** the loans, borrow on the website ([how to](#libraries-with-a-captcha)).
🔍 = DaWinci system: searching is verified, **nobody has tried borrowing in the application yet** (tell us in [Issues](../../issues)). See [Borrowing from DaWinci libraries](#borrowing-from-dawinci-libraries).
❔ = the catalogue is connected to Palmknihy, but nobody has tried searching and borrowing in the application yet (tell us in [Issues](../../issues)):

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovak libraries

| &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Knižnica / Knihovna / Library | Adresa / Address | Tested |
| :---: | --- | --- | :---: |
|  | <h3>Bratislavský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/40px-Coat_of_Arms_of_Bratislava.svg.png" height="24" alt="Bratislava"></a> | Mestská knižnica v Bratislave | `https://opac.mestskakniznica.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Petr%C5%BEalka.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Coat_of_Arms_of_Petr%C5%BEalka.svg/40px-Coat_of_Arms_of_Petr%C5%BEalka.svg.png" height="24" alt="Petržalka"></a> | Knižnica Petržalka, Bratislava | `https://petrzalka.tritius.sk` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/40px-Coat_of_Arms_of_Bratislava.svg.png" height="24" alt="Bratislava"></a> | Knižnica Ružinov, Bratislava | `https://www.library.sk/arl-ruz` | ⬇️ download only |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/40px-Coat_of_Arms_of_Bratislava.svg.png" height="24" alt="Bratislava"></a> | Staromestská knižnica, Bratislava | `https://starlib.tritius.sk` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/40px-Coat_of_Arms_of_Bratislava.svg.png" height="24" alt="Bratislava"></a> | Knižnica Bratislava-Nové Mesto | `https://opac.kbnm.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Malacky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3d/Coat_of_Arms_of_Malacky.svg/40px-Coat_of_Arms_of_Malacky.svg.png" height="24" alt="Malacky"></a> | Knižnica MCK, Malacky | `https://arl4.library.sk/arl-mal` | ⬇️ download only |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pezinok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/13/Coat_of_Arms_of_Pezinok.svg/40px-Coat_of_Arms_of_Pezinok.svg.png" height="24" alt="Pezinok"></a> | Malokarpatská knižnica v Pezinku | `https://pezinok.tritius.sk` | ❔ not tried |
|  | <h3>Trnavský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Trnava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b1/Coat_of_Arms_of_Trnava.svg/40px-Coat_of_Arms_of_Trnava.svg.png" height="24" alt="Trnava"></a> | Knižnica Juraja Fándlyho, Trnava | `https://ttkjf.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Senica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Senica.svg/40px-Coat_of_Arms_of_Senica.svg.png" height="24" alt="Senica"></a> | Záhorská knižnica, Senica | `https://sezk.dawinci.sk` | 🔍 borrowing not tried |
|  | <h3>Trenčiansky kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f9/Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg/40px-Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg.png" height="24" alt="Trenčín"></a> | Verejná knižnica Michala Rešetku v Trenčíne | `https://katalog.tsk.sk/library/vkmr` | ✅ |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Prievidza.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_Arms_of_Prievidza.svg/40px-Coat_of_Arms_of_Prievidza.svg.png" height="24" alt="Prievidza"></a> | Hornonitrianska knižnica v Prievidzi | `https://katalog.tsk.sk/library/hnkpd` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg/40px-Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg.png" height="24" alt="Považská Bystrica"></a> | Považská knižnica v Považskej Bystrici | `https://katalog.tsk.sk/library/kniznicapb` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png/20px-Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png" height="24" alt="Nové Mesto nad Váhom"></a> | Mestská knižnica Ľ. V. Riznera, Nové Mesto nad Váhom | `https://nmnv.dawinci.sk` | 🔍 borrowing not tried |
|  | <h3>Nitriansky kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nitra.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/05/Coat_of_Arms_of_Nitra.svg/40px-Coat_of_Arms_of_Nitra.svg.png" height="24" alt="Nitra"></a> | Krajská knižnica Karola Kmeťka, Nitra | `https://kkk.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/17/Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg/40px-Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg.png" height="24" alt="Nové Zámky"></a> | Knižnica Antona Bernoláka, Nové Zámky | `https://nzkab.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Levice.svg/40px-Coat_of_Arms_of_Levice.svg.png" height="24" alt="Levice"></a> | Tekovská knižnica, Levice | `https://tklv.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg/40px-Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg.png" height="24" alt="Topoľčany"></a> | Tribečská knižnica, Topoľčany | `https://topolcany.dawinci.sk` | 🔍 borrowing not tried |
|  | <h3>Žilinský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C5%BDilina.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c3/Coat_of_Arms_of_%C5%BDilina.svg/40px-Coat_of_Arms_of_%C5%BDilina.svg.png" height="24" alt="Žilina"></a> | Krajská knižnica v Žiline | `https://zsk.tritius.sk` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C4%8Cadca.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/79/Coat_of_Arms_of_%C4%8Cadca.svg/40px-Coat_of_Arms_of_%C4%8Cadca.svg.png" height="24" alt="Čadca"></a> | Kysucká knižnica v Čadci | `https://zsk.tritius.sk/library/cadca` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/76/Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg/40px-Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg.png" height="24" alt="Dolný Kubín"></a> | Oravská knižnica, Dolný Kubín | `https://zsk.tritius.sk/library/dolnykubin` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ru%C5%BEomberok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b9/Coat_of_Arms_of_Ru%C5%BEomberok.svg/40px-Coat_of_Arms_of_Ru%C5%BEomberok.svg.png" height="24" alt="Ružomberok"></a> | Mestská knižnica Ružomberok | `https://ruzomberok.tritius.sk` | ⬇️ download only |
|  | <h3>Banskobystrický kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg/40px-Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg.png" height="24" alt="Banská Bystrica"></a> | Verejná knižnica Mikuláša Kováča, Banská Bystrica | `https://vkmk.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Zvolen.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Zvolen.svg/40px-Coat_of_Arms_of_Zvolen.svg.png" height="24" alt="Zvolen"></a> | Krajská knižnica Ľudovíta Štúra, Zvolen | `https://catalog.kskls.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Lu%C4%8Denec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/8/89/Coat_of_Arms_of_Lu%C4%8Denec.svg/40px-Coat_of_Arms_of_Lu%C4%8Denec.svg.png" height="24" alt="Lučenec"></a> | Novohradská knižnica, Lučenec | `https://nklc.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fd/Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg/40px-Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg.png" height="24" alt="Rimavská Sobota"></a> | Knižnica Mateja Hrebendu, Rimavská Sobota | `https://opac.kmh.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg/40px-Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg.png" height="24" alt="Veľký Krtíš"></a> | Hontiansko-novohradská knižnica A. H. Škultétyho, Veľký Krtíš | `https://katalog.hnk-vk.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5b/Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg/40px-Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg.png" height="24" alt="Kremnica"></a> | Knižnica Jána Kollára, Kremnica | `https://katalog.kjkk.sk` | 🔍 borrowing not tried |
|  | <h3>Prešovský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pre%C5%A1ov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4c/Coat_of_Arms_of_Pre%C5%A1ov.svg/40px-Coat_of_Arms_of_Pre%C5%A1ov.svg.png" height="24" alt="Prešov"></a> | Krajská knižnica P. O. Hviezdoslava, Prešov | `https://kpoh.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Poprad.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/9b/Coat_of_Arms_of_Poprad.svg/40px-Coat_of_Arms_of_Poprad.svg.png" height="24" alt="Poprad"></a> | Podtatranská knižnica, Poprad | `https://pppk.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bardejov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/de/Coat_of_Arms_of_Bardejov.svg/40px-Coat_of_Arms_of_Bardejov.svg.png" height="24" alt="Bardejov"></a> | Okresná knižnica Dávida Gutgesela, Bardejov | `https://bjkdg.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levo%C4%8Da.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1c/Coat_of_Arms_of_Levo%C4%8Da.svg/40px-Coat_of_Arms_of_Levo%C4%8Da.svg.png" height="24" alt="Levoča"></a> | Knižnica Jána Henkela, Levoča | `https://levoca.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Humenn%C3%A9.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/00/Coat_of_arms_of_Humenn%C3%A9.png/20px-Coat_of_arms_of_Humenn%C3%A9.png" height="24" alt="Humenné"></a> | Vihorlatská knižnica, Humenné | `https://hevk.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg/40px-Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg.png" height="24" alt="Stará Ľubovňa"></a> | Ľubovnianska knižnica, Stará Ľubovňa | `https://sllk.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Svidn%C3%ADk.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c7/Coat_of_Arms_of_Svidn%C3%ADk.svg/40px-Coat_of_Arms_of_Svidn%C3%ADk.svg.png" height="24" alt="Svidník"></a> | Podduklianska knižnica, Svidník | `https://skpk.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5f/Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg/40px-Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg.png" height="24" alt="Vranov nad Topľou"></a> | Hornozemplínska knižnica, Vranov nad Topľou | `https://vthk.dawinci.sk` | 🔍 borrowing not tried |
|  | <h3>Košický kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Igl%C3%B3.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coa_Slovakia_Town_Igl%C3%B3.svg/40px-Coa_Slovakia_Town_Igl%C3%B3.svg.png" height="24" alt="Spišská Nová Ves"></a> | Spišská knižnica, Spišská Nová Ves | `https://snv.tritius.sk` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Michalovce.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Michalovce.svg/40px-Coat_of_Arms_of_Michalovce.svg.png" height="24" alt="Michalovce"></a> | Zemplínska knižnica Gorazda Zvonického, Michalovce | `https://michalovce.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Trebi%C5%A1ov.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/66/Coat_of_arms_of_Trebi%C5%A1ov.png/20px-Coat_of_arms_of_Trebi%C5%A1ov.png" height="24" alt="Trebišov"></a> | Zemplínska knižnica, Trebišov | `https://trebisov.dawinci.sk` | 🔍 borrowing not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f7/Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg/40px-Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg.png" height="24" alt="Rožňava"></a> | Gemerská knižnica Pavla Dobšinského, Rožňava | `https://roznava.dawinci.sk` | 🔍 borrowing not tried |

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> Czech libraries

| &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Knižnica / Knihovna / Library | Adresa / Address | Tested |
| :---: | --- | --- | :---: |
|  | <h3>Jihočeský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a7/CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg/40px-CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg.png" height="24" alt="Český Krumlov"></a> | Městská knihovna v Českém Krumlově | `https://ckrumlov.tritius.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:CoA_Vimperk.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/90/CoA_Vimperk.png/40px-CoA_Vimperk.png" height="24" alt="Vimperk"></a> | Městská knihovna Vimperk | `https://vimperk.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Volyn%C4%9B_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/98/Volyn%C4%9B_CoA.svg/40px-Volyn%C4%9B_CoA.svg.png" height="24" alt="Volyně"></a> | Městská knihovna Volyně | `https://volyne.tritius.cz` | ❔ not tried |
|  | <h3>Jihomoravský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b6/Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg/40px-Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg" height="24" alt="Moravský Krumlov"></a> | Městská knihovna Moravský Krumlov | `https://mkrumlov.tritius.cz` | ❔ not tried |
|  | <h3>Karlovarský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/40px-Karlovy_Vary_COA.svg.png" height="24" alt="Karlovy Vary"></a> | Krajská knihovna Karlovy Vary | `https://katalog.knihovnakv.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/40px-Karlovy_Vary_COA.svg.png" height="24" alt="Karlovy Vary"></a> | Městská knihovna Karlovy Vary | `https://mkkv.tritius.cz` | ⬇️ download only |
|  | <h3>Kraj Vysočina</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/6d/Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png/40px-Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png" height="24" alt="Havlíčkův Brod"></a> | Krajská knihovna Vysočiny, Havlíčkův Brod | `https://tritius.kkvysociny.cz` | ⬇️ download only |
| <a href="https://commons.wikimedia.org/wiki/File:Pelhrimov.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/Pelhrimov.gif/40px-Pelhrimov.gif" height="24" alt="Pelhřimov"></a> | Městská knihovna Pelhřimov | `https://tritius.knih-pe.cz` | ⬇️ download only |
| <a href="https://commons.wikimedia.org/wiki/File:Telc_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/2/20/Telc_CoA.png/40px-Telc_CoA.png" height="24" alt="Telč"></a> | Městská knihovna Telč | `https://mktelc.tritius.cz` | ⬇️ download only |
| <a href="https://commons.wikimedia.org/wiki/File:CoA_of_Trebic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c5/CoA_of_Trebic.svg/40px-CoA_of_Trebic.svg.png" height="24" alt="Třebíč"></a> | Městská knihovna v Třebíči | `https://trebic.tritius.cz` | ⬇️ download only |
|  | <h3>Královéhradecký kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Dobru%C5%A1ka_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/57/Dobru%C5%A1ka_CoA_CZ.svg/40px-Dobru%C5%A1ka_CoA_CZ.svg.png" height="24" alt="Dobruška"></a> | Městská knihovna Dobruška | `https://dobruska.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:N%C3%A1chod_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/62/N%C3%A1chod_CoA_CZ.svg/40px-N%C3%A1chod_CoA_CZ.svg.png" height="24" alt="Náchod"></a> | Knihovna Náchod | `https://nachod.tritius.cz` | ⬇️ download only |
|  | <h3>Liberecký kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Jilemnice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d8/Jilemnice_CoA_CZ.svg/40px-Jilemnice_CoA_CZ.svg.png" height="24" alt="Jilemnice"></a> | Městská knihovna Jaroslava Havlíčka, Jilemnice | `https://jilemnice.tritius.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Nov%C3%BD_Bor_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/38/Nov%C3%BD_Bor_CoA_CZ.svg/40px-Nov%C3%BD_Bor_CoA_CZ.svg.png" height="24" alt="Nový Bor"></a> | Knihovna Vladislava Jindry, Nový Bor | `https://novybor.tritius.cz` |  |
|  | <h3>Moravskoslezský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Cesky_Tesin_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d2/Cesky_Tesin_CoA.png/40px-Cesky_Tesin_CoA.png" height="24" alt="Český Těšín"></a> | Městská knihovna Český Těšín | `https://ceskytesin.tritius.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Opava_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f4/Opava_CoA.svg/40px-Opava_CoA.svg.png" height="24" alt="Opava"></a> | Knihovna Petra Bezruče v Opavě | `https://kpbo.tritius.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Ostrava_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a1/Ostrava_CoA_CZ.svg/40px-Ostrava_CoA_CZ.svg.png" height="24" alt="Ostrava"></a> | Knihovna města Ostravy | `https://tritius.kmo.cz` | ⬇️ download only |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_T%C5%99inec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1f/Coat_of_arms_of_T%C5%99inec.svg/40px-Coat_of_arms_of_T%C5%99inec.svg.png" height="24" alt="Třinec"></a> | Knihovna Třinec | `https://tritius.knihovnatrinec.cz` | ✅ |
|  | <h3>Olomoucký kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Litovel.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fa/Znak_m%C4%9Bsta_Litovel.png/40px-Znak_m%C4%9Bsta_Litovel.png" height="24" alt="Litovel"></a> | Městská knihovna Litovel | `https://litovel.tritius.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/53/Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg/40px-Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg.png" height="24" alt="Olomouc"></a> | Knihovna města Olomouce | `https://tritius.kmol.cz` |  |
|  | <h3>Pardubický kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Pardubice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/0e/Pardubice_CoA_CZ.svg/40px-Pardubice_CoA_CZ.svg.png" height="24" alt="Pardubice"></a> | Krajská knihovna v Pardubicích | `https://kkpce.tritius.cz` |  |
|  | <h3>Plzeňský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/91/Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif/40px-Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif" height="24" alt="Horní Bříza"></a> | Městská knihovna Horní Bříza | `https://hornibriza.tritius.cz` | ❔ not tried |
|  | <h3>Středočeský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/40px-Kladno_CoA.png" height="24" alt="Kladno"></a> | Městská knihovna Kladno | `https://mkkl.tritius.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Kol%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/12/Kol%C3%ADn.svg/40px-Kol%C3%ADn.svg.png" height="24" alt="Kolín"></a> | Městská knihovna Kolín | `https://kolin.tritius.cz` | ⬇️ download only |
| <a href="https://commons.wikimedia.org/wiki/File:M%C4%9Bln%C3%ADk_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7f/M%C4%9Bln%C3%ADk_CoA_CZ.svg/40px-M%C4%9Bln%C3%ADk_CoA_CZ.svg.png" height="24" alt="Mělník"></a> | Městská knihovna Mělník | `https://melnik.tritius.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Nymburk_CoA_CZ.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Nymburk_CoA_CZ.jpg/40px-Nymburk_CoA_CZ.jpg" height="24" alt="Nymburk"></a> | Městská knihovna Nymburk | `https://tritius.knihovnanymburk.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3c/Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif/40px-Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif" height="24" alt="Poděbrady"></a> | Městská knihovna Poděbrady | `https://tritius.knihovnapodebrady.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:CZE_Sedl%C4%8Dany_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/CZE_Sedl%C4%8Dany_COA.svg/40px-CZE_Sedl%C4%8Dany_COA.svg.png" height="24" alt="Sedlčany"></a> | Městská knihovna Sedlčany | `https://sedlcany.tritius.cz` | ❔ not tried |
|  | <h3>Ústecký kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:B%C3%ADlina_m%C4%9Bsto_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/B%C3%ADlina_m%C4%9Bsto_znak.png/40px-B%C3%ADlina_m%C4%9Bsto_znak.png" height="24" alt="Bílina"></a> | Městská knihovna Bílina | `https://tritius.knihovnabilina.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:ChomutovCoA.PNG"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1e/ChomutovCoA.PNG/40px-ChomutovCoA.PNG" height="24" alt="Chomutov"></a> | Chomutovská knihovna | `https://chomutovskaknihovna.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg/40px-Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg" height="24" alt="Děčín"></a> | Městská knihovna Děčín | `https://decin.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:J%C3%ADlov%C3%A9_Herb.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/65/J%C3%ADlov%C3%A9_Herb.svg/40px-J%C3%ADlov%C3%A9_Herb.svg.png" height="24" alt="Jílové"></a> | Městská knihovna Jílové | `https://jilove.tritius.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:Most_CoA.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Most_CoA.gif/40px-Most_CoA.gif" height="24" alt="Most"></a> | Městská knihovna Most | `https://most.tritius.cz` |  |
| <a href="https://commons.wikimedia.org/wiki/File:CoA_of_Teplice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/08/CoA_of_Teplice.svg/40px-CoA_of_Teplice.svg.png" height="24" alt="Teplice"></a> | Regionální knihovna Teplice | `https://tritius.knihovna-teplice.cz` | ❔ not tried |
| <a href="https://commons.wikimedia.org/wiki/File:CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/ff/CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg/40px-CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg.png" height="24" alt="Ústí nad Labem"></a> | Knihovna Ústeckého kraje, Ústí nad Labem | `https://tritius.knihovnauk.cz` |  |
|  | <h3>Zlínský kraj</h3> |  |  |
| <a href="https://commons.wikimedia.org/wiki/File:UH_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4d/UH_znak.png/40px-UH_znak.png" height="24" alt="Uherské Hradiště"></a> | Knihovna BBB, Uherské Hradiště | `https://knihovnabbb.tritius.cz` |  |

All these libraries are offered right in the menu (by region); for ⬇️ the application shows the address to borrow at instead of searching. Other libraries with a Tritius catalogue have similar addresses (e.g. `https://tritius.<library>.cz`
or `…/library/<code>`); if one works for you, let us know and we will add it here.

<details>
<summary>Other Tritius catalogues (no e-books to borrow)</summary>

On 30 November 2026 these catalogues had no e-books that could be borrowed. If a library starts lending them, enter its address via **Custom address…**.

**<a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovak libraries**

| Library | Address |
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

**<a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> Czech libraries**

| Library | Address |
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

### How to find your library's address

If your library is not in the menu, find the address of its catalogue like this:

1. On your library's website, open the **online catalogue** (the link is usually called
   "Katalóg", "Katalog", "On-line katalóg" or "Vyhľadávanie/Vyhledávání").
2. Check that it is **Tritius** or **DaWinci**; Knihovníček checks it too once you enter the address. With Tritius
   the browser tab says "Katalóg Tritius | …" or "Katalog Tritius | …" and the page footer says
   "© Tritius Solutions"; DaWinci usually has `dawinci.sk` or `?fn=` in the address. Other catalogues
   (e.g. Clavius, KOHA, ARL, Verbis/Portaro) are not supported.
3. Copy the address from the browser's address bar:
   - if it contains `/library/<code>`, keep it up to the code, e.g. `https://katalog.tsk.sk/library/vkmr`,
   - otherwise the beginning is enough, e.g. `https://tritius.knihovnatrinec.cz`.

   Knihovníček removes the rest of the address (e.g. `/search?q=…` or `/detail/…`) itself; `https://` may be left out.
4. Check that the library lends Palmknihy e-books: search the catalogue for e.g. `palmknihy`.
   E-books that can be borrowed have a **Požičať E-knihu / Půjčit E-knihu** button. Without it,
   Knihovníček finds nothing to borrow in that catalogue.
5. In Knihovníček choose **Settings → City library – catalogue → Custom address…**, enter the address
   and then the **Library password** (the login uses the same e-mail as Palmknihy,
   or the [library card number](#borrowing-from-dawinci-libraries) with DaWinci).

If another library works for you, tell us in [Issues](../../issues) and we will add it to the menu.

## How to borrow e-books

You can also borrow an e-book right on your library's website – Knihovníček then
downloads the loan to your e-reader. Your library's website explains how to
register and borrow e-books (including linking your library account with Palmknihy).

### Borrowing from DaWinci libraries

These libraries do not log in with an e-mail but with the **library card number**. Once you pick such
a library, Settings show the row **Library card number**; enter it as on the library's website
(in Trnava with the prefix 3707), and the **Library password** below it.

Several of them charge a **fee** for an e-book and a loan cannot be returned early. Knihovníček
therefore shows the library's notice first and borrows only after you confirm. When the library gives
an answer the application does not know, it shows that answer; check **My loans** first then.

### Libraries with a CAPTCHA

*The same steps work for Knižnica Ružinov and Knižnica MCK Malacky; they have no CAPTCHA, but Knihovníček does not know their ARL system.*

Some Tritius catalogues check that you are not a robot before they search (a "Human Verification" page
with a lamp and a slider). The e-reader cannot show it, so Knihovníček cannot search or borrow there.
It still downloads the loans:

1. Open your library's catalogue on a phone or computer and solve the check.
2. Log in and tap **Požičať E-knihu / Půjčit E-knihu** at the e-book. Your e-mail at the library must be
   the same as in Palmknihy.
3. In Knihovníček, tap **Download new loans**. The loan appears in Palmknihy after about a minute.

In Settings you only need the Palmknihy e-mail and password. You may choose the library (the application then reminds you
of its address), but you do not have to; the library password is not needed.

This applies to the libraries marked ⬇️ in the [table](#verified-libraries) (as of December 2026). The catalogues of
Nepomuk, Černovice u Tábora and Britské centrum Pardubice have a CAPTCHA too; we could
not find out whether they lend Palmknihy e-books.

## Limitations

For now the application:

- runs on PocketBooks with firmware 6.x (see [Tested e-readers](#tested-e-readers)),
- works with e-books only (audiobooks are skipped),
- searches Tritius and DaWinci catalogues only (it cannot tell how many e-books you have borrowed in the latter),
- cannot use Tritius catalogues protected by a "Human Verification" check (CAPTCHA),
  see [Libraries with a CAPTCHA](#libraries-with-a-captcha).

An active loan whose file you delete is hidden until it expires, so it is not
downloaded by itself. To get it back, use **My loans** → **Download deleted again**.

## Origin and credits

The Palmknihy communication comes from [Neknihy](https://github.com/thalman/neknihy)
by **Tomáš Halman** ([@thalman](https://github.com/thalman)), via the fork
[Neknihy NextGen](https://github.com/misko903/neknihy) and the plugin
[knihovnicek.koplugin](https://github.com/misko903/knihovnicek.koplugin) (author: misko903).

Icons: [Material Design Icons](https://pictogrammers.com/library/mdi/) (Pictogrammers,
Apache 2.0, see `third_party/MDI-LICENSE`). JSON: [cJSON](https://github.com/DaveGamble/cJSON) (MIT).
Signature verification: [Monocypher](https://monocypher.org) (CC0).

Town coats of arms: [Wikimedia Commons](https://commons.wikimedia.org) (mostly public domain; those of Uherské Hradiště and [Český Krumlov](https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg) [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/)).

## Development

The device-independent logic (`src/core`) is tested on a computer:

```bash
cmake -B build && cmake --build build && ./build/ktests
```

On Windows without a compiler: `python tools/hosttest.py` (needs `pip install ziglang`).

The e-reader application is built in GitHub Actions with the official
[PocketBook SDK](https://github.com/pocketbook/SDK_6.3.0) (branch 6.5, B288 toolchain).
A release is made by pushing a `vX.Y.Z` tag.

## License

GPL-3.0 (see [LICENSE](LICENSE)).
