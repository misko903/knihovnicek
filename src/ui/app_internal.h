#pragma once
// What the parts of the application (app*.cpp) share with each other; the rest of the program uses app.h.

#include <inkview.h>

#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "app.h"

namespace kn {

const char* const CONFIG_DIR = "/mnt/ext1/system/config";
const char* const OPEN_PATH = "/tmp/knihovnicek-open";  // the book to open after a restart (see openBook)
const int OPEN_PAUSE_MS = 3000;

extern App* theApp;
extern ifont* titleFont;
extern ifont* rowFont;
extern ifont* boldFont;
extern ifont* subFont;

inline const char* orUnknown(const char* s) { return s && *s ? s : "?"; }
inline std::string orEmpty(const char* s) { return s ? s : ""; }

long long now();
void fonts(int h);  // opens the fonts for a screen of this height, once
bool windowOpen();   // a dialog, the keyboard or a menu is on screen
std::string browserPath();  // the web browser of the firmware; "" when the reader has none
void openTimer();   // calls App::tryOpen

// System popup menu: a header and items {index, text}; done gets the index or -1.
void popupMenu(const std::string& header, const std::vector<std::pair<int, std::string>>& items, int x, int y,
               std::function<void(int)> done);
// b2 and b3 may be null; done gets the number of the button.
void dialog(int icon, const std::string& text, const char* b1, const char* b2, const char* b3,
            std::function<void(int)> done);
void info(int icon, const std::string& text);

}  // namespace kn
