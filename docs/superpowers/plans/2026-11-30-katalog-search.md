# Vyhľadávanie a požičiavanie z katalógu Tritius – plán implementácie

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** V PocketBook aplikácii vyhľadať e-knihy v katalógu Tritius (ručne zadaná adresa) a požičať ich, aby sa potom stiahli ako bežné výpožičky Palmknihy.

**Architecture:** Port `knihovnicek.koplugin/nk_katalog.lua` do C++. Všetko bez siete (adresa, parsovanie HTML, rozpoznanie odpovedí, texty chýb) je v `src/core/katalog.*` a testuje sa na PC s uloženými stránkami v `tests/fixtures/`. `Http` dostane voliteľné cookies a vypnutie presmerovaní. `src/net/katalog_client.*` robí anti-bot, prihlásenie, hľadanie a požičanie. UI pridá položku na hlavnej obrazovke, obrazovku výsledkov a tri nastavenia.

**Tech Stack:** C++14 (GCC 6.3 z PocketBook SDK), InkView, libcurl, vlastný test runner `tests/test.h`, `python tools/hosttest.py`.

**Spec:** `docs/superpowers/specs/2026-11-30-katalog-search-design.md`

## Global Constraints

- C++14, žiadne nové knižnice. `src/core` nesmie závisieť od siete ani InkView.
- Existujúce volania `Http` (Palmknihy, sťahovanie, aktualizácie) sa správajú presne ako doteraz: predvolene sa nasledujú presmerovania a nepoužívajú sa cookies.
- Heslo, `_csrf`, `AuthToken` ani `JSESSIONID` sa nikdy nezapisujú do `knihovnicek.log`. Na `Http` katalógu sa nikdy nevolá `setDebugFile` (curl verbose vypisuje hlavičky `Cookie`).
- Do logu ide pri prihlásení a požičaní HTTP kód a `Location` bez query stringu (`stripQuery`).
- Veľkosť stránky hľadania je `100`. Oblasť `area` je `701` len pre hostiteľa `katalog.tsk.sk` s kódom `vkmr`, inde `-1`.
- Parametre hľadania (overené na TSK aj v Třinci 2026-11-30): `field=0&q=<q>&area=<a>&allsrc=on&pageSize=100&page=<n>` na `<host><path>/search`.
- Výsledky sa vždy filtrujú: preč audioknihy a záznamy bez odkazu `/eborrow/`.
- Každý nový text je v `src/core/i18n_texts.inc` v EN, CS aj SK (presné znenie nižšie).
- Testy sa spúšťajú z koreňa repozitára (fixtúry sa čítajú cez cestu `tests/fixtures/...`).

## Review Focus

1. Používateľ vloží adresu s medzerou, bez `https://`, s `/search?q=…` za kódom alebo s `http://`. Očakáva sa, že sa uloží čistá adresa `https://host[/library/kód]`. Test: `parse_catalog_url_variants` (Task 1).
2. Vypršaná session pri požičaní (presmerovanie na login): jedno prihlásenie znova a jeden nový pokus, potom chyba. Nikdy „Požičané“. Test: `classify_borrow` (Task 1) a kód v Task 5.
3. *Zrušiť* po odoslaní `request-eborrow`: zobrazí sa „Nie je isté…“, nie „Zrušené“. Pokrýva Task 7, krok 4.
4. Strana bez e-kníh, za ktorou sú ďalšie strany: zobrazí sa riadok „Na tejto strane nie sú e-knihy“ a *Ďalšia strana*, nie „Nič sa nenašlo“. Test: `filter_page_without_ebooks` (Task 2).
5. Starý súbor nastavení bez nových kľúčov sa načíta, nové kľúče prežijú uloženie. Test: `settings_catalog_roundtrip` (Task 3).

---

## Súbory

| Súbor | Zodpovednosť |
| --- | --- |
| `src/core/katalog.h/.cpp` (nový) | adresa katalógu, URL hľadania, form encoding, csrf, bot check, rozpoznanie odpovedí, parsovanie výsledkov, filter, `stripQuery` |
| `src/core/settings.h/.cpp` | kľúče `cat_url`, `cat_user`, `cat_pass` |
| `src/core/view.h/.cpp` | `catalogErrorText` |
| `src/core/i18n_texts.inc` | nové texty |
| `src/net/http.h/.cpp` | cookies, vypnutie presmerovaní, `HttpResponse::location` |
| `src/net/katalog_client.h/.cpp` (nový) | sieťová logika katalógu |
| `src/ui/app.h/.cpp` | položka *Vyhľadať v knižnici*, `Screen::Results`, nastavenia, požičanie |
| `src/ui/icons.h`, `tools/gen_icons.py`, `src/ui/icon_data.inc` | ikona `Search` |
| `tests/test_katalog.cpp` (nový), `tests/fixtures/katalog-*.html` (už v repozitári) | testy |
| `CMakeLists.txt` | `WORKING_DIRECTORY` pre `ktests` |
| `.gitattributes` | `tests/fixtures/** -text` |
| `README.md`, `README.cs.md`, `README.en.md` | sekcia o vyhľadávaní a overené adresy |

