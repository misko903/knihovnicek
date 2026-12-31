// Screens of the application: rows, drawing and taps.
#include "app_internal.h"

#include <algorithm>
#include <cstdio>
#include <ctime>

#include "dark.h"
#include "fsutil.h"
#include "i18n.h"
#include "paths.h"

namespace kn {

namespace {

const int EXPIRING_DAYS = 3;  // the main screen warns about loans ending this soon

}  // namespace

void App::show(Screen s) {
    screen_ = s;
    pager_.reset();
    draw();
}

void App::buildRows() {
    rows_.clear();
    switch (screen_) {
        case Screen::Main: {
            std::string searchedIn = catalogLabel(settings_.catUrl);
            for (const SavedLibrary& l : settings_.savedLibraries)
                if (l.url == settings_.catUrl) {  // more accounts there: say which one borrows
                    searchedIn = settings_.chosen().login() + " · " + searchedIn;  // first: a long name gets cut
                    break;
                }
            const std::string soon = expiringText(store_, now(), EXPIRING_DAYS);
            rows_.push_back({T("search"), searchedIn, [this] { openSearch(); }, Icon::Search});
            std::string loansNote = quotaText(quota_);
            if (!soon.empty()) loansNote += (loansNote.empty() ? "" : " · ") + soon;
            if (!settings_.savedLibraries.empty())
                rows_.push_back({T("my_libraries"), "", [this] { showLibraries(); }, Icon::Key});
            rows_.push_back({T("my_loans"), loansNote,
                             [this] { openLoans(); }, Icon::Books});
            int saved = static_cast<int>(later_.of(settings_.catUrl).size());
            if (saved) rows_.push_back({T("for_later"), bookCount(saved), [this] { show(Screen::Later); }, Icon::BookEmpty});
            rows_.push_back({T("download_new"), "", [this] { downloadNew(); }, Icon::Download});
            rows_.push_back({T("clean_expired"), "", [this] { cleanExpired(); }, Icon::Trash});
            rows_.push_back({T("settings"), "", [this] { show(Screen::Settings); }, Icon::Gear});
            rows_.push_back({T("about"), "", [this] { show(Screen::About); }, Icon::Info});
            rows_.push_back({T("exit_app"), "", [] { CloseApp(); }, Icon::Exit});
            break;
        }
        case Screen::Loans: {
            rows_.push_back({T("loans_refresh"), loansProblem_.empty() ? loansUpdatedText(settings_.loansUpdated) : loansProblem_,
                             [this] { refreshLoans(); }, Icon::Update});
            const size_t head = rows_.size();
            auto todo = store_.toDownload(now());
            if (!todo.empty()) {
                std::vector<long long> ids;
                for (Book* b : todo) ids.push_back(b->palmId);
                rows_.push_back({std::string(T("download_all")) + " (" + std::to_string(ids.size()) + ")", "",
                                 [this, ids] { download(ids); }, Icon::Download});
            }
            const bool accounts = store_.manyAccounts();
            for (Book* b : store_.visible(now())) {
                long long id = b->palmId;
                std::string sub = bookStatus(store_, *b, now());
                if (accounts) sub += " · " + b->account.substr(0, b->account.find('@'));
                if (!b->authors.empty()) sub += " · " + b->authors;  // the date first: long author lists get cut
                rows_.push_back({b->title, sub, [this, id] { bookTap(id); },
                                 store_.fileExists(*b) ? Icon::BookFull : Icon::BookEmpty,
                                 [this, id] { bookMenu(id); }});
            }
            auto deleted = store_.deletedLoans(now());
            if (!deleted.empty()) {
                std::vector<long long> ids;
                std::vector<std::string> titles;
                for (Book* b : deleted) {
                    ids.push_back(b->palmId);
                    titles.push_back(b->title);
                }
                rows_.push_back({Tf("deleted_again", static_cast<int>(ids.size())), joinList(titles),
                                 [this, ids] { download(ids); }, Icon::Download});
            }
            if (rows_.size() == head) rows_.push_back({T("no_loans"), "", nullptr});
            break;
        }
        case Screen::Settings:
            rows_.push_back({T("email"), settings_.email.empty() ? T("unset") : settings_.email,
                             [this] { editText(T("email"), settings_.email, false, [this](const std::string& v) { setPalmLogin(v, settings_.password); }); }, Icon::Mail});
            rows_.push_back({T("password"), settings_.password.empty() ? T("unset") : "••••••",
                             [this] { editText(T("password"), "", true, [this](const std::string& v) { setPalmLogin(settings_.email, v); }); }, Icon::Key});
            {
                std::string name = catalogName(settings_.catUrl);
                rows_.push_back({T("cat_url"),
                                 settings_.catUrl.empty() ? T("unset") : name.empty() ? settings_.catUrl : name,
                                 [this] { showLibraries(); }, Icon::Search});
            }
            if (!settings_.searchOnly()) {  // no password there: the app does not log in
                bool card = settings_.dawinci();
                if (card)
                    rows_.push_back({T("cat_card"), settings_.catCard.empty() ? T("unset") : settings_.catCard,
                                     [this] { editText(T("cat_card"), settings_.catCard, false, [this](const std::string& v) { settings_.catCard = v; }); }, Icon::Key});
                const char* label = card ? "cat_card_pass" : "cat_pass";
                rows_.push_back({T(label), settings_.catPassword.empty() ? T("unset") : "••••••",
                                 [this, label] { editText(T(label), "", true, [this](const std::string& v) { settings_.catPassword = v; }); }, Icon::Key});
            }
            rows_.push_back({T("folder"), settings_.dir, [this] { openFolderBrowser(); }, Icon::Folder});
            rows_.push_back({T("auto_updates"), settings_.autoUpdate ? T("on") : T("off"),
                             [this] {
                                 settings_.autoUpdate = !settings_.autoUpdate;
                                 saveSettings();
                                 appLog("auto update: %s", settings_.autoUpdate ? "on" : "off");
                                 draw();
                             },
                             Icon::Update});
            rows_.push_back({T("libraries_refresh"), "", [this] { refreshLibraries(); }, Icon::Update});
            rows_.push_back({T("auto_download"), settings_.autoDownload ? T("on") : T("off"),
                             [this] {
                                 settings_.autoDownload = !settings_.autoDownload;
                                 saveSettings();
                                 draw();
                             },
                             Icon::Download});
            rows_.push_back({T("auto_clean"), settings_.autoClean ? T("on") : T("off"),
                             [this] {
                                 settings_.autoClean = !settings_.autoClean;
                                 saveSettings();
                                 draw();
                             },
                             Icon::Trash});
            if (settings_.hasLogin())
                rows_.push_back({T("logout"), T("logout_sub"), [this] { confirmLogout(); }, Icon::Logout});
            break;
        case Screen::About: {
            Row name{std::string(T("title")) + " " + KN_VERSION, T("about_text"), nullptr, Icon::Info, nullptr};
            name.bold = true;
            rows_.push_back(name);
            rows_.push_back({Tf("about_device", orUnknown(GetDeviceModel())),
                             Tf("about_firmware", orUnknown(GetSoftwareVersion())), nullptr, Icon::Memory});
            struct FeedbackRow {
                Feedback kind;
                const char *title, *text;
                Icon icon;
            };
            const FeedbackRow feedback[] = {{Feedback::Works, "works_question", "works_text", Icon::Check},
                                            {Feedback::Bug, "report_bug", "bug_text", Icon::Mail},
                                            {Feedback::Idea, "suggest_idea", "idea_text", Icon::Plus}};
            for (const FeedbackRow& f : feedback) {
                rows_.push_back({T(f.title), T("feedback_tap"),
                                 [this, f] {
                                     showAddress(T(f.text), feedbackUrl(f.kind, orEmpty(GetDeviceModel()),
                                                                        orEmpty(GetSoftwareVersion()), KN_VERSION));
                                 },
                                 f.icon});
            }
            rows_.push_back({T("check_updates"), "", [this] { checkUpdateNow(); }, Icon::Update});
            break;
        }
        case Screen::Folder:
            buildFolderRows();
            break;
        case Screen::Search:
            rows_.push_back({T("search_new"), "", [this] { searchDialog(""); }, Icon::Search});
            for (const std::string& q : settings_.searchHistory)
                rows_.push_back({q, "", [this, q] { runSearch(q, 1); }, Icon::Search, [this, q] { searchDialog(q); }});
            rows_.push_back({T("search_clear"), "",
                             [this] {
                                 settings_.searchHistory.clear();
                                 saveSettings();
                                 show(Screen::Main);
                             },
                             Icon::Trash});
            break;
        case Screen::Results: {
            std::string query = results_.query;
            int before = results_.first - 1, after = results_.last + 1;
            if (before >= 1)
                rows_.push_back({T("prev_page"), "", [this, query, before] { runSearch(query, before, -1); }});
            for (const Work& w : results_.works) rows_.push_back(workRow(w));
            if (results_.works.empty()) rows_.push_back({T("no_ebooks_page"), "", nullptr});
            if (after <= results_.pages)
                rows_.push_back({T("next_page"), "", [this, query, after] { runSearch(query, after); }});
            break;
        }
        case Screen::Later:
            for (const Work& w : later_.of(settings_.catUrl)) {
                Row row = workRow(w);
                row.hold = [this, w] {
                    popupMenu(w.title, {{1, T("later_remove")}}, lastTapX_, lastTapY_, [this, w](int index) {
                        if (index == 1) toggleLater(w);
                        if (later_.of(settings_.catUrl).empty()) show(Screen::Main);
                        else draw();
                    });
                };
                rows_.push_back(row);
            }
            break;
        case Screen::Libraries: {
            auto library = [this](const SavedLibrary& l, bool chosen) {
                const std::string name = catalogName(l.url).empty() ? l.url : catalogName(l.url);
                std::string sub = chosen ? T("library_chosen") : "";
                if (!l.login().empty()) sub += (sub.empty() ? "" : " · ") + l.login();
                Row row{name, sub, [this, l, chosen] {
                            if (chosen) back();
                            else chooseAccount(l);
                        }, chosen ? Icon::Check : Icon::Search, nullptr};
                row.hold = [this, l, name, chosen] {
                    popupMenu(name, {{1, T("library_forget")}}, lastTapX_, lastTapY_, [this, l, chosen](int index) {
                        if (index == 1) {
                            settings_.forgetLibrary(l);
                            if (chosen) leaveCatalog();
                            saveSettings();
                            appLog("library forgotten");
                        }
                        if (settings_.savedLibraries.empty() && settings_.catUrl.empty()) show(librariesFrom_);
                        else draw();
                    });
                };
                rows_.push_back(row);
            };
            if (!settings_.catUrl.empty()) library(settings_.chosen(), true);
            for (const SavedLibrary& l : settings_.savedLibraries) library(l, false);
            // the first account has to be complete, or the second one would take its place
            if (settings_.hasLogin() && !settings_.catUrl.empty() &&
                (settings_.searchOnly() || settings_.catWebOnly || settings_.hasCatLogin()))
                rows_.push_back({T("library_account_add"), "", [this] { addAccount(); }, Icon::Plus});
            rows_.push_back({T("library_add"), "", [this] { chooseCatalog(); }, Icon::Plus});
            break;
        }
        case Screen::Detail:
        case Screen::Address:
            break;  // no rows, see drawDetail() and drawAddress()
    }
}

void App::buildFolderRows() {
    if (folderDir_.empty()) {
        rows_.push_back({T("storage_internal"), "/mnt/ext1", [this] {
                             folderDir_ = "/mnt/ext1";
                             show(Screen::Folder);
                         }, Icon::Memory});
        if (isDir("/mnt/ext2"))
            rows_.push_back({T("storage_sd"), "/mnt/ext2", [this] {
                                 folderDir_ = "/mnt/ext2";
                                 show(Screen::Folder);
                             }, Icon::SdCard});
        return;
    }
    rows_.push_back({T("folder_choose"), folderDir_, [this] {
                         if (!dirWritable(folderDir_)) {
                             appLog("folder not writable: %s", folderDir_.c_str());
                             info(ICON_WARNING, Tf("folder_not_writable", settings_.dir.c_str()));
                             return;
                         }
                         settings_.dir = folderDir_;
                         saveSettings();
                         appLog("folder: %s", folderDir_.c_str());
                         show(Screen::Settings);
                     }, Icon::Check});
    rows_.push_back({T("folder_new"), "", [this] { newFolder(); }, Icon::Plus});
    rows_.push_back({T("folder_up"), "", [this] {
                         std::string up = parentDir(folderDir_);
                         folderDir_ = storageRoot(up).empty() ? "" : up;
                         show(Screen::Folder);
                     }, Icon::Up});
    auto dirs = listSubdirs(folderDir_);
    sortVisibleDirs(dirs);
    for (const auto& name : dirs) {
        std::string path = joinPath(folderDir_, name);
        rows_.push_back({name, "", [this, path] {
                             folderDir_ = path;
                             show(Screen::Folder);
                         }, Icon::Folder});
    }
}

void App::drawRow(int index) {
    const Row& row = rows_[index];
    int y = headerH_ + (index - pager_->first()) * rowH_;
    int x = margin_;
    if (row.icon != Icon::None) {
        int s = rowH_ / 2;
        drawIcon(row.icon, margin_, y + (rowH_ - s) / 2, s, BLACK);
        x = margin_ + s + margin_ / 1;
    }
    int w = width_ - x - margin_;
    if (row.subtitle.empty()) {
        SetFont(rowFont, row.action ? BLACK : DGRAY);
        DrawTextRect(x, y, w, rowH_, row.title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
    } else if (row.wrap) {  // the title may take two lines
        SetFont(rowFont, BLACK);
        DrawTextRect(x, y + rowH_ / 20, w, rowH_ * 13 / 20, row.title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE);
        SetFont(subFont, DGRAY);
        DrawTextRect(x, y + rowH_ * 7 / 10, w, rowH_ / 4, row.subtitle.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
    } else {
        SetFont(row.bold ? boldFont : rowFont, BLACK);
        DrawTextRect(x, y + rowH_ / 10, w, rowH_ / 2, row.title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
        SetFont(subFont, DGRAY);
        DrawTextRect(x, y + rowH_ / 2, w, rowH_ * 2 / 5, row.subtitle.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
    }
    DrawLine(margin_, y + rowH_ - 1, width_ - margin_, y + rowH_ - 1, LGRAY);
}

void App::draw() {
    if (task_) return;  // the system progress window is on top
    width_ = ScreenWidth();
    height_ = ScreenHeight() - PanelHeight();
    margin_ = width_ / 25;
    headerH_ = height_ / 9;
    footerH_ = height_ / 11;
    rowH_ = height_ / 8;
    buttonH_ = rowH_;
    buttonY_ = height_ - margin_ - buttonH_;
    fonts(height_);
    if (!openPath_.empty()) {
        drawMessage(T("opening_wait"), T("cancel"));
        return;
    }

    takeFormats();
    buildRows();
    // the main menu always fits on one page
    if (screen_ == Screen::Main && !rows_.empty())
        rowH_ = std::min(rowH_, (height_ - headerH_) / static_cast<int>(rows_.size()));
    int page = pager_ ? pager_->page() : startPage_;
    startPage_ = 0;
    int count = static_cast<int>(rows_.size());
    pager_.reset(new Pager(headerH_, pagerBottom(headerH_, height_, footerH_, rowH_, count), rowH_, count));
    for (int i = 0; i < page; ++i) pager_->next();

    ClearScreen();
    std::string title = screen_ == Screen::Loans      ? withQuota(T("my_loans"), quota_)
                        : screen_ == Screen::Settings ? T("settings")
                        : screen_ == Screen::About    ? T("about")
                        : screen_ == Screen::Folder   ? (folderDir_.empty() ? T("folder") : folderDir_)
                        : screen_ == Screen::Search   ? T("search")
                        : screen_ == Screen::Results  ? resultsTitle()
                        : screen_ == Screen::Later    ? T("for_later")
                        : screen_ == Screen::Detail   ? T("book_info")
                        : screen_ == Screen::Address  ? T("address_title")
                        : screen_ == Screen::Libraries ? T("my_libraries")
                                                      : T("title");
    SetFont(titleFont, BLACK);
    if (screen_ != Screen::Main) {
        int s = headerH_ / 2;
        drawIcon(Icon::Back, margin_ - s / 4, (headerH_ - s) / 2, s, BLACK);
        const int tx = margin_ + s;
        DrawTextRect(tx, 0, width_ - tx - margin_, headerH_, title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
    } else {  // the icon and the name together in the middle of the screen
        const int s = rowH_ / 2, gap = margin_ / 2;
        const int textW = std::min(StringWidth(title.c_str()), width_ - 2 * margin_ - s - gap);
        const int x = (width_ - s - gap - textW) / 2;
        drawIcon(Icon::App, x, (headerH_ - s) / 2, s, BLACK);
        const int tx = x + s + gap;  // the box reaches the margin, so the text is not cut by rounding
        DrawTextRect(tx, 0, width_ - tx - margin_, headerH_, title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
    }
    FillArea(0, headerH_ - 3, width_, 3, BLACK);

    if (screen_ == Screen::Detail) drawDetail();
    if (screen_ == Screen::Address) drawAddress();
    int first = pager_->first();
    for (int r = 0; r < pager_->perPage() && first + r < static_cast<int>(rows_.size()); ++r) drawRow(first + r);

    if (pager_->pageCount() > 1) {
        int fy = height_ - footerH_;
        FillArea(0, fy, width_, 2, BLACK);
        int s = footerH_ / 2;
        drawIcon(Icon::Back, margin_, fy + (footerH_ - s) / 2, s, BLACK);
        drawIcon(Icon::Next, width_ - margin_ - s, fy + (footerH_ - s) / 2, s, BLACK);
        char buf[32];
        std::snprintf(buf, sizeof buf, "%d / %d", pager_->page() + 1, pager_->pageCount());
        SetFont(rowFont, BLACK);
        DrawTextRect(0, fy, width_, footerH_, buf, ALIGN_CENTER | VALIGN_MIDDLE);
    }
    DrawPanel(nullptr, "", nullptr, -1);  // system status bar: clock, battery
    FullUpdate();
    loadFormats();
}

// Cover on the left, title, authors, publisher and keywords next to it, then the description, the
// e-loans left and the Borrow button at the bottom. Long texts are cut so that everything stays on one screen.
void App::drawDetail() {
    coverX_ = margin_;
    coverY_ = headerH_ + margin_;
    coverW_ = width_ / 3;
    coverH_ = std::min(coverW_ * 3 / 2, (buttonY_ - coverY_) * 2 / 3);
    drawCover();

    // Draws text at y, at most maxH high, and returns the y below it.
    auto block = [this](ifont* font, int color, int x, int y, int w, int maxH, const std::string& text) {
        if (text.empty() || maxH <= 0) return y;
        SetFont(font, color);
        int h = TextRectHeight(w, text.c_str(), ALIGN_LEFT);
        int flags = ALIGN_LEFT | VALIGN_TOP;
        if (h > maxH) {
            h = maxH;
            flags |= DOTS;
        }
        DrawTextRect(x, y, w, h, text.c_str(), flags);
        return y + h + margin_ / 2;
    };
    int x = coverX_ + coverW_ + margin_, w = width_ - x - margin_, bottom = coverY_ + coverH_;
    int y = block(boldFont, BLACK, x, coverY_, w, coverH_ / 2, work_.title.empty() ? "?" : work_.title);
    y = block(rowFont, BLACK, x, y, w, std::min(coverH_ / 4, bottom - y), joinAuthors(work_.authors));
    y = block(subFont, DGRAY, x, y, w, bottom - y, work_.publishInfo);
    block(subFont, DGRAY, x, y, w, bottom - y, joinList(work_.keywords));

    std::string left = quotaQuestion(quota_);
    int quotaH = left.empty() ? 0 : rowH_ / 2;
    int quotaY = buttonY_ - margin_ / 2 - quotaH;
    descY_ = bottom + margin_ / 2;
    descH_ = quotaY - descY_;
    descPages_.clear();
    drawDescription();
    if (quotaH) {
        SetFont(subFont, BLACK);
        DrawTextRect(margin_, quotaY, width_ - 2 * margin_, quotaH, left.c_str(), ALIGN_CENTER | VALIGN_MIDDLE | DOTS);
    }
    drawDetailButtons();
}

void App::showAddress(const std::string& text, const std::string& url, bool webSearch) {
    if (!makeQr(url, addressQr_)) {  // too long an address: at least the text
        draw();
        info(ICON_INFORMATION, text);
        return;
    }
    addressText_ = text;
    addressUrl_ = url;
    addressSearch_ = webSearch;
    addressBrowser_ = !browserPath().empty();
    if (!addressBrowser_) appLog("no browser in the reader");
    addressFrom_ = screen_;
    addressPage_ = pager_ ? pager_->page() : 0;
    show(Screen::Address);
}

void App::drawAddress() {
    const int w = width_ - 2 * margin_, gap = margin_ / 2, top = headerH_ + margin_;
    const int bottom = addressBrowser_ ? buttonY_ - gap : height_ - margin_;
    const int hintH = rowH_ / 2, cells = addressQr_.size + 2 * QR_QUIET;
    SetFont(rowFont, BLACK);
    int textH = TextRectHeight(w, addressText_.c_str(), ALIGN_LEFT);
    if (textH > (bottom - top) / 2) {  // the code needs its half
        SetFont(subFont, BLACK);
        textH = std::min(TextRectHeight(w, addressText_.c_str(), ALIGN_LEFT), (bottom - top) / 2);
    }
    DrawTextRect(margin_, top, w, textH, addressText_.c_str(), ALIGN_LEFT | VALIGN_TOP);
    const int qrTop = top + textH + gap, room = bottom - hintH - qrTop;
    const int cell = std::max(1, std::min(w * 3 / 4, room) / cells);  // whole pixels: sharp edges
    const int x0 = (width_ - cell * cells) / 2 + cell * QR_QUIET;
    const int y0 = qrTop + (room - cell * cells) / 2 + cell * QR_QUIET;
    // phones read a dark code on a light background, so in dark mode it stays so: a white square with its margin
    const bool dark = darkMode();
    const int quiet = cell * QR_QUIET;
    if (dark) FillArea(x0 - quiet, y0 - quiet, cell * cells, cell * cells, BLACK);
    for (int y = 0; y < addressQr_.size; ++y)
        for (int x = 0; x < addressQr_.size; ++x)
            if (addressQr_.at(x, y)) FillArea(x0 + x * cell, y0 + y * cell, cell, cell, dark ? WHITE : BLACK);
    SetFont(subFont, DGRAY);
    DrawTextRect(margin_, bottom - hintH, w, hintH, T("address_hint"), ALIGN_CENTER | VALIGN_MIDDLE);
    if (addressBrowser_) drawButton(T(addressSearch_ ? "web_search" : "web_open"));
}

bool App::hasLaterButton() {
    return later_.has(settings_.catUrl, work_.workId) || detailAction() == BookAction::Borrow;
}

void App::drawDetailButtons() {
    const char* label = "borrow";
    switch (detailAction()) {
        case BookAction::Borrow: break;
        case BookAction::Open: label = "open"; break;
        case BookAction::Download:
        case BookAction::Wait: label = "download"; break;
        case BookAction::Loans: label = "my_loans"; break;
    }
    if (!hasLaterButton()) {
        drawButton(T(label));
        return;
    }
    const char* save = T(later_.has(settings_.catUrl, work_.workId) ? "later_remove" : "later_add");
    int gap = margin_ / 2, w = (width_ - 2 * margin_ - gap) / 2, right = margin_ + w + gap;
    FillArea(margin_, buttonY_, width_ - 2 * margin_, buttonH_, WHITE);
    for (int i = 0; i < 3; ++i) DrawRect(margin_ + i, buttonY_ + i, w - 2 * i, buttonH_ - 2 * i, BLACK);
    SetFont(rowFont, BLACK);
    if (StringWidth(save) > w - margin_) SetFont(subFont, BLACK);
    DrawTextRect(margin_, buttonY_, w, buttonH_, save, ALIGN_CENTER | VALIGN_MIDDLE);
    FillArea(right, buttonY_, w, buttonH_, BLACK);
    SetFont(rowFont, WHITE);
    DrawTextRect(right, buttonY_, w, buttonH_, T(label), ALIGN_CENTER | VALIGN_MIDDLE);
}

void App::drawButton(const char* text) {
    FillArea(margin_, buttonY_, width_ - 2 * margin_, buttonH_, BLACK);
    SetFont(rowFont, WHITE);
    DrawTextRect(margin_, buttonY_, width_ - 2 * margin_, buttonH_, text, ALIGN_CENTER | VALIGN_MIDDLE);
}

bool App::onButton(int x, int y) const {
    return y >= buttonY_ && y < buttonY_ + buttonH_ && x >= margin_ && x < width_ - margin_;
}

// One page of the description; "1 / 3 ›" below it when there are more.
void App::drawDescription() {
    int w = width_ - 2 * margin_, footer = rowH_ / 3;
    FillArea(margin_, descY_, w, descH_, WHITE);
    if (desc_.empty()) {
        SetFont(subFont, DGRAY);
        const char* why = "desc_loading";
        if (descReady_) why = (QueryNetwork() & NET_CONNECTED) == 0 ? "desc_offline" : "desc_none";
        DrawTextRect(margin_, descY_, w, descH_, T(why), ALIGN_LEFT | VALIGN_TOP);
        return;
    }
    SetFont(subFont, BLACK);
    if (descPages_.empty()) {
        auto fits = [w](int h) {
            return [w, h](const std::string& s) { return TextRectHeight(w, s.c_str(), ALIGN_LEFT) <= h; };
        };
        descPages_ = splitPages(desc_, fits(descH_));
        if (descPages_.size() > 1) descPages_ = splitPages(desc_, fits(descH_ - footer));
        descPage_ = std::min(descPage_, static_cast<int>(descPages_.size()) - 1);
    }
    int count = static_cast<int>(descPages_.size());
    DrawTextRect(margin_, descY_, w, count > 1 ? descH_ - footer : descH_, descPages_[descPage_].c_str(),
                 ALIGN_LEFT | VALIGN_TOP);
    if (count > 1) {
        std::string pos = (descPage_ > 0 ? "‹ " : "") + std::to_string(descPage_ + 1) + " / " + std::to_string(count) +
                          (descPage_ + 1 < count ? " ›" : "");
        SetFont(subFont, DGRAY);
        DrawTextRect(margin_, descY_ + descH_ - footer, w, footer, pos.c_str(), ALIGN_RIGHT | VALIGN_MIDDLE);
    }
}

void App::turnPage(int step) {
    if (screen_ == Screen::Detail) turnDescription(step);
    else if (pager_ && pager_->turn(step)) draw();  // nothing to redraw on the first and last page
}

void App::turnDescription(int step) {
    int page = descPage_ + step;
    if (page < 0 || page >= static_cast<int>(descPages_.size())) return;
    descPage_ = page;
    drawDescription();
    PartialUpdate(margin_, descY_, width_ - 2 * margin_, descH_);
}

void App::drawCover() {
    FillArea(coverX_, coverY_, coverW_, coverH_, WHITE);
    if (cover_) {
        drawPicture(coverX_ + (coverW_ - cover_->width) / 2, coverY_, cover_);
        return;
    }
    DrawRect(coverX_, coverY_, coverW_, coverH_, LGRAY);
    int s = coverW_ / 3;
    drawIcon(Icon::BookEmpty, coverX_ + (coverW_ - s) / 2, coverY_ + (coverH_ - s) / 2, s, BLACK);
}

void App::updateProgress() {
    if (!task_) return;
    std::string text;
    {
        std::lock_guard<std::mutex> lock(task_->mutex);
        text = task_->text;
    }
    int elapsed = static_cast<int>(std::time(nullptr) - taskStart_);
    int percent = busyPercent(task_->now.load(), task_->total.load(), elapsed);
    std::string line = task_->cancel.load() ? std::string(T("cancelling")) : text + "\n" + elapsedText(elapsed);
    const std::string size = sizeText(task_->total.load());
    if (!task_->cancel.load() && !size.empty()) line += " · " + size;
    if (line == progressShown_ && percent == progressPercent_) return;
    progressShown_ = line;
    progressPercent_ = percent;
    UpdateProgressbar(line.c_str(), percent);
}

void App::cancelTask() {
    if (!task_ || task_->cancel.load()) return;
    appLog("cancel");
    task_->cancel = true;
    updateProgress();
}

void App::tap(int x, int y, bool hold) {
    if (task_) return;
    if (!openPath_.empty()) {
        if (onButton(x, y)) cancelOpen();
        return;
    }
    if (!pager_) return;
    lastTapX_ = x;
    lastTapY_ = y;
    if (y < headerH_) {
        if (screen_ != Screen::Main && x < width_ / 3) back();
        return;
    }
    if (y >= height_ - footerH_ && pager_->pageCount() > 1) {
        if (x < width_ / 3) turnPage(-1);
        else if (x > width_ * 2 / 3) turnPage(1);
        return;
    }
    if (screen_ == Screen::Detail) {
        if (y >= descY_ && y < descY_ + descH_) {
            turnDescription(x < width_ / 3 ? -1 : 1);
            return;
        }
        if (!onButton(x, y)) return;
        // the second tap of a double tap on a result must not borrow (an e-loan cannot be returned)
        if (std::chrono::steady_clock::now() - detailShown_ < std::chrono::milliseconds(1500)) return;
        int bx = margin_, bw = width_ - 2 * margin_;
        if (hasLaterButton()) {
            if (x < width_ / 2) {
                toggleLater(work_);
                if (hasLaterButton()) {
                    drawDetailButtons();
                    PartialUpdate(margin_, buttonY_, width_ - 2 * margin_, buttonH_);
                } else {
                    draw();  // a borrowed book taken off the list: one wide button
                }
                return;
            }
            bx = width_ / 2 + margin_ / 4;  // see drawDetailButtons()
            bw = width_ - margin_ - bx;
        }
        InvertAreaBW(bx, buttonY_, bw, buttonH_);
        PartialUpdate(bx, buttonY_, bw, buttonH_);
        detailButton();
        return;
    }
    if (screen_ == Screen::Address) {
        if (!addressBrowser_ || !onButton(x, y)) return;
        InvertAreaBW(margin_, buttonY_, width_ - 2 * margin_, buttonH_);
        PartialUpdate(margin_, buttonY_, width_ - 2 * margin_, buttonH_);
        if (addressSearch_) searchOnWeb();
        else openBrowser(addressUrl_);
        return;
    }
    int idx = pager_->itemAt(y);
    if (idx >= 0 && idx < static_cast<int>(rows_.size()) && rows_[idx].action) {
        // a copy: the action may rebuild rows_
        auto action = hold && rows_[idx].hold ? rows_[idx].hold : rows_[idx].action;
        InvertAreaBW(0, headerH_ + (idx - pager_->first()) * rowH_, width_, rowH_);
        PartialUpdate(0, headerH_ + (idx - pager_->first()) * rowH_, width_, rowH_);
        action();
    }
}

void App::back() {
    switch (screen_) {
        case Screen::Main:
            CloseApp();
            break;
        case Screen::Folder:
            if (folderDir_.empty()) {
                show(Screen::Settings);
            } else {
                std::string up = parentDir(folderDir_);
                folderDir_ = storageRoot(up).empty() ? "" : up;
                show(Screen::Folder);
            }
            break;
        case Screen::Results:
            show(settings_.searchHistory.empty() ? Screen::Main : Screen::Search);
            break;
        case Screen::Detail:
            closeDetail();
            break;
        case Screen::Libraries:
            show(librariesFrom_);
            break;
        case Screen::Address:
            startPage_ = addressPage_;
            show(addressFrom_);
            break;
        default:
            show(Screen::Main);
            break;
    }
}

}  // namespace kn
