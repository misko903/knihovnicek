#pragma once
// Dark mode of the reader. Firmware 6.8 and newer turns the whole screen dark by itself, but only for
// applications that say they are ready for it.
#include <inkview.h>

namespace kn {

const int EVT_DARK_MODE_CHANGED = 268;  // EVT_SCREEN_INVERSION_MODE_CHANGED of SDK 6.8; ours is older

bool allowDarkMode();  // call it in EVT_INIT; false: this firmware has no dark mode
bool darkMode();       // the screen is dark now
// Draws a picture so that it does not become a negative in dark mode.
void drawPicture(int x, int y, ibitmap* picture);

}  // namespace kn
