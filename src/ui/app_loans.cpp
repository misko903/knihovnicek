// Loans from Palmknihy: the list, downloading, opening and deleting books.
#include "app_internal.h"

#include <unistd.h>

#include <algorithm>
#include <map>

#include "fsutil.h"
#include "i18n.h"
#include "katalog_client.h"
#include "palm_client.h"
#include "paths.h"
#include "util.h"

namespace kn {

namespace {

const int OPEN_TRIES = 20;         // with the pauses about a minute
const int FORMATS_TIME_S = 20;  // asking for the formats of new loans; the rest is asked next time
const int RETRY_PAUSE_S = 3;      // before a lost download is tried again
const int MAX_RECONNECTS = 2;     // then Wi-Fi is connected again, this many times in a row

}  // namespace

void App::fetchLoans(std::function<void()> then) {
    struct Account {
        PalmLogin login;
        std::shared_ptr<PalmSession> session;
        std::vector<Rent> rents;
        std::string err;  // "" = rents are its answer
    };
    auto accounts = std::make_shared<std::vector<Account>>();
    for (const PalmLogin& p : settings_.palmLogins()) accounts->push_back({p, palmSession(p.email), {}, "cancelled"});
    // the one in use, whose failure stops all, is the first
    if (accounts->empty()) accounts->push_back({{settings_.email, settings_.password}, palmSession(settings_.email), {}, ""});
    // with a library catalogue also how many e-loans are borrowed there; its failure does not stop the loans
    bool askCatalog = !settings_.catUrl.empty() && !settings_.catWebOnly &&
                      !settings_.searchOnly() && settings_.hasCatLogin();
    KatalogClient* k = askCatalog ? &katalog() : nullptr;
    // DaWinci does not state the limit, it is in the list of libraries; for the others the one found last time
    const bool dawinci = settings_.dawinci();
    int knownLimit = dawinci ? catalogEloanLimit(settings_.catUrl)
                     : settings_.catLimitUrl == settings_.catUrl ? settings_.catLimit : -1;
    auto quota = std::make_shared<LoanQuota>();
    auto formats = std::make_shared<std::map<long long, std::string>>();  // of loans that do not say
    const std::vector<long long> known = store_.formatsKnown();
    run(T("loading"),
        [accounts, k, knownLimit, quota, formats, known](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            // the library catalogue is asked at the same time; it has its own connection
            std::atomic<bool> stop{false}, done{false};
            std::thread library;
            if (k) library = std::thread([k, knownLimit, quota, &stop, &done] {
                auto start = std::chrono::steady_clock::now();
                std::string qerr;
                k->setCancel(&stop);
                if (!k->loanQuota(knownLimit, *quota, qerr)) {
                    appLog("quota failed: %s", qerr.c_str());
                    *quota = LoanQuota();
                }
                k->setCancel(nullptr);
                appLog("catalog quota: %.1f s",
                       std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count());
                done = true;
            });
            bool ok = true;
            std::vector<Rent> rents;  // of all the accounts
            for (size_t i = 0; i < accounts->size() && ok && !t.cancel.load(); ++i) {
                Account& a = (*accounts)[i];
                PalmClient palm(http, a.login.email, a.login.password, a.session, appLog);
                a.err.clear();
                if (palm.login(a.err) && palm.rents(a.rents, a.err)) {
                    a.err.clear();
                    rents.insert(rents.end(), a.rents.begin(), a.rents.end());
                } else {
                    if (a.err.empty()) a.err = "error";
                    appLog("loans of account %d failed: %s", static_cast<int>(i + 1), a.err.c_str());
                    if (i == 0) {
                        err = a.err;
                        ok = false;
                    }
                }
            }
            // only nice to know: a failure or a cancel here keeps the loans
            const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(FORMATS_TIME_S);
            for (size_t i = 0; ok && i < rents.size() && std::chrono::steady_clock::now() < end; ++i) {
                const Rent& r = rents[i];
                long long until = 0;
                if (!r.formats.empty()) continue;  // the loan says it itself
                if (std::find(known.begin(), known.end(), r.palmId) != known.end()) continue;
                if (parseTime(r.endTime, until) && until < now()) continue;
                std::string found, ferr;
                if (!fetchFormats(http, r, found, ferr)) {
                    appLog("formats %lld: %s", r.palmId, ferr.c_str());
                    break;
                }
                appLog("formats %lld: %s", r.palmId, found.c_str());
                (*formats)[r.palmId] = found;
            }
            if (k) {
                // without the loans the quota is of no use
                while (!done.load()) {
                    if (!ok || t.cancel.load()) stop = true;
                    usleep(50 * 1000);
                }
                library.join();
            }
            return ok;
        },
        [this, accounts, then, quota, formats, dawinci](bool ok, const std::string& err) {
            if (!ok) {
                draw();
                if (err != "cancelled") error(err);
                return;
            }
            loansProblem_.clear();
            for (const Account& a : *accounts) {
                if (a.err.empty()) {
                    appLog("loans: %d", static_cast<int>(a.rents.size()));
                    store_.merge(a.rents, now(), a.login.email);
                } else {
                    loansProblem_ += (loansProblem_.empty() ? "" : "\n") +
                                     Tf("account_failed", a.login.email.c_str(), errorText(a.err).c_str());
                }
            }
            quota_ = *quota;
            if (!dawinci && quota_.limit >= 0 &&
                (quota_.limit != settings_.catLimit || settings_.catLimitUrl != settings_.catUrl)) {
                settings_.catLimit = quota_.limit;
                settings_.catLimitUrl = settings_.catUrl;
            }
            for (const auto& f : *formats) store_.setFormats(f.first, f.second);
            settings_.loansUpdated = now();
            saveSettings();
            loansKnown_ = true;
            linkPending(accounts->front().rents);
            saveBooks();
            then();
            later([this] { maybeCheckUpdate(false); });  // the network is up now anyway
        });
}

// At start: forget expired books (when enabled), then welcome a new user or download new loans
// (when enabled); the update check follows.
void App::startActions() {
    if (settings_.autoClean) {
        int n = store_.cleanExpired(now());
        if (n > 0) {
            saveBooks();
            draw();
        }
        appLog("start: clean expired: %d", n);
    }
    if (!settings_.hasLogin()) {
        welcome();
        return;
    }
    if (settings_.autoDownload) syncNew();
    else maybeCheckUpdate(true);
}

// First start: what the application needs, then the e-mail and password, then the loans.
void App::welcome() {
    dialog(ICON_INFORMATION, T("welcome"), T("continue"), T("cancel"), nullptr, [this](int button) {
        draw();
        if (button != 1) return;
        askLogin([this] {
            if (settings_.autoDownload) syncNew();
            else refreshLoans();
        });
    });
}

// Downloads new loans without asking; with nothing new it just stays on the main screen.
void App::syncNew() {
    if (!online()) return;
    fetchLoans([this] {
        std::vector<long long> ids;
        for (Book* b : store_.toDownload(now())) ids.push_back(b->palmId);
        appLog("start: new loans: %d", static_cast<int>(ids.size()));
        if (ids.empty()) show(Screen::Main);
        else download(ids);
    });
}

void App::openLoans() {
    if (!settings_.hasLogin()) {
        askLogin([this] { refreshLoans(); });
        return;
    }
    if (settings_.loansUpdated == 0 && store_.visible().empty()) {  // nothing to show yet
        refreshLoans();
        return;
    }
    show(Screen::Loans);
    // Wi-Fi is never switched on for this: the books in the reader open without it
    if (!loansKnown_ && (QueryNetwork() & NET_CONNECTED) != 0)
        fetchLoans([this] { show(Screen::Loans); });
}

void App::refreshLoans() {
    if (!online()) return;
    fetchLoans([this] { show(Screen::Loans); });
}

void App::downloadNew() {
    if (!settings_.hasLogin()) {
        askLogin([this] { downloadNew(); });
        return;
    }
    if (!online()) return;
    fetchLoans([this] {
        std::vector<long long> ids;
        for (Book* b : store_.toDownload(now())) ids.push_back(b->palmId);
        std::vector<long long> deleted;
        for (Book* b : store_.deletedLoans(now())) deleted.push_back(b->palmId);
        if (ids.empty() && !deleted.empty()) {
            draw();
            dialog(ICON_QUESTION, Tf("nothing_new_deleted", static_cast<int>(deleted.size())), T("download"), T("close"),
                   nullptr, [this, deleted](int button) {
                       draw();
                       if (button == 1) download(deleted);
                   });
            return;
        }
        if (ids.empty()) {
            draw();
            info(ICON_INFORMATION, T("nothing_new"));
            return;
        }
        download(ids);
    });
}

void App::download(const std::vector<long long>& ids) {
    if (!settings_.hasLogin()) {
        askLogin([this, ids] { download(ids); });
        return;
    }
    if (!dirWritable(settings_.dir)) {
        askOtherFolder();
        return;
    }
    auto batch = std::make_shared<Batch>();
    batch->dir = settings_.dir;
    for (long long id : ids)
        if (Book* b = store_.find(id)) batch->books.push_back(*b);
    // one account after another, each with a single login
    std::stable_sort(batch->books.begin(), batch->books.end(), [this](const Book& a, const Book& b) {
        return settings_.palmLogin(a.account).email < settings_.palmLogin(b.account).email;
    });
    if (batch->books.empty() || !online()) return;
    runBatch(batch);
}

void App::runBatch(std::shared_ptr<Batch> batch) {
    batch->lost.clear();
    struct Account {
        PalmLogin login;
        std::shared_ptr<PalmSession> session;
    };
    std::vector<Account> accounts;  // of batch->books
    for (const Book& b : batch->books) {
        const PalmLogin login = settings_.palmLogin(b.account);
        accounts.push_back({login, palmSession(login.email)});
    }
    const bool single = accounts.front().login.email == accounts.back().login.email;
    run(T("loading"),
        [batch, accounts, single](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            std::unique_ptr<PalmClient> palm;
            std::string used, refused;  // the account that palm is for, and why it could not log in
            const std::vector<Book>& books = batch->books;
            for (size_t i = batch->results.size(); i < books.size() && !t.cancel.load(); ++i) {
                const Account& a = accounts[i];
                if (!palm || used != a.login.email) {
                    http.setProgress(nullptr, nullptr);
                    palm.reset(new PalmClient(http, a.login.email, a.login.password, a.session, appLog));
                    used = a.login.email;
                    refused.clear();
                    if (!palm->login(refused)) {
                        if (t.cancel.load()) break;
                        if (isConnectionError(refused)) {
                            batch->lost = refused;
                            break;
                        }
                        if (single) {
                            err = refused;
                            return false;
                        }
                    }
                    http.setProgress(&t.now, &t.total);
                }
                if (!refused.empty()) {
                    batch->results.push_back({books[i].palmId, "", refused});
                    continue;
                }
                const std::string title = withFormats(books[i].title, books[i].formats);
                t.now = 0;
                t.total = 0;
                t.setText(Tf("downloading", static_cast<int>(i + 1), static_cast<int>(books.size()), title.c_str()));
                auto pause = [&t, &title] {
                    t.now = 0;
                    t.total = 0;
                    t.setText(Tf("download_retry", title.c_str()));
                    for (int k = 0; k < RETRY_PAUSE_S * 5 && !t.cancel.load(); ++k) usleep(200 * 1000);
                    return !t.cancel.load();
                };
                Result r{books[i].palmId, "", ""};
                if (!palm->downloadAgain(books[i], batch->dir, pause, r.filename, r.err)) {
                    r.filename.clear();
                    if (t.cancel.load()) break;
                    if (isConnectionError(r.err)) {  // the next books would fail as well
                        batch->lost = r.err;
                        break;
                    }
                }
                batch->results.push_back(r);
            }
            return true;
        },
        [this, batch](bool ok, const std::string& err) {
            const bool progress = batch->stored < batch->results.size();
            for (; batch->stored < batch->results.size(); ++batch->stored) {
                const Result& r = batch->results[batch->stored];
                if (r.filename.empty()) {
                    appLog("download %lld failed: %s", r.palmId, r.err.c_str());
                    continue;
                }
                store_.markDownloaded(r.palmId, r.filename, batch->dir);
                BookReady(joinPath(batch->dir, r.filename).c_str());
                appLog("downloaded %lld -> %s", r.palmId, r.filename.c_str());
            }
            saveBooks();
            if (progress) batch->reconnects = 0;
            if (ok && !batch->lost.empty() && batch->reconnects < MAX_RECONNECTS) {
                ++batch->reconnects;
                // only the main thread may switch Wi-Fi on
                drawMessage(T("reconnecting"));
                int rc = NetConnect(nullptr);
                appLog("connection lost (%s), NetConnect rc=%d", batch->lost.c_str(), rc);
                if (rc == NET_OK) {
                    runBatch(batch);
                    return;
                }
            }
            finishBatch(*batch, ok, err);
        });
}

void App::finishBatch(const Batch& batch, bool ok, const std::string& err) {
    int done = 0, failedN = 0;
    std::vector<std::string> files;
    std::string one;  // format and size of the last one
    std::string failed;
    for (size_t i = 0; i < batch.books.size(); ++i) {
        const bool tried = i < batch.results.size();
        if (tried && !batch.results[i].filename.empty()) {
            ++done;
            files.push_back(batch.results[i].filename);
            if (Book* b = store_.find(batch.books[i].palmId)) one = bookFormat(store_, *b);
        } else if (tried || !batch.lost.empty()) {  // else cancelled before its turn
            ++failedN;
            failed += batch.books[i].title + ": " + errorText(tried ? batch.results[i].err : batch.lost) + "\n";
        }
    }
    const std::string doneText = withFormats(Tf("downloaded_n", done), done == 1 ? one : formatCounts(files));
    screen_ = Screen::Loans;
    draw();
    if (!ok) {
        if (err != "cancelled") error(err);
        else if (done > 0) info(ICON_INFORMATION, doneText);
        return;
    }
    std::string text = doneText;
    if (failedN) text += "\n" + Tf("failed_n", failedN, failed.c_str());
    info(failedN ? ICON_WARNING : ICON_INFORMATION, text);
}

void App::bookTap(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b) return;
    if (store_.fileExists(*b)) openBook(store_.filePath(*b));
    else if (store_.isExpired(*b, now())) bookInfo(palmId);
    else download({palmId});
}

