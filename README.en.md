# Knihovníček for PocketBook

[Slovensky](README.md) · [Česky](README.cs.md) · **English**

### 📚 Borrow e-books from your library right on your PocketBook. Works with Slovak and Czech libraries!

Borrow e-books from **Slovak and Czech libraries** (via Palmknihy) and have
them on your e-reader with a single tap – no computer, no cable, no copying
files around. Loans are downloaded to the e-reader and open in PocketBook's
own reader.

Knihovníček is a standalone application for **PocketBook** e-readers (firmware 6.x).
It needs no KOReader, server or computer: it talks to Palmknihy directly from the e-reader.
If you use KOReader, there is also the [Knihovníček plugin for KOReader](https://github.com/misko903/knihovnicek.koplugin).

What it does:

- **My loans** – your current Palmknihy loans (with their expiry date; loans ending within 3 days are shown on the main screen); tap a
  book to download, open or delete it,
- **Download new loans** – downloads every e-book you do not have yet,
- **Delete expired books** – deletes the files of loans that have expired,
- **Settings** – Palmknihy login and the folder for books (also on an SD card).

Loading and downloading can be cancelled at any time. The interface is in
Slovak, Czech and English, following the language of the e-reader.

## Installation

1. Download `knihovnicek-pocketbook.zip` from [Releases](../../releases).
2. Connect the e-reader over USB and unzip the archive into the **root** of
   the e-reader (the `applications` folder merges with the existing one). This
   adds `applications/knihovnicek.app` and the folder `applications/knihovnicek/`.
3. Disconnect the e-reader and start **knihovnicek** from **Applications** (after
   the first start and a restart it shows as **Knihovníček** with its icon).
4. On the first start it asks for your Palmknihy e-mail and password and then
   downloads your loans.

On the first start Knihovníček adds itself to the applications menu with its own
icon (among the PocketBook applications; in `system/config/desktop/view.json`, the
original file is kept as `view.json.knihovnicek.bak`). The icon appears after
restarting the e-reader.

## Settings

| Item | Meaning |
| --- | --- |
| Palmknihy e-mail / password | login to your Palmknihy account |
| Folder | where books are downloaded; `Knihovnicek` in the internal memory by default |
| Download new loans at start | after start it connects to Wi-Fi and downloads new loans (on by default) |
| Delete expired books at start | after start it deletes the files of expired loans (off by default) |
| Check for updates automatically | once a day at start it looks for a new version and offers to install it (on by default) |

Changing the folder does not move books you already have – they stay where they
are and can still be opened and deleted from the application.

The data is stored as plain text in `system/config/knihovnicek.cfg`
(the state of loans in `knihovnicek-books.json`). An activity log (please
send it when reporting a problem) is in `system/knihovnicek.log`.

## How to borrow e-books

You can borrow an e-book right on your library's website – Knihovníček then
downloads the loan to your e-reader. Your library's website explains how to
register and borrow e-books (including linking your library account with Palmknihy).

## Limitations

For now the application:

- runs on PocketBooks with firmware 6.x (tested on a PocketBook Verse Pro),
- works with e-books only (audiobooks are skipped),
- cannot search the library catalogue (the [KOReader plugin](https://github.com/misko903/knihovnicek.koplugin) can).

An active loan whose file you delete is hidden until it expires, so it is not
downloaded again.

## Origin and credits

The Palmknihy communication comes from [Neknihy](https://github.com/thalman/neknihy)
by **Tomáš Halman** ([@thalman](https://github.com/thalman)), via the fork
[Neknihy NextGen](https://github.com/misko903/neknihy) and the plugin
[knihovnicek.koplugin](https://github.com/misko903/knihovnicek.koplugin) (author: misko903).

Icons: [Material Design Icons](https://pictogrammers.com/library/mdi/) (Pictogrammers,
Apache 2.0, see `third_party/MDI-LICENSE`). JSON: [cJSON](https://github.com/DaveGamble/cJSON) (MIT).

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