Fixtúry (stiahnuté anonymne 2026-11-30, `pageSize=20`):

- `katalog-tsk-search.html`: VKMR, `q=Hrabal`, `area=701`, „z celkom 12“, všetkých 12 sa dá požičať.
- `katalog-trinec-search.html`: Třinec koreň, `q=Viewegh`, `area=-1`, „z celkem 97“, 20 záznamov, požičať sa dá 6: `1910272, 1952983, 1812472, 1842904, 1842923, 1947071`.
- `katalog-tsk-empty.html`: VKMR, nič sa nenašlo.
- `katalog-tsk-home.html` (`<meta name="_csrf">` aj `<input name="_csrf">`, `wd="vkmr"`), `katalog-trinec-home.html` (`<input name="_csrf">`, `wd=""`).

---

### Task 1: Adresa katalógu, požiadavky a rozpoznanie odpovedí (core)

**Files:**
- Create: `src/core/katalog.h`, `src/core/katalog.cpp`, `tests/test_katalog.cpp`
- Modify: `CMakeLists.txt` (`add_test(NAME ktests COMMAND ktests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})`), `.gitattributes` (`tests/fixtures/** -text`)

**Interfaces:**
- Produces (namespace `kn`, `katalog.h`):
  ```cpp
  const int KATALOG_PAGE_SIZE = 100;
  struct CatalogUrl {
      std::string host;  // "https://katalog.tsk.sk" (always https, lower-case host, no trailing /)
      std::string path;  // "/library/vkmr" or "" (catalogue at the root)
      std::string code;  // "vkmr" or "" ; posted as "wd" at login
      std::string text() const { return host + path; }
  };
  bool parseCatalogUrl(const std::string& input, CatalogUrl& out);
  int ebookArea(const CatalogUrl& u);                       // 701 or -1
  std::string urlEncode(const std::string& s);              // RFC 3986 unreserved kept, space -> %20
  std::string formEncode(const std::vector<std::pair<std::string, std::string>>& fields);  // space -> +
  std::string searchUrl(const CatalogUrl& u, const std::string& query, int page);
  std::string findCsrf(const std::string& html);           // "" when none
  bool isBotCheck(const std::string& location);             // contains "i-am-not-a-robot" or "i-am-a-robot"
  std::string stripQuery(const std::string& url);           // "https://h/x?a=b" -> "https://h/x"
  enum class CatResult { Ok, BadLogin, NeedLogin, BotCheck, Unexpected };
  CatResult classifyLogin(long code, const std::string& location);
  CatResult classifyBorrow(long code, const std::string& location);
  ```