void App::bookMenu(long long palmId) {
    enum { Open = 1, Download, BorrowAgain, Info, Delete };
    Book* b = store_.find(palmId);
    if (!b) return;
    bool file = store_.fileExists(*b);
    std::vector<std::pair<int, std::string>> items;
    if (file) items.push_back({Open, T("open")});
    else if (!store_.isExpired(*b, now())) items.push_back({Download, T("download")});
    if (store_.isExpired(*b, now())) items.push_back({BorrowAgain, T("borrow_again")});
    items.push_back({Info, T("book_info")});
    items.push_back({Delete, file ? T("delete_file") : T("remove_from_list")});
    std::string path = store_.filePath(*b);
    popupMenu(b->title, items, lastTapX_, lastTapY_, [this, palmId, path, file](int index) {
        draw();
        if (index == Open) openBook(path);
        else if (index == Download) download({palmId});
        else if (index == BorrowAgain) borrowAgain(palmId);
        else if (index == Info) bookInfo(palmId);
        else if (index == Delete) file ? deleteBook(palmId) : removeBook(palmId);
    });
}

// Title, authors and status; an expired book without a file can be borrowed again or leave the list.
void App::bookInfo(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b) return;
    std::string text = b->title;
    if (!b->authors.empty()) text += "\n" + b->authors;
    text += "\n" + bookStatus(store_, *b, now());
    draw();
    if (store_.fileExists(*b) || !store_.isExpired(*b, now())) {
        info(ICON_INFORMATION, text);
        return;
    }
    dialog(ICON_INFORMATION, text, T("borrow_again"), T("remove_from_list"), T("close"), [this, palmId](int button) {
        if (button == 1) {
            draw();
            borrowAgain(palmId);
            return;
        }
        if (button == 2) {
            store_.deleteBook(palmId, now());
            saveBooks();
            appLog("removed %lld", palmId);
        }
        draw();
    });
}

