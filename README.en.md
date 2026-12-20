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
- **Search the library** – finds e-books in your library's catalogue (Tritius, DaWinci or ARL) or in the Czech portal Knihovny.cz
  and borrows one with a tap; you then download it like your other loans,
- **Download new loans** – downloads every e-book you do not have yet,
- **Delete expired books** – deletes the files of loans that have expired,
- **Settings** – Palmknihy login, the library catalogue address and the folder for books (also on an SD card).

When Wi-Fi drops out during a download, the application tries again, reconnects if needed and goes on with the missing books.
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
| Check for updates automatically | once a day at start it looks for a new version and offers to install it; only a version signed by the author is installed. It also quietly refreshes the list of libraries when it has changed (on by default) |
| Refresh the list of libraries | downloads the latest list right away, for example when the automatic check is off |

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

1. In **Settings**, tap **City library – catalogue** and pick your library: use
   **Find by town or name…** (the beginning is enough, accents may be left out: "zil") or go by regions (another one can be typed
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

**My loans** opens at once, even without the internet: it shows the list kept in the e-reader, so downloaded books
can be opened at any time. With Wi-Fi on, the list is refreshed the first time you open it after starting the application; otherwise
tap **Refresh loans** (the time of the last update is shown there).

The **format** (EPUB or PDF) is shown too. Before borrowing it is what Palmknihy offers, with more formats for example
“EPUB, PDF”. Once borrowed, the list of loans shows the format and **size of the file** you will get even before the download,
for example “PDF 19.4 MB”. Palmknihy decides the format of a loan; it cannot be chosen in the application.

### More libraries

Are you a reader of more libraries? In **Settings**, tap **City library – catalogue → Another library…** and enter its password too. The main
screen then offers **My libraries**: tap one to switch to it, hold your finger on it to remove it with its login. Each has its own
password and card number; they are never sent to another library. The search goes to the chosen one, the Palmknihy loans are common.

### The list of libraries

The list of libraries is kept in the e-reader and works without the internet. Once a day Knihovníček quietly
checks GitHub for a newer one and accepts only a list signed by the author, so new libraries arrive without
an update of the application. Nothing about you or your library is sent to GitHub.
To switch the check off, use **Check for updates automatically** in Settings.

**Why is the list signed?** It decides which address the e-reader sends your library password to, and that
is often your birth number. Someone who took over the project's GitHub account could add a fake library to the
list. Without the private key, which is not on GitHub, they cannot sign it, and the e-reader refuses such a list.
It keeps the last verified or the built-in one. An older list passed off as a new one is refused too. Updates of
the application are signed in the same way.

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
[Palmknihy map](https://www.google.com/maps/d/viewer?mid=1YKFK_m4r5N07AlbNmHoPjcTBkanUOqFu)), but the application cannot search its catalogue (protected by a CAPTCHA or another check; Vyškov does not show what can be borrowed until you log in): Knihovníček can **only download** the loans, borrow on the website ([how to](#libraries-with-a-captcha)).
🔍 = DaWinci system: searching is verified, **nobody has tried borrowing in the application yet** (tell us in [Issues](../../issues)). See [Borrowing from DaWinci libraries](#borrowing-from-dawinci-libraries).
🌐 = ARL system: the application **searches the catalogue, but cannot borrow yet**. Borrow on the library's website, then download the book on the e-reader ([how to](#borrowing-from-arl-libraries)).
🌐 at **Knihovny.cz** = the common portal of Czech libraries: the application **only searches** it, you borrow from your own library ([how to](#searching-knihovnycz)).
❔ = the catalogue is connected to Palmknihy, but nobody has tried searching and borrowing in the application yet (tell us in [Issues](../../issues)):

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovak libraries

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Library</th><th align="left">System</th><th align="left">Address</th><th>Tested</th></tr>
<tr><td colspan="5" align="left" height="40"><b>Bratislavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td>Mestská knižnica v Bratislave</td><td>DaWinci</td><td><code>https://opac.mestskakniznica.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Petr%C5%BEalka.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Coat_of_Arms_of_Petr%C5%BEalka.svg/120px-Coat_of_Arms_of_Petr%C5%BEalka.svg.png" height="20" alt="Petržalka"></a></td><td>Knižnica Petržalka, Bratislava</td><td>Tritius</td><td><code>https://petrzalka.tritius.sk</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td>Knižnica Ružinov, Bratislava</td><td>ARL</td><td><code>https://www.library.sk/arl-ruz</code></td><td align="center">🌐 <a href="https://www.library.sk/arl-ruz">borrow on the web</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td>Staromestská knižnica, Bratislava</td><td>Tritius</td><td><code>https://starlib.tritius.sk</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td>Knižnica Bratislava-Nové Mesto</td><td>DaWinci</td><td><code>https://opac.kbnm.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Malacky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3d/Coat_of_Arms_of_Malacky.svg/120px-Coat_of_Arms_of_Malacky.svg.png" height="20" alt="Malacky"></a></td><td>Knižnica MCK, Malacky</td><td>ARL</td><td><code>https://arl4.library.sk/arl-mal</code></td><td align="center">🌐 <a href="https://arl4.library.sk/arl-mal">borrow on the web</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pezinok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/13/Coat_of_Arms_of_Pezinok.svg/120px-Coat_of_Arms_of_Pezinok.svg.png" height="20" alt="Pezinok"></a></td><td>Malokarpatská knižnica v Pezinku</td><td>Tritius</td><td><code>https://pezinok.tritius.sk</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Trnavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Trnava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b1/Coat_of_Arms_of_Trnava.svg/120px-Coat_of_Arms_of_Trnava.svg.png" height="20" alt="Trnava"></a></td><td>Knižnica Juraja Fándlyho, Trnava</td><td>DaWinci</td><td><code>https://ttkjf.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Senica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Senica.svg/120px-Coat_of_Arms_of_Senica.svg.png" height="20" alt="Senica"></a></td><td>Záhorská knižnica, Senica</td><td>DaWinci</td><td><code>https://sezk.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Trenčiansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f9/Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg/120px-Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg.png" height="20" alt="Trenčín"></a></td><td>Verejná knižnica Michala Rešetku v Trenčíne</td><td>Tritius</td><td><code>https://katalog.tsk.sk/library/vkmr</code></td><td align="center">✅</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Prievidza.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_Arms_of_Prievidza.svg/120px-Coat_of_Arms_of_Prievidza.svg.png" height="20" alt="Prievidza"></a></td><td>Hornonitrianska knižnica v Prievidzi</td><td>Tritius</td><td><code>https://katalog.tsk.sk/library/hnkpd</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg.png" height="20" alt="Považská Bystrica"></a></td><td>Považská knižnica v Považskej Bystrici</td><td>Tritius</td><td><code>https://katalog.tsk.sk/library/kniznicapb</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png/120px-Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png" height="20" alt="Nové Mesto nad Váhom"></a></td><td>Mestská knižnica Ľ. V. Riznera, Nové Mesto nad Váhom</td><td>DaWinci</td><td><code>https://nmnv.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Nitriansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nitra.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/05/Coat_of_Arms_of_Nitra.svg/120px-Coat_of_Arms_of_Nitra.svg.png" height="20" alt="Nitra"></a></td><td>Krajská knižnica Karola Kmeťka, Nitra</td><td>DaWinci</td><td><code>https://kkk.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/17/Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg/120px-Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg.png" height="20" alt="Nové Zámky"></a></td><td>Knižnica Antona Bernoláka, Nové Zámky</td><td>DaWinci</td><td><code>https://nzkab.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Levice.svg/120px-Coat_of_Arms_of_Levice.svg.png" height="20" alt="Levice"></a></td><td>Tekovská knižnica, Levice</td><td>DaWinci</td><td><code>https://tklv.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg/120px-Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg.png" height="20" alt="Topoľčany"></a></td><td>Tribečská knižnica, Topoľčany</td><td>DaWinci</td><td><code>https://topolcany.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Žilinský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C5%BDilina.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c3/Coat_of_Arms_of_%C5%BDilina.svg/120px-Coat_of_Arms_of_%C5%BDilina.svg.png" height="20" alt="Žilina"></a></td><td>Krajská knižnica v Žiline</td><td>Tritius</td><td><code>https://zsk.tritius.sk</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C4%8Cadca.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/79/Coat_of_Arms_of_%C4%8Cadca.svg/120px-Coat_of_Arms_of_%C4%8Cadca.svg.png" height="20" alt="Čadca"></a></td><td>Kysucká knižnica v Čadci</td><td>Tritius</td><td><code>https://zsk.tritius.sk/library/cadca</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/76/Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg/120px-Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg.png" height="20" alt="Dolný Kubín"></a></td><td>Oravská knižnica, Dolný Kubín</td><td>Tritius</td><td><code>https://zsk.tritius.sk/library/dolnykubin</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ru%C5%BEomberok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b9/Coat_of_Arms_of_Ru%C5%BEomberok.svg/120px-Coat_of_Arms_of_Ru%C5%BEomberok.svg.png" height="20" alt="Ružomberok"></a></td><td>Mestská knižnica Ružomberok</td><td>Tritius</td><td><code>https://ruzomberok.tritius.sk</code></td><td align="center">⬇️ download only</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Banskobystrický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg.png" height="20" alt="Banská Bystrica"></a></td><td>Verejná knižnica Mikuláša Kováča, Banská Bystrica</td><td>DaWinci</td><td><code>https://vkmk.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Zvolen.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Zvolen.svg/120px-Coat_of_Arms_of_Zvolen.svg.png" height="20" alt="Zvolen"></a></td><td>Krajská knižnica Ľudovíta Štúra, Zvolen</td><td>DaWinci</td><td><code>https://catalog.kskls.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Lu%C4%8Denec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/8/89/Coat_of_Arms_of_Lu%C4%8Denec.svg/120px-Coat_of_Arms_of_Lu%C4%8Denec.svg.png" height="20" alt="Lučenec"></a></td><td>Novohradská knižnica, Lučenec</td><td>DaWinci</td><td><code>https://nklc.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fd/Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg/120px-Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg.png" height="20" alt="Rimavská Sobota"></a></td><td>Knižnica Mateja Hrebendu, Rimavská Sobota</td><td>DaWinci</td><td><code>https://opac.kmh.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg/120px-Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg.png" height="20" alt="Veľký Krtíš"></a></td><td>Hontiansko-novohradská knižnica A. H. Škultétyho, Veľký Krtíš</td><td>DaWinci</td><td><code>https://katalog.hnk-vk.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5b/Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg/120px-Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg.png" height="20" alt="Kremnica"></a></td><td>Knižnica Jána Kollára, Kremnica</td><td>DaWinci</td><td><code>https://katalog.kjkk.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Prešovský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pre%C5%A1ov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4c/Coat_of_Arms_of_Pre%C5%A1ov.svg/120px-Coat_of_Arms_of_Pre%C5%A1ov.svg.png" height="20" alt="Prešov"></a></td><td>Krajská knižnica P. O. Hviezdoslava, Prešov</td><td>DaWinci</td><td><code>https://kpoh.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Poprad.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/9b/Coat_of_Arms_of_Poprad.svg/120px-Coat_of_Arms_of_Poprad.svg.png" height="20" alt="Poprad"></a></td><td>Podtatranská knižnica, Poprad</td><td>DaWinci</td><td><code>https://pppk.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bardejov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/de/Coat_of_Arms_of_Bardejov.svg/120px-Coat_of_Arms_of_Bardejov.svg.png" height="20" alt="Bardejov"></a></td><td>Okresná knižnica Dávida Gutgesela, Bardejov</td><td>DaWinci</td><td><code>https://bjkdg.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levo%C4%8Da.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1c/Coat_of_Arms_of_Levo%C4%8Da.svg/120px-Coat_of_Arms_of_Levo%C4%8Da.svg.png" height="20" alt="Levoča"></a></td><td>Knižnica Jána Henkela, Levoča</td><td>DaWinci</td><td><code>https://levoca.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Humenn%C3%A9.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/00/Coat_of_arms_of_Humenn%C3%A9.png/120px-Coat_of_arms_of_Humenn%C3%A9.png" height="20" alt="Humenné"></a></td><td>Vihorlatská knižnica, Humenné</td><td>DaWinci</td><td><code>https://hevk.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg/120px-Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg.png" height="20" alt="Stará Ľubovňa"></a></td><td>Ľubovnianska knižnica, Stará Ľubovňa</td><td>DaWinci</td><td><code>https://sllk.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Svidn%C3%ADk.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c7/Coat_of_Arms_of_Svidn%C3%ADk.svg/120px-Coat_of_Arms_of_Svidn%C3%ADk.svg.png" height="20" alt="Svidník"></a></td><td>Podduklianska knižnica, Svidník</td><td>DaWinci</td><td><code>https://skpk.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5f/Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg/120px-Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg.png" height="20" alt="Vranov nad Topľou"></a></td><td>Hornozemplínska knižnica, Vranov nad Topľou</td><td>DaWinci</td><td><code>https://vthk.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Košický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Igl%C3%B3.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coa_Slovakia_Town_Igl%C3%B3.svg/120px-Coa_Slovakia_Town_Igl%C3%B3.svg.png" height="20" alt="Spišská Nová Ves"></a></td><td>Spišská knižnica, Spišská Nová Ves</td><td>Tritius</td><td><code>https://snv.tritius.sk</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Michalovce.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Michalovce.svg/120px-Coat_of_Arms_of_Michalovce.svg.png" height="20" alt="Michalovce"></a></td><td>Zemplínska knižnica Gorazda Zvonického, Michalovce</td><td>DaWinci</td><td><code>https://michalovce.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Trebi%C5%A1ov.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/66/Coat_of_arms_of_Trebi%C5%A1ov.png/120px-Coat_of_arms_of_Trebi%C5%A1ov.png" height="20" alt="Trebišov"></a></td><td>Zemplínska knižnica, Trebišov</td><td>DaWinci</td><td><code>https://trebisov.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f7/Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg/120px-Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg.png" height="20" alt="Rožňava"></a></td><td>Gemerská knižnica Pavla Dobšinského, Rožňava</td><td>DaWinci</td><td><code>https://roznava.dawinci.sk</code></td><td align="center">🔍 borrowing not tried</td></tr>
</table>

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> Czech libraries

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<details>
<summary>Show the Czech libraries by region</summary>

<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Library</th><th align="left">System</th><th align="left">Address</th><th>Tested</th></tr>
<tr><td colspan="5" align="left" height="40"><b>Celá ČR (whole Czech Republic)</b></td></tr>
<tr><td></td><td>Knihovny.cz (portal of Czech libraries)</td><td>portal</td><td><code>https://www.knihovny.cz</code></td><td align="center">🌐 <a href="https://www.knihovny.cz">borrow on the web</a></td></tr>
<tr><td colspan="5" align="left" height="40"><b>Hlavní město Praha</b></td></tr>
<tr><td></td><td>Knihovna na Vinohradech, Praha</td><td>Tritius</td><td><code>https://knv.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Březiněves</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/brezineves</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Dolní Chabry</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/dchabry</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Horní Počernice</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/hpocernice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Kbely</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/kbely</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Kolovraty</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/kolovraty</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Letňany</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/letnany</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Praha-Radotín</td><td>Tritius</td><td><code>https://raks.mlp.cz/library/radotin</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Jihočeský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Blatná</td><td>Tritius</td><td><code>https://blatna.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg/120px-Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg.png" height="20" alt="České Budějovice"></a></td><td>Jihočeská vědecká knihovna v Českých Budějovicích</td><td>ARL</td><td><code>https://katalog.cbvk.cz/arl-cbvk</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a7/CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg/120px-CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg.png" height="20" alt="Český Krumlov"></a></td><td>Městská knihovna v Českém Krumlově</td><td>Tritius</td><td><code>https://ckrumlov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Dačice</td><td>Tritius</td><td><code>https://knihovna.mkdac.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Jindřichův Hradec</td><td>Tritius</td><td><code>https://jh.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kardašova Řečice</td><td>Tritius</td><td><code>https://kardasova-recice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Milevsko_znak.png"><img src="https://upload.wikimedia.org/wikipedia/commons/2/24/Milevsko_znak.png" height="20" alt="Milevsko"></a></td><td>Městská knihovna Milevsko</td><td>Koha</td><td><code>https://katalog.knihmil.cz</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Nová Bystřice</td><td>Tritius</td><td><code>https://jh.tritius.cz/library/novabystrice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Písek</td><td>Tritius</td><td><code>https://tritius.knih-pi.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Soběslav</td><td>Tritius</td><td><code>https://jck.tritius.cz/library/sobeslav</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Veselí nad Lužnicí</td><td>Tritius</td><td><code>https://jck.tritius.cz/library/veselinl</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_Vimperk.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/90/CoA_Vimperk.png/120px-CoA_Vimperk.png" height="20" alt="Vimperk"></a></td><td>Městská knihovna Vimperk</td><td>Tritius</td><td><code>https://vimperk.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Volary</td><td>Tritius</td><td><code>https://volary.knihovny.net</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Volyn%C4%9B_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/98/Volyn%C4%9B_CoA.svg/120px-Volyn%C4%9B_CoA.svg.png" height="20" alt="Volyně"></a></td><td>Městská knihovna Volyně</td><td>Tritius</td><td><code>https://volyne.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Čkyně</td><td>Tritius</td><td><code>https://prachatice.tritius.cz/library/ckyne</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Husinec</td><td>Tritius</td><td><code>https://prachatice.tritius.cz/library/husinec</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lhenice</td><td>Tritius</td><td><code>https://jck.tritius.cz/library/lhenice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Vsemyslice_znak.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/15/Vsemyslice_znak.gif/120px-Vsemyslice_znak.gif" height="20" alt="Všemyslice"></a></td><td>Obecní knihovna Neznašov</td><td>ARL</td><td><code>https://neznasov.knihovnybudejovicka.cz/arl-reg</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Stachy</td><td>Tritius</td><td><code>https://jck.tritius.cz/library/stachy</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Vacov</td><td>Tritius</td><td><code>https://prachatice.tritius.cz/library/vacov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Zdíkově</td><td>Tritius</td><td><code>https://prachatice.tritius.cz/library/zdikov</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Jihomoravský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Brno_%28znak%29.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Brno_%28znak%29.svg/120px-Brno_%28znak%29.svg.png" height="20" alt="Brno"></a></td><td>Knihovna Jiřího Mahena v Brně</td><td>ARL</td><td><code>https://katalog.kjm.cz/arl-kjm</code></td><td align="center">🌐 <a href="https://katalog.kjm.cz/arl-kjm">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Hodonín</td><td>Tritius</td><td><code>https://hodonin.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Hustopeče</td><td>Tritius</td><td><code>https://hustopece.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kuřim</td><td>Tritius</td><td><code>https://kurim.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Mikulov</td><td>Tritius</td><td><code>https://mikulov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Modřice</td><td>Tritius</td><td><code>https://modrice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b6/Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg/120px-Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg" height="20" alt="Moravský Krumlov"></a></td><td>Městská knihovna Moravský Krumlov</td><td>Tritius</td><td><code>https://mkrumlov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Rousínov</td><td>Tritius</td><td><code>https://knihovna.rousinov.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna ve Slavkově u Brna</td><td>ARL</td><td><code>https://www.library.sk/arl-vy-p3</code></td><td align="center">🌐 <a href="https://www.library.sk/arl-vy-p3">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Šlapanice</td><td>Tritius</td><td><code>https://slapanice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Tišnov</td><td>Tritius</td><td><code>https://katalog.knihovnatisnov.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská Jiráskova knihovna Újezd u Brna</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/ujezdubrna</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Vy%C5%A1kova.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d1/Znak_m%C4%9Bsta_Vy%C5%A1kova.svg/120px-Znak_m%C4%9Bsta_Vy%C5%A1kova.svg.png" height="20" alt="Vyškov"></a></td><td>Knihovna Karla Dvořáčka, Vyškov</td><td>ARL</td><td><code>https://www.library.sk/arl-vy</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Znojmo</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Ždánice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/zdanice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Blažovice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/blazovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Branišovice</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/branisovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Dobřínsko</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/dobrinsko</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Dolní Bojanovice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/dolnibojanovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Hrušovany u Brna</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/hrusovany</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Hýsly</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/hysly</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Kanice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/kanice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lelekovice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/lelekovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lipov</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/lipov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Litobratřice</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/litobratrice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Louka</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/louka</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lysice</td><td>Tritius</td><td><code>https://knihovna.lysice.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Medlice</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/medlice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Mokrá</td><td>Tritius</td><td><code>https://katalog.knihovna-mokra.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Mutěnice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/mutenice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Ostopovice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/ostopovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Popůvky</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/popuvky</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna v Přeskačích</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/preskace</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Příbram na Moravě</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/pribram</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Radějov</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/radejov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Ratíškovice</td><td>Tritius</td><td><code>https://jmk.tritius.cz/library/ratiskovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Rohatec</td><td>Tritius</td><td><code>https://jmk.tritius.cz/library/rohatec</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Rozdrojovicích</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/rozdrojovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Střelice</td><td>Tritius</td><td><code>https://jmk.tritius.cz/library/strelice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Svatobořice-Mistřín</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/svatoborice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Svitávka</td><td>Tritius</td><td><code>https://knihovna.mestys-svitavka.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Šardice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/sardice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Šatov</td><td>Tritius</td><td><code>https://baze.knihovnazn.cz/library/satov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Šerkovice</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/serkovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Poděbrad Troubsko</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/troubsko</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Uhřice</td><td>Tritius</td><td><code>https://hodonin.tritius.cz/library/uhrice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Zbraslav</td><td>Tritius</td><td><code>https://kurim.tritius.cz/library/zbraslav</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Karlovarský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna a infocentrum Bochov</td><td>Tritius</td><td><code>https://bochov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Březová</td><td>Tritius</td><td><code>https://knihovna.mu-brezova.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Františkovy Lázně</td><td>Tritius</td><td><code>https://knihovnafl.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Chodov</td><td>Tritius</td><td><code>https://tritius.knihovnachodov.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td>Krajská knihovna Karlovy Vary</td><td>Tritius</td><td><code>https://katalog.knihovnakv.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td>Městská knihovna Karlovy Vary</td><td>Tritius</td><td><code>https://mkkv.tritius.cz</code></td><td align="center">⬇️ download only</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Kraj Vysočina</b></td></tr>
<tr><td></td><td>Městská knihovna Brtnice</td><td>Tritius</td><td><code>https://brtnice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/6d/Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png/120px-Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png" height="20" alt="Havlíčkův Brod"></a></td><td>Krajská knihovna Vysočiny, Havlíčkův Brod</td><td>Tritius</td><td><code>https://tritius.kkvysociny.cz</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Hrotovice</td><td>Tritius</td><td><code>https://kkv.tritius.cz/library/hrotovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Humpolec</td><td>Tritius</td><td><code>https://humpolec.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Ignáta Herrmanna, Chotěboř</td><td>Tritius</td><td><code>https://chotebor.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Jaroměřice nad Rokytnou</td><td>Tritius</td><td><code>https://jaromericenr.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Ledeč nad Sázavou</td><td>Tritius</td><td><code>https://tritius.knihled.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Moravské Budějovice</td><td>Tritius</td><td><code>https://mbud.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Náměšť nad Oslavou</td><td>Tritius</td><td><code>https://knihovna.mks-namest.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Pacov</td><td>Tritius</td><td><code>https://pacov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pelhrimov.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/Pelhrimov.gif/120px-Pelhrimov.gif" height="20" alt="Pelhřimov"></a></td><td>Městská knihovna Pelhřimov</td><td>Tritius</td><td><code>https://tritius.knih-pe.cz</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Telc_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/2/20/Telc_CoA.png/120px-Telc_CoA.png" height="20" alt="Telč"></a></td><td>Městská knihovna Telč</td><td>Tritius</td><td><code>https://mktelc.tritius.cz</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Trebic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c5/CoA_of_Trebic.svg/120px-CoA_of_Trebic.svg.png" height="20" alt="Třebíč"></a></td><td>Městská knihovna v Třebíči</td><td>Tritius</td><td><code>https://trebic.tritius.cz</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Velká Bíteš</td><td>Tritius</td><td><code>https://katalog.knihovnabites.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Velké Meziříčí</td><td>Tritius</td><td><code>https://velkemezirici.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Královéhradecký kraj</b></td></tr>
<tr><td></td><td>Knihovna Břetislava Kafky, Červený Kostelec</td><td>Tritius</td><td><code>https://knihovnack.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Barunky Panklové, Česká Skalice</td><td>Tritius</td><td><code>https://ceskaskalice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Dobru%C5%A1ka_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/57/Dobru%C5%A1ka_CoA_CZ.svg/120px-Dobru%C5%A1ka_CoA_CZ.svg.png" height="20" alt="Dobruška"></a></td><td>Městská knihovna Dobruška</td><td>Tritius</td><td><code>https://dobruska.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Knihovna města Hradce Králové</td><td>Tritius</td><td><code>https://kmhk.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:N%C3%A1chod_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/62/N%C3%A1chod_CoA_CZ.svg/120px-N%C3%A1chod_CoA_CZ.svg.png" height="20" alt="Náchod"></a></td><td>Knihovna Náchod</td><td>Tritius</td><td><code>https://nachod.tritius.cz</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Opočno</td><td>Tritius</td><td><code>https://rychnov.tritius.cz/library/opocno</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Svoboda nad Úpou</td><td>Tritius</td><td><code>https://svobodanup.tritius.cz/library/svoboda</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Trutnov</td><td>Tritius</td><td><code>https://trutnov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Heldova městská knihovna Třebechovice pod Orebem</td><td>Tritius</td><td><code>https://trebechovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Vrchlabí</td><td>Tritius</td><td><code>https://vrchlabi.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Žacléři</td><td>Tritius</td><td><code>https://vck.tritius.cz/library/zacler</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Batňovice</td><td>Tritius</td><td><code>https://trutnov.tritius.cz/library/batnovice</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Liberecký kraj</b></td></tr>
<tr><td></td><td>Městská knihovna ve Cvikově</td><td>Tritius</td><td><code>https://cvikov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Česká Lípa</td><td>Tritius</td><td><code>https://tritius.knihovna-cl.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Jablonec nad Jizerou</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/jablonecko</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Jilemnice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d8/Jilemnice_CoA_CZ.svg/120px-Jilemnice_CoA_CZ.svg.png" height="20" alt="Jilemnice"></a></td><td>Městská knihovna Jaroslava Havlíčka, Jilemnice</td><td>Tritius</td><td><code>https://jilemnice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kamenický Šenov</td><td>Tritius</td><td><code>https://kamsenov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_Liberec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/01/Znak_Liberec.svg/120px-Znak_Liberec.svg.png" height="20" alt="Liberec"></a></td><td>Krajská vědecká knihovna v Liberci</td><td>ARL</td><td><code>https://ipac.kvkli.cz/arl-li</code></td><td align="center">🌐 <a href="https://ipac.kvkli.cz/arl-li">borrow on the web</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nov%C3%BD_Bor_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/38/Nov%C3%BD_Bor_CoA_CZ.svg/120px-Nov%C3%BD_Bor_CoA_CZ.svg.png" height="20" alt="Nový Bor"></a></td><td>Knihovna Vladislava Jindry, Nový Bor</td><td>Tritius</td><td><code>https://novybor.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Rokytnice nad Jizerou</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/rokytnice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Semily</td><td>Tritius</td><td><code>https://semily.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Stráž pod Ralskem</td><td>Tritius</td><td><code>https://tritius.knihovna-cl.cz/library/strazpr</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Tanvald</td><td>Tritius</td><td><code>https://lck.tritius.cz/library/tanvald</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Vysoké nad Jizerou</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/vysoke</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Košťálově</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/kostalov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Oldřichov v Hájích</td><td>ARL</td><td><code>https://oldrichov.kniholib.cz/arl-lir</code></td><td align="center">🌐 <a href="https://oldrichov.kniholib.cz/arl-lir">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Poniklá</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/ponikla</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna ve Slané</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/slana</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna ve Svijanech</td><td>ARL</td><td><code>https://svijany.kniholib.cz/arl-lir</code></td><td align="center">🌐 <a href="https://svijany.kniholib.cz/arl-lir">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Tatobitech</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/tatobity</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna ve Valteřicích</td><td>Tritius</td><td><code>https://semily.tritius.cz/library/valterice</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Moravskoslezský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Bílovec</td><td>Tritius</td><td><code>https://bilovec.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Cesky_Tesin_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d2/Cesky_Tesin_CoA.png/120px-Cesky_Tesin_CoA.png" height="20" alt="Český Těšín"></a></td><td>Městská knihovna Český Těšín</td><td>Tritius</td><td><code>https://ceskytesin.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Frýdek-Místek</td><td>Tritius</td><td><code>https://fmi.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Klimkovice</td><td>Tritius</td><td><code>https://klimkovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kopřivnice</td><td>Tritius</td><td><code>https://koprivnice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Nový Jičín</td><td>Tritius</td><td><code>https://knihovnanj.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Opava_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f4/Opava_CoA.svg/120px-Opava_CoA.svg.png" height="20" alt="Opava"></a></td><td>Knihovna Petra Bezruče v Opavě</td><td>Tritius</td><td><code>https://kpbo.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Orlová</td><td>Tritius</td><td><code>https://orlova.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Ostrava_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a1/Ostrava_CoA_CZ.svg/120px-Ostrava_CoA_CZ.svg.png" height="20" alt="Ostrava"></a></td><td>Knihovna města Ostravy</td><td>Tritius</td><td><code>https://tritius.kmo.cz</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Příbor</td><td>Tritius</td><td><code>https://pribor.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Studénka</td><td>Tritius</td><td><code>https://studenka.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna a Šenovské muzeum, Šenov</td><td>Tritius</td><td><code>https://senov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_T%C5%99inec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1f/Coat_of_arms_of_T%C5%99inec.svg/120px-Coat_of_arms_of_T%C5%99inec.svg.png" height="20" alt="Třinec"></a></td><td>Knihovna Třinec</td><td>Tritius</td><td><code>https://tritius.knihovnatrinec.cz</code></td><td align="center">✅</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Vítkov</td><td>Tritius</td><td><code>https://smk.tritius.cz/library/vitkov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Bolatice</td><td>Tritius</td><td><code>https://smk.tritius.cz/library/bolatice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Pavla Křížkovského Holasovice</td><td>Tritius</td><td><code>https://holasovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Vřesina</td><td>Tritius</td><td><code>https://knihovnanj.tritius.cz/library/vresina</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Olomoucký kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Lipník nad Bečvou</td><td>Tritius</td><td><code>https://lipnik.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Litovel.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fa/Znak_m%C4%9Bsta_Litovel.png/120px-Znak_m%C4%9Bsta_Litovel.png" height="20" alt="Litovel"></a></td><td>Městská knihovna Litovel</td><td>Tritius</td><td><code>https://litovel.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/53/Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg/120px-Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg.png" height="20" alt="Olomouc"></a></td><td>Knihovna města Olomouce</td><td>Tritius</td><td><code>https://tritius.kmol.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Přerově</td><td>Tritius</td><td><code>https://tritius.knihovnaprerov.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Šternberk</td><td>Tritius</td><td><code>https://sternberk.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Bělkovice-Lašťany</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/belkovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Bystročice</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/bystrocice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Grygov</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Grygov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Hlubočky</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Hlubocky</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Hlušovice</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Hlusovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Charváty</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Charvaty</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Kokory</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/kokory</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Lutín</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/lutin</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Mrsklesy</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Mrsklesy</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Štěpánov</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Stepanov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Těšetice</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/tesetice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Tršice</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Trsice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Velký Týnec</td><td>Tritius</td><td><code>https://regionol.tritius.kmol.cz/library/Tynec</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Všechovice</td><td>Tritius</td><td><code>https://vsechovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Pardubický kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Březová nad Svitavou</td><td>Tritius</td><td><code>https://tritius.booksy.cz/library/brezova</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pardubice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/0e/Pardubice_CoA_CZ.svg/120px-Pardubice_CoA_CZ.svg.png" height="20" alt="Pardubice"></a></td><td>Krajská knihovna v Pardubicích</td><td>Tritius</td><td><code>https://kkpce.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Přelouč</td><td>Tritius</td><td><code>https://prelouc.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna ve Svitavách</td><td>Tritius</td><td><code>https://tritius.booksy.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna městyse Choltice</td><td>Tritius</td><td><code>https://kkpce.tritius.cz/library/choltice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Jaroměřice</td><td>Tritius</td><td><code>https://knihovna.jevicko.cz/library/Jaromerice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Moravany</td><td>Tritius</td><td><code>https://kkpce.tritius.cz/library/moravany</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Opatovice nad Labem</td><td>Tritius</td><td><code>https://kkpce.tritius.cz/library/opatovicenl</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Řečany nad Labem</td><td>Tritius</td><td><code>https://kkpce.tritius.cz/library/recany</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Plzeňský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Blovice</td><td>Tritius</td><td><code>https://blovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna B. Němcové, Domažlice</td><td>Tritius</td><td><code>https://domazlice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Horažďovice</td><td>Tritius</td><td><code>https://horazdovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/91/Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif/120px-Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif" height="20" alt="Horní Bříza"></a></td><td>Městská knihovna Horní Bříza</td><td>Tritius</td><td><code>https://hornibriza.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kaznějov</td><td>Tritius</td><td><code>https://tritius.kaznejov.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Klatovy</td><td>Tritius</td><td><code>https://klatovy.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Kralovicích</td><td>Tritius</td><td><code>https://tritius.knihovnakralovice.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna města Plzně</td><td>Tritius</td><td><code>https://tritius.plzen.eu</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Spálené Poříčí</td><td>Tritius</td><td><code>https://blovice.tritius.cz/library/spaleneporici</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Sušice</td><td>Tritius</td><td><code>https://susice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Hejná</td><td>Tritius</td><td><code>https://horazdovice.tritius.cz/library/hejna</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Žihle</td><td>Tritius</td><td><code>https://plk.tritius.cz/library/zihle</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Středočeský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna Benešov</td><td>Tritius</td><td><code>https://benesov.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna E. Petišky, Brandýs nad Labem</td><td>Tritius</td><td><code>https://brandysnl.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Čáslav</td><td>Tritius</td><td><code>https://online.knihovnacaslav.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Čelákovice</td><td>Tritius</td><td><code>https://celakovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Dobříš</td><td>Tritius</td><td><code>https://dobris.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Ivana Slavíka, Hořovice</td><td>Tritius</td><td><code>https://horovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td>Městská knihovna Kladno</td><td>Tritius</td><td><code>https://mkkl.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td>Středočeská vědecká knihovna v Kladně</td><td>ARL</td><td><code>https://ipac.svkkl.cz/arl-kl</code></td><td align="center">🌐 <a href="https://ipac.svkkl.cz/arl-kl">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Klecany</td><td>Tritius</td><td><code>https://katalog.knihovna-klecany.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kol%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/12/Kol%C3%ADn.svg/120px-Kol%C3%ADn.svg.png" height="20" alt="Kolín"></a></td><td>Městská knihovna Kolín</td><td>Tritius</td><td><code>https://kolin.tritius.cz</code></td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kralupy nad Vltavou</td><td>Tritius</td><td><code>https://kralupy.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Kutná Hora</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:M%C4%9Bln%C3%ADk_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7f/M%C4%9Bln%C3%ADk_CoA_CZ.svg/120px-M%C4%9Bln%C3%ADk_CoA_CZ.svg.png" height="20" alt="Mělník"></a></td><td>Městská knihovna Mělník</td><td>Tritius</td><td><code>https://melnik.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Milovice</td><td>Tritius</td><td><code>https://milovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Mníšek pod Brdy</td><td>Tritius</td><td><code>https://katalog.mnisek.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nymburk_CoA_CZ.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Nymburk_CoA_CZ.jpg/120px-Nymburk_CoA_CZ.jpg" height="20" alt="Nymburk"></a></td><td>Městská knihovna Nymburk</td><td>Tritius</td><td><code>https://tritius.knihovnanymburk.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3c/Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif/120px-Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif" height="20" alt="Poděbrady"></a></td><td>Městská knihovna Poděbrady</td><td>Tritius</td><td><code>https://tritius.knihovnapodebrady.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Jana Drdy, Příbram</td><td>Tritius</td><td><code>https://pribram.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Rožmitál pod Třemšínem</td><td>Tritius</td><td><code>https://ic.tremsinsko.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Husova knihovna Říčany</td><td>Tritius</td><td><code>https://tritius-knihovna.ricany.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZE_Sedl%C4%8Dany_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/CZE_Sedl%C4%8Dany_COA.svg/120px-CZE_Sedl%C4%8Dany_COA.svg.png" height="20" alt="Sedlčany"></a></td><td>Městská knihovna Sedlčany</td><td>Tritius</td><td><code>https://sedlcany.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Budiměřicích</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/budimerice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Čerčany</td><td>Tritius</td><td><code>https://benesov.tritius.cz/library/cercany</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Davle</td><td>Tritius</td><td><code>https://sck.tritius.cz/library/davle</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Dolní Břežany</td><td>Tritius</td><td><code>https://pribram.tritius.cz/library/dbrezany</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Hradištko</td><td>Tritius</td><td><code>https://pribram.tritius.cz/library/hradistko</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Kulturní centrum Kamenice</td><td>Tritius</td><td><code>https://sck.tritius.cz/library/kamenice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní lidová knihovna Mcely</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/mcely</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Nelahozeves</td><td>Tritius</td><td><code>https://sck.tritius.cz/library/nelahozeves</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Psáry</td><td>Tritius</td><td><code>https://sck.tritius.cz/library/psary</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Ratenice</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/ratenice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Sibřina</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/sibrina</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Suchomasty</td><td>Tritius</td><td><code>https://pribram.tritius.cz/library/suchomasty</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Velký Osek</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/velkyosek</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Veltruby</td><td>Tritius</td><td><code>https://kutnahora.tritius.cz/library/veltruby</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Ústecký kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:B%C3%ADlina_m%C4%9Bsto_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/B%C3%ADlina_m%C4%9Bsto_znak.png/120px-B%C3%ADlina_m%C4%9Bsto_znak.png" height="20" alt="Bílina"></a></td><td>Městská knihovna Bílina</td><td>Tritius</td><td><code>https://tritius.knihovnabilina.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg/120px-Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg" height="20" alt="Děčín"></a></td><td>Městská knihovna Děčín</td><td>Tritius</td><td><code>https://decin.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Chabařovice</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/chabarovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Chlumec</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/chlumec</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:ChomutovCoA.PNG"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1e/ChomutovCoA.PNG/120px-ChomutovCoA.PNG" height="20" alt="Chomutov"></a></td><td>Chomutovská knihovna</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:J%C3%ADlov%C3%A9_Herb.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/65/J%C3%ADlov%C3%A9_Herb.svg/120px-J%C3%ADlov%C3%A9_Herb.svg.png" height="20" alt="Jílové"></a></td><td>Městská knihovna Jílové</td><td>Tritius</td><td><code>https://jilove.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Kadaň</td><td>Tritius</td><td><code>https://tritius.knihovnakadan.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Libochovice</td><td>Tritius</td><td><code>https://usk.tritius.cz/library/libochovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Most_CoA.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Most_CoA.gif/120px-Most_CoA.gif" height="20" alt="Most"></a></td><td>Městská knihovna Most</td><td>Tritius</td><td><code>https://most.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Rumburk</td><td>Tritius</td><td><code>https://rumburk.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Teplice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/08/CoA_of_Teplice.svg/120px-CoA_of_Teplice.svg.png" height="20" alt="Teplice"></a></td><td>Regionální knihovna Teplice</td><td>Tritius</td><td><code>https://tritius.knihovna-teplice.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Trmice</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/trmice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/ff/CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg/120px-CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg.png" height="20" alt="Ústí nad Labem"></a></td><td>Knihovna Ústeckého kraje, Ústí nad Labem</td><td>Tritius</td><td><code>https://tritius.knihovnauk.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Vejprty</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vejprty</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Bílence</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/bilence</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Blatně</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/blatno</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Boleboř</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/bolebor</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní veřejná knihovna Březno</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/brezno</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Černovice</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/cernovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Hora Svatého Šebestiána</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/sebestian</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Chbanech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/chbany</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Kalku</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/kalek</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Kovářská</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/kovarska</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Kryštofových Hamrech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/hamry</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Křimově</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/krimov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Libědicích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/libedice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna v Malém Březně</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/malebrezno</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Malečov</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/malecov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní veřejná knihovna Málkov</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/malkov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Mašťově</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/mastov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní lidová knihovna Měděnec</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/medenec</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Místě</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/misto</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Okounově</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/okounov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Perštejně</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/perstejn</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Pesvice</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/pesvice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní lidová knihovna v Pětipsech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/petipsy</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna v Petrovicích</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/petrovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Podlesicích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/podlesice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Povrlech</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/povrly</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Přestanově</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/prestanov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Račeticích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/racetice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Radonice</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/radonice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Veřejná knihovna Řehlovice</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/rehlovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v obci Spořice</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/sporice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Strupčicích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/strupcice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Telnice</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/telnice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Tisé</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/tisa</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna v Údlicích</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/udlice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Velkém Březně</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/velkebrezno</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Velkém Chvojně</td><td>Tritius</td><td><code>https://katalog.knihovnauk.cz/library/velkechvojno</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna Vilémov</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vilemov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní veřejná knihovna Vrskmaň</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vrskman</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Všehrdech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vsehrdy</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Všestudech</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vsestudy</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Obecní knihovna ve Vysoké Peci</td><td>Tritius</td><td><code>https://chomutovskaknihovna.tritius.cz/library/vysokapec</code></td><td align="center">❔ not tried</td></tr>
<tr><td colspan="5" align="left" height="40"><b>Zlínský kraj</b></td></tr>
<tr><td></td><td>Městská knihovna v Bojkovicích</td><td>Tritius</td><td><code>https://knihovna.muzeumbojkovska.cz/library/mestskaknihovna</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Bystřice pod Hostýnem</td><td>Tritius</td><td><code>https://mkbph.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna Holešov</td><td>Tritius</td><td><code>https://tritius.holesov.info</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Hulíně</td><td>Tritius</td><td><code>https://knihy.knihovnahulin.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Kroměřížska, Kroměříž</td><td>Tritius</td><td><code>https://kromeriz.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Městská knihovna v Morkovicích</td><td>Tritius</td><td><code>https://morkovice.tritius.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:UH_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4d/UH_znak.png/120px-UH_znak.png" height="20" alt="Uherské Hradiště"></a></td><td>Knihovna BBB, Uherské Hradiště</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz</code></td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td>Knihovna Františka Kožíka, Uherský Brod</td><td>Tritius</td><td><code>https://tritius.ub.cz</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Boršice</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/borsice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Buchlovice</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/buchlovice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Dolní Němčí</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/dolninemci</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Mistřice</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/mistrice</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Ořechov</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/orechov</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Salaš</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/salas</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní lidová knihovna Tučapy</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/tucapy</code></td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td>Místní knihovna Velehrad</td><td>Tritius</td><td><code>https://knihovnabbb.tritius.cz/library/velehrad</code></td><td align="center">❔ not tried</td></tr>
</table>

</details>

All these libraries are offered right in the menu (by region); for ⬇️ the application shows the address to borrow at, with a QR code, instead of searching. Other libraries with a Tritius catalogue have similar addresses (e.g. `https://tritius.<library>.cz`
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
   "© Tritius Solutions"; DaWinci usually has `dawinci.sk` or `?fn=` in the address. With ARL only
   the libraries in the menu work; other catalogues (e.g. Clavius, KOHA, Verbis/Portaro) are not supported.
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

### Borrowing from ARL libraries

You can search the libraries marked 🌐 (Ružinov, Malacky, Knihovna Jiřího Mahena in Brno, Liberec, Středočeská vědecká knihovna in Kladno, Oldřichov v Hájích, Svijany and Slavkov u Brna) right on the e-reader, but the application cannot borrow there yet:

1. Find the book in Knihovníček. The **Borrow** button shows the address where the book is borrowed and a QR code that opens it on a phone.
2. On a phone or computer, log in and confirm the loan. If the book is not shown, find it in the catalogue and choose **Požičať si e-knihu / Půjčit si e-knihu**.
3. In Knihovníček, tap **Download new loans**.

The application does not need the library password here.

**Beta:** no reader with an account in these libraries has tried the direct link to the loan yet. If you have one, tell us in [Issues](../../issues) whether the right book was shown after logging in.

### Searching Knihovny.cz

The portal [Knihovny.cz](https://www.knihovny.cz) searches all participating Czech libraries at once. The application shows only the Palmknihy e-books that some of them lend. It helps when the catalogue of your Czech library does not work in the application:

1. In Settings, choose **City library – catalogue → Knihovny.cz (all Czech libraries)** and find the book. The **Borrow** button shows the address of its page and a QR code for a phone.
2. Open it on a phone or computer, choose your library and borrow the book in its catalogue. You have to be its reader and it has to offer the book.
3. In Knihovníček, tap **Download new loans**.

The Czech union catalogue (CASLIN) is not in the application: it lists the collections of libraries, not Palmknihy loans.

### Libraries with a CAPTCHA

Some Tritius catalogues check that you are not a robot before they search (a "Human Verification" page
with a lamp and a slider). The e-reader cannot show it, so Knihovníček cannot search or borrow there.
The ARL catalogues of Neznašov and České Budějovice and the catalogue of Milevsko (Koha system) have a similar check ("Making sure you're not a bot!"), which a browser passes by itself.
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
- searches Tritius, DaWinci and ARL catalogues and the portal Knihovny.cz only (it cannot borrow in ARL and Knihovny.cz, and there and in DaWinci it cannot tell how many e-books you have borrowed),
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
A release is made by pushing a `vX.Y.Z` tag. The list of libraries changes without a release, see [docs/kniznice.md](docs/kniznice.md) (in Slovak).

## License

GPL-3.0 (see [LICENSE](LICENSE)).
