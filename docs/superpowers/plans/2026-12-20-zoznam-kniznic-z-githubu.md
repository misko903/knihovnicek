# Zoznam knižníc z GitHubu Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Zoznam knižníc sa dá zmeniť na GitHube bez vydania aplikácie; čítačka si drží podpísanú kópiu.

**Architecture:** `assets/kniznice.json` je jediný zdroj. Generátor z neho robí zabudovanú kópiu, `src/core/libraries.*` ho číta a overuje bez siete, `knownCatalogs()` vracia práve platný zoznam. Sťahovanie beží vo vlákne dennej kontroly aktualizácií, výmena zoznamu len v hlavnom vlákne.

**Tech Stack:** C++14, cJSON, minisign (`signature.h`), InkView, Python 3 (generátor), PowerShell 7.4 (podpis).

**Spec:** `docs/superpowers/specs/2026-12-20-zoznam-kniznic-z-githubu-design.md`

## Global Constraints

- Testy na počítači: `python tools/hosttest.py` (prekladá cez zig, bez CMake, preto je vygenerovaný súbor v repozitári). Zostavenie pre čítačku beží len v GitHub Actions.
- Súbory: `assets/kniznice.json`, `assets/kniznice.json.minisig`; v čítačke `/mnt/ext1/system/config/knihovnicek-kniznice.json` a to isté s `.minisig`.
- Adresy: `https://raw.githubusercontent.com/misko903/knihovnicek/main/assets/kniznice.json` a `.minisig`.
- Podpísaná poznámka je presne `kniznice.json <serial>`, kľúče `updateKeys()`.
- Automatická kontrola je tichá: žiadne okno, iba `appLog`. Riadi ju `Settings::autoUpdate`.
- Texty v `i18n_texts.inc` vždy en, cs, sk. Komentáre v kóde po anglicky.
- Rozpracované zmeny hľadania podľa mesta (`library_find.*` a súvisiace) sa dokončia a zapíšu do gitu pred úlohou 1.

## Review Focus

- Zoznam s inou než `https` adresou alebo adresou v nenormálnom tvare: celý zoznam sa odmietne (úloha 1).
- Položka so systémom, ktorý táto verzia nepozná: preskočí sa, ostatné platia (úloha 1).
- Správne podpísaný, ale starší zoznam: nepoužije sa (úloha 2).
- Podpis už nový a súbor ešte starý (vyrovnávacia pamäť GitHubu) alebo naopak: nič sa neuloží, skúsi sa nabudúce (úloha 2).
- Nastavená knižnica zo zoznamu zmizne: adresa ostane, ukáže sa namiesto názvu (úloha 1).

---

### Task 1: Zoznam ako súbor

**Files:**
- Create: `assets/kniznice.json`, `tools/gen_libraries.py`, `src/core/libraries_data.inc` (generovaný), `src/core/libraries.h`, `src/core/libraries.cpp`, `tests/test_libraries.cpp`
- Modify: `src/core/katalog.h`, `src/core/katalog.cpp`, `src/core/library_find.cpp`, `src/ui/app.cpp`, `src/ui/app.h`, `tools/check_catalogs.sh`

**Interfaces:**
- Produces (`katalog.h`):
  - `struct KnownCatalog { std::string name, url; bool webOnly; std::string region; bool czech; bool dawinci; };`
  - `const std::vector<KnownCatalog>& knownCatalogs();` – na začiatku zabudovaný zoznam
  - `void setKnownCatalogs(std::vector<KnownCatalog> list);` – len z hlavného vlákna
  - `bool catalogDawinci(const std::string& url);` – známy katalóg so systémom DaWinci
- Produces (`libraries.h`):
  - `struct LibraryList { long long serial = 0; std::vector<KnownCatalog> catalogs; };`
  - `bool parseLibraries(const std::string& json, LibraryList& out);` – pri `false` sa `out` nemení
  - `std::string builtInLibrariesJson();`

Formát:

```json
{
  "serial": 1,
  "slovak": [
    {"region": "Bratislavský kraj", "libraries": [
      {"name": "Mestská knižnica v Bratislave", "url": "https://opac.mestskakniznica.sk", "system": "dawinci"}
    ]}
  ],
  "czech": [
    {"region": "", "libraries": [
      {"name": "Knihovny.cz", "url": "https://www.knihovny.cz", "system": "portal"}
    ]},
    {"region": "Jihočeský kraj", "libraries": [
      {"name": "Městská knihovna Milevsko", "url": "https://katalog.knihmil.cz", "system": "vufind", "webOnly": true}
    ]}
  ]
}
```

