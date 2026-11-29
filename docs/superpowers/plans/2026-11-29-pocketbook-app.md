# Knihovníček pre PocketBook – implementačný plán

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Natívna aplikácia `knihovnicek.app` pre PocketBook (firmvér 6.x), ktorá sťahuje výpožičky z Palmknihy.

**Architecture:** Logika bez závislostí na zariadení je v `src/core/` (C++14 + cJSON) a testuje sa na Linuxe v CI. `src/net/` obaľuje libcurl, `src/ui/` používa InkView. Na zariadenie sa kompiluje v GitHub Actions toolchainom `SDK-B288` z `pocketbook/SDK_6.3.0@6.5`.

**Tech Stack:** C++14 (GCC 6.3), CMake ≥ 3.10, InkView, libcurl (openssl variant zo SDK), cJSON (vendored), GitHub Actions.

**Spec:** `docs/superpowers/specs/2026-11-29-pocketbook-app-design.md`

## Global Constraints

- C++14, nič novšie (GCC 6.3 v SDK). Bez výnimiek v `src/core` cez hranicu API: chyby sa vracajú cez `bool` + `std::string& err`.
- Palmknihy BASE `https://prodapp.palmknihy.cz`. Endpointy: `POST /users/login/` (JSON `{email,password}` → `token`), `GET /rents/?refresh` (timeout 120 s / spolu 300 s), `GET /v3/books/file/<palm_id>/<variant_palm_id|1>/`.
- Audioknihy (`item_type == "audiobook"`) a položky bez `palm_id` sa preskakujú.
- Sťahujú sa len URL z parametra `url` začínajúce na `https://cdn.palmknihy.cz`, inak sa použije `file`.
- Predvolený priečinok `/mnt/ext1/Knihovnicek`, nastavenia `/mnt/ext1/system/config/knihovnicek.cfg`, stav `/mnt/ext1/system/config/knihovnicek-books.json`.
- User-Agent: `Knihovnicek-PocketBook (+https://github.com/misko903/knihovnicek)`.
- Texty v jazykoch sk / cs / en. Neznámy jazyk → en. Texty sa preberajú z `knihovnicek.koplugin/nk_i18n.lua`.
- Na PC nie je kompilátor: každá kontrola znamená push na vetvu `dev` a beh CI (`gh run watch`).

## Review Focus

1. **Palmknihy nedodá `end_time` alebo dodá zónu `+01:00` / `Z` / zlomky sekúnd** → výpožička sa nesmie považovať za prepadnutú, kým naozaj neprepadla. Test v Task 2.
2. **Výpožička bola zmazaná používateľom a je stále aktívna** → „Stiahnuť nové“ ju nestiahne. Ak zmizne z `/rents/` a ešte neprepadla, zostane v stave (nepozná sa dôvod). Test v Task 4.
3. **Názov súboru s diakritikou, `/`, `:` alebo prázdny** → bezpečné meno, pri prázdnom `book-<palm_id>`. Test v Task 2.
4. **Poškodený alebo chýbajúci `knihovnicek-books.json`** → prázdny stav, žiadny pád. Test v Task 4.
5. **Stiahnutie preruší sieť** → `.part` sa zmaže a hotový súbor sa nevytvorí. Kontrola v Task 6 (na zariadení) a v kóde `Http::download`.

---

### Task 1: Kostra repa, testovací runner, CI na PC

**Files:**
- Create: `CMakeLists.txt`, `src/core/CMakeLists.txt`, `tests/test_main.cpp`, `tests/test.h`, `third_party/cjson/cJSON.c`, `third_party/cjson/cJSON.h` (+ LICENSE), `.github/workflows/ci.yml`, `.gitignore`, `LICENSE` (GPL-3.0 ako plugin)

**Interfaces:**
- Produces: knižnica CMake `kcore` (statická, `src/core/*.cpp` + cJSON), test `ktests`. V `tests/test.h` makrá `TEST(name)`, `CHECK(cond)`, `CHECK_EQ(a,b)`. Runner vráti ≠0 pri chybe.
- Option `KN_DEVICE` (OFF): ak je ON, pridá `src/net`, `src/ui` a cieľ `knihovnicek.app`. Ak je OFF, zostanú len `kcore` + `ktests`.

- [ ] Step 1: Vytvor súbory. Test `TEST(sanity) { CHECK_EQ(1+1, 2); }`.
- [ ] Step 2: `ci.yml` s jobom `host-tests`: ubuntu-latest, `cmake -B build && cmake --build build && ./build/ktests`.
- [ ] Step 3: Commit, push na `dev`, `gh run watch` → zelený.

### Task 2: `core/util` – čas, mená súborov, query, prípona

