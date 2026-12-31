// The application: screens (main menu, loans, settings, folder browser) drawn with InkView.
// Network work runs in a background thread while a busy screen with a Cancel button is shown.
#pragma once
#include <atomic>
#include <chrono>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "books.h"
#include "icons.h"
#include "katalog.h"
#include "later.h"
#include "libraries_client.h"
#include "palm_session.h"
#include "qr.h"
#include "settings.h"
#include "update.h"
#include "view.h"

struct ibitmap_s;  // InkView bitmap

namespace kn {

class KatalogClient;

class App {
public:
    App();
    ~App();
    int onEvent(int type, int par1, int par2);
    void pollTask();    // timer: updates the progress window, finishes the background task
    void cancelTask();  // the Cancel button of the progress window
    void pollUpdateCheck();  // timer: result of the automatic update check
    void tryOpen();          // timer: opens openPath_ after a restart, again when refused
    void pollBook();         // timer: description and cover of the book detail
    void pollFormats();      // timer: formats of the books in a list

    // State shared with the background task.
    struct Task {
        std::atomic<bool> cancel{false}, done{false};
        std::atomic<long long> now{0}, total{0};  // bytes of the running download (0 = unknown)
        std::mutex mutex;
        std::string text;  // shown on the busy screen
        bool ok = false;
        std::string err;
        void setText(const std::string& t) {
            std::lock_guard<std::mutex> lock(mutex);
            text = t;
        }
    };

private:
    enum class Screen { Main, Loans, Settings, About, Folder, Search, Results, Later, Detail, Address, Libraries };
    struct Row {
        std::string title, subtitle;
        std::function<void()> action;
        Icon icon = Icon::None;
        std::function<void()> hold;  // long press; none -> the same as a tap
        bool bold = false;           // title in bold (only drawn for rows with a subtitle)
        bool wrap = false;           // a long title on two lines (only for rows with a subtitle)
        long long palmId = 0;        // a book of the library whose formats are looked for: its number,
        std::string record{};        // or the page of the record that has it
    };
    struct Result {
        long long palmId;
        std::string filename, err;
    };

    // screens
    void show(Screen s);
    void buildRows();
    void buildFolderRows();
    void draw();
    void drawRow(int index);  // of rows_, on the current page
    void drawMessage(const char* text, const char* button = nullptr);  // the only thing on the screen
    void drawButton(const char* text);  // the wide button at the bottom
    bool onButton(int x, int y) const;
    // Screen::Detail: the button row, split when the book can be put on (or off) the list for later
    void drawDetailButtons();
    bool hasLaterButton();
    void drawDetail();  // Screen::Detail below the header
    void drawCover();   // the cover box only
    void drawDescription();
    void turnPage(int step);  // of the list or of the description of a book
    void turnDescription(int step);
    // Screen::Address: the text (with the address in it) and the QR code of the address for a phone, and a button
    // for the browser of the reader when it has one: opens the address, or searches the catalogue there (webSearch).
    void showAddress(const std::string& text, const std::string& url, bool webSearch = false);
    void drawAddress();
    void updateProgress();
    void tap(int x, int y, bool hold = false);
    void back();

    // background work: work runs in a thread (no InkView calls, no access to store_ from the main
    // thread meanwhile); finish runs on the main thread. A cancelled task finishes with err "cancelled".
    void run(const std::string& text, std::function<bool(Task&, std::string&)> work,
             std::function<void(bool, const std::string&)> finish);