Pravidlá čítania: `serial` ≥ 1; aspoň jedna knižnica; `name`, `url`, `system` neprázdne texty; `parseCatalogUrl(url)` uspeje a `text()` je presne `url`; adresa sa neopakuje. Porušenie odmietne celý zoznam. Systémy: `tritius`, `dawinci`, `arl`, `portal`. Iný systém bez `webOnly` sa preskočí. `arl` musí spĺňať `isArl`, `portal` musí spĺňať `isPortal`, inak sa odmietne celý zoznam (inak by sa heslo poslalo ako do Tritia).

- [ ] **Step 1: Testy** v `tests/test_libraries.cpp`; `LIST(entry)` je pomocník, ktorý vráti zoznam so `serial` 7, krajom „Žilinský kraj“ a danou položkou:

```cpp
TEST(libraries_built_in_is_the_asset) {
    CHECK_EQ(kn::builtInLibrariesJson(), readText("assets/kniznice.json"));
    kn::LibraryList l;
    CHECK(kn::parseLibraries(kn::builtInLibrariesJson(), l));
    CHECK_EQ(l.catalogs.size(), kn::knownCatalogs().size());
}
TEST(libraries_parse) {
    kn::LibraryList l;
    CHECK(kn::parseLibraries(LIST(R"({"name":"A","url":"https://a.example.sk","system":"dawinci"})"), l));
    CHECK_EQ(l.serial, 7LL);
    CHECK_EQ(l.catalogs[0].region, std::string("Žilinský kraj"));
    CHECK(l.catalogs[0].dawinci && !l.catalogs[0].czech && !l.catalogs[0].webOnly);
}
TEST(libraries_unknown_system_is_skipped) {
    // "new" next to a tritius entry -> 1 catalogue; "new" with webOnly true -> kept
}
TEST(libraries_refused) {
    // each returns false and leaves l.serial at its former value: "", "[]", serial 0, no libraries,
    // url http://a.example.sk, url https://a.example.sk/ (not normalized), the same url twice,
    // empty name, missing system, arl without /arl-, portal at another host
}
TEST(libraries_replaced) {
    const auto before = kn::knownCatalogs();
    kn::setKnownCatalogs({{"A", "https://a.example.sk", false, "Žilinský kraj", false, true}});
    CHECK_EQ(kn::catalogName("https://a.example.sk"), std::string("A"));
    CHECK(kn::catalogDawinci("https://a.example.sk"));
    CHECK_EQ(kn::catalogLabel("https://most.tritius.cz"), std::string("most.tritius.cz"));  // no longer listed
    kn::setKnownCatalogs(before);
}
```
Testy `libraries_unknown_system_is_skipped` a `libraries_refused` rozpísať na `CHECK` pre každý uvedený prípad.

- [ ] **Step 2:** `python tools/hosttest.py` → nekompiluje sa (`libraries.h` chýba).
- [ ] **Step 3: Dáta.** Všetky položky z `knownCatalogs()` preniesť do JSON v rovnakom poradí, `serial` 1. Systém: `isDawinci` → `dawinci`, `isArl` → `arl`, portál → `portal`, Milevsko → `vufind`, ostatné `tritius`. Vyškov patrí do `czech`. Dlhý komentár nad zoznamom (čo je overené a kedy) presunúť do `docs/kniznice.md`.
- [ ] **Step 4: Generátor.** `tools/gen_libraries.py` zapíše `src/core/libraries_data.inc`: jeden literál na riadok JSON, oddelené čiarkami (pole `const char* const[]`), bez závislosti od kódovania (znaky mimo ASCII ako osmičkové `\ooo`). `builtInLibrariesJson()` riadky spojí znakom `\n`.
- [ ] **Step 5: Kód.** `knownCatalogs()` pri prvom volaní prečíta zabudovaný JSON. `catalogCzech(url)` vráti pri známom katalógu jeho `czech`, inak rozhodne doména `.cz`; výnimka `/arl-vy` zmizne. `OWN_DOMAINS` v `dawinci.cpp` nemeniť (`isDawinci` volajú aj vlákna, zoznam sa v nich čítať nesmie).
- [ ] **Step 6: Aplikácia.** `saveCatalog(url, …)` pri známom katalógu dostane `catalogDawinci(url)`. `chooseKnownCatalog` drží v menu kópie `KnownCatalog`, nie ukazovatele, aby ich výmena zoznamu nezneplatnila.
- [ ] **Step 7:** `tools/check_catalogs.sh` číta adresy z `assets/kniznice.json` (`grep -o '"url": *"https://[^"]*'`). `sh -n tools/check_catalogs.sh` → bez chyby; počet nájdených adries sa rovná `knownCatalogs().size()`.
- [ ] **Step 8:** `python tools/hosttest.py` → prejde, aj nezmenené počty v `test_katalog.cpp` a `test_library_find.cpp`.
- [ ] **Step 9:** Commit „Zoznam knižníc v assets/kniznice.json“.