- [ ] **Step 1: Write the failing tests** v `tests/test_katalog.cpp`. Pomocník `std::string fixture(const char* name)` načíta `tests/fixtures/<name>` (binárne, `std::ifstream`) a pri chýbajúcom súbore vráti `""` a pridá chybu (`CHECK(false)`).

  ```cpp
  TEST(parse_catalog_url_variants) {
      kn::CatalogUrl u;
      CHECK(kn::parseCatalogUrl("https://katalog.tsk.sk/library/vkmr", u));
      CHECK_EQ(u.host, std::string("https://katalog.tsk.sk"));
      CHECK_EQ(u.path, std::string("/library/vkmr"));
      CHECK_EQ(u.code, std::string("vkmr"));
      CHECK(kn::parseCatalogUrl("  katalog.tsk.sk/library/vkmr/search?q=x  ", u));
      CHECK_EQ(u.text(), std::string("https://katalog.tsk.sk/library/vkmr"));
      CHECK(kn::parseCatalogUrl("http://Tritius.KnihovnaTrinec.cz/", u));
      CHECK_EQ(u.text(), std::string("https://tritius.knihovnatrinec.cz"));
      CHECK_EQ(u.code, std::string(""));
      CHECK(kn::parseCatalogUrl("https://tritius.knihovnatrinec.cz/search?q=a", u));
      CHECK_EQ(u.path, std::string(""));
      CHECK(kn::parseCatalogUrl("https://tritius.knihovnatrinec.cz/library/hradek/", u));
      CHECK_EQ(u.code, std::string("hradek"));
  }
  TEST(parse_catalog_url_invalid) {
      kn::CatalogUrl u;
      CHECK(!kn::parseCatalogUrl("", u));
      CHECK(!kn::parseCatalogUrl("knihy", u));          // no dot in host
      CHECK(!kn::parseCatalogUrl("ftp://a.sk", u));
      CHECK(!kn::parseCatalogUrl("https://a.sk/library/", u));  // empty code
  }
  TEST(ebook_area) {
      kn::CatalogUrl u;
      kn::parseCatalogUrl("katalog.tsk.sk/library/vkmr", u);   CHECK_EQ(kn::ebookArea(u), 701);
      kn::parseCatalogUrl("katalog.tsk.sk/library/gmab", u);   CHECK_EQ(kn::ebookArea(u), -1);
      kn::parseCatalogUrl("tritius.knihovnatrinec.cz", u);    CHECK_EQ(kn::ebookArea(u), -1);
  }
  TEST(search_url) {
      kn::CatalogUrl u;
      kn::parseCatalogUrl("https://tritius.knihovnatrinec.cz", u);
      CHECK_EQ(kn::searchUrl(u, "Mornštajnová a&b", 2),
               std::string("https://tritius.knihovnatrinec.cz/search?field=0&q=Morn%C5%A1tajnov%C3%A1%20a%26b"
                           "&area=-1&allsrc=on&pageSize=100&page=2"));
  }
  TEST(form_encode) {
      CHECK_EQ(kn::formEncode({{"username", "a b@c.sk"}, {"password", "p&=%"}}),
               std::string("username=a+b%40c.sk&password=p%26%3D%25"));
  }
  TEST(find_csrf) {
      CHECK(!kn::findCsrf(fixture("katalog-tsk-home.html")).empty());
      CHECK(!kn::findCsrf(fixture("katalog-trinec-home.html")).empty());
      CHECK_EQ(kn::findCsrf("<meta name=\"_csrf\" content=\"abc\" />"), std::string("abc"));
      CHECK_EQ(kn::findCsrf("<input type=\"hidden\" name=\"_csrf\" value=\"\" />"), std::string(""));
  }
  TEST(bot_check_and_strip) {
      CHECK(kn::isBotCheck("https://h/i-am-not-a-robot?returnUrl=x"));
      CHECK(kn::isBotCheck("/library/vkmr/i-am-a-robot"));
      CHECK(!kn::isBotCheck("https://h/library/vkmr/"));
      CHECK_EQ(kn::stripQuery("https://h/x?search=1&page=2"), std::string("https://h/x"));
  }
  TEST(classify_login) {
      CHECK(kn::classifyLogin(302, "https://h/library/vkmr/") == kn::CatResult::Ok);
      CHECK(kn::classifyLogin(302, "https://h/login?error") == kn::CatResult::BadLogin);
      CHECK(kn::classifyLogin(302, "https://h/?error=bad") == kn::CatResult::BadLogin);
      CHECK(kn::classifyLogin(302, "https://h/i-am-not-a-robot") == kn::CatResult::BotCheck);
      CHECK(kn::classifyLogin(200, "") == kn::CatResult::Unexpected);
  }
  TEST(classify_borrow) {
      CHECK(kn::classifyBorrow(302, "https://h/library/vkmr/eborrow-success?x") == kn::CatResult::Ok);
      CHECK(kn::classifyBorrow(302, "https://h/library/vkmr/login") == kn::CatResult::NeedLogin);
      CHECK(kn::classifyBorrow(302, "https://h/i-am-a-robot") == kn::CatResult::BotCheck);
      CHECK(kn::classifyBorrow(302, "https://h/library/vkmr/eborrow/1?error") == kn::CatResult::Unexpected);
      CHECK(kn::classifyBorrow(200, "") == kn::CatResult::Unexpected);
  }
  ```

- [ ] **Step 2: Run** `python tools/hosttest.py`. Expected: build fails (`katalog.h` not found).

- [ ] **Step 3: Implement `katalog.h/.cpp`** podľa Interfaces. Pravidlá, ktoré testy nepokrývajú úplne:
  - `parseCatalogUrl`: trim; doplní `https://`, ak chýba schéma; `http://` prepíše na `https://`; iná schéma je chyba. Host je po prvé `/`, `?` alebo `#`, zmení sa na malé písmená, musí obsahovať `.` a len `[a-z0-9.-]` (port nie je podporovaný). Ak cesta začína `/library/<kód>`, `code` = kód (`[A-Za-z0-9_-]+`, prázdny je chyba, veľké písmená sa zachovajú, napr. `Obk_bocanovice`), `path` = `/library/<kód>`. Akákoľvek iná cesta sa zahodí (`path` = `""`).
  - `classifyLogin`: kód mimo 301/302/303/307/308 → `Unexpected`; bot check → `BotCheck`; `Location` (malé písmená) obsahuje `login` alebo `error` → `BadLogin`; inak `Ok`.
  - `classifyBorrow`: presmerovanie s `eborrow-success` → `Ok`; bot check → `BotCheck`; `Location` obsahuje `login` → `NeedLogin`; inak `Unexpected`.
  - `findCsrf`: prvé `<input … name="_csrf" value="…">` s neprázdnou hodnotou, inak prvé `<meta name="_csrf" content="…">`. Atribúty v ľubovoľnom poradí (ako `Util.attr`).

- [ ] **Step 4: Run** `python tools/hosttest.py`. Expected: `… tests, 0 failures`.

- [ ] **Step 5: Commit**
  ```bash
  git add src/core/katalog.h src/core/katalog.cpp tests/test_katalog.cpp tests/fixtures CMakeLists.txt .gitattributes
  git commit -m "Katalóg: adresa, požiadavky a rozpoznanie odpovedí Tritius"
  ```

### Task 2: Parsovanie a filter výsledkov (core)

**Files:**
- Modify: `src/core/katalog.h`, `src/core/katalog.cpp`, `tests/test_katalog.cpp`

