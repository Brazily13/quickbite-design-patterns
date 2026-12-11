#pragma once

#include "imgui.h"

namespace quickbite {
namespace gui {

/** Every colour the window uses, in one place, so the light and dark themes stay consistent. */
struct Palette {
    ImVec4 background;     // window background
    ImVec4 surface;        // cards and panels
    ImVec4 surfaceAlt;     // inputs, columns, subtle fills
    ImVec4 border;
    ImVec4 text;
    ImVec4 textMuted;
    ImVec4 primary;        // QuickBite orange
    ImVec4 primaryHover;
    ImVec4 primaryActive;
    ImVec4 accent;         // pink, the other end of the brand gradient
    ImVec4 success;
    ImVec4 danger;
    ImVec4 warning;
    ImVec4 info;
    ImVec4 purple;
    ImVec4 teal;
    ImVec4 shadow;
};

/** The three weights of the Poppins font built into the program. */
struct Fonts {
    ImFont* regular = nullptr;
    ImFont* semibold = nullptr;
    ImFont* bold = nullptr;
};

/** Fonts, sizes and colours of the window. */
class Theme {
public:
    /** Loads the built-in Poppins fonts. Call once, before the first frame. */
    static void loadFonts();

    /** Rounding, padding and spacing. Call once (before scaling the style for high-DPI screens). */
    static void applySizes();

    /** Switches between the light and dark colours. Can be called at any time. */
    static void applyColors(bool dark);

    static bool isDark();
    static const Palette& colors();
    static const Fonts& fonts();

    /** Body text size in pixels, before high-DPI scaling. */
    static float baseSize();
};

}  // namespace gui
}  // namespace quickbite