### Task 2: Overenie a sťahovanie

**Files:**
- Create: `src/net/libraries_client.h`, `src/net/libraries_client.cpp`, `tests/test_libraries_client.cpp`, `tests/fixtures/libraries/` (zoznam so `serial` 7, jeho podpis, skúšobný verejný kľúč)
- Modify: `src/core/libraries.h`, `src/core/libraries.cpp`, `CMakeLists.txt`, `tools/hosttest.py`, `cmake/device.cmake` (podľa toho, ako uvádzajú `palm_client.cpp`)

**Interfaces:**
- Consumes: `parseLibraries`, `verifyMinisign`, `updateKeys`, `Http::request`
- Produces:
  - `long long signedSerial(const std::string& minisig);` – číslo z poznámky `kniznice.json <serial>`, inak `-1`
  - `bool openLibraries(const std::string& json, const std::string& minisig, const std::vector<std::string>& keys, long long newerThan, LibraryList& out);` – overí podpis, `serial` v súbore = v poznámke, `serial > newerThan`
  - `enum class LibrariesCheck { Failed, Current, Updated };`
  - `struct LibrariesDownload { std::string json, minisig; LibraryList list; };`
  - `LibrariesCheck fetchLibraries(Http& http, long long current, const std::vector<std::string>& keys, LibrariesDownload& out, std::string& err);`

Skúšobný kľúč vytvoriť `minisign -G -E -W` v dočasnom priečinku; súkromnú časť do repozitára nedávať.

- [ ] **Step 1: Testy:**
  - `signed_serial`: platný podpis → 7; `""`, poznámka `knihovnicek.bin v1.0`, `kniznice.json x`, `kniznice.json -1` → -1.
  - `open_libraries`: platný s `newerThan` 6 → `true`; s `newerThan` 7 → `false`; zmenený jeden znak JSON → `false`; iný kľúč → `false`; podpis patrí súboru s iným `serial` → `false`.
  - `fetch_current`: podpis 7, `current` 7 → `Current` a presne jedna požiadavka.
  - `fetch_updated`: `current` 6 → `Updated`, dve požiadavky, `out.list.serial` 7.
  - `fetch_failed`: 404 na podpis, chyba siete, 404 na zoznam, zoznam starší než podpis, zoznam nad 256 kB → `Failed`, neprázdne `err`.
- [ ] **Step 2:** `python tools/hosttest.py` → nekompiluje sa.
- [ ] **Step 3:** Implementovať. Časový limit požiadavky 30 s.
- [ ] **Step 4:** `python tools/hosttest.py` → prejde.
- [ ] **Step 5:** Commit „Stiahnutie a overenie zoznamu knižníc“.

### Task 3: Aplikácia a README

**Files:**
- Modify: `src/ui/app.h`, `src/ui/app.cpp`, `src/core/i18n_texts.inc`, `README.md`, `README.cs.md`, `README.en.md`

**Interfaces:**
- Consumes: `openLibraries`, `fetchLibraries`, `setKnownCatalogs`, `updateKeys`, `readFile`, `writeFileAtomic`
- Produces: `App::loadLibraries()`, `App::useLibraries(const LibrariesDownload&)`, `App::refreshLibraries()`, člen `long long librariesSerial_`

Texty (en / cs / sk):

| Kľúč | Text |
| --- | --- |
| `libraries_refresh` | Refresh the list of libraries / Obnovit seznam knihoven / Obnoviť zoznam knižníc |
| `libraries_checking` | Checking the list of libraries… / Kontroluji seznam knihoven… / Kontrolujem zoznam knižníc… |
| `libraries_updated` | The list of libraries has been updated (%d). / Seznam knihoven byl aktualizován (%d). / Zoznam knižníc je aktualizovaný (%d). |
| `libraries_current` | The list of libraries is up to date. / Seznam knihoven je aktuální. / Zoznam knižníc je aktuálny. |