**Interfaces:**
- Consumes: `KATALOG_PAGE_SIZE` (Task 1).
- Produces:
  ```cpp
  std::string htmlText(const std::string& fragment);  // strip tags, decode entities, collapse whitespace, trim
  struct Work {
      long long workId = 0, palmId = 0;               // palmId 0 = unknown
      std::string title, publishInfo, workType;
      std::vector<std::string> authors, keywords;     // no duplicates, page order
      bool ebook = false, audiobook = false;          // ebook: has an href=".../eborrow/..."
  };
  struct SearchPage { int total = 0; std::vector<Work> works; };
  SearchPage parseSearch(const std::string& html);
  struct SearchResult {
      std::string query;
      int page = 1, pages = 1, total = 0;
      std::vector<Work> works;                        // only borrowable e-books
  };
  SearchResult filterBorrowable(const SearchPage& p, const std::string& query, int page);
  ```

- [ ] **Step 1: Write the failing tests**
  ```cpp
  TEST(html_text) {
      CHECK_EQ(kn::htmlText(" <b>Ka&amp;Ko</b>\n  &#269;&#x161;&nbsp;x &quot;y&quot; "), std::string("Ka&Ko čš x \"y\""));
  }
  TEST(parse_search_tsk) {
      kn::SearchPage p = kn::parseSearch(fixture("katalog-tsk-search.html"));
      CHECK_EQ(p.total, 12);
      CHECK_EQ(p.works.size(), size_t(12));
      const kn::Work* w = nullptr;
      for (const auto& x : p.works) if (x.workId == 1477627) w = &x;
      CHECK(w != nullptr);
      if (w) {
          CHECK_EQ(w->title, std::string("Obsluhoval jsem anglického krále"));
          CHECK_EQ(w->palmId, 386194LL);
          CHECK(w->ebook);
          CHECK(!w->audiobook);
      }
      for (const auto& x : p.works)
          if (x.workId == 1439831) CHECK_EQ(x.authors.size() > 0 ? x.authors[0] : std::string(), std::string("Frejtichová, Jarmila"));
  }
  TEST(parse_search_trinec) {
      kn::SearchPage p = kn::parseSearch(fixture("katalog-trinec-search.html"));
      CHECK_EQ(p.total, 97);
      CHECK_EQ(p.works.size(), size_t(20));
      int ebooks = 0;
      for (const auto& x : p.works) ebooks += x.ebook ? 1 : 0;
      CHECK_EQ(ebooks, 6);
  }
  TEST(parse_search_empty) {
      kn::SearchPage p = kn::parseSearch(fixture("katalog-tsk-empty.html"));
      CHECK_EQ(p.total, 0);
      CHECK(p.works.empty());
  }
  TEST(filter_borrowable_trinec) {
      kn::SearchResult r = kn::filterBorrowable(kn::parseSearch(fixture("katalog-trinec-search.html")), "Viewegh", 1);
      CHECK_EQ(r.works.size(), size_t(6));
      CHECK_EQ(r.works[0].workId, 1910272LL);   // page order kept
      CHECK_EQ(r.pages, 1);                      // 97 records / 100 per page
      CHECK_EQ(r.total, 6);                      // one page: count what is shown
      CHECK_EQ(r.query, std::string("Viewegh"));
  }
  TEST(filter_drops_audiobooks) {
      kn::SearchPage p;
      kn::Work a; a.workId = 1; a.ebook = true; a.audiobook = true;
      kn::Work b; b.workId = 2; b.ebook = true;
      kn::Work c; c.workId = 3;
      p.total = 3; p.works = {a, b, c};
      kn::SearchResult r = kn::filterBorrowable(p, "q", 1);
      CHECK_EQ(r.works.size(), size_t(1));
      CHECK_EQ(r.works[0].workId, 2LL);
  }
  TEST(filter_page_without_ebooks) {
      kn::SearchPage p;
      kn::Work c; c.workId = 3;
      p.total = 250; p.works = {c};
      kn::SearchResult r = kn::filterBorrowable(p, "q", 1);
      CHECK(r.works.empty());
      CHECK_EQ(r.pages, 3);
      CHECK_EQ(r.total, 250);                    // more pages: the catalogue's total
  }
  ```

- [ ] **Step 2: Run** `python tools/hosttest.py`. Expected: build fails (`parseSearch` undeclared).

- [ ] **Step 3: Implement** (očakávané hodnoty v testoch sú z fixtúr; ak sa názov líši len pribalenou zodpovednosťou „/ autor“, ktorú plugin tiež necháva, uprav test podľa správania pluginu, nie parser) ako `Katalog.parseSearch`/`parseRecord`/`isAudio` v `nk_katalog.lua`: záznam začína `<div … data-work-id="N" …>` s triedou `result` a končí pred ďalším. Polia `Title`, `Authors`, `Publish_info`, `Keywords` sú `<div class="…">` segmenty, hodnoty sú v `showitem-content` `<span>`. `workType` je `data-original-title` alebo `title` zo `<span … work-type …>` bez koncového `-` a medzier. `audiobook`: `workType` (alebo kľúčové slovo, keď je typ prázdny) obsahuje `audio` a neobsahuje `vizu` (bez ohľadu na veľkosť písmen). `total` z `.pagination-info` za `celkom`/`celkem`/`of` (číslice s medzerami, bodkami, čiarkami, napr. „26 911“), inak počet záznamov. `filterBorrowable`: `pages = max(1, ceil(total / KATALOG_PAGE_SIZE))`, `total = pages == 1 ? works.size() : p.total`.

