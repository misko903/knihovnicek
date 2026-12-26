// Borrowing in the library and waiting for the loan in Palmknihy.
#include "app_internal.h"

#include <unistd.h>

#include <algorithm>

#include "arl.h"
#include "dawinci.h"
#include "fsutil.h"
#include "i18n.h"
#include "katalog_client.h"
#include "palm_client.h"
#include "paths.h"
#include "portal.h"

namespace kn {

namespace {

const int LOAN_WAIT_S = 180;  // a new loan appears in Palmknihy about a minute after borrowing
const int LOAN_PAUSE_S = 10;

struct DawinciAnswer {  // written by the task, read after it has finished
    bool posted = false;
    std::string message;
};

}  // namespace

bool App::isBorrowed(const Work& w) {
    if (pending(w.workId)) return true;  // also when the last list of the catalogue failed
    if (std::find(quota_.works.begin(), quota_.works.end(), w.workId) != quota_.works.end()) return true;
    Book* b = store_.forWork(w.workId, settings_.catUrl, "", now());  // only a remembered loan, no guessing
    return b != nullptr;
}

PendingLoan* App::pending(long long workId) {
    for (PendingLoan& p : pending_)
        if (p.workId == workId) return &p;
    return nullptr;
}

App::BookAction App::detailAction(Book** book) {
    if (!isBorrowed(work_)) return BookAction::Borrow;
    if (pending(work_.workId)) return BookAction::Wait;
    Book* b = store_.forWork(work_.workId, settings_.catUrl, work_.title, now());
    if (book) *book = b;
    if (!b) return BookAction::Loans;
    return store_.fileExists(*b) ? BookAction::Open : BookAction::Download;
}

void App::detailButton() {
    Book* b = nullptr;
    switch (detailAction(&b)) {
        case BookAction::Borrow:
            if (settings_.searchOnly()) {
                const bool portal = settings_.portal();
                const std::string url = portal ? portalRecordUrl(settings_.catalog(), work_.palmId)
                                               : arlLoanUrl(settings_.catalog(), work_.workId);
                std::string text = Tf(portal ? "borrow_portal" : "borrow_on_web", url.c_str());
                if (!portal && url != settings_.catUrl) text += std::string("\n") + T("loan_link_beta");
                showAddress(text, url);
                return;
            }
            if (settings_.hasCatLogin()) {
                if (settings_.dawinci()) askDawinci(work_);
                else borrow(work_);
                return;
            }
            draw();  // the button is inverted
            info(ICON_INFORMATION, T(settings_.dawinci() ? "no_card_login" : "no_cat_login"));
            return;
        case BookAction::Open:
            openBook(store_.filePath(*b));
            return;
        case BookAction::Download:
            download({b->palmId});
            return;
        case BookAction::Wait:
            if (online()) awaitLoan(work_.workId);
            return;
        case BookAction::Loans:  // a loan that the stored list does not have
            if (settings_.hasLogin()) refreshLoans();
            else openLoans();
            return;
    }
}

void App::borrow(const Work& w) {
    if (!online()) return;
    KatalogClient* k = &katalog();
    auto posted = std::make_shared<bool>(false);  // written by the task, read after it has finished
    long long workId = w.workId;
    run(T("borrowing"),
        [k, workId, posted](Task& t, std::string& err) {
            k->setCancel(&t.cancel);
            bool sent = false;
            bool ok = k->borrow(workId, sent, err);
            *posted = sent;
            return ok;
        },
        [this, posted, w](bool ok, const std::string& err) {
            if (ok) borrowed(w);
            else borrowFailed(*posted, err);
        });
}

void App::borrowed(const Work& w) {
    if (quota_.known()) ++quota_.active;
    quota_.works.push_back(w.workId);
    if (later_.remove(settings_.catUrl, w.workId)) saveLater();
    PendingLoan p;
    p.workId = w.workId;
    p.title = w.title;
    if (w.workId == work_.workId) p.formats = formats_;
    p.known = loansKnown_;
    if (loansKnown_) p.before = store_.endTimes(settings_.email);
    pending_.push_back(p);
    draw();
    awaitLoan(w.workId);
}

void App::borrowFailed(bool posted, const std::string& err) {
    draw();
    if (borrowOutcomeUnknown(posted, err)) {
        appLog("borrow unknown: %s", err.c_str());
        info(ICON_WARNING, T("borrow_unknown"));
    } else if (err != "cancelled") {
        appLog("borrow failed: %s", err.c_str());
        bool card = err == "cat_bad_login" && settings_.dawinci();
        info(ICON_WARNING, card ? T("bad_card_login") : catalogErrorText(err));
    }
}

void App::askDawinci(const Work& w) {
    if (!online()) return;
    KatalogClient* k = &katalog();
    auto notice = std::make_shared<std::string>();
    long long workId = w.workId;
    run(T("loading"),
        [k, workId, notice](Task& t, std::string& err) {
            k->setCancel(&t.cancel);
            return k->dawinciNotice(workId, *notice, err);
        },
        [this, w, notice](bool ok, const std::string& err) {
            if (!ok) {
                borrowFailed(false, err);
                return;
            }
            draw();
            std::string terms = notice->empty() ? std::string(T("borrow_no_notice")) : Tf("borrow_notice", notice->c_str());
            dialog(ICON_QUESTION, Tf("borrow_ask", w.title.c_str()) + "\n\n" + terms, T("borrow"), T("cancel"), nullptr,
                   [this, w, notice](int button) {
                       draw();
                       if (button == 1) borrowDawinci(w, *notice);
                   });
        });
}

void App::borrowDawinci(const Work& w, const std::string& agreed) {
    if (!online()) return;
    KatalogClient* k = &katalog();
    auto a = std::make_shared<DawinciAnswer>();
    long long workId = w.workId;
    run(T("borrowing"),
        [k, workId, agreed, a](Task& t, std::string& err) {
            k->setCancel(&t.cancel);
            return k->borrowDawinci(workId, agreed, a->posted, a->message, err);
        },
        [this, w, a](bool ok, const std::string& err) { dawinciAnswered(w, ok, a->posted, a->message, err); });
}

void App::askTerms(const Work& w, const std::string& terms) {
    dialog(ICON_QUESTION, Tf("borrow_terms", terms.c_str()), T("borrow_agree"), T("cancel"), nullptr,
           [this, w](int button) {
               draw();
               if (button != 1 || !online()) return;
               KatalogClient* k = &katalog();
               auto a = std::make_shared<DawinciAnswer>();
               long long workId = w.workId;
               run(T("borrowing"),
                   [k, workId, a](Task& t, std::string& err) {
                       k->setCancel(&t.cancel);
                       return k->acceptDawinciTerms(workId, a->posted, a->message, err);
                   },
                   [this, w, a](bool ok, const std::string& err) {
                       dawinciAnswered(w, ok, a->posted, a->message, err);
                   });
           });
}

void App::dawinciAnswered(const Work& w, bool ok, bool posted, const std::string& message, const std::string& err) {
    if (ok) {
        borrowed(w);
    } else if (err == "cat_terms") {
        draw();
        askTerms(w, message);
    } else if (err == "cat_answer" || err == "cat_refused") {
        const char* result = T(err == "cat_refused" ? "not_borrowed" : "borrow_unknown");
        draw();
        info(ICON_WARNING, message.empty() ? std::string(result)
                                           : Tf("borrow_answer", message.c_str()) + "\n\n" + result);
    } else {
        borrowFailed(posted, err);
    }
}

void App::linkPending(const std::vector<Rent>& rents) {
    for (size_t i = 0; i < pending_.size();) {
        long long id = matchLoan(rents, pending_[i], now());
        if (id) {
            store_.link(id, pending_[i].workId, settings_.catUrl);
            store_.setFormats(id, pending_[i].formats);
            appLog("loan %lld is record %lld", id, pending_[i].workId);
            pending_.erase(pending_.begin() + static_cast<long>(i));
        } else {
            ++i;
        }
    }
}

// The form "It works for me" with this library filled in; the reader sends it from a phone.
void App::loanWorks() {
    const std::string name = catalogName(settings_.catUrl);
    showAddress(T("loan_works_text"),
                feedbackUrl(Feedback::Works, orEmpty(GetDeviceModel()), orEmpty(GetSoftwareVersion()), KN_VERSION,
                            name.empty() ? settings_.catUrl : name));
}

// Palmknihy lists a new loan about a minute after the library lent it. The loan itself is safe
// whatever happens here: after a cancel or a failure it can be downloaded later as any other.
void App::awaitLoan(long long workId) {
    if (!settings_.hasLogin()) {
        askLogin([this, workId] { awaitLoan(workId); });
        return;
    }
    if (!dirWritable(settings_.dir)) {
        askOtherFolder();
        return;
    }
    PendingLoan* found = pending(workId);
    if (!found) return;
    struct Wait {
        std::vector<Rent> rents;  // the last answer
        bool listed = false;      // rents is filled
        Result file{0, "", ""};
        PendingLoan loan;
    };
    auto w = std::make_shared<Wait>();
    w->loan = *found;
    std::string email = settings_.email, password = settings_.password, dir = settings_.dir;
    auto session = palmSession(email);
    run(T("loan_waiting"),
        [w, email, password, session, dir](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            PalmClient palm(http, email, password, session, appLog);
            if (!palm.login(err)) return false;
            auto end = std::chrono::steady_clock::now() + std::chrono::seconds(LOAN_WAIT_S);
            while (!t.cancel.load()) {
                std::vector<Rent> rents;
                std::string rerr;
                long long id = 0;
                if (palm.rents(rents, rerr)) {
                    w->rents = rents;
                    w->listed = true;
                    id = matchLoan(rents, w->loan, now());
                } else {
                    appLog("waiting for the loan: %s", rerr.c_str());  // the next try may work
                }
                for (const Rent& r : rents) {
                    if (!id || r.palmId != id) continue;
                    Book b;
                    b.palmId = r.palmId;
                    b.variantPalmId = r.variantPalmId;
                    b.title = r.title;
                    t.setText(Tf("downloading", 1, 1, withFormats(b.title, r.formats.empty() ? w->loan.formats : r.formats).c_str()));
                    http.setProgress(&t.now, &t.total);
                    w->file.palmId = id;
                    w->file.err.clear();
                    if (palm.download(b, dir, w->file.filename, w->file.err)) return true;
                    w->file.filename.clear();
                    if (t.cancel.load()) return false;
                    http.setProgress(nullptr, nullptr);
                    t.now = 0;
                    t.total = 0;
                    if (w->file.err != "pending" && !isConnectionError(w->file.err)) return true;  // reported by finish
                    t.setText(T("loan_waiting"));
                    break;
                }
                if (std::chrono::steady_clock::now() >= end) return true;
                for (int i = 0; i < LOAN_PAUSE_S * 5 && !t.cancel.load(); ++i) usleep(200 * 1000);
            }
            return false;
        },
        [this, w, workId, dir, email](bool ok, const std::string& err) {
            if (PendingLoan* p = pending(workId)) *p = w->loan;
            if (w->listed) {
                store_.merge(w->rents, now(), email);
                loansKnown_ = true;
                settings_.loansUpdated = now();
                saveSettings();
                linkPending(w->rents);
            }
            const Result& f = w->file;
            if (!f.filename.empty()) {
                store_.markDownloaded(f.palmId, f.filename, dir);
                BookReady(joinPath(dir, f.filename).c_str());
                appLog("downloaded %lld -> %s", f.palmId, f.filename.c_str());
            }
            saveBooks();
            draw();
            if (!f.filename.empty()) {
                std::string path = joinPath(dir, f.filename);
                Book* b = store_.find(f.palmId);
                std::string text = Tf("loan_ready", b ? withFormats(b->title, bookFormat(store_, *b)).c_str() : "");
                // once for each library: the whole way from the library to the file has just worked
                const bool ask = dwLoanUntested(settings_.catalog()) && settings_.askFeedback(settings_.catUrl);
                if (ask) {
                    saveSettings();
                    text += std::string("\n\n") + T("loan_feedback");
                }
                dialog(ICON_INFORMATION, text, T("open"), T("later"), ask ? T("let_know") : nullptr,
                       [this, path](int button) {
                           if (button == 3) {
                               loanWorks();
                               return;
                           }
                           draw();
                           if (button == 1) openBook(path);
                       });
            } else if (!ok) {
                if (err != "cancelled") error(err);
            } else if (f.palmId && f.err != "pending") {
                error(f.err);
            } else {
                info(ICON_INFORMATION, T("borrow_not_yet"));
            }
        });
}

}  // namespace kn