**Files:** Create `src/core/util.h`, `src/core/util.cpp`, `tests/test_util.cpp`

**Interfaces (Produces):**
- `bool parseTime(const std::string& iso, long long& epoch)` – ISO 8601 `YYYY-MM-DDTHH:MM:SS[.fff][Z|±HH:MM]`, bez zóny = UTC. Bez `timegm` (vlastné `daysFromCivil` ako v `nk_util.lua`).
- `std::string safeName(const std::string& s, const std::string& fallback)` – rovnaké pravidlá ako `Util.safeName` v plugine (preložiť z Lua 1:1).
- `std::map<std::string,std::string> parseQuery(const std::string& q)` + `std::string urlDecode(const std::string&)`.
- `std::string extensionFor(const std::string& contentType, const std::string& contentDisposition)` → `.epub` / `.pdf` / prípona z `filename=`, predvolene `.epub`.
- `std::string formatDate(long long epoch)` → `DD.MM.YYYY` (UTC + lokálny posun nie je potrebný).

- [ ] Step 1: Testy:
  - `parseTime("2026-12-01T10:00:00Z")` == 1796119200; `"2026-12-01T11:00:00+01:00"` == to isté; `"2026-12-01T10:00:00.123456Z"` == to isté; `""` → false; `"nonsense"` → false.
  - `safeName("", "book-7") == "book-7"`; vstupy s `/`, `:`, diakritikou podľa správania Lua verzie (hodnoty prečítaj z `nk_util.lua` a `knihovnicek.koplugin/tests/run.lua`).
  - `parseQuery("a=1&filename=Kniha%20x&url=https%3A%2F%2Fcdn.palmknihy.cz%2Fx")["url"] == "https://cdn.palmknihy.cz/x"`.
  - `extensionFor("application/epub+zip","") == ".epub"`, `("application/pdf","") == ".pdf"`, `("application/octet-stream","attachment; filename=\"a.MOBI\"") == ".mobi"`, `("", "") == ".epub"`.
- [ ] Step 2: Push → CI červený (nedefinované symboly).
- [ ] Step 3: Implementuj.
- [ ] Step 4: Push → CI zelený. Commit `core: util`.

### Task 3: `core/palm` – spracovanie odpovedí Palmknihy

**Files:** Create `src/core/palm.h`, `src/core/palm.cpp`, `tests/test_palm.cpp`, `tests/fixtures.h` (JSON ukážky ako string literály)

**Interfaces (Produces):**
```cpp
struct Rent { long long palmId; long long variantPalmId; std::string title, authors, endTime; };
struct FileInfo { bool ready; std::string url, baseName; };
bool parseLogin(const std::string& body, std::string& token, std::string& err);
bool parseRents(const std::string& body, std::vector<Rent>& out, std::string& err);
bool parseFileInfo(const std::string& body, long long palmId, FileInfo& out, std::string& err);
std::string loginBody(const std::string& email, const std::string& password); // JSON, správne escapované
```
- `authors`: „Meno Priezvisko, …“ z `persons[]` s `type=="author"`, bez duplicít (ako `Palm.authors`). `variantPalmId` je 1, ak chýba.
- `parseFileInfo`: `ready=false`, ak chýba `status` alebo `file`. `baseName = safeName(query.filename, "book-<palmId>")`. `url` = `query.url`, ak začína na `https://cdn.palmknihy.cz` (case-insensitive), inak `file`.

- [ ] Step 1: Testy: login s tokenom → token; login bez tokenu → false. Rents: 3 položky (ebook, audiobook, bez palm_id) → 1 výsledok s autormi `"Jana Nová, Peter Starý"` pri duplicitnom autorovi. FileInfo: `{"status":true,"file":"https://x/y?filename=Kniha&url=https%3A%2F%2Fcdn.palmknihy.cz%2Fa.epub"}` → ready, url `https://cdn.palmknihy.cz/a.epub`, baseName `Kniha`. `{"status":false}` → ready=false. `loginBody("a\"b","p")` je validný JSON.
- [ ] Step 2: CI červený → implementuj → CI zelený. Commit `core: palm`.

### Task 4: `core/books` – stav výpožičiek

**Files:** Create `src/core/books.h`, `src/core/books.cpp`, `tests/test_books.cpp`

