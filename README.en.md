# Knihovníček for PocketBook

[Slovensky](README.md) · [Česky](README.cs.md) · **English**

### 📚 Borrow e-books from your library right on your PocketBook. Works with Slovak and Czech libraries!

Borrow e-books from **Slovak and Czech libraries** (via Palmknihy) and have
them on your e-reader with a single tap – no computer, no cable, no copying
files around. Loans are downloaded to the e-reader and open in PocketBook's
own reader.

> [!TIP]
> ### 🛒 Knihovníček is also in the PB Community Market
> [**PB Community Market**](https://github.com/misko903/pocketbook-market) is an unofficial market of apps for PocketBook e-readers. It installs and updates
> Knihovníček and other apps **right on the e-reader**; you need a computer only once, to install the market.
>
> [**⬇ Download the market**](https://github.com/misko903/pocketbook-market/releases/latest/download/market-pocketbook.zip) · [All the apps on the web](https://misko903.github.io/pocketbook-market/)

Knihovníček is a standalone application for **PocketBook** e-readers (firmware 6.x).
It needs no KOReader, server or computer: it talks to Palmknihy directly from the e-reader.
If you use KOReader, there is also the [Knihovníček plugin for KOReader](https://github.com/misko903/knihovnicek.koplugin). The plugin also works on a jailbroken **Kindle** with KOReader installed, so there is no separate Kindle app.

What it does:

- **My loans** – your current Palmknihy loans (with their expiry date; when one ends within 3 days, the main screen shows its title and date, “+1” means one more); tap a
  book to download or open it, hold your finger on it for a menu (including delete),
- **Search the library** – finds e-books in your library's catalogue (Tritius, DaWinci or ARL) or in the Czech portal Knihovny.cz
  and borrows one with a tap; you then download it like your other loans,
- **Download new loans** – downloads every e-book you do not have yet,
- **Delete expired books** – deletes the files of loans that have expired,
- **Settings** – Palmknihy login, the library catalogue address and the folder for books (also on an SD card).

E-readers with buttons: **Next page** and **Previous page** turn the pages of lists and of a book description,
**Back** returns to the previous screen, **Home** closes the app and **Menu** opens the settings from the main screen.

When Wi-Fi drops out during a download, the application tries again, reconnects if needed and goes on with the missing books.
Loading, searching and downloading can be cancelled at any time. The interface is in
Slovak, Czech and English, following the language of the e-reader. From firmware 6.8 on, the application turns dark together with the dark mode of the e-reader.

## Installation

**Through the market:** install [PB Community Market](https://github.com/misko903/pocketbook-market), find **Knihovníček** in it and tap to install it.

**Without the market, using a computer:**

1. Download `knihovnicek-pocketbook.zip` from [Releases](../../releases).
2. Connect the e-reader over USB and unzip the archive into the **root** of
   the e-reader (the `applications` folder merges with the existing one). This
   adds `applications/knihovnicek.app` and the folder `applications/knihovnicek/`.
3. Disconnect the e-reader and start **knihovnicek** from **Applications** (after
   the first start and a restart it shows as **Knihovníček** with its icon).
4. On the first start it asks for your Palmknihy e-mail and password and then
   loads your loans.

On the first start Knihovníček adds itself to the applications menu with its own
icon (in the group **Services**, an update moves it there from General once; in `system/config/desktop/view.json`, the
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

**Two accounts in one library** (for two members of a family, for example): in **Settings** tap the row with the
library catalogue and then **Another account in this library…**. Switch between the accounts on the main screen in
**My libraries**; the chosen one is used for searching and borrowing. **My loans** shows the books of all the accounts
together and says whose each of them is.

Only e-books that can be borrowed are shown (no audiobooks or printed books).

At **My loans**, in the search results and before borrowing, the application shows how many
e-books you have borrowed out of the library's limit (e.g. “borrowed 1 of 10”). It reads the limit and your loans from the catalogue when
it downloads loans, so it needs the library password.
DaWinci libraries do not state the limit in the account; the app knows it where the library has published it on its
website, otherwise only the number is shown (“borrowed: 1”).

**My loans** opens at once, even without the internet: it shows the list kept in the e-reader, so downloaded books
can be opened at any time. With Wi-Fi on, the list is refreshed the first time you open it after starting the application; otherwise
tap **Refresh loans** (the time of the last update is shown there).

An expired book can be **borrowed again**: hold your finger on it and choose **Borrow again**. The application searches for its title
in the chosen library and you borrow it like any other. When nothing is found, you can edit the search right away.

The **format** (EPUB or PDF) is shown too. Before borrowing, also in the search results, it is what
Palmknihy offers, with more formats for example “EPUB, PDF”; Palmknihy does not state the file size then. Once borrowed, the list of loans shows the format and **size of the file** you will get even before the download,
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
| PocketBook InkPad Color 3 | PB743K3 | 6.10 |
| PocketBook Verta | PB635 | 6.12 (only starting it so far) |

Knihovníček should also work on other PocketBooks with firmware 6.x, but nobody has confirmed it yet.
If you have it on another e-reader, let us know in [Issues](../../issues) whether it works.

There is one package for all e-readers, it picks the right program when it starts. The build for
e-readers with the RK3566 processor is confirmed on the Verta; nobody has tried it on the InkPad One or PocketBook Q yet.

### Verified libraries

Verified addresses (November and December 2026). The name of a library opens its catalogue. ✅ = also tested with the application on an e-reader; for the others we only
checked that the catalogue lists e-books to borrow. ⬇️ = the library lends Palmknihy e-books (according to its website or the
[Palmknihy map](https://www.google.com/maps/d/viewer?mid=1YKFK_m4r5N07AlbNmHoPjcTBkanUOqFu)), but the application cannot search its catalogue (protected by a CAPTCHA or another check; Vyškov does not show what can be borrowed until you log in): Knihovníček can **only download** the loans, borrow on the website ([how to](#libraries-with-a-captcha)).
🔍 = DaWinci system: searching is verified, **borrowing in the application has so far been tried only in the Bratislava City Library**, not in this one yet (tell us in [Issues](../../issues)). See [Borrowing from DaWinci libraries](#borrowing-from-dawinci-libraries).
🌐 = ARL system: the application **searches the catalogue, but cannot borrow yet**. Borrow on the library's website, then download the book on the e-reader ([how to](#borrowing-from-arl-libraries)).
🌐 at **Knihovny.cz** = the common portal of Czech libraries: the application **only searches** it, you borrow from your own library ([how to](#searching-knihovnycz)).
❔ = the catalogue is connected to Palmknihy, but nobody has tried searching and borrowing in the application yet (tell us in [Issues](../../issues)):

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_Slovakia.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e6/Flag_of_Slovakia.svg/40px-Flag_of_Slovakia.svg.png" height="18" alt="SK"></a> Slovak libraries

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<details>
<summary>Show the Slovak libraries by region</summary>

<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Library</th><th align="left">System</th><th>Tested</th></tr>
<tr><td colspan="4" align="left" height="40"><b>Bratislavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://opac.mestskakniznica.sk">Mestská knižnica v Bratislave</a></td><td>DaWinci</td><td align="center">✅</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Petr%C5%BEalka.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Coat_of_Arms_of_Petr%C5%BEalka.svg/120px-Coat_of_Arms_of_Petr%C5%BEalka.svg.png" height="20" alt="Petržalka"></a></td><td><a href="https://petrzalka.tritius.sk">Knižnica Petržalka, Bratislava</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://www.library.sk/arl-ruz">Knižnica Ružinov, Bratislava</a></td><td>ARL</td><td align="center">🌐 <a href="https://www.library.sk/arl-ruz">borrow on the web</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://starlib.tritius.sk">Staromestská knižnica, Bratislava</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bratislava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/ca/Coat_of_Arms_of_Bratislava.svg/120px-Coat_of_Arms_of_Bratislava.svg.png" height="20" alt="Bratislava"></a></td><td><a href="https://opac.kbnm.sk">Knižnica Bratislava-Nové Mesto</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Malacky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3d/Coat_of_Arms_of_Malacky.svg/120px-Coat_of_Arms_of_Malacky.svg.png" height="20" alt="Malacky"></a></td><td><a href="https://arl4.library.sk/arl-mal">Knižnica MCK, Malacky</a></td><td>ARL</td><td align="center">🌐 <a href="https://arl4.library.sk/arl-mal">borrow on the web</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pezinok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/13/Coat_of_Arms_of_Pezinok.svg/120px-Coat_of_Arms_of_Pezinok.svg.png" height="20" alt="Pezinok"></a></td><td><a href="https://pezinok.tritius.sk">Malokarpatská knižnica v Pezinku</a></td><td>Tritius</td><td align="center"></td></tr>
<tr><td colspan="4" align="left" height="40"><b>Trnavský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Trnava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b1/Coat_of_Arms_of_Trnava.svg/120px-Coat_of_Arms_of_Trnava.svg.png" height="20" alt="Trnava"></a></td><td><a href="https://ttkjf.dawinci.sk">Knižnica Juraja Fándlyho, Trnava</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Senica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Senica.svg/120px-Coat_of_Arms_of_Senica.svg.png" height="20" alt="Senica"></a></td><td><a href="https://sezk.dawinci.sk">Záhorská knižnica, Senica</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Trenčiansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f9/Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg/120px-Coat_of_Arms_of_Tren%C4%8D%C3%ADn.svg.png" height="20" alt="Trenčín"></a></td><td><a href="https://katalog.tsk.sk/library/vkmr">Verejná knižnica Michala Rešetku v Trenčíne</a></td><td>Tritius</td><td align="center">✅</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Prievidza.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_Arms_of_Prievidza.svg/120px-Coat_of_Arms_of_Prievidza.svg.png" height="20" alt="Prievidza"></a></td><td><a href="https://katalog.tsk.sk/library/hnkpd">Hornonitrianska knižnica v Prievidzi</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Pova%C5%BEsk%C3%A1_Bystrica.svg.png" height="20" alt="Považská Bystrica"></a></td><td><a href="https://katalog.tsk.sk/library/kniznicapb">Považská knižnica v Považskej Bystrici</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png/120px-Coat_of_arms_of_Nov%C3%A9_Mesto_nad_V%C3%A1hom.png" height="20" alt="Nové Mesto nad Váhom"></a></td><td><a href="https://nmnv.dawinci.sk">Mestská knižnica Ľ. V. Riznera, Nové Mesto nad Váhom</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Nitriansky kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nitra.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/05/Coat_of_Arms_of_Nitra.svg/120px-Coat_of_Arms_of_Nitra.svg.png" height="20" alt="Nitra"></a></td><td><a href="https://kkk.dawinci.sk">Krajská knižnica Karola Kmeťka, Nitra</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/17/Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg/120px-Coat_of_Arms_of_Nov%C3%A9_Z%C3%A1mky.svg.png" height="20" alt="Nové Zámky"></a></td><td><a href="https://nzkab.dawinci.sk">Knižnica Antona Bernoláka, Nové Zámky</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7b/Coat_of_Arms_of_Levice.svg/120px-Coat_of_Arms_of_Levice.svg.png" height="20" alt="Levice"></a></td><td><a href="https://tklv.dawinci.sk">Tekovská knižnica, Levice</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg/120px-Coat_of_Arms_of_Topo%C4%BE%C4%8Dany.svg.png" height="20" alt="Topoľčany"></a></td><td><a href="https://topolcany.dawinci.sk">Tribečská knižnica, Topoľčany</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Žilinský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C5%BDilina.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c3/Coat_of_Arms_of_%C5%BDilina.svg/120px-Coat_of_Arms_of_%C5%BDilina.svg.png" height="20" alt="Žilina"></a></td><td><a href="https://zsk.tritius.sk">Krajská knižnica v Žiline</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_%C4%8Cadca.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/79/Coat_of_Arms_of_%C4%8Cadca.svg/120px-Coat_of_Arms_of_%C4%8Cadca.svg.png" height="20" alt="Čadca"></a></td><td><a href="https://zsk.tritius.sk/library/cadca">Kysucká knižnica v Čadci</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/76/Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg/120px-Coat_of_Arms_of_Doln%C3%BD_Kub%C3%ADn.svg.png" height="20" alt="Dolný Kubín"></a></td><td><a href="https://zsk.tritius.sk/library/dolnykubin">Oravská knižnica, Dolný Kubín</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ru%C5%BEomberok.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b9/Coat_of_Arms_of_Ru%C5%BEomberok.svg/120px-Coat_of_Arms_of_Ru%C5%BEomberok.svg.png" height="20" alt="Ružomberok"></a></td><td><a href="https://ruzomberok.tritius.sk">Mestská knižnica Ružomberok</a></td><td>Tritius</td><td align="center">⬇️ download only</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Banskobystrický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg/120px-Coat_of_Arms_of_Bansk%C3%A1_Bystrica.svg.png" height="20" alt="Banská Bystrica"></a></td><td><a href="https://vkmk.dawinci.sk">Verejná knižnica Mikuláša Kováča, Banská Bystrica</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Zvolen.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Zvolen.svg/120px-Coat_of_Arms_of_Zvolen.svg.png" height="20" alt="Zvolen"></a></td><td><a href="https://catalog.kskls.sk">Krajská knižnica Ľudovíta Štúra, Zvolen</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Lu%C4%8Denec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/8/89/Coat_of_Arms_of_Lu%C4%8Denec.svg/120px-Coat_of_Arms_of_Lu%C4%8Denec.svg.png" height="20" alt="Lučenec"></a></td><td><a href="https://nklc.dawinci.sk">Novohradská knižnica, Lučenec</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fd/Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg/120px-Coat_of_Arms_of_Rimavsk%C3%A1_Sobota.svg.png" height="20" alt="Rimavská Sobota"></a></td><td><a href="https://opac.kmh.sk">Knižnica Mateja Hrebendu, Rimavská Sobota</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg/120px-Coat_of_Arms_of_Ve%C4%BEk%C3%BD_Krt%C3%AD%C5%A1.svg.png" height="20" alt="Veľký Krtíš"></a></td><td><a href="https://katalog.hnk-vk.sk">Hontiansko-novohradská knižnica A. H. Škultétyho, Veľký Krtíš</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5b/Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg/120px-Coa_Slovakia_Town_K%C3%B6rm%C3%B6cb%C3%A1nya.svg.png" height="20" alt="Kremnica"></a></td><td><a href="https://katalog.kjkk.sk">Knižnica Jána Kollára, Kremnica</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Prešovský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Pre%C5%A1ov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4c/Coat_of_Arms_of_Pre%C5%A1ov.svg/120px-Coat_of_Arms_of_Pre%C5%A1ov.svg.png" height="20" alt="Prešov"></a></td><td><a href="https://kpoh.dawinci.sk">Krajská knižnica P. O. Hviezdoslava, Prešov</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Poprad.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/9b/Coat_of_Arms_of_Poprad.svg/120px-Coat_of_Arms_of_Poprad.svg.png" height="20" alt="Poprad"></a></td><td><a href="https://pppk.dawinci.sk">Podtatranská knižnica, Poprad</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Bardejov.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/de/Coat_of_Arms_of_Bardejov.svg/120px-Coat_of_Arms_of_Bardejov.svg.png" height="20" alt="Bardejov"></a></td><td><a href="https://bjkdg.dawinci.sk">Okresná knižnica Dávida Gutgesela, Bardejov</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Levo%C4%8Da.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1c/Coat_of_Arms_of_Levo%C4%8Da.svg/120px-Coat_of_Arms_of_Levo%C4%8Da.svg.png" height="20" alt="Levoča"></a></td><td><a href="https://levoca.dawinci.sk">Knižnica Jána Henkela, Levoča</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Humenn%C3%A9.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/00/Coat_of_arms_of_Humenn%C3%A9.png/120px-Coat_of_arms_of_Humenn%C3%A9.png" height="20" alt="Humenné"></a></td><td><a href="https://hevk.dawinci.sk">Vihorlatská knižnica, Humenné</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg/120px-Coat_of_Arms_of_Star%C3%A1_%C4%BDubov%C5%88a.svg.png" height="20" alt="Stará Ľubovňa"></a></td><td><a href="https://sllk.dawinci.sk">Ľubovnianska knižnica, Stará Ľubovňa</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Svidn%C3%ADk.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c7/Coat_of_Arms_of_Svidn%C3%ADk.svg/120px-Coat_of_Arms_of_Svidn%C3%ADk.svg.png" height="20" alt="Svidník"></a></td><td><a href="https://skpk.dawinci.sk">Podduklianska knižnica, Svidník</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/5f/Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg/120px-Coat_of_Arms_of_Vranov_nad_Top%C4%BEou.svg.png" height="20" alt="Vranov nad Topľou"></a></td><td><a href="https://vthk.dawinci.sk">Hornozemplínska knižnica, Vranov nad Topľou</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Košický kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Igl%C3%B3.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d9/Coa_Slovakia_Town_Igl%C3%B3.svg/120px-Coa_Slovakia_Town_Igl%C3%B3.svg.png" height="20" alt="Spišská Nová Ves"></a></td><td><a href="https://snv.tritius.sk">Spišská knižnica, Spišská Nová Ves</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Michalovce.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a5/Coat_of_Arms_of_Michalovce.svg/120px-Coat_of_Arms_of_Michalovce.svg.png" height="20" alt="Michalovce"></a></td><td><a href="https://michalovce.dawinci.sk">Zemplínska knižnica Gorazda Zvonického, Michalovce</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Trebi%C5%A1ov.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/66/Coat_of_arms_of_Trebi%C5%A1ov.png/120px-Coat_of_arms_of_Trebi%C5%A1ov.png" height="20" alt="Trebišov"></a></td><td><a href="https://trebisov.dawinci.sk">Zemplínska knižnica, Trebišov</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f7/Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg/120px-Coa_Slovakia_Town_Ro%C5%BE%C5%88ava.svg.png" height="20" alt="Rožňava"></a></td><td><a href="https://roznava.dawinci.sk">Gemerská knižnica Pavla Dobšinského, Rožňava</a></td><td>DaWinci</td><td align="center">🔍 search</td></tr>
</table>

</details>

### <a href="https://commons.wikimedia.org/wiki/File:Flag_of_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cb/Flag_of_the_Czech_Republic.svg/40px-Flag_of_the_Czech_Republic.svg.png" height="18" alt="CZ"></a> Czech libraries

<!-- GitHub strips colours but shades every even row: the empty <tr></tr> keep the regions on even rows and the libraries on odd ones. The &nbsp; in the header keep the coats of arms from shrinking. -->
<details>
<summary>Show the Czech libraries by region</summary>

<table>
<tr><th>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</th><th align="left">Library</th><th align="left">System</th><th>Tested</th></tr>
<tr><td colspan="4" align="left" height="40"><b>Celá ČR (whole Czech Republic)</b></td></tr>
<tr><td></td><td><a href="https://www.knihovny.cz">Knihovny.cz (portal of Czech libraries)</a></td><td>portal</td><td align="center">🌐 <a href="https://www.knihovny.cz">borrow on the web</a></td></tr>
<tr><td colspan="4" align="left" height="40"><b>Hlavní město Praha</b></td></tr>
<tr><td></td><td><a href="https://knv.tritius.cz">Knihovna na Vinohradech, Praha</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/brezineves">Místní knihovna Praha-Březiněves</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/dchabry">Místní knihovna Praha-Dolní Chabry</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/hpocernice">Místní knihovna Praha-Horní Počernice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/kbely">Místní knihovna Praha-Kbely</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/kolovraty">Místní knihovna Praha-Kolovraty</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/letnany">Místní knihovna Praha-Letňany</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://raks.mlp.cz/library/radotin">Místní knihovna Praha-Radotín</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Jihočeský kraj</b></td></tr>
<tr><td></td><td><a href="https://blatna.tritius.cz">Městská knihovna Blatná</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/ef/Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg/120px-Coat_of_arms_of_%C4%8Cesk%C3%A9_Bud%C4%9Bjovice.svg.png" height="20" alt="České Budějovice"></a></td><td><a href="https://katalog.cbvk.cz/arl-cbvk">Jihočeská vědecká knihovna v Českých Budějovicích</a></td><td>ARL</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a7/CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg/120px-CZ_%C4%8Cesk%C3%BD_Krumlov_COA.svg.png" height="20" alt="Český Krumlov"></a></td><td><a href="https://ckrumlov.tritius.cz">Městská knihovna v Českém Krumlově</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mkdac.cz">Městská knihovna Dačice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jh.tritius.cz">Městská knihovna Jindřichův Hradec</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kardasova-recice.tritius.cz">Městská knihovna Kardašova Řečice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Milevsko_znak.png"><img src="https://upload.wikimedia.org/wikipedia/commons/2/24/Milevsko_znak.png" height="20" alt="Milevsko"></a></td><td><a href="https://katalog.knihmil.cz">Městská knihovna Milevsko</a></td><td>Koha</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jh.tritius.cz/library/novabystrice">Městská knihovna Nová Bystřice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knih-pi.cz">Městská knihovna Písek</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/sobeslav">Městská knihovna Soběslav</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/veselinl">Městská knihovna Veselí nad Lužnicí</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_Vimperk.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/90/CoA_Vimperk.png/120px-CoA_Vimperk.png" height="20" alt="Vimperk"></a></td><td><a href="https://vimperk.tritius.cz">Městská knihovna Vimperk</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://volary.knihovny.net">Knihovna Volary</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Volyn%C4%9B_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/98/Volyn%C4%9B_CoA.svg/120px-Volyn%C4%9B_CoA.svg.png" height="20" alt="Volyně"></a></td><td><a href="https://volyne.tritius.cz">Městská knihovna Volyně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/ckyne">Obecní knihovna Čkyně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/husinec">Obecní knihovna Husinec</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/lhenice">Obecní knihovna Lhenice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Vsemyslice_znak.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/15/Vsemyslice_znak.gif/120px-Vsemyslice_znak.gif" height="20" alt="Všemyslice"></a></td><td><a href="https://neznasov.knihovnybudejovicka.cz/arl-reg">Obecní knihovna Neznašov</a></td><td>ARL</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jck.tritius.cz/library/stachy">Obecní knihovna Stachy</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/vacov">Obecní knihovna Vacov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prachatice.tritius.cz/library/zdikov">Obecní knihovna ve Zdíkově</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Jihomoravský kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Brno_%28znak%29.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/32/Brno_%28znak%29.svg/120px-Brno_%28znak%29.svg.png" height="20" alt="Brno"></a></td><td><a href="https://katalog.kjm.cz/arl-kjm">Knihovna Jiřího Mahena v Brně</a></td><td>ARL</td><td align="center">🌐 <a href="https://katalog.kjm.cz/arl-kjm">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz">Městská knihovna Hodonín</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hustopece.tritius.cz">Městská knihovna Hustopeče</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz">Městská knihovna Kuřim</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://mikulov.tritius.cz">Městská knihovna Mikulov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://modrice.tritius.cz">Městská knihovna Modřice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/b/b6/Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg/120px-Coat_of_Arms_of_Moravsk%C3%BD_Krumlov.jpg" height="20" alt="Moravský Krumlov"></a></td><td><a href="https://mkrumlov.tritius.cz">Městská knihovna Moravský Krumlov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.rousinov.cz">Městská knihovna Rousínov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://www.library.sk/arl-vy-p3">Městská knihovna ve Slavkově u Brna</a></td><td>ARL</td><td align="center">🌐 <a href="https://www.library.sk/arl-vy-p3">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://slapanice.tritius.cz">Městská knihovna Šlapanice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnatisnov.cz">Městská knihovna Tišnov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/ujezdubrna">Městská Jiráskova knihovna Újezd u Brna</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Vy%C5%A1kova.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d1/Znak_m%C4%9Bsta_Vy%C5%A1kova.svg/120px-Znak_m%C4%9Bsta_Vy%C5%A1kova.svg.png" height="20" alt="Vyškov"></a></td><td><a href="https://www.library.sk/arl-vy">Knihovna Karla Dvořáčka, Vyškov</a></td><td>ARL</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz">Městská knihovna Znojmo</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/zdanice">Městská knihovna Ždánice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/blazovice">Obecní knihovna Blažovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/branisovice">Obecní knihovna Branišovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/dobrinsko">Místní knihovna Dobřínsko</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/dolnibojanovice">Obecní knihovna Dolní Bojanovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/hrusovany">Místní knihovna Hrušovany u Brna</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/hysly">Obecní knihovna Hýsly</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/kanice">Obecní knihovna Kanice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/lelekovice">Obecní knihovna Lelekovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/lipov">Obecní knihovna Lipov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/litobratrice">Místní knihovna Litobratřice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/louka">Obecní knihovna Louka</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.lysice.cz">Obecní knihovna Lysice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/medlice">Knihovna Medlice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovna-mokra.cz">Obecní knihovna Mokrá</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/mutenice">Místní knihovna Mutěnice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/ostopovice">Obecní knihovna Ostopovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/popuvky">Obecní knihovna Popůvky</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/preskace">Místní knihovna v Přeskačích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/pribram">Obecní knihovna Příbram na Moravě</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/radejov">Obecní knihovna Radějov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jmk.tritius.cz/library/ratiskovice">Obecní knihovna Ratíškovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jmk.tritius.cz/library/rohatec">Obecní knihovna Rohatec</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/rozdrojovice">Obecní knihovna v Rozdrojovicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jmk.tritius.cz/library/strelice">Obecní knihovna Střelice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/svatoborice">Místní knihovna Svatobořice-Mistřín</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mestys-svitavka.cz">Obecní knihovna Svitávka</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/sardice">Obecní knihovna Šardice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://baze.knihovnazn.cz/library/satov">Obecní knihovna Šatov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/serkovice">Obecní knihovna Šerkovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/troubsko">Obecní knihovna Poděbrad Troubsko</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://hodonin.tritius.cz/library/uhrice">Místní knihovna Uhřice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kurim.tritius.cz/library/zbraslav">Obecní knihovna Zbraslav</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Karlovarský kraj</b></td></tr>
<tr><td></td><td><a href="https://bochov.tritius.cz">Městská knihovna a infocentrum Bochov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mu-brezova.cz">Městská knihovna Březová</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnafl.tritius.cz">Městská knihovna Františkovy Lázně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnachodov.cz">Městská knihovna Chodov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td><a href="https://katalog.knihovnakv.cz">Krajská knihovna Karlovy Vary</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Karlovy_Vary_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/e/e2/Karlovy_Vary_COA.svg/120px-Karlovy_Vary_COA.svg.png" height="20" alt="Karlovy Vary"></a></td><td><a href="https://mkkv.tritius.cz">Městská knihovna Karlovy Vary</a></td><td>Tritius</td><td align="center">⬇️ download only</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Kraj Vysočina</b></td></tr>
<tr><td></td><td><a href="https://brtnice.tritius.cz">Městská knihovna Brtnice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/6d/Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png/120px-Havl%C3%AD%C4%8Dk%C5%AFv_Brod_znak.png" height="20" alt="Havlíčkův Brod"></a></td><td><a href="https://tritius.kkvysociny.cz">Krajská knihovna Vysočiny, Havlíčkův Brod</a></td><td>Tritius</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkv.tritius.cz/library/hrotovice">Městská knihovna Hrotovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://humpolec.tritius.cz">Městská knihovna Humpolec</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chotebor.tritius.cz">Knihovna Ignáta Herrmanna, Chotěboř</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://jaromericenr.tritius.cz">Městská knihovna Jaroměřice nad Rokytnou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihled.cz">Městská knihovna Ledeč nad Sázavou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://mbud.tritius.cz">Městská knihovna Moravské Budějovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.mks-namest.cz">Městská knihovna Náměšť nad Oslavou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pacov.tritius.cz">Městská knihovna Pacov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pelhrimov.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/Pelhrimov.gif/120px-Pelhrimov.gif" height="20" alt="Pelhřimov"></a></td><td><a href="https://tritius.knih-pe.cz">Městská knihovna Pelhřimov</a></td><td>Tritius</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Telc_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/2/20/Telc_CoA.png/120px-Telc_CoA.png" height="20" alt="Telč"></a></td><td><a href="https://mktelc.tritius.cz">Městská knihovna Telč</a></td><td>Tritius</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Trebic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/c5/CoA_of_Trebic.svg/120px-CoA_of_Trebic.svg.png" height="20" alt="Třebíč"></a></td><td><a href="https://trebic.tritius.cz">Městská knihovna v Třebíči</a></td><td>Tritius</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnabites.cz">Městská knihovna Velká Bíteš</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://velkemezirici.tritius.cz">Městská knihovna Velké Meziříčí</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Královéhradecký kraj</b></td></tr>
<tr><td></td><td><a href="https://knihovnack.tritius.cz">Knihovna Břetislava Kafky, Červený Kostelec</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://ceskaskalice.tritius.cz">Knihovna Barunky Panklové, Česká Skalice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Dobru%C5%A1ka_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/57/Dobru%C5%A1ka_CoA_CZ.svg/120px-Dobru%C5%A1ka_CoA_CZ.svg.png" height="20" alt="Dobruška"></a></td><td><a href="https://dobruska.tritius.cz">Městská knihovna Dobruška</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kmhk.tritius.cz">Knihovna města Hradce Králové</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:N%C3%A1chod_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/62/N%C3%A1chod_CoA_CZ.svg/120px-N%C3%A1chod_CoA_CZ.svg.png" height="20" alt="Náchod"></a></td><td><a href="https://nachod.tritius.cz">Knihovna Náchod</a></td><td>Tritius</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://rychnov.tritius.cz/library/opocno">Městská knihovna Opočno</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://svobodanup.tritius.cz/library/svoboda">Městská knihovna Svoboda nad Úpou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://trutnov.tritius.cz">Městská knihovna Trutnov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://trebechovice.tritius.cz">Heldova městská knihovna Třebechovice pod Orebem</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://vrchlabi.tritius.cz">Městská knihovna Vrchlabí</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://vck.tritius.cz/library/zacler">Městská knihovna v Žacléři</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://trutnov.tritius.cz/library/batnovice">Obecní knihovna Batňovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Liberecký kraj</b></td></tr>
<tr><td></td><td><a href="https://cvikov.tritius.cz">Městská knihovna ve Cvikově</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovna-cl.cz">Městská knihovna Česká Lípa</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/jablonecko">Městská knihovna Jablonec nad Jizerou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Jilemnice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d8/Jilemnice_CoA_CZ.svg/120px-Jilemnice_CoA_CZ.svg.png" height="20" alt="Jilemnice"></a></td><td><a href="https://jilemnice.tritius.cz">Městská knihovna Jaroslava Havlíčka, Jilemnice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kamsenov.tritius.cz">Městská knihovna Kamenický Šenov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_Liberec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/01/Znak_Liberec.svg/120px-Znak_Liberec.svg.png" height="20" alt="Liberec"></a></td><td><a href="https://ipac.kvkli.cz/arl-li">Krajská vědecká knihovna v Liberci</a></td><td>ARL</td><td align="center">🌐 <a href="https://ipac.kvkli.cz/arl-li">borrow on the web</a></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nov%C3%BD_Bor_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/38/Nov%C3%BD_Bor_CoA_CZ.svg/120px-Nov%C3%BD_Bor_CoA_CZ.svg.png" height="20" alt="Nový Bor"></a></td><td><a href="https://novybor.tritius.cz">Knihovna Vladislava Jindry, Nový Bor</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/rokytnice">Městská knihovna Rokytnice nad Jizerou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz">Městská knihovna Semily</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovna-cl.cz/library/strazpr">Městská knihovna Stráž pod Ralskem</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://lck.tritius.cz/library/tanvald">Městská knihovna Tanvald</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/vysoke">Městská knihovna Vysoké nad Jizerou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/kostalov">Obecní knihovna v Košťálově</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://oldrichov.kniholib.cz/arl-lir">Obecní knihovna Oldřichov v Hájích</a></td><td>ARL</td><td align="center">🌐 <a href="https://oldrichov.kniholib.cz/arl-lir">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/ponikla">Místní knihovna Poniklá</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/slana">Místní knihovna ve Slané</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://svijany.kniholib.cz/arl-lir">Místní knihovna ve Svijanech</a></td><td>ARL</td><td align="center">🌐 <a href="https://svijany.kniholib.cz/arl-lir">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/tatobity">Obecní knihovna v Tatobitech</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://semily.tritius.cz/library/valterice">Místní knihovna ve Valteřicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Moravskoslezský kraj</b></td></tr>
<tr><td></td><td><a href="https://bilovec.tritius.cz">Městská knihovna Bílovec</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Cesky_Tesin_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/d/d2/Cesky_Tesin_CoA.png/120px-Cesky_Tesin_CoA.png" height="20" alt="Český Těšín"></a></td><td><a href="https://ceskytesin.tritius.cz">Městská knihovna Český Těšín</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://fmi.tritius.cz">Městská knihovna Frýdek-Místek</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://klimkovice.tritius.cz">Městská knihovna Klimkovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://koprivnice.tritius.cz">Městská knihovna Kopřivnice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnanj.tritius.cz">Městská knihovna Nový Jičín</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Opava_CoA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f4/Opava_CoA.svg/120px-Opava_CoA.svg.png" height="20" alt="Opava"></a></td><td><a href="https://kpbo.tritius.cz">Knihovna Petra Bezruče v Opavě</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://orlova.tritius.cz">Městská knihovna Orlová</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Ostrava_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/a/a1/Ostrava_CoA_CZ.svg/120px-Ostrava_CoA_CZ.svg.png" height="20" alt="Ostrava"></a></td><td><a href="https://tritius.kmo.cz">Knihovna města Ostravy</a></td><td>Tritius</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribor.tritius.cz">Městská knihovna Příbor</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://studenka.tritius.cz">Městská knihovna Studénka</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://senov.tritius.cz">Knihovna a Šenovské muzeum, Šenov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_T%C5%99inec.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1f/Coat_of_arms_of_T%C5%99inec.svg/120px-Coat_of_arms_of_T%C5%99inec.svg.png" height="20" alt="Třinec"></a></td><td><a href="https://tritius.knihovnatrinec.cz">Knihovna Třinec</a></td><td>Tritius</td><td align="center">✅</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://smk.tritius.cz/library/vitkov">Městská knihovna Vítkov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://smk.tritius.cz/library/bolatice">Místní knihovna Bolatice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://holasovice.tritius.cz">Místní knihovna Pavla Křížkovského Holasovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnanj.tritius.cz/library/vresina">Obecní knihovna Vřesina</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Olomoucký kraj</b></td></tr>
<tr><td></td><td><a href="https://lipnik.tritius.cz">Městská knihovna Lipník nad Bečvou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Litovel.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/fa/Znak_m%C4%9Bsta_Litovel.png/120px-Znak_m%C4%9Bsta_Litovel.png" height="20" alt="Litovel"></a></td><td><a href="https://litovel.tritius.cz">Městská knihovna Litovel</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/5/53/Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg/120px-Coat_of_arms_of_Olomouc%2C_city_in_the_Czech_Republic.svg.png" height="20" alt="Olomouc"></a></td><td><a href="https://tritius.kmol.cz">Knihovna města Olomouce</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnaprerov.cz">Městská knihovna v Přerově</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sternberk.tritius.cz">Městská knihovna Šternberk</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/belkovice">Obecní knihovna Bělkovice-Lašťany</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/bystrocice">Obecní knihovna Bystročice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Grygov">Knihovna Grygov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Hlubocky">Obecní knihovna Hlubočky</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Hlusovice">Místní knihovna Hlušovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Charvaty">Obecní knihovna Charváty</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/kokory">Obecní knihovna Kokory</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/lutin">Obecní knihovna Lutín</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Mrsklesy">Obecní knihovna Mrsklesy</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Stepanov">Knihovna Štěpánov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/tesetice">Místní knihovna Těšetice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Trsice">Místní knihovna Tršice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://regionol.tritius.kmol.cz/library/Tynec">Místní knihovna Velký Týnec</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://vsechovice.tritius.cz">Místní knihovna Všechovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Pardubický kraj</b></td></tr>
<tr><td></td><td><a href="https://tritius.booksy.cz/library/brezova">Městská knihovna Březová nad Svitavou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Pardubice_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/0e/Pardubice_CoA_CZ.svg/120px-Pardubice_CoA_CZ.svg.png" height="20" alt="Pardubice"></a></td><td><a href="https://kkpce.tritius.cz">Krajská knihovna v Pardubicích</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://prelouc.tritius.cz">Městská knihovna Přelouč</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.booksy.cz">Městská knihovna ve Svitavách</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/choltice">Knihovna městyse Choltice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovna.jevicko.cz/library/Jaromerice">Obecní knihovna Jaroměřice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/moravany">Obecní knihovna Moravany</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/opatovicenl">Obecní knihovna Opatovice nad Labem</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kkpce.tritius.cz/library/recany">Obecní knihovna Řečany nad Labem</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Plzeňský kraj</b></td></tr>
<tr><td></td><td><a href="https://blovice.tritius.cz">Městská knihovna Blovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://domazlice.tritius.cz">Městská knihovna B. Němcové, Domažlice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://horazdovice.tritius.cz">Městská knihovna Horažďovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/9/91/Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif/120px-Znak_m%C4%9Bsta_Horn%C3%AD_B%C5%99%C3%ADza.gif" height="20" alt="Horní Bříza"></a></td><td><a href="https://hornibriza.tritius.cz">Městská knihovna Horní Bříza</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.kaznejov.cz">Městská knihovna Kaznějov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://klatovy.tritius.cz">Městská knihovna Klatovy</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnakralovice.cz">Městská knihovna v Kralovicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.plzen.eu">Knihovna města Plzně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://blovice.tritius.cz/library/spaleneporici">Městská knihovna Spálené Poříčí</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://susice.tritius.cz">Městská knihovna Sušice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://horazdovice.tritius.cz/library/hejna">Místní knihovna Hejná</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://plk.tritius.cz/library/zihle">Obecní knihovna Žihle</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Středočeský kraj</b></td></tr>
<tr><td></td><td><a href="https://benesov.tritius.cz">Městská knihovna Benešov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://brandysnl.tritius.cz">Knihovna E. Petišky, Brandýs nad Labem</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://online.knihovnacaslav.cz">Městská knihovna Čáslav</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://celakovice.tritius.cz">Městská knihovna Čelákovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://dobris.tritius.cz">Městská knihovna Dobříš</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://horovice.tritius.cz">Knihovna Ivana Slavíka, Hořovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td><a href="https://mkkl.tritius.cz">Městská knihovna Kladno</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kladno_CoA.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/f0/Kladno_CoA.png/120px-Kladno_CoA.png" height="20" alt="Kladno"></a></td><td><a href="https://ipac.svkkl.cz/arl-kl">Středočeská vědecká knihovna v Kladně</a></td><td>ARL</td><td align="center">🌐 <a href="https://ipac.svkkl.cz/arl-kl">borrow on the web</a></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovna-klecany.cz">Městská knihovna Klecany</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Kol%C3%ADn.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/12/Kol%C3%ADn.svg/120px-Kol%C3%ADn.svg.png" height="20" alt="Kolín"></a></td><td><a href="https://kolin.tritius.cz">Městská knihovna Kolín</a></td><td>Tritius</td><td align="center">⬇️ download only</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kralupy.tritius.cz">Městská knihovna Kralupy nad Vltavou</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz">Knihovna Kutná Hora</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:M%C4%9Bln%C3%ADk_CoA_CZ.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7f/M%C4%9Bln%C3%ADk_CoA_CZ.svg/120px-M%C4%9Bln%C3%ADk_CoA_CZ.svg.png" height="20" alt="Mělník"></a></td><td><a href="https://melnik.tritius.cz">Městská knihovna Mělník</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://milovice.tritius.cz">Městská knihovna Milovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.mnisek.cz">Městská knihovna Mníšek pod Brdy</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Nymburk_CoA_CZ.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/10/Nymburk_CoA_CZ.jpg/120px-Nymburk_CoA_CZ.jpg" height="20" alt="Nymburk"></a></td><td><a href="https://tritius.knihovnanymburk.cz">Městská knihovna Nymburk</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3c/Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif/120px-Znak_m%C4%9Bsta_Pod%C4%9Bbrady.gif" height="20" alt="Poděbrady"></a></td><td><a href="https://tritius.knihovnapodebrady.cz">Městská knihovna Poděbrady</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz">Knihovna Jana Drdy, Příbram</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://ic.tremsinsko.cz">Městská knihovna Rožmitál pod Třemšínem</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius-knihovna.ricany.cz">Husova knihovna Říčany</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CZE_Sedl%C4%8Dany_COA.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/3b/CZE_Sedl%C4%8Dany_COA.svg/120px-CZE_Sedl%C4%8Dany_COA.svg.png" height="20" alt="Sedlčany"></a></td><td><a href="https://sedlcany.tritius.cz">Městská knihovna Sedlčany</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/budimerice">Obecní knihovna v Budiměřicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://benesov.tritius.cz/library/cercany">Obecní knihovna Čerčany</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/davle">Místní knihovna Davle</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz/library/dbrezany">Obecní knihovna Dolní Břežany</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz/library/hradistko">Obecní knihovna Hradištko</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/kamenice">Kulturní centrum Kamenice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/mcely">Obecní lidová knihovna Mcely</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/nelahozeves">Místní knihovna Nelahozeves</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://sck.tritius.cz/library/psary">Obecní knihovna Psáry</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/ratenice">Obecní knihovna Ratenice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/sibrina">Obecní knihovna Sibřina</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://pribram.tritius.cz/library/suchomasty">Obecní knihovna Suchomasty</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/velkyosek">Obecní knihovna Velký Osek</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kutnahora.tritius.cz/library/veltruby">Obecní knihovna Veltruby</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Ústecký kraj</b></td></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:B%C3%ADlina_m%C4%9Bsto_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/c/cd/B%C3%ADlina_m%C4%9Bsto_znak.png/120px-B%C3%ADlina_m%C4%9Bsto_znak.png" height="20" alt="Bílina"></a></td><td><a href="https://tritius.knihovnabilina.cz">Městská knihovna Bílina</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7e/Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg/120px-Coat_of_arms_of_D%C4%9B%C4%8D%C3%ADn.jpg" height="20" alt="Děčín"></a></td><td><a href="https://decin.tritius.cz">Městská knihovna Děčín</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/chabarovice">Městská knihovna Chabařovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/chlumec">Městská knihovna Chlumec</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:ChomutovCoA.PNG"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/1/1e/ChomutovCoA.PNG/120px-ChomutovCoA.PNG" height="20" alt="Chomutov"></a></td><td><a href="https://chomutovskaknihovna.tritius.cz">Chomutovská knihovna</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:J%C3%ADlov%C3%A9_Herb.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/6/65/J%C3%ADlov%C3%A9_Herb.svg/120px-J%C3%ADlov%C3%A9_Herb.svg.png" height="20" alt="Jílové"></a></td><td><a href="https://jilove.tritius.cz">Městská knihovna Jílové</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.knihovnakadan.cz">Městská knihovna Kadaň</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://usk.tritius.cz/library/libochovice">Městská knihovna Libochovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:Most_CoA.gif"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/3/33/Most_CoA.gif/120px-Most_CoA.gif" height="20" alt="Most"></a></td><td><a href="https://most.tritius.cz">Městská knihovna Most</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://rumburk.tritius.cz">Městská knihovna Rumburk</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_Teplice.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/0/08/CoA_of_Teplice.svg/120px-CoA_of_Teplice.svg.png" height="20" alt="Teplice"></a></td><td><a href="https://tritius.knihovna-teplice.cz">Regionální knihovna Teplice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/trmice">Městská knihovna Trmice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/f/ff/CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg/120px-CoA_of_%C3%9Ast%C3%AD_nad_Labem.svg.png" height="20" alt="Ústí nad Labem"></a></td><td><a href="https://tritius.knihovnauk.cz">Knihovna Ústeckého kraje, Ústí nad Labem</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vejprty">Městská knihovna Vejprty</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/bilence">Obecní knihovna Bílence</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/blatno">Obecní knihovna v Blatně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/bolebor">Obecní knihovna Boleboř</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/brezno">Místní veřejná knihovna Březno</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/cernovice">Obecní knihovna Černovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/sebestian">Obecní knihovna Hora Svatého Šebestiána</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/chbany">Obecní knihovna ve Chbanech</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/kalek">Obecní knihovna v Kalku</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/kovarska">Obecní knihovna Kovářská</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/hamry">Obecní knihovna v Kryštofových Hamrech</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/krimov">Obecní knihovna v Křimově</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/libedice">Obecní knihovna v Libědicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/malebrezno">Místní knihovna v Malém Březně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/malecov">Místní knihovna Malečov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/malkov">Místní veřejná knihovna Málkov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/mastov">Obecní knihovna v Mašťově</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/medenec">Místní lidová knihovna Měděnec</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/misto">Obecní knihovna v Místě</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/okounov">Obecní knihovna v Okounově</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/perstejn">Obecní knihovna v Perštejně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/pesvice">Obecní knihovna Pesvice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/petipsy">Obecní lidová knihovna v Pětipsech</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/petrovice">Místní knihovna v Petrovicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/podlesice">Obecní knihovna v Podlesicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/povrly">Obecní knihovna v Povrlech</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/prestanov">Obecní knihovna v Přestanově</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/racetice">Obecní knihovna v Račeticích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/radonice">Obecní knihovna Radonice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/rehlovice">Veřejná knihovna Řehlovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/sporice">Obecní knihovna v obci Spořice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/strupcice">Obecní knihovna ve Strupčicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/telnice">Obecní knihovna Telnice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/tisa">Obecní knihovna v Tisé</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/udlice">Obecní knihovna v Údlicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/velkebrezno">Obecní knihovna ve Velkém Březně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://katalog.knihovnauk.cz/library/velkechvojno">Obecní knihovna ve Velkém Chvojně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vilemov">Obecní knihovna Vilémov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vrskman">Místní veřejná knihovna Vrskmaň</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vsehrdy">Obecní knihovna ve Všehrdech</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vsestudy">Obecní knihovna ve Všestudech</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://chomutovskaknihovna.tritius.cz/library/vysokapec">Obecní knihovna ve Vysoké Peci</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr><td colspan="4" align="left" height="40"><b>Zlínský kraj</b></td></tr>
<tr><td></td><td><a href="https://knihovna.muzeumbojkovska.cz/library/mestskaknihovna">Městská knihovna v Bojkovicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://mkbph.tritius.cz">Městská knihovna Bystřice pod Hostýnem</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.holesov.info">Městská knihovna Holešov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihy.knihovnahulin.cz">Městská knihovna v Hulíně</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://kromeriz.tritius.cz">Knihovna Kroměřížska, Kroměříž</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://morkovice.tritius.cz">Městská knihovna v Morkovicích</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td align="center"><a href="https://commons.wikimedia.org/wiki/File:UH_znak.png"><img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/4/4d/UH_znak.png/120px-UH_znak.png" height="20" alt="Uherské Hradiště"></a></td><td><a href="https://knihovnabbb.tritius.cz">Knihovna BBB, Uherské Hradiště</a></td><td>Tritius</td><td align="center"></td></tr>
<tr></tr>
<tr><td></td><td><a href="https://tritius.ub.cz">Knihovna Františka Kožíka, Uherský Brod</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/borsice">Místní knihovna Boršice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/buchlovice">Místní knihovna Buchlovice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/dolninemci">Místní knihovna Dolní Němčí</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/mistrice">Místní knihovna Mistřice</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/orechov">Místní knihovna Ořechov</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/salas">Místní knihovna Salaš</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/tucapy">Místní lidová knihovna Tučapy</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
<tr></tr>
<tr><td></td><td><a href="https://knihovnabbb.tritius.cz/library/velehrad">Místní knihovna Velehrad</a></td><td>Tritius</td><td align="center">❔ not tried</td></tr>
</table>

</details>

All these libraries are offered right in the menu (by region); for ⬇️ the application opens the search for e-books in the browser of the e-reader, or shows the address with a QR code for a phone. Other libraries with a Tritius catalogue have similar addresses (e.g. `https://tritius.<library>.cz`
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

Mestská knižnica v Bratislave also asks you to agree with the terms of Palmknihy for every e-book. The application
shows them and orders the book only after you tap **Agree and borrow**. When the library refuses the loan (for
example because your card is blocked), you see its reason.

In the other DaWinci libraries the application asks once, after the first book is borrowed and downloaded, whether you will let us know that it works.
**Let us know** shows a QR code and a browser button for a form with the library and reader filled in; the application itself sends nothing.

### Borrowing from ARL libraries

You can search the libraries marked 🌐 (Ružinov, Malacky, Knihovna Jiřího Mahena in Brno, Liberec, Středočeská vědecká knihovna in Kladno, Oldřichov v Hájích, Svijany and Slavkov u Brna) right on the e-reader, but the application cannot borrow there yet:

1. Find the book in Knihovníček. The **Borrow** button shows the address where the book is borrowed with a QR code for a phone and the button **Open in the browser** for the browser of the e-reader.
2. On a phone or computer, log in and confirm the loan. If the book is not shown, find it in the catalogue and choose **Požičať si e-knihu / Půjčit si e-knihu**.
3. In Knihovníček, tap **Download new loans**.

The application does not need the library password here.

**Beta:** no reader with an account in these libraries has tried the direct link to the loan yet. If you have one, tell us in [Issues](../../issues) whether the right book was shown after logging in.

### Searching Knihovny.cz

The portal [Knihovny.cz](https://www.knihovny.cz) searches all participating Czech libraries at once. The application shows only the Palmknihy e-books that some of them lend. It helps when the catalogue of your Czech library does not work in the application:

1. In Settings, choose **City library – catalogue → Knihovny.cz (all Czech libraries)** and find the book. The **Borrow** button shows the address of its page, a QR code for a phone and the button **Open in the browser**.
2. Open it on a phone or computer, choose your library and borrow the book in its catalogue. You have to be its reader and it has to offer the book.
3. In Knihovníček, tap **Download new loans**.

The Czech union catalogue (CASLIN) is not in the application: it lists the collections of libraries, not Palmknihy loans.

### Libraries with a CAPTCHA

Some Tritius catalogues check that you are not a robot before they search (a "Human Verification" page
with a lamp and a slider). A person has to pass it, so Knihovníček itself cannot search or borrow there.
The ARL catalogues of Neznašov and České Budějovice and the catalogue of Milevsko (Koha system) have a similar check ("Making sure you're not a bot!"), which a browser passes by itself.
It still downloads the loans:

1. Choose your library, tap **Search the library** and **Search in the browser**: the results open in the browser of the
   e-reader (not tried on an e-reader yet). Or open the catalogue on a phone or computer, the QR code is on the same screen. Solve the check.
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
- searches Tritius, DaWinci and ARL catalogues and the portal Knihovny.cz only (it cannot borrow in ARL and Knihovny.cz, and there it cannot tell how many e-books you have borrowed),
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
Unpacking of updates: [miniz](https://github.com/richgel999/miniz) (MIT).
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
PocketBook has published no SDK for e-readers with RK3566; an ordinary compiler builds their program, see `cmake/rk3566.cmake`.
A release is made by pushing a `vX.Y.Z` tag. The list of libraries changes without a release, see [docs/kniznice.md](docs/kniznice.md) (in Slovak).

## License

GPL-3.0 (see [LICENSE](LICENSE)).
