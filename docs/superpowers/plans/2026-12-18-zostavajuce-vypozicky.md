# Koľko e-výpožičiek ostáva – plán implementácie

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Pri *Moje výpožičky*, vo výsledkoch hľadania a v otázke pred požičaním ukázať „ostáva X z Y“ podľa katalógu Tritius.

**Architecture:** Parsovanie stránok katalógu v `src/core/katalog` (testy na PC), sieť v `KatalogClient::loanQuota`, zobrazenie v `App`. Počet sa zisťuje v tej istej úlohe ako výpožičky z Palmknihy; jeho chyba výpožičky neruší.

**Tech Stack:** C++14, libcurl (`Http`), InkView, vlastné testy `tests/test.h`, `python tools/hosttest.py`.

**Spec:** `docs/superpowers/specs/2026-12-18-zostavajuce-vypozicky-design.md`

## Global Constraints

- Limit sa číta z vety „Je možné požičať si maximálne 10 dokumentov naraz.“ na `<knižnica>/eborrow/<workId>`.
- Aktívne výpožičky: záznamy so stavom „Požičané“ na `<knižnica>/profile/borrowings/eborrowings`.
- Chyba katalógu neruší výpožičky z Palmknihy; len sa zapíše do logu.
- Limit sa ukladá do nastavení spolu s adresou katalógu; po zmene adresy sa zisťuje znova.
- Texty SK, CS, EN; heslo, `_csrf`, `AuthToken`, `JSESSIONID` nikdy v logu.
- Uložené HTML ukážky bez mena čitateľa a platnosti registrácie.

## Review Focus

- Stránka e-výpožičiek má každú výpožičku dvakrát (mobilné tabuľky aj tabuľka `hidden-xs`) → počíta sa každá raz (test `active_eloans_counts_each_once`).
- Vypršané prihlásenie vráti prihlasovaciu stránku namiesto zoznamu → nie „0 požičaných“, ale neznámy počet (`-1`) a jedno nové prihlásenie (test `active_eloans_unknown_on_other_page`).
- Prázdny zoznam („Neboli nájdené žiadne záznamy.“) → 0, nie neznáme (test `active_eloans_empty_list`).
- Viac požičaných ako limit (limit sa znížil) → „ostáva 0 z N“, nie záporné číslo (test `quota_text_never_negative`).
- *Zrušiť* počas zisťovania počtu → výpožičky z Palmknihy sa aj tak uložia (ručne na čítačke).

---

### Task 1: Parsovanie limitu a aktívnych e-výpožičiek

**Files:**
- Modify: `src/core/katalog.h`, `src/core/katalog.cpp`
- Create: `tests/fixtures/katalog-tsk-eborrow.html`, `tests/fixtures/katalog-tsk-eborrowings.html` (z `tritius_stranky/pozicanie.html` a `e_vypozicky.html`: len obsah `<div class="portlet">` s e-výpožičkou / zoznamom, meno a dátum registrácie preč)
- Test: `tests/test_katalog.cpp`

**Interfaces:**
- Produces:
  - `struct LoanQuota { int limit = -1; int active = -1; bool known() const { return active >= 0; } };`
  - `int parseLoanLimit(const std::string& html);` – prvé číslo za „maxim“ (bez ohľadu na veľkosť písmen, do 60 bajtov) v `htmlText(html)`; `-1` keď nie je.
  - `int parseActiveEloans(const std::string& html);` – `-1`, keď stránka neobsahuje `profile/borrowings/eborrowings` ani `pagination-info` alebo `alert`; inak počet mobilných tabuliek (`<table class=" table`), ktorých posledné `<td>` začína „Požičan“, „Vypůjčen“ alebo „Borrowed“ (bez ohľadu na veľkosť písmen).

- [ ] **Step 1: Testy**

