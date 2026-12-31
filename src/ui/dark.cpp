#include "dark.h"

#include <dlfcn.h>

#include <cstddef>

namespace kn {

namespace {

const int CAPABILITY_INVERSION = 1;  // APP_CAPABILITY_SUPPORT_SCREEN_INVERSION of SDK 6.8

void invert(ibitmap* b) {
    const size_t size = static_cast<size_t>(b->scanline) * b->height;
    for (size_t i = 0; i < size; ++i) b->data[i] = static_cast<unsigned char>(~b->data[i]);
}

}  // namespace

// The functions are looked up at run time: a firmware without them must not stop the start.
bool allowDarkMode() {
    using CapabilityFn = void (*)(int);
    auto setCapability = reinterpret_cast<CapabilityFn>(dlsym(RTLD_DEFAULT, "IvSetAppCapability"));
    if (setCapability) setCapability(CAPABILITY_INVERSION);
    return setCapability != nullptr;
}

bool darkMode() {
    using InversionFn = bool (*)();
    static const auto inversion = reinterpret_cast<InversionFn>(dlsym(RTLD_DEFAULT, "IvGetScreenModeInversion"));
    return inversion && inversion();
}

void drawPicture(int x, int y, ibitmap* picture) {
    const bool dark = darkMode();
    if (dark) invert(picture);  // the firmware inverts it back
    DrawBitmap(x, y, picture);
    if (dark) invert(picture);
}

}  // namespace kn