**Interfaces (Produces):**
```cpp
enum class Status { New, Ok, Deleted };
struct Book { long long palmId, variantPalmId; std::string title, authors, endTime, filename, dir; Status status; };
struct Fs { std::function<bool(const std::string&)> exists; std::function<bool(const std::string&)> remove; };
class BookStore {
public:
  explicit BookStore(Fs fs);
  bool load(const std::string& json);          // poškodený JSON → prázdny stav, vráti false
  std::string save() const;
  void merge(const std::vector<Rent>& rents);  // ako fetchLoans v main.lua
  std::vector<Book*> visible();                // bez Deleted, zoradené podľa title (case-insensitive, bajtovo)
  std::vector<Book*> toDownload(long long now);// visible, neprepadnuté, súbor neexistuje
  bool isExpired(const Book&, long long now) const; // chýbajúci / neplatný endTime = neprepadnutá
  bool fileExists(const Book&) const;          // dir + "/" + filename
  void markDownloaded(long long palmId, const std::string& filename, const std::string& dir);
  void deleteBook(long long palmId, long long now); // ako deleteBook v main.lua
  int cleanExpired(long long now);             // vráti počet zmazaných súborov
};
```

- [ ] Step 1: Testy: merge pridá novú s `New`, druhý merge zachová `filename/dir/status` a aktualizuje `title`/`endTime`. `deleteBook` aktívnej → `Deleted` a súbor zmazaný, nie je v `toDownload`. `deleteBook` prepadnutej → zabudnutá. `cleanExpired` zmaže súbor a záznam, vráti 1. `isExpired` s `endTime=""` → false. `load("{garbage")` → false a `visible()` prázdne. `save` → `load` zachová všetky polia.
- [ ] Step 2: CI červený → implementuj → CI zelený. Commit `core: books`.

### Task 5: `core/i18n`

**Files:** Create `src/core/i18n.h`, `src/core/i18n.cpp`, `tests/test_i18n.cpp`

**Interfaces (Produces):** `void setLang(const std::string& code)` (berie prvé 2 znaky: `sk`/`cs`/iné → `en`), `const char* T(const char* key)`, `std::string Tf(const char* key, ...)` (printf-štýl). Kľúče prevezmi z `nk_i18n.lua` pre funkcie z prvej verzie, plus nové: `app_title`, `menu_loans`, `menu_download_new`, `menu_clean`, `menu_settings`, `menu_about`, `set_email`, `set_password`, `set_folder`, `folder_not_writable`, `open`, `download`, `delete`, `probe_ok` („Prihlásené. Výpožičiek: %d“), `login_required`.

- [ ] Step 1: Testy: `setLang("sk_SK"); T("menu_loans") == "Moje výpožičky"`; `setLang("cs")` → česky; `setLang("de")` → anglicky; neznámy kľúč vráti samotný kľúč; každý kľúč existuje vo všetkých troch jazykoch (test iteruje tabuľku).
- [ ] Step 2: CI červený → implementuj → CI zelený. Commit `core: i18n`.

### Task 6: Sieť + build na zariadenie + **sonda** (míľnik na čítačke)

**Files:** Create `src/net/http.h`, `src/net/http.cpp`, `src/net/palm_client.h`, `src/net/palm_client.cpp`, `src/ui/probe_main.cpp`, `cmake/device.cmake`, `.github/workflows/device.yml`

**Interfaces (Produces):**
```cpp
struct HttpResponse { long code; std::string body, contentType, contentDisposition; };
class Http { public:
  Http(); ~Http();                                    // curl_global_init raz
  bool request(const std::string& method, const std::string& url,
               const std::vector<std::string>& headers, const std::string& body,
               long timeoutSec, HttpResponse& out, std::string& err);
  bool download(const std::string& url, const std::string& finalPathNoExt,
                long timeoutSec, std::string& ext, std::string& err); // .part → rename, pri chybe .part zmaže
};
class PalmClient { public:
  PalmClient(Http&, std::string email, std::string password);
  bool login(std::string& err);
  bool rents(std::vector<Rent>& out, std::string& err);
  bool download(const Book& b, const std::string& dir, std::string& filename, std::string& err); // err=="pending" ak nie je pripravené
};
```
- CA certifikáty: najprv systémové (bez `CURLOPT_CAINFO`). Ak `CURLE_SSL_CACERT*`, skús postupne `/etc/ssl/certs/ca-certificates.crt`, `/mnt/ext1/applications/knihovnicek/cacert.pem`. Chybová hláška obsahuje kód curl a cestu, aby sa dala nahlásiť.
- `device.yml`: ubuntu-latest, sparse checkout `pocketbook/SDK_6.3.0@6.5` len `SDK-B288` (cache `actions/cache` podľa SHA vetvy), `SDK-B288/bin/update_path.sh`, `cmake -DCMAKE_TOOLCHAIN_FILE=SDK-B288/share/cmake/arm_conf.cmake -DKN_DEVICE=ON`, linkuje `inkview`, `curl` (z `sysroot/libcurl-openssl`), artefakt `knihovnicek.app` + `cacert.pem` (z curl.se, uložený v repe `assets/cacert.pem`).
- Sonda `probe_main.cpp`: `InkViewMain(handler)`. Na `EVT_INIT`: prečítaj email/heslo z `knihovnicek.cfg` (`OpenConfig`/`ReadString`). Ak chýbajú, opýtaj sa cez `OpenKeyboard` a ulož. `NetConnect(NULL)`, potom `PalmClient::login` + `rents`. Výsledok ukáž cez `Message(ICON_INFORMATION, …, Tf("probe_ok", n), …)`, chybu cez `ICON_ERROR`. Potom `CloseApp()`.

