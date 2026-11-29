// The application: screens (main menu, loans, settings) drawn with InkView.
#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "books.h"
#include "settings.h"
#include "view.h"

namespace kn {

class App {
public:
    App();
    int onEvent(int type, int par1, int par2);

private:
    enum class Screen { Main, Loans, Settings };
    struct Row {
        std::string title, subtitle;
        std::function<void()> action;
    };

    // screens
    void show(Screen s);
    void buildRows();
    void draw();
    void busy(const std::string& text);
    void tap(int x, int y);
    void back();

    // actions
    void askLogin(std::function<void()> then);
    bool online();
    bool fetchLoans(std::string& err);  // login + rents + merge + save
    void openLoans();
    void downloadNew();
    void download(const std::vector<long long>& ids);
    void bookDialog(long long palmId);
    void deleteBook(long long palmId);
    void cleanExpired();
    void chooseFolder();
    void editText(const char* title, std::string* value, bool password);
    void about();

    // helpers
    void saveBooks();
    void saveSettings();
    void error(const std::string& err);

    Screen screen_ = Screen::Main;
    std::vector<Row> rows_;
    std::unique_ptr<Pager> pager_;
    Settings settings_;
    BookStore store_;
    bool started_ = false;
    int width_ = 0, height_ = 0, headerH_ = 0, footerH_ = 0, rowH_ = 0, margin_ = 0;
};

// Runs fn from the event loop a moment later (outside keyboard and dialog callbacks).
void later(std::function<void()> fn);
void appLog(const char* fmt, ...);

}  // namespace kn