    // actions
    void askLogin(std::function<void()> then);
    void keyboard(const char* title, const std::string& init, bool password,
                  std::function<void(bool, const std::string&)> done);
    void editText(const char* title, const std::string& value, bool password, std::function<void(const std::string&)> save);
    void setPalmLogin(const std::string& email, const std::string& password);  // of the account in use
    std::shared_ptr<PalmSession> palmSession(const std::string& email);
    bool online();
    void fetchLoans(std::function<void()> then);  // login + rents, then merge + save
    void startActions();
    void welcome();
    void syncNew();
    void openLoans();  // the stored list at once; refreshed when online, once per session
    void refreshLoans();  // asks Palmknihy; a failure leaves the stored list on the screen
    void downloadNew();
    void loanWorks();  // QR code of the form saying that borrowing in this library works
    // Waits until the book just borrowed in the catalogue appears in Palmknihy, and downloads it.
    void awaitLoan(long long workId);
    void linkPending(const std::vector<Rent>& rents);  // after the answer was merged into store_
    void download(const std::vector<long long>& ids);
    // One download of several books, over more background tasks when the connection gets lost.
    struct Batch {
        std::vector<Book> books;      // copies: the thread never touches store_
        std::vector<Result> results;  // finished books, in the order of books
        size_t stored = 0;            // results already put in store_
        int reconnects = 0;           // in a row without a finished book
        std::string dir, lost;        // lost: the connection error that stopped the task, "" = none
    };
    void runBatch(std::shared_ptr<Batch> batch);
    void finishBatch(const Batch& batch, bool ok, const std::string& err);
    void bookTap(long long palmId);   // the main action: open, download, or the info of an expired one
    void bookMenu(long long palmId);  // long press: every action for the book
    void bookInfo(long long palmId);
    void borrowAgain(long long palmId);
    void removeBook(long long palmId);
    void confirmLogout();
    void openBook(const std::string& path);
    void cancelOpen();
    void deleteBook(long long palmId);
    void cleanExpired();
    void openFolderBrowser();
    void askOtherFolder();
    void newFolder();
    // library catalogue
    KatalogClient& katalog();  // the client for the current settings (main thread, before run())
    void showLibraries();   // Screen::Libraries, or the menu below when there is nothing to switch
    void chooseAccount(const SavedLibrary& account);
    void addAccount();  // another reader's login to the chosen library
    void askAccount(std::shared_ptr<SavedLibrary> a, int step);  // one keyboard after another; nothing is kept before the end
    void chooseCatalog();   // menu: find, Slovak or Czech regions, the portal, a custom address
    void findLibrary(const std::string& text);
    void chooseRegion(bool czech);
    void chooseRegionCatalog(const std::string& region);
    void chooseKnownCatalog(const std::string& header, const std::vector<const KnownCatalog*>& found);
    void chooseCatalogPage(const std::string& header, const std::vector<std::pair<std::string, std::string>>& list,
                           size_t first);  // url, name
    void editCatalogUrl();
    void detectCatalog(const CatalogUrl& u);  // a typed address: Tritius or DaWinci?
    void saveKnownCatalog(const std::string& url);  // its system is known from the list or from the address
    void saveCatalog(const std::string& url, bool dawinci);
    void leaveCatalog();  // forgets what was read from the catalogue used so far
    void showWebCatalog();  // Screen::Address of a catalogue that the app cannot search
    void searchOnWeb();     // asks what to look for and opens the results in the browser of the reader
    void openBrowser(const std::string& url);
    bool canSearch();   // else says why: no library is chosen, or it has to be searched on the web
    void openSearch();  // recent searches, or the keyboard when there are none
    void searchDialog(const std::string& text);
    void runSearch(const std::string& query, int page, int step = 1);  // step: see KatalogClient::search
    void openDetail(const Work& w);
    void closeDetail();  // back to the same page of the list it was opened from
    Row workRow(const Work& w);  // a book of the library in a list
    // Formats of the books on the screen, one after another in the background; the rows are completed as they come.
    void loadFormats();
    bool takeFormats();  // what has come so far; true when there is something new
    void toggleLater(const Work& w);  // on the list for later / off it; the caller draws, a message comes after
    bool saveLater();
    void loadBook();     // description and cover in the background; without them the rest still works
    // The button of the detail: Borrow, or what can be done with a book that is borrowed already.
    enum class BookAction { Borrow, Open, Download, Wait, Loans };
    BookAction detailAction(Book** book = nullptr);
    void detailButton();
    bool isBorrowed(const Work& w);
    PendingLoan* pending(long long workId);
    void borrow(const Work& w);
    void askDawinci(const Work& w);  // shows what the library charges, then borrowDawinci
    void borrowDawinci(const Work& w, const std::string& agreed);
    void askTerms(const Work& w, const std::string& terms);  // of the library, then orders the book
    void dawinciAnswered(const Work& w, bool ok, bool posted, const std::string& message, const std::string& err);
    void borrowed(const Work& w);    // after the library has lent the book
    void borrowFailed(bool posted, const std::string& err);
    void maybeCheckUpdate(bool connect);
    void checkUpdateNow();
    // the list of libraries: the built-in one, or a newer one kept in the reader
    void loadLibraries();
    void useLibraries(const LibrariesDownload& d);  // keeps it and offers it from now on
    void followLibraries();  // the chosen library may have changed in the list
    void refreshLibraries();                        // from Settings; the automatic check is silent
    void offerUpdate(const Release& rel);
    void installUpdate(const Release& rel);

    // helpers
    void installLauncher();
    bool finishUpdate();  // true when it shows a message (startActions follow it)
    void installIcons();
    void installCertificates();
    void registerDesktop();
    bool writeDesktop(const std::string& text, const std::string& out);  // the old and the new view.json
    bool restartApp();
    void saveBooks();
    void saveSettings();
    std::string resultsTitle() const;
    void error(const std::string& err);

