// New versions, the list of libraries from GitHub and what the application installs in the reader.
#include "app_internal.h"

#include <dlfcn.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cerrno>
#include <cstdio>
#include <cstring>

#include "cacert.h"
#include "desktop.h"
#include "fsutil.h"
#include "i18n.h"
#include "katalog_client.h"
#include "sha256.h"
#include "signature.h"

namespace kn {

namespace {

void updateTimer() {
    if (theApp) theApp->pollUpdateCheck();
}

// GitHub's answer about the latest release (runs in a thread).
bool fetchRelease(Http& http, Release& out, std::string& err) {
    HttpResponse r;
    if (!http.request("GET", UPDATE_API, {"Accept: application/vnd.github+json"}, "", 30, r, err)) return false;
    if (r.code >= 300) {
        err = "GitHub: HTTP " + std::to_string(r.code);
        return false;
    }
    return parseRelease(r.body, out, err);
}

}  // namespace

// Automatic check of the version and of the list of libraries: at most once a day, only when enabled and for
// release builds. At start
// (connect == true) it switches Wi-Fi on quietly when needed; otherwise only when already online.
void App::maybeCheckUpdate(bool connect) {
    const bool version = updateDue(settings_.updateChecked, now());
    const bool list = updateDue(settings_.librariesChecked, now());
    if (!settings_.autoUpdate || updateThread_.joinable() || !isReleaseVersion(KN_VERSION) || (!version && !list))
        return;
    if ((QueryNetwork() & NET_CONNECTED) == 0) {
        // a list that failed is tried again only when online: not a reason to switch Wi-Fi on at every start
        if (!connect || !version) return;
        // NetConnectSilent is looked up at run time: a firmware without it must not stop the start
        using ConnectFn = int (*)(const char*);
        auto silent = reinterpret_cast<ConnectFn>(dlsym(RTLD_DEFAULT, "NetConnectSilent"));
        int rc = silent ? silent(nullptr) : NetConnect(nullptr);
        appLog("update: %s rc=%d", silent ? "NetConnectSilent" : "NetConnect", rc);
        draw();
        if (rc != NET_OK) return;
    }
    appLog("update: automatic check");
    updateDone_ = false;
    const long long serial = librariesSerial_;
    updateAsked_ = version;
    librariesAsked_ = list;
    updateThread_ = std::thread([this, serial, version, list] {
        Http http;
        Release rel;
        LibrariesDownload libraries;
        std::string err, librariesErr;
        bool ok = version && fetchRelease(http, rel, err);
        LibrariesCheck check = LibrariesCheck::Failed;
        if (list) check = fetchLibraries(http, serial, updateKeys(), libraries, librariesErr);
        {
            std::lock_guard<std::mutex> lock(updateMutex_);
            updateOk_ = ok;
            updateRelease_ = rel;
            updateErr_ = err;
            librariesCheck_ = check;
            librariesNew_ = libraries;
            librariesErr_ = librariesErr;
        }
        updateDone_ = true;
    });
    SetHardTimer("kn_update", updateTimer, 1000);
}

void App::pollUpdateCheck() {
    // wait for the thread, and for the user to finish any running task
    if (!updateDone_.load() || task_ || !openPath_.empty() || windowOpen()) {
        SetHardTimer("kn_update", updateTimer, 1000);
        return;
    }
    updateThread_.join();
    Release rel;
    bool ok;
    {
        std::lock_guard<std::mutex> lock(updateMutex_);
        ok = updateOk_;
        rel = updateRelease_;
        if (updateAsked_ && !ok) appLog("update: check failed: %s", updateErr_.c_str());
        if (librariesCheck_ == LibrariesCheck::Updated && librariesNew_.list.serial > librariesSerial_)
            useLibraries(librariesNew_);
        if (librariesCheck_ != LibrariesCheck::Failed) {
            settings_.librariesChecked = now();
            saveSettings();
        } else if (librariesAsked_) {
            appLog("libraries: check failed: %s", librariesErr_.c_str());
        }
        librariesNew_ = LibrariesDownload();
    }
    if (!ok) return;  // try again next time
    settings_.updateChecked = now();
    saveSettings();
    appLog("update: latest %s, installed %s", rel.version.c_str(), KN_VERSION);
    if (isNewer(rel.version, KN_VERSION) && !rel.url.empty() && rel.version != settings_.updateSkip)
        offerUpdate(rel);
}

void App::checkUpdateNow() {
    if (!online()) return;
    auto rel = std::make_shared<Release>();
    run(T("update_checking"),
        [rel](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            return fetchRelease(http, *rel, err);
        },
        [this, rel](bool ok, const std::string& err) {
            draw();
            if (!ok) {
                if (err != "cancelled") error(err);
                return;
            }
            settings_.updateChecked = now();
            saveSettings();
            appLog("update: latest %s, installed %s", rel->version.c_str(), KN_VERSION);
            if (!isNewer(rel->version, KN_VERSION)) info(ICON_INFORMATION, Tf("up_to_date", KN_VERSION));
            else if (rel->url.empty()) info(ICON_INFORMATION, Tf("update_no_file", rel->version.c_str()));
            else offerUpdate(*rel);
        });
}

void App::loadLibraries() {
    LibraryList list;
    parseLibraries(builtInLibrariesJson(), list);
    librariesSerial_ = list.serial;
    std::string json, minisig;
    // an older list than the built-in one is left from before an update of the application
    if (readFile(LIBRARIES_PATH, json) && readFile(LIBRARIES_SIGNATURE_PATH, minisig) &&
        openLibraries(json, minisig, updateKeys(), librariesSerial_, list)) {
        librariesSerial_ = list.serial;
        setKnownCatalogs(std::move(list.catalogs));
    }
    followLibraries();
    appLog("libraries: list %lld, %d libraries", librariesSerial_, static_cast<int>(knownCatalogs().size()));
}

void App::useLibraries(const LibrariesDownload& d) {
    makeDirs(CONFIG_DIR);
    if (!writeFileAtomic(LIBRARIES_PATH, d.json) || !writeFileAtomic(LIBRARIES_SIGNATURE_PATH, d.minisig))
        appLog("libraries: cannot save %s", LIBRARIES_PATH);  // used until the application exits
    librariesSerial_ = d.list.serial;
    setKnownCatalogs(d.list.catalogs);
    followLibraries();
    appLog("libraries: new list %lld, %d libraries", librariesSerial_, static_cast<int>(d.list.catalogs.size()));
}

void App::followLibraries() {
    if (!settings_.syncCatalog()) return;
    katalog_.reset();  // the system may be another one
    saveSettings();
}

void App::refreshLibraries() {
    if (!online()) return;
    auto found = std::make_shared<LibrariesDownload>();
    auto check = std::make_shared<LibrariesCheck>(LibrariesCheck::Failed);
    const long long serial = librariesSerial_;
    run(T("libraries_checking"),
        [found, check, serial](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            *check = fetchLibraries(http, serial, updateKeys(), *found, err);
            return *check != LibrariesCheck::Failed;
        },
        [this, found, check](bool ok, const std::string& err) {
            // the automatic check may have brought the same list meanwhile
            const bool updated = ok && *check == LibrariesCheck::Updated && found->list.serial > librariesSerial_;
            if (updated) useLibraries(*found);
            if (ok) {
                settings_.librariesChecked = now();
                saveSettings();
            }
            draw();
            if (!ok) {
                if (err != "cancelled") error(err);
                return;
            }
            info(ICON_INFORMATION, updated ? Tf("libraries_updated", static_cast<int>(knownCatalogs().size()))
                                           : std::string(T("libraries_current")));
        });
}

void App::offerUpdate(const Release& rel) {
    std::string text = Tf("update_available", rel.version.c_str(), KN_VERSION);
    if (!rel.notes.empty()) {
        text += std::string("\n\n") + T("update_news");
        for (const auto& note : rel.notes) text += note == "\xE2\x80\xA6" ? "\n" + note : "\n\xE2\x80\xA2 " + note;
    }
    dialog(ICON_QUESTION, text, T("update_install"), T("later"),
           nullptr, [this, rel](int button) {
               draw();
               if (button == 1) installUpdate(rel);
           });
}

// Downloads the package next to the running program, checks it is signed by the author, takes the program for
// this reader out of it and replaces the running file (Linux keeps the old one open until the application
// exits). The old program stays as a backup until the new one confirms its first start (finishUpdate, LAUNCHER_SCRIPT).
void App::installUpdate(const Release& rel) {
    if (!online()) return;
    if (rel.sha256.empty()) appLog("update: GitHub states no SHA-256");
    run(T("update_installing"),
        [rel](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            // the signature first: without it there is no reason to download the package
            HttpResponse signature;
            if (rel.signatureUrl.empty()) {
                appLog("update: %s is not signed", rel.version.c_str());
                err = "bad signature";
                return false;
            }
            if (!http.request("GET", rel.signatureUrl, {}, "", 60, signature, err)) return false;
            if (signature.code >= 300) {
                err = "GitHub: HTTP " + std::to_string(signature.code);
                return false;
            }
            http.setProgress(&t.now, &t.total);
            // not ".zip": the reader lists such files among the books
            const std::string tmp = std::string(PROGRAM_PATH) + ".new", zip = std::string(PROGRAM_PATH) + ".package";
            if (!http.fetchFile(rel.url, zip, 300, err)) return false;
            std::string package, program;
            const bool read = readFile(zip, package);
            std::remove(zip.c_str());
            if (!read || (!rel.sha256.empty() && sha256Hex(package) != rel.sha256)) {
                err = "invalid download";
                return false;
            }
            // nothing is unpacked before the signature is checked
            if (!verifyMinisign(package, signature.body, updateKeys(), updateComment(rel.version))) {
                appLog("update: the signature of %s is not valid", rel.version.c_str());
                err = "bad signature";
                return false;
            }
            if (!programFromPackage(package, program) ||
                !looksLikeApp(program.substr(0, 16), static_cast<long long>(program.size()))) {
                appLog("update: the package of %s has no program for this reader", rel.version.c_str());
                err = "invalid download";
                return false;
            }
            if (!writeFileAtomic(tmp, program)) {
                err = std::string("write failed: ") + std::strerror(errno);
                return false;
            }
            chmod(tmp.c_str(), 0755);
            std::remove(TRIED_PATH);
            std::remove(FAILED_PATH);
            bool marked = writeFileAtomic(PENDING_PATH, rel.version);
            sync();  // the new program is complete on the disk before it replaces the old one
            bool saved = marked && std::rename(PROGRAM_PATH, BACKUP_PATH) == 0;
            if (!saved || std::rename(tmp.c_str(), PROGRAM_PATH) != 0) {
                err = std::string("rename failed: ") + std::strerror(errno);
                if (saved) std::rename(BACKUP_PATH, PROGRAM_PATH);
                std::remove(PENDING_PATH);
                std::remove(tmp.c_str());
                return false;
            }
            sync();
            return true;
        },
        [this, rel](bool ok, const std::string& err) {
            draw();
            if (!ok) {
                if (err != "cancelled") error(err);
                return;
            }
            appLog("update: installed %s", rel.version.c_str());
            dialog(ICON_INFORMATION, Tf("update_done", rel.version.c_str()), T("restart"), T("later"), nullptr,
                   [this](int button) {
                       if (button != 1) draw();
                       else if (!restartApp()) CloseApp();
                   });
        });
}

// --- installation ------------------------------------------------------------------------------

// Starts the (just replaced) program as a new task and closes this one. NewTask is looked up at
// run time; false: this firmware cannot do it and the application still runs.
bool App::restartApp() {
    using NewTaskFn = int (*)(const char*, const char* const[], const char*, const char*, const ibitmap*, unsigned int);
    auto newTask = reinterpret_cast<NewTaskFn>(dlsym(RTLD_DEFAULT, "NewTask"));
    int rc = -1;
    if (newTask) {
        const char* const args[] = {APP_PATH, nullptr};
        rc = newTask(APP_PATH, args, "knihovnicek", T("title"), nullptr, TASK_MAKEACTIVE);
    }
    appLog("restart: NewTask %s rc=%d", newTask ? "found" : "missing", rc);
    if (rc < 0) return false;
    CloseApp();
    return true;
}

// knihovnicek.app that is still the program (installed before the launcher, or replaced by the
// self-update of an older version) becomes applications/knihovnicek/knihovnicek, and the launcher
// script takes its place (see update.h). Without the launcher firmware 6.11+ does not start it.
// A launcher of another version is replaced too.
void App::installLauncher() {
    std::string head;
    if (!readFile(APP_PATH, head) || head == LAUNCHER_SCRIPT) return;
    if (!isProgramFile(head)) {
        bool ok = writeFileAtomic(APP_PATH, LAUNCHER_SCRIPT);
        if (ok) chmod(APP_PATH, 0755);
        appLog("launcher: %s", ok ? "replaced" : "replacing failed");
        return;
    }
    if (!makeDirs("/mnt/ext1/applications/knihovnicek") || std::rename(APP_PATH, PROGRAM_PATH) != 0) {
        appLog("launcher: moving the program failed: %s", std::strerror(errno));
        return;
    }
    chmod(PROGRAM_PATH, 0755);
    if (!writeFileAtomic(APP_PATH, LAUNCHER_SCRIPT)) {
        // without a launcher the menu has nothing to start: put the program back
        appLog("launcher: writing failed: %s", std::strerror(errno));
        std::rename(PROGRAM_PATH, APP_PATH);
        return;
    }
    chmod(APP_PATH, 0755);
    appLog("launcher: installed");
}

// Called once, after the first screen is drawn: confirms an update, or tells that the launcher
// brought the previous version back.
bool App::finishUpdate() {
    std::string pending, failed;
    readFile(PENDING_PATH, pending);
    readFile(FAILED_PATH, failed);
    switch (updateState(pending, failed, fileExistsOnDisk(BACKUP_PATH), KN_VERSION)) {
        case UpdateState::None:
            return false;
        case UpdateState::Confirm:
            appLog("update: %s confirmed", KN_VERSION);
            removeFile(PENDING_PATH);  // first: without it the launcher never brings the backup back
            removeFile(TRIED_PATH);
            removeFile(BACKUP_PATH);
            return false;
        case UpdateState::OldStillRuns:
            appLog("update: %s waits, %s still runs", pending.c_str(), KN_VERSION);
            removeFile(TRIED_PATH);
            return false;
        case UpdateState::Leftover:
            appLog("update: %s was interrupted", pending.c_str());
            removeFile(PENDING_PATH);
            removeFile(TRIED_PATH);
            return false;
        case UpdateState::RolledBack:
            break;
    }
    appLog("update: %s did not start, back to %s", failed.c_str(), KN_VERSION);
    removeFile(FAILED_PATH);
    settings_.updateSkip = failed;
    saveSettings();
    later([this, failed] {
        dialog(ICON_WARNING, Tf("update_failed", failed.c_str()), T("close"), nullptr, nullptr, [this](int) {
            draw();
            startActions();
        });
    });
    return true;
}

// Brings the menu icons up to date after a self-update, which downloads only the program. The
// desktop shows them after a restart of the reader.
void App::installIcons() {
    for (const IconFile& icon : desktopIcons()) {
        std::string current;
        if (readFile(icon.path, current) && current == icon.data) continue;
        bool ok = makeDirs("/mnt/ext1/applications/knihovnicek") && writeFileAtomic(icon.path, icon.data);
        appLog("icon: %s %s", icon.path.c_str(), ok ? "written" : "writing failed");
    }
}

// The CA certificates (assets/cacert.pem) come with the program for the same reason: an old file would
// one day stop verifying the servers on readers whose own certificates are too old (see Http::perform).
void App::installCertificates() {
    const std::string path = "/mnt/ext1/applications/knihovnicek/cacert.pem", data = caCertificates();
    std::string current;
    if (readFile(path, current) && current == data) return;
    bool ok = makeDirs("/mnt/ext1/applications/knihovnicek") && writeFileAtomic(path, data);
    appLog("certificates: %s", ok ? "written" : "writing failed");
}

// Adds the application with its icon to the desktop's view.json (see desktop.h). Keeps a backup
// of the original file and writes nothing when the backup fails or the file has an unknown shape.
void App::registerDesktop() {
    if (!fileExistsOnDisk("/mnt/ext1/applications/knihovnicek/icon.bmp")) return;
    std::string text, out;
    if (!readFile(VIEW_JSON_PATH, text)) {
        appLog("desktop: cannot read %s", VIEW_JSON_PATH);
        return;
    }
    bool sort = settings_.desktopSort;
    const bool changed = addDesktopEntry(text, out, sort);
    if (changed && !writeDesktop(text, out)) return;
    if (sort == settings_.desktopSort) return;
    settings_.desktopSort = sort;
    saveSettings();
}

bool App::writeDesktop(const std::string& text, const std::string& out) {
    std::string backup = std::string(VIEW_JSON_PATH) + ".knihovnicek.bak";
    if (!fileExistsOnDisk(backup) && !writeFileAtomic(backup, text)) {
        appLog("desktop: cannot write backup %s", backup.c_str());
        return false;
    }
    bool ok = writeFileAtomic(VIEW_JSON_PATH, out);
    appLog("desktop: icon %s", ok ? "registered" : "NOT registered (write failed)");
    return ok;
}

}  // namespace kn