// Finds an expired book in the chosen library; borrowing goes on from its detail as usual. The new loan
// may have the same Palmknihy number, BookStore::merge counts with it.
void App::borrowAgain(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b || !canSearch()) return;
    appLog("borrow again: %lld", palmId);
    runSearch(b->title, 1);
}

// A book without a file: an active loan leaves the list until it expires, so it is confirmed.
void App::removeBook(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b) return;
    dialog(ICON_QUESTION, Tf("confirm_remove", b->title.c_str()), T("yes"), T("no"), nullptr,
           [this, palmId](int button) {
               if (button == 1) {
                   store_.deleteBook(palmId, now());
                   saveBooks();
                   appLog("removed %lld", palmId);
               }
               draw();
           });
}

// The system reader starts on top of the applications only when this one is gone:
// so it closes after a successful OpenBook. The firmware refuses (rc 1) a book downloaded by this very
// process, however long it waits (30 tries in 2 minutes with a PDF), and opens it at once after a
// restart of the application. So a refused book is opened by a new process (OPEN_PATH, tryOpen).
void App::openBook(const std::string& path) {
    iv_filetype* ft = FileType(path.c_str());
    const char* handler = GetFileHandler(path.c_str());
    appLog("open %s (handler %s, program %s)", path.c_str(), handler ? handler : "-",
           ft && ft->program ? ft->program : "-");
    int rc = OpenBook(path.c_str(), "", 0);
    appLog("OpenBook rc=%d", rc);
    if (rc == 0) {
        CloseApp();
        return;
    }
    if (writeFileAtomic(OPEN_PATH, path)) {
        openPath_ = path;
        draw();  // the waiting message stays until the new process draws its own
        if (restartApp()) return;
        openPath_.clear();
        removeFile(OPEN_PATH);
    }
    draw();
    info(ICON_WARNING, T("open_from_library"));
}

