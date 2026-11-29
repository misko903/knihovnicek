// The application: screens (main menu, loans, settings, folder browser) drawn with InkView.
// Network work runs in a background thread while a busy screen with a Cancel button is shown.
#pragma once
#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "books.h"
#include "icons.h"
#include "settings.h"
#include "view.h"

namespace kn {

class App {
public:
    App();
    int onEvent(int type, int par1, int par2);
    void pollTask();  // timer: finishes the background task

    // State shared with the background task.
    struct Task {
        std::atomic<bool> cancel{false}, done{false};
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
    enum class Screen { Main, Loans, Settings, Folder };
    struct Row {
        std::string title, subtitle;
        std::function<void()> action;
        Icon icon = Icon::None;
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
    void drawBusy();
    void tap(int x, int y);
    void back();

    // background work: work runs in a thread (no InkView calls, no access to store_ from the main
    // thread meanwhile); finish runs on the main thread. A cancelled task finishes with err "cancelled".
    void run(const std::string& text, std::function<bool(Task&, std::string&)> work,
             std::function<void(bool, const std::string&)> finish);

    // actions
    void askLogin(std::function<void()> then);
    void keyboard(const char* title, const std::string& init, bool password,
                  std::function<void(bool, const std::string&)> done);
    void editText(const char* title, std::string* value, bool password);
    bool online();
    void fetchLoans(std::function<void()> then);  // login + rents, then merge + save
    void openLoans();
    void downloadNew();
    void download(const std::vector<long long>& ids);
    void bookDialog(long long palmId);
    void openBook(const std::string& path);
    void deleteBook(long long palmId);
    void cleanExpired();
    void openFolderBrowser();
    void newFolder();
    void about();

    // helpers
    void registerDesktop();
    void saveBooks();
    void saveSettings();
    void error(const std::string& err);

    Screen screen_ = Screen::Main;
    std::vector<Row> rows_;
    std::unique_ptr<Pager> pager_;
    Settings settings_;
    BookStore store_;
    std::string folderDir_;  // folder browser: current folder, "" = storage list
    bool started_ = false;
    std::unique_ptr<Task> task_;
    std::thread thread_;
    std::function<void(bool, const std::string&)> finish_;
    std::string busyShown_;
    int width_ = 0, height_ = 0, headerH_ = 0, footerH_ = 0, rowH_ = 0, margin_ = 0;
    int cancelX_ = 0, cancelY_ = 0, cancelW_ = 0, cancelH_ = 0;
};

// Runs fn from the event loop a moment later (outside keyboard and dialog callbacks).
void later(std::function<void()> fn);
void appLog(const char* fmt, ...);

}  // namespace kn