    Screen screen_ = Screen::Main;
    std::vector<Row> rows_;
    std::unique_ptr<Pager> pager_;
    Settings settings_;
    BookStore store_;
    std::unique_ptr<KatalogClient> katalog_;
    std::map<std::string, std::shared_ptr<PalmSession>> palmSessions_;  // by e-mail; used by one task at a time
    std::string loansProblem_;  // the other accounts whose loans were not loaded last time, and why
    SearchResult results_;    // Screen::Results
    Work work_;               // Screen::Detail
    LaterList later_;
    Screen detailFrom_ = Screen::Results;  // list to return to from the detail: Results or Later
    int resultsPage_ = 0;     // and its page
    std::string addressText_;  // Screen::Address
    QrCode addressQr_;
    std::string addressUrl_;
    bool addressSearch_ = false;   // the button searches the catalogue
    bool addressBrowser_ = false;  // there is a browser, so there is the button
    Screen addressFrom_ = Screen::Main;  // the screen to return to from the address, and its page
    int addressPage_ = 0;
    Screen librariesFrom_ = Screen::Main;  // the same for the libraries
    int startPage_ = 0;       // list page for the next draw of a new screen
    // Download of the description and the cover of one book. The thread holds it too, so it may
    // outlive the application object.
    struct BookJob {
        std::atomic<bool> cancel{false}, descDone{false}, done{false};
        std::string desc, descErr, formats;  // written by the thread before descDone
        std::string cover, coverErr;  // written by the thread before done
    };
    std::shared_ptr<BookJob> bookJob_;
    // Formats of the books in a list, read like BookJob.
    struct FormatsJob {
        std::atomic<bool> cancel{false}, done{false};
        std::vector<std::pair<long long, std::string>> books;  // Row::palmId, Row::record
        std::mutex mutex;
        std::map<std::string, std::string> found;  // under the mutex; keys as in formatsOf_
    };
    std::shared_ptr<FormatsJob> formatsJob_;
    std::map<std::string, std::string> formatsOf_;  // formatsKey -> formats or NO_FORMATS, for this session
    long long bookId_ = 0;  // palmId (or -workId) of the data below or of the running job; 0 = load again
    ibitmap_s* cover_ = nullptr;
    std::string desc_;     // starts with the formats
    std::string formats_;  // of the same book, "" = not known
    bool descReady_ = false;              // false: still loading
    std::vector<std::string> descPages_;  // desc_ cut for the screen, empty = not cut yet
    int descPage_ = 0, descY_ = 0, descH_ = 0;
    int coverX_ = 0, coverY_ = 0, coverW_ = 0, coverH_ = 0;
    int buttonY_ = 0, buttonH_ = 0;  // the wide button (Borrow, Cancel)
    std::chrono::steady_clock::time_point detailShown_;
    std::vector<PendingLoan> pending_;  // borrowed in this session, not in Palmknihy yet
    bool loansKnown_ = false;           // store_ holds an answer of Palmknihy from this session
    LoanQuota quota_;         // e-loans left in the library catalogue, from the last loan download
    std::string folderDir_;  // folder browser: current folder, "" = storage list
    std::string openPath_;  // the book being opened, "" = none; nothing else is drawn meanwhile
    int openTries_ = 0;
    bool started_ = false;
    bool darkSupported_ = false;  // the firmware has a dark mode
    std::unique_ptr<Task> task_;
    std::thread thread_;
    std::function<void(bool, const std::string&)> finish_;
    long long taskStart_ = 0;
    std::string progressShown_;
    int progressPercent_ = -1;
    int lastTapX_ = 0, lastTapY_ = 0;
    bool held_ = false;  // a long press was handled: the pointer-up that follows is not a tap
    std::thread updateThread_;
    std::atomic<bool> updateDone_{false};
    std::mutex updateMutex_;
    bool updateAsked_ = false, librariesAsked_ = false;  // what the thread was started for
    bool updateOk_ = false;
    Release updateRelease_;
    std::string updateErr_;
    LibrariesCheck librariesCheck_ = LibrariesCheck::Failed;  // found by the same thread, under updateMutex_
    LibrariesDownload librariesNew_;
    std::string librariesErr_;
    long long librariesSerial_ = 0;  // of the list in use
    int width_ = 0, height_ = 0, headerH_ = 0, footerH_ = 0, rowH_ = 0, margin_ = 0;
};

// Runs fn from the event loop a moment later (outside keyboard and dialog callbacks).
void later(std::function<void()> fn);
void appLog(const char* fmt, ...);

}  // namespace kn