- [ ] **Step 1:** Pridať texty; `python tools/hosttest.py` → prejde (`i18n_all_keys_in_all_languages`, prípadne upraviť počet kľúčov v `test_i18n.cpp`).
- [ ] **Step 2:** `loadLibraries()` pri štarte pred prvým vykreslením: prečíta oba uložené súbory, `openLibraries(…, serial zabudovaného, …)`, pri úspechu `setKnownCatalogs`. Inak zostane zabudovaný; do záznamu ide použitý `serial`.
- [ ] **Step 3:** Vlákno v `maybeCheckUpdate` po `fetchRelease` zavolá `fetchLibraries`, aj keď kontrola verzie zlyhala. Výsledok odovzdá cez `updateMutex_`. `pollUpdateCheck` po `join` zavolá `useLibraries` skôr, než sa pri chybe verzie vráti. Nič nezobrazí.
- [ ] **Step 4:** `useLibraries` zapíše oba súbory (`writeFileAtomic`), vymení zoznam a nastaví `librariesSerial_`. Nepodarený zápis sa zapíše do záznamu a zoznam platí do zatvorenia.
- [ ] **Step 5:** V Nastaveniach pod **Kontrolovať aktualizácie automaticky** riadok `libraries_refresh` s ikonou `Icon::Update` → `refreshLibraries()`: `online()`, `run(…)`, potom `libraries_updated` s počtom, `libraries_current`, alebo chyba.
- [ ] **Step 6: README** vo všetkých troch jazykoch (en a cs preložiť). Riadok tabuľky Nastavenie:
  - „Kontrolovať aktualizácie automaticky | raz denne pri spustení zistí, či je nová verzia, a ponúkne jej inštaláciu; nainštaluje len verziu podpísanú autorom. Zároveň potichu obnoví zoznam knižníc, ak sa zmenil (predvolene zapnuté)“
  - nový riadok „Obnoviť zoznam knižníc | stiahne najnovší zoznam hneď, napríklad keď je automatická kontrola vypnutá“
  - odsek vo Vyhľadávaní v knižnici: „Zoznam knižníc je uložený v čítačke a funguje aj bez internetu. Raz denne sa Knihovníček potichu pozrie na GitHub, či nie je novší, a stiahne len zoznam podpísaný autorom. Nové knižnice tak pribúdajú bez aktualizácie aplikácie. Na GitHub sa pritom neposielajú žiadne údaje o vás ani o vašej knižnici.“
- [ ] **Step 7:** `python tools/hosttest.py` → prejde. Commit „Zoznam knižníc sa obnovuje z GitHubu raz denne“.
- [ ] **Step 8:** Po nahratí vetvy (len so súhlasom používateľa) musí prejsť *Device build*; na počítači sa `src/ui` preložiť nedá.

### Task 4: Podpisovanie

**Files:**
- Create: `tools/sign_libraries.ps1`
- Modify: `docs/podpisovanie.md`, `docs/kniznice.md`

**Interfaces:**
- Consumes: `assets/kniznice.json`, kľúč a kontroly podľa `tools/sign_release.ps1`
- Produces: `assets/kniznice.json.minisig` s poznámkou `kniznice.json <serial>`

- [ ] **Step 1:** Skript `sign_libraries.ps1 [-Key cesta]`: odmietne súbor s `\r`; odmietne `serial`, ktorý nie je väčší než v `origin/main` (ak tam súbor už je); spustí `gen_libraries.py` a `hosttest.py`; ukáže rozdiel oproti `origin/main` a vypýta si „ano“; podpíše `minisign -S -s $Key -t "kniznice.json <serial>"`; overí ako `sign_release.ps1` (algoritmus `ED`, presná poznámka, jeden z dvoch kľúčov). Nič necommituje ani nenahráva.
- [ ] **Step 2:** Overiť syntax bez podpisovania: `[System.Management.Automation.Language.Parser]::ParseFile(...)` → 0 chýb.
- [ ] **Step 3:** Dokumentácia: upraviť JSON, zvýšiť `serial`, `pwsh tools/sign_libraries.ps1`, commit, dostať do `main`. Čítačky zmenu dostanú do jedného dňa.
- [ ] **Step 4:** Commit „Podpisovanie zoznamu knižníc“.
- [ ] **Step 5 (používateľ):** podpísať prvý zoznam svojím kľúčom. Kým nie je v `main` zoznam aj podpis, aplikácia používa zabudovaný.
- [ ] **Step 6 (používateľ, na čítačke s verziou vydania):** po úplnom reštarte skontrolovať v zázname `serial`, skúsiť **Obnoviť zoznam knižníc** a výber knižnice s vypnutým Wi-Fi.