void App::tryOpen() {
    if (openPath_.empty()) return;
    int rc = OpenBook(openPath_.c_str(), "", 0);
    ++openTries_;
    appLog("OpenBook after restart rc=%d, try %d", rc, openTries_);
    if (rc == 0) {
        openPath_.clear();
        CloseApp();
        return;
    }
    if (openTries_ < OPEN_TRIES) {
        SetHardTimer("kn_open", openTimer, OPEN_PAUSE_MS);
        return;
    }
    openPath_.clear();
    draw();
    info(ICON_WARNING, T("open_from_library"));
}

void App::cancelOpen() {
    appLog("open: cancelled");
    removeFile(OPEN_PATH);
    openPath_.clear();
    draw();
}

void App::deleteBook(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b) return;
    dialog(ICON_QUESTION, Tf("confirm_delete", b->title.c_str()), T("yes"), T("no"), nullptr,
           [this, palmId](int button) {
               if (button == 1) {
                   store_.deleteBook(palmId, now());
                   saveBooks();
                   appLog("deleted %lld", palmId);
               }
               draw();
           });
}

// Forgetting the login needs a confirmation; "Cancel" is the first (preselected) button so a
// stray tap or OK press keeps the login.
void App::confirmLogout() {
    std::string text = Tf("confirm_logout", settings_.email.c_str());
    if (!later_.empty()) text += std::string("\n") + T("later_logout");
    dialog(ICON_QUESTION, text, T("cancel"), T("forget"), nullptr,
           [this](int button) {
               if (button == 2) {
                   settings_.forgetLogins();
                   katalog_.reset();
                   palmSessions_.clear();
                   loansProblem_.clear();
                   settings_.searchHistory.clear();
                   later_.clear();
                   removeFile(LATER_PATH);
                   quota_ = LoanQuota();
                   pending_.clear();
                   loansKnown_ = false;
                   settings_.loansUpdated = 0;
                   saveSettings();
                   appLog("login forgotten");
               }
               draw();
           });
}