```cpp
TEST(loan_limit_from_eborrow_page) {
    CHECK_EQ(kn::parseLoanLimit(fixture("katalog-tsk-eborrow.html")), 10);
    CHECK_EQ(kn::parseLoanLimit("<p>Je možné vypůjčit si maximálně 3 dokumenty najednou.</p>"), 3);
    CHECK_EQ(kn::parseLoanLimit("<p>Výpožičná doba je 31 dní.</p>"), -1);
}
TEST(active_eloans_counts_each_once) {
    CHECK_EQ(kn::parseActiveEloans(fixture("katalog-tsk-eborrowings.html")), 1);  // 1 Požičané, 8 Vrátené
}
TEST(active_eloans_empty_list) {
    CHECK_EQ(kn::parseActiveEloans("<a href=\"/library/vkmr/profile/borrowings/eborrowings\">E</a>"
                                   "<div class=\"alert alert-block alert-warning\">Neboli nájdené žiadne záznamy.</div>"), 0);
}
TEST(active_eloans_unknown_on_other_page) {
    CHECK_EQ(kn::parseActiveEloans(fixture("katalog-tsk-home.html")), -1);
}
```

- [ ] **Step 2:** `python tools/hosttest.py` → nekompiluje sa (funkcie chýbajú).
- [ ] **Step 3:** Implementovať v `katalog.cpp`.
- [ ] **Step 4:** `python tools/hosttest.py` → všetky testy prejdú.
- [ ] **Step 5:** Commit „Katalóg: limit a aktívne e-výpožičky zo stránok Tritiusu“.

### Task 2: Nastavenia, text „ostáva X z Y“ a preklady

**Files:**
- Modify: `src/core/settings.h`, `src/core/settings.cpp`, `src/core/view.h`, `src/core/view.cpp`, `src/core/i18n_texts.inc`
- Test: `tests/test_settings.cpp`, `tests/test_view.cpp`, `tests/test_i18n.cpp`

**Interfaces:**
- Consumes: `LoanQuota` (Task 1)
- Produces:
  - `Settings::catLimit` (`int`, predvolene `-1`, kľúč `cat_limit`), `Settings::catLimitUrl` (`std::string`, kľúč `cat_limit_url`).
  - `std::string quotaText(const LoanQuota& q);` – `""` keď `!q.known()`; `Tf("quota_active", active)` keď `limit < 0`; inak `Tf("quota_left", max(0, limit-active), limit)`.
  - `std::string quotaQuestion(const LoanQuota& q);` – `""` keď `!q.known() || q.limit < 0`; inak `Tf("quota_left_q", max(0, limit-active), limit)`.
  - Kľúče: `quota_left` „%d of %d left“ / „zbývá %d z %d“ / „ostáva %d z %d“; `quota_active` „borrowed: %d“ / „vypůjčeno: %d“ / „požičané: %d“; `quota_left_q` „You can borrow %d more of %d.“ / „Můžete si půjčit ještě %d z %d.“ / „Môžete si požičať ešte %d z %d.“

- [ ] **Step 1: Testy**

```cpp
TEST(settings_cat_limit_roundtrip) {  // test_settings.cpp
    kn::Settings s; CHECK_EQ(s.catLimit, -1);
    s.catLimit = 10; s.catLimitUrl = "https://katalog.tsk.sk/library/vkmr";
    kn::Settings t; t.parse(s.serialize());
    CHECK_EQ(t.catLimit, 10); CHECK_EQ(t.catLimitUrl, s.catLimitUrl);
}
TEST(quota_text) {  // test_view.cpp, setLang("sk")
    kn::LoanQuota q; CHECK_EQ(kn::quotaText(q), std::string(""));
    q.active = 1; CHECK_EQ(kn::quotaText(q), std::string("požičané: 1")); CHECK_EQ(kn::quotaQuestion(q), std::string(""));
    q.limit = 10; CHECK_EQ(kn::quotaText(q), std::string("ostáva 9 z 10"));
    CHECK_EQ(kn::quotaQuestion(q), std::string("Môžete si požičať ešte 9 z 10."));
}
TEST(quota_text_never_negative) {
    kn::LoanQuota q; q.limit = 2; q.active = 3; CHECK_EQ(kn::quotaText(q), std::string("ostáva 0 z 2"));
}
```
`i18n_all_keys_in_all_languages` pokryje preklady.