- [ ] **Step 4: Run** `python tools/hosttest.py`. Expected: `0 failures`.

- [ ] **Step 5: Commit** `git commit -m "Katalóg: parsovanie výsledkov hľadania a filter e-kníh"` (pridaj zmenené súbory).

### Task 3: Nastavenia, texty a chybové hlásenia (core)

**Files:**
- Modify: `src/core/settings.h/.cpp`, `src/core/i18n_texts.inc`, `src/core/view.h/.cpp`, `tests/test_settings.cpp`, `tests/test_view.cpp`, `tests/test_i18n.cpp`

**Interfaces:**
- Produces:
  ```cpp
  // Settings
  std::string catUrl, catUser, catPassword;   // keys cat_url, cat_user, cat_pass
  std::string catLogin() const;               // catUser, or email when catUser is empty
  bool hasCatLogin() const;                   // !catLogin().empty() && !catPassword.empty()
  // view.h
  std::string catalogErrorText(const std::string& err);
  ```
- Chybové reťazce, ktoré vracia `KatalogClient` (Task 5) a ktoré mapuje `catalogErrorText`:
  `"cat_bad_login"` → `bad_cat_login`, `"cat_bot_check"` → `err_bot_check`, `"cat_borrow"` → `err_borrow`,
  `"cat_no_csrf"` a reťazce začínajúce `"Katalog: "` → `err_catalog`, curl 5/6/7/56 → `err_no_catalog`,
  inak `errorText(err)`.

- [ ] **Step 1: Write the failing tests**
  ```cpp
  // test_settings.cpp
  TEST(settings_catalog_roundtrip) {
      kn::Settings old;
      CHECK(old.parse("email=a@b.sk\npassword=x\n"));      // file from v0.1.2
      CHECK(old.catUrl.empty());
      CHECK_EQ(old.catLogin(), std::string("a@b.sk"));
      CHECK(!old.hasCatLogin());
      old.catUrl = "https://katalog.tsk.sk/library/vkmr";
      old.catUser = "12345";
      old.catPassword = "p=1\n";
      kn::Settings t;
      t.parse(old.serialize());
      CHECK_EQ(t.catUrl, old.catUrl);
      CHECK_EQ(t.catLogin(), std::string("12345"));
      CHECK_EQ(t.catPassword, std::string("p=1\n"));
      CHECK(t.hasCatLogin());
  }
  // test_view.cpp
  TEST(catalog_error_text) {
      kn::setLang("sk");
      CHECK_EQ(kn::catalogErrorText("cat_bad_login"), std::string(kn::T("bad_cat_login")));
      CHECK_EQ(kn::catalogErrorText("Katalog: HTTP 500"), std::string(kn::T("err_catalog")));
      CHECK_EQ(kn::catalogErrorText("curl 6: Could not resolve host"), std::string(kn::T("err_no_catalog")));
      CHECK_EQ(kn::catalogErrorText("curl 28: Timeout"), std::string(kn::T("timeout")));
  }
  // test_i18n.cpp: every new key exists in all three languages (T(key) != key for en, cs, sk)
  TEST(i18n_catalog_keys) { /* loop over the key list below for setLang("en"), ("cs"), ("sk") */ }
  ```

- [ ] **Step 2: Run** `python tools/hosttest.py`. Expected: build fails.