void App::cleanExpired() {
    dialog(ICON_QUESTION, T("confirm_clean"), T("yes"), T("no"), nullptr, [this](int button) {
        if (button != 1) {
            draw();
            return;
        }
        int n = store_.cleanExpired(now());
        saveBooks();
        appLog("clean expired: %d", n);
        draw();
        info(ICON_INFORMATION, n > 0 ? Tf("deleted_n", n) : T("nothing_expired"));
    });
}

// The folder for books cannot be written to, for example the SD card is out: offer to choose another one.
void App::askOtherFolder() {
    appLog("download folder not writable: %s", settings_.dir.c_str());
    draw();
    dialog(ICON_WARNING, Tf("download_folder_bad", settings_.dir.c_str()), T("choose_folder"), T("close"), nullptr,
           [this](int button) {
               if (button == 1) openFolderBrowser();
               else draw();
           });
}

void App::openFolderBrowser() {
    folderDir_ = isDir(settings_.dir) && !storageRoot(settings_.dir).empty() ? settings_.dir : "";
    show(Screen::Folder);
}

void App::newFolder() {
    keyboard(T("folder_name"), "", false, [this](bool ok, const std::string& name) {
        if (!ok || name.empty()) {
            draw();
            return;
        }
        std::string path = joinPath(folderDir_, name);
        if (!validFolderName(name) || !makeDirs(path)) {
            appLog("cannot create folder %s", path.c_str());
            draw();
            info(ICON_WARNING, T("bad_folder_name"));
            return;
        }
        folderDir_ = path;
        show(Screen::Folder);
    });
}

}  // namespace kn