- [ ] **Step 2:** `python tools/hosttest.py` → nekompiluje sa.
- [ ] **Step 3:** Implementovať.
- [ ] **Step 4:** `python tools/hosttest.py` → prejde.
- [ ] **Step 5:** Commit „Nastavenia a texty pre zostávajúce e-výpožičky“.

### Task 3: `KatalogClient::loanQuota`

**Files:**
- Modify: `src/net/katalog_client.h`, `src/net/katalog_client.cpp`

**Interfaces:**
- Consumes: `parseLoanLimit`, `parseActiveEloans`, `LoanQuota`, `searchUrl`, `parseSearch`
- Produces: `bool loanQuota(int knownLimit, LoanQuota& out, std::string& err);` – chyby ako `borrow`, plus `"cat_quota"` keď stránku nevie prečítať.

Postup: prihlásiť sa, ak treba. `get(<knižnica>/profile/borrowings/eborrowings)` → `parseActiveEloans`; pri `-1` raz `loggedIn_ = false`, prihlásiť a skúsiť znova, potom `"cat_quota"`. Keď `knownLimit < 0`: `get(searchUrl(url_, "*", 1))`, prvé dielo s `ebook`, `get(<knižnica>/eborrow/<workId>)` → `parseLoanLimit` (`-1` nie je chyba). Log: `catalog quota: active %d, limit %d`.

- [ ] **Step 1:** Implementovať.
- [ ] **Step 2:** Build pre čítačku (`cmake/device.cmake` alebo CI `device.yml`) bez chýb a varovaní v týchto súboroch.
- [ ] **Step 3:** Commit „KatalogClient: koľko e-výpožičiek ostáva“.

### Task 4: Zobrazenie v aplikácii a README

**Files:**
- Modify: `src/ui/app.h`, `src/ui/app.cpp`, `README.md`, `README.cs.md`, `README.en.md`

**Interfaces:**
- Consumes: `KatalogClient::loanQuota`, `quotaText`, `quotaQuestion`, `Settings::catLimit/catLimitUrl`
- Produces: `LoanQuota quota_` v `App`.

- [ ] **Step 1:** `fetchLoans`: ak `!catUrl.empty() && hasCatLogin()`, vziať `&katalog()` a `knownLimit = catLimitUrl == catUrl ? catLimit : -1` pred `run`; v úlohe po úspechu Palmknihy zavolať `loanQuota` (zlyhanie len `appLog("quota failed: %s")`, úloha je úspešná). V `finish` nastaviť `quota_`; nový limit `>= 0` uložiť do `catLimit/catLimitUrl` a `saveSettings()`.
- [ ] **Step 2:** Hlavná obrazovka: podnadpis *Moje výpožičky* = `quotaText` a `expiring_n` spojené „ · “ (prázdne časti vynechať). Nadpis výsledkov: `Tf("results", total)` + „ · “ + `quotaText`, ak nie je prázdny. `confirmBorrow`: `borrow_q` + `"\n\n" + quotaQuestion`, ak nie je prázdna. Po úspešnom požičaní `++quota_.active`, ak `quota_.known()`.
- [ ] **Step 3:** README (SK, CS, EN): v sekcii o vyhľadávaní jedna veta, že aplikácia ukazuje, koľko e-výpožičiek ešte ostáva (podľa katalógu, potrebuje heslo do knižnice). Nezahrnúť cudzie neuložené zmeny README do commitu (len vlastné riadky, `git add -p`).
- [ ] **Step 4:** `python tools/hosttest.py` prejde, build pre čítačku prejde.
- [ ] **Step 5:** Commit „Ukázať, koľko e-výpožičiek ostáva“.