- [ ] **Step 3: Implement** nastavenia (kľúče `cat_url`, `cat_user`, `cat_pass`, rovnaké escapovanie) a `catalogErrorText`. Doplň texty `{key, en, cs, sk}`:

  | key | en | cs | sk |
  | --- | --- | --- | --- |
  | `search` | Search the library | Hledat v knihovně | Vyhľadať v knižnici |
  | `search_title` | Book title or author | Název knihy nebo autor | Názov knihy alebo autor |
  | `searching` | Searching… | Hledám… | Hľadám… |
  | `no_results` | Nothing found | Nic nenalezeno | Nič sa nenašlo |
  | `no_ebooks_page` | No e-books on this page | Na této straně nejsou e-knihy | Na tejto strane nie sú e-knihy |
  | `results` | Results: %d | Výsledků: %d | Výsledkov: %d |
  | `next_page` | Next page › | Další strana › | Ďalšia strana › |
  | `prev_page` | ‹ Previous page | ‹ Předchozí strana | ‹ Predchádzajúca strana |
  | `borrow_q` | Borrow this book?\n%s | Půjčit si tuto knihu?\n%s | Požičať si túto knihu?\n%s |
  | `borrow` | Borrow | Půjčit | Požičať |
  | `borrowing` | Borrowing… | Půjčuji… | Požičiavam… |
  | `borrowed` | Borrowed. Download new loans now? | Vypůjčeno. Stáhnout nové výpůjčky? | Vypožičané. Stiahnuť nové výpožičky? |
  | `borrow_not_yet` | The new loan is not in Palmknihy yet. Try Download new loans in a moment. | Nová výpůjčka se v Palmknihy ještě neobjevila. Zkuste za chvíli Stáhnout nové výpůjčky. | Nová výpožička sa v Palmknihy ešte neobjavila. Skúste o chvíľu Stiahnuť nové výpožičky. |
  | `borrow_unknown` | It is not certain whether the book was borrowed. Check My loans. | Není jisté, zda se kniha půjčila. Podívejte se do Mých výpůjček. | Nie je isté, či sa kniha požičala. Pozrite Moje výpožičky. |
  | `cat_url` | Catalogue address | Adresa katalogu | Adresa katalógu |
  | `cat_user` | Catalogue login | Přihlašovací jméno do katalogu | Prihlasovacie meno do katalógu |
  | `cat_user_default` | (Palmknihy e-mail) | (e-mail Palmknihy) | (e-mail Palmknihy) |
  | `cat_pass` | Catalogue password | Heslo do katalogu | Heslo do katalógu |
  | `no_cat_url` | Set the catalogue address in Settings first. Working addresses are listed in the README on GitHub. | Nejdřív v Nastavení zadejte adresu katalogu. Funkční adresy jsou v README na GitHubu. | Najprv v Nastaveniach zadajte adresu katalógu. Funkčné adresy sú v README na GitHube. |
  | `bad_cat_url` | This is not a catalogue address. Example:\nhttps://katalog.tsk.sk/library/vkmr | Toto není adresa katalogu. Příklad:\nhttps://tritius.knihovnatrinec.cz | Toto nie je adresa katalógu. Príklad:\nhttps://katalog.tsk.sk/library/vkmr |
  | `no_cat_login` | Set the catalogue password in Settings first. | Nejdřív v Nastavení zadejte heslo do katalogu. | Najprv v Nastaveniach zadajte heslo do katalógu. |
  | `bad_cat_login` | Catalogue login failed, check the login and password. | Přihlášení do katalogu se nezdařilo, zkontrolujte jméno a heslo. | Prihlásenie do katalógu zlyhalo, skontrolujte meno a heslo. |
  | `err_bot_check` | The catalogue refused the request (robot check). Try again later. | Katalog požadavek odmítl (kontrola robotů). Zkuste to později. | Katalóg požiadavku odmietol (kontrola robotov). Skúste to neskôr. |
  | `err_catalog` | The library catalogue has a problem, try again later. | Katalog knihovny má problém, zkuste to později. | Katalóg knižnice má problém, skúste to neskôr. |
  | `err_no_catalog` | The catalogue cannot be reached. Check the address and the Wi-Fi connection. | Katalog není dostupný. Zkontrolujte adresu a připojení k Wi-Fi. | Katalóg nie je dostupný. Skontrolujte adresu a pripojenie na Wi-Fi. |
  | `err_borrow` | The catalogue did not accept the loan (already borrowed or the limit is reached?). | Katalog výpůjčku nepřijal (už ji máte nebo je dosažen limit?). | Katalóg výpožičku neprijal (už ju máte alebo je dosiahnutý limit?). |

  Ak niektorý kľúč už v `i18n_texts.inc` je, nepridávaj ho druhýkrát.

- [ ] **Step 4: Run** `python tools/hosttest.py`. Expected: `0 failures`.

- [ ] **Step 5: Commit** `git commit -m "Katalóg: nastavenia, texty a chybové hlásenia"`.

### Task 4: Cookies a presmerovania v `Http` (net)

**Files:**
- Modify: `src/net/http.h`, `src/net/http.cpp`

**Interfaces:**
- Produces:
  ```cpp
  struct HttpResponse { long code; std::string body, contentType, contentDisposition, location; };
  // Http
  void enableCookies();                         // cookies are kept between this object's requests
  void setCookie(const std::string& host, const std::string& name, const std::string& value);  // host without scheme
  void setFollowRedirects(bool follow);         // default true
  ```

- [ ] **Step 1: Implement.** `location` sa vyplní z hlavičky `Location` (pri novej odpovedi `HTTP/` sa vymaže, ako `contentType`). Cookies: `CURLSH` so `CURL_LOCK_DATA_COOKIE` vytvorený v `enableCookies()`, uvoľnený v `~Http()`. V `request()` a `fetchPart()` sa nastaví `CURLOPT_SHARE` a `CURLOPT_COOKIEFILE ""`, len keď share existuje. `setCookie` pridá riadok cez `CURLOPT_COOKIELIST` vo formáte Netscape (`host\tFALSE\t/\tFALSE\t0\tname\tvalue`) na dočasnom handle so share. `setFollowRedirects(false)` nastaví `CURLOPT_FOLLOWLOCATION 0` v `common()`. Bez týchto volaní ostáva všetko ako predtým.

- [ ] **Step 2: Verify** `python tools/hosttest.py` (core sa nezmenil, `0 failures`) a build pre čítačku v CI (`.github/workflows/device.yml`) po pushi. Expected: build prejde bez varovaní v `http.cpp`.

- [ ] **Step 3: Commit** `git commit -m "Http: voliteľné cookies a vypnutie presmerovaní"`.

### Task 5: `KatalogClient` (net)