- [ ] Step 1: Implementuj `Http`, `PalmClient` (volá funkcie z Task 3) a sondu. Uprav `ci.yml`, aby kompiloval aj `KN_DEVICE` cez `device.yml`.
- [ ] Step 2: Push → oba joby zelené, artefakt obsahuje ARM binárku (`file knihovnicek.app` → „ELF 32-bit LSB … ARM“).
- [ ] Step 3: Commit `device: probe`. **Zastav sa:** pošli misko903 odkaz na artefakt a návod (skopírovať `knihovnicek.app` do `applications/`, `cacert.pem` do `applications/knihovnicek/`). Čakaj na výsledok. Podľa chyby oprav certifikáty alebo linkovanie a opakuj.

### Task 7: Rozhranie aplikácie

**Files:** Create `src/ui/main.cpp` (nahrádza sondu ako entry point; sonda zostáva ako cieľ `probe.app`), `src/ui/app.h`, `src/ui/app.cpp`, `src/ui/settings.h`, `src/ui/settings.cpp`, `src/ui/platform_fs.cpp` (`Fs` cez `stat`/`unlink`, test zápisu do priečinka)

**Interfaces:**
- Consumes: `BookStore`, `PalmClient`, `T/Tf`, `formatDate`.
- `Settings { std::string email, password, dir; bool load(); bool save(); }` – `dir` je predvolene `/mnt/ext1/Knihovnicek`.
- `bool dirWritable(const std::string&)` – `mkdir -p` a skúšobný súbor `.knihovnicek-test`.

Správanie (overuje sa na zariadení):
- Hlavné menu `OpenMenu` s položkami zo spec. Pri prvom spustení bez prihlásenia sa najprv spýta na e-mail a heslo.
- Dlhé operácie: pred sieťovým volaním `ShowHourglass()` + krátka správa (`T("loading")`), pri sťahovaní `UpdateProgressbar`/`DialogSynchro`-štýl hlásenie „Sťahujem i/n: názov“.
- Moje výpožičky: zoznam (`OpenList` alebo vlastné vykreslenie) s riadkom `názov — autori · stav · vyprší DD.MM.YYYY`. Ťuk → `OpenMenu` Stiahnuť / Otvoriť / Zmazať podľa stavu. Otvoriť → `OpenBook(path, "", 0)`.
- Zmazanie aj „Zmazať prepadnuté“ sa pýta na potvrdenie (`Dialog` s Áno/Nie).
- Nastavenia → Priečinok: `OpenDirectorySelector(T("set_folder"), buf, len, cb)`. Ak `!dirWritable` → `Message(ICON_WARNING, T("folder_not_writable"))` a ponechá pôvodný. Heslo sa v menu zobrazuje ako `••••`.
- Po každej zmene súborov zavolá systémové preindexovanie knižnice, ak ho SDK ponúka (overiť v `inkview.h`, napr. `UpdateBookList`/`BookReady`). Ak nie, nič.

- [ ] Step 1: Implementuj a push → CI zelený.
- [ ] Step 2: Commit `ui: app`. **Zastav sa:** misko903 vyskúša scenáre: prvé spustenie, zoznam, stiahnuť nové, otvoriť, zmazať, zmazať prepadnuté, zmena priečinka (aj na nezapisovateľný, napr. `/`). Oprav nahlásené chyby.

### Task 8: Dokumentácia a prvé vydanie

**Files:** Create `README.md` (sk), `README.cs.md`, `README.en.md`, `.github/workflows/release.yml`

- README podľa štruktúry pluginu: čo vie, pôvod a poďakovanie (Tomáš Halman / Neknihy), inštalácia (rozbaliť zip do koreňa čítačky), nastavenie, obmedzenia (firmvér 6.x, bez katalógu).
- `release.yml`: na tag `v*` → host testy + device build, verzia z tagu do `-DKN_VERSION`, zip `knihovnicek-pocketbook.zip` so štruktúrou `applications/knihovnicek.app`, `applications/knihovnicek/cacert.pem`.
- [ ] Step 1: Napíš, push, merge `dev` → `main` (po súhlase misko903), tag `v0.1.0` (po súhlase).