**Files:**
- Create: `src/net/katalog_client.h`, `src/net/katalog_client.cpp`
- Modify: `cmake/device.cmake` (zdroje `src/net` sú vymenované ručne, pridaj `src/net/katalog_client.cpp` vedľa `palm_client.cpp`)

**Interfaces:**
- Consumes: Task 1, 2 (`CatalogUrl`, `searchUrl`, `formEncode`, `findCsrf`, `isBotCheck`, `classifyLogin`, `classifyBorrow`, `stripQuery`, `parseSearch`, `filterBorrowable`, `ebookArea`), Task 4 (`Http`).
- Produces:
  ```cpp
  class KatalogClient {
  public:
      using Log = void (*)(const char* fmt, ...);
      KatalogClient(CatalogUrl url, std::string user, std::string password, Log log);
      bool sameAs(const std::string& urlText, const std::string& user, const std::string& password) const;
      void setCancel(const std::atomic<bool>* cancel);   // per task
      bool search(const std::string& query, int page, SearchResult& out, std::string& err);
      // posted becomes true once the request-eborrow POST has been started.
      bool borrow(long long workId, bool& posted, std::string& err);
  };
  ```

- [ ] **Step 1: Implement** podľa `nk_katalog.lua`:
  - Konštruktor: `http_.enableCookies()`, `http_.setFollowRedirects(false)`. Timeout 60 s.
  - `get(url)`: GET. Ak je odpoveď presmerovanie a `isBotCheck(location)`, raz zavolaj `GET <host>/jsapi/pow/token`, z JSON (cJSON) vezmi `token`, `setCookie(host bez https://, "AuthToken", token)` a GET zopakuj. Druhý bot check vráti `"cat_bot_check"`. Iné presmerovanie nasleduj ručne (najviac 5, relatívne `Location` doplň hostiteľom).
  - `csrf()`: `get(url.text() + "/")`, `findCsrf`. Prázdny vráti `"cat_no_csrf"`.
  - `login()`: `POST <host>/process-login` s `wd=<code>`, `target_url=`, `username`, `password`, `_csrf` (`Content-Type: application/x-www-form-urlencoded`). `classifyLogin`: `BadLogin` → `"cat_bad_login"`, `BotCheck` → `"cat_bot_check"`, `Unexpected` → `"Katalog: HTTP <code>"`. Log: `catalog login: HTTP %ld -> %s` (s `stripQuery(location)`).
  - `search`: `get(searchUrl(url, query, page))` s oblasťou z `ebookArea`. Kód ≥ 300 vráti `"Katalog: HTTP <code>"`. Inak `filterBorrowable(parseSearch(body), query, page)`.
  - `borrow`: ak nie je prihlásený, `login()`. Potom `csrf()`, `posted = true`, `POST <url.text()>/request-eborrow` s `workId`, `providerId=-1`, `agree=on`, `_csrf`. `classifyBorrow`: `NeedLogin` → prihlás sa a skús ešte raz (len raz), druhý `NeedLogin` → `"cat_bad_login"`; `BotCheck` → `"cat_bot_check"`; `Unexpected` → `"cat_borrow"`. Log: `catalog borrow %lld: HTTP %ld -> %s`.
  - Chyby curl a `"cancelled"` z `Http` sa vracajú nezmenené.

- [ ] **Step 2: Verify** build pre čítačku v CI. Expected: prejde.

- [ ] **Step 3: Commit** `git commit -m "KatalogClient: hľadanie, prihlásenie a požičanie v Tritiuse"`.

### Task 6: Ikona hľadania

**Files:**
- Modify: `src/ui/icons.h` (`Search` za `Update`), `tools/gen_icons.py` (`("Search", "magnify")`), `src/ui/icon_data.inc` (pregenerované)

- [ ] **Step 1:** Stiahni `@mdi/font` (`npm pack @mdi/font`, alebo z unpkg) do dočasného priečinka mimo repa, spusti `python tools/gen_icons.py <ttf> <css>`.
- [ ] **Step 2: Verify** `git diff --stat src/ui/icon_data.inc`: pribudne len `Search`, ostatné ikony sa nezmenia (ak sa zmenia, verzia fontu je iná; použi tú, z ktorej vznikli existujúce, alebo pridaj len nový blok).
- [ ] **Step 3: Commit** `git commit -m "Ikona pre vyhľadávanie"`.

### Task 7: Obrazovky v aplikácii (ui)

**Files:**
- Modify: `src/ui/app.h`, `src/ui/app.cpp`

**Interfaces:**
- Consumes: `KatalogClient` (Task 5), `Settings::catUrl/catUser/catPassword/catLogin/hasCatLogin`, `catalogErrorText` (Task 3), `parseCatalogUrl` (Task 1), `Icon::Search` (Task 6).
- Produces v `App`: `Screen::Results`; členy `std::unique_ptr<KatalogClient> katalog_`, `SearchResult results_`, `std::string lastQuery_`, `bool afterBorrow_ = false`; metódy `void searchDialog()`, `void runSearch(const std::string& query, int page)`, `void confirmBorrow(const Work& w)`, `void borrow(long long workId)`, `void editCatalogUrl()`, `KatalogClient& katalog()`.

- [ ] **Step 1: Nastavenia.** Za riadok `password` pridaj:
  - `cat_url`: podtitul `catUrl` alebo `T("unset")`, ikona `Icon::Search`. Akcia `editCatalogUrl()`: klávesnica s aktuálnou adresou; prázdne alebo zrušené nechá pôvodnú; `parseCatalogUrl` zlyhá → `info(ICON_WARNING, T("bad_cat_url"))`, inak sa uloží `u.text()`.
  - `cat_user`: podtitul `catUser` alebo `T("cat_user_default")`, ikona `Mail`, `editText`. (Prázdne zadanie v `editText` nechá pôvodnú hodnotu; na návrat k e-mailu stačí zadať e-mail.)
  - `cat_pass`: podtitul `••••••` alebo `T("unset")`, ikona `Key`, `editText(..., true)`.
  - Po každej zmene týchto troch hodnôt `katalog_.reset()`.
- [ ] **Step 2: Hlavná obrazovka.** Za *Moje výpožičky* riadok `{T("search"), "", [this]{ searchDialog(); }, Icon::Search}`.
- [ ] **Step 3: Hľadanie.** `searchDialog()`: bez `catUrl` → `info(ICON_INFORMATION, T("no_cat_url"))`. Inak klávesnica `T("search_title")` predvyplnená `lastQuery_`; neprázdne → `lastQuery_ = q; runSearch(q, 1)`. `runSearch`: `online()`, potom `run(T("searching"), work, finish)`. Work: `katalog().setCancel(&t.cancel)` a `search(...)` do `shared_ptr<SearchResult>`. Finish: chyba → `info(ICON_WARNING, catalogErrorText(err))` (okrem `"cancelled"`); `works.empty() && page == 1 && pages == 1` → `info(..., T("no_results"))`; inak `results_ = *r; show(Screen::Results)`. `katalog()` vytvorí klienta z nastavení, ak `katalog_` chýba alebo `!sameAs(...)`. Volá sa len na hlavnom vlákne pred `run`, vlákno používa už vytvorený objekt.
- [ ] **Step 4: Výsledky a požičanie.** `Screen::Results`: hlavička `Tf("results", results_.total)`; riadky: `prev_page` (ak `page > 1`), knihy (názov, podtitul `joinAuthors(authors)`, ikona `BookEmpty`, akcia `confirmBorrow`), `no_ebooks_page` bez akcie (ak `works` je prázdne), `next_page` (ak `page < pages`). *Späť* vedie na `Screen::Main`. `confirmBorrow`: `!hasCatLogin()` → `info(T("no_cat_login"))`; inak `dialog(ICON_QUESTION, Tf("borrow_q", title), T("borrow"), T("cancel"))` a pri prvom tlačidle `borrow(workId)`. `borrow`: `run(T("borrowing"), …)` so `shared_ptr<std::atomic<bool>> posted`. Finish:
  - `ok` → `dialog(ICON_INFORMATION, T("borrowed"), T("download_new"), T("later"))`. Pri prvom tlačidle sa zavolá `downloadNew()` s príznakom `afterBorrow_ = true`, aby sa namiesto `T("nothing_new")` zobrazilo `T("borrow_not_yet")` (príznak sa po použití vynuluje).
  - `err == "cancelled" && *posted` → `info(ICON_WARNING, T("borrow_unknown"))`.
  - `err == "cancelled"` → nič.
  - inak `info(ICON_WARNING, catalogErrorText(err))`.
- [ ] **Step 5: Verify** build pre čítačku v CI a `python tools/hosttest.py` (`0 failures`).
- [ ] **Step 6: Commit** `git commit -m "Vyhľadávanie a požičiavanie z katalógu knižnice"`.

### Task 8: README a overenie na živých katalógoch

**Files:**
- Modify: `README.md`, `README.cs.md`, `README.en.md`, `docs/superpowers/specs/2026-11-29-pocketbook-app-design.md` (v *Mimo prvej verzie* odkaz na nový návrh)

- [ ] **Step 1: Over adresy.** Pre každú knižnicu TSK z `knihovnicek.koplugin/nk_katalog.lua` (`Katalog.LIBRARIES`) a pre Třinec (koreň a 24 pobočiek z `https://tritius.knihovnatrinec.cz/`) spusti anonymné hľadanie (bot token + `search?field=0&q=palmknihy&area=-1&allsrc=on&pageSize=20&page=1`) a zapíš si, či výsledky obsahujú `/eborrow/`. Do README idú len adresy s `/eborrow/`.
- [ ] **Step 2: README.** Vo všetkých troch jazykoch pribudne bod *Vyhľadať v knižnici* v zozname „Čo vie“, sekcia „Vyhľadávanie v knižnici“ (ako zadať adresu, že meno je e-mail alebo číslo čitateľa podľa knižnice, že bez hesla do katalógu sa dá len hľadať) a tabuľka overených adries z kroku 1.
- [ ] **Step 3: Commit** `git commit -m "README: vyhľadávanie v knižnici a overené adresy katalógov"`.
- [ ] **Step 4: Na čítačke** (misko903 pre TSK, testerka pre Třinec) podľa *Overenie* v návrhu. Pri chybe pošlú `knihovnicek.log`.
