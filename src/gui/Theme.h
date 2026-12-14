#pragma once

#include "imgui.h"

namespace quickbite {
namespace gui {

/** All the colours the window uses. There is one for light mode and one for dark mode. */
struct Palette {
    ImVec4 background;     // window background
    ImVec4 surface;        // cards and panels
    ImVec4 surfaceAlt;     // inputs, columns, soft fills
    ImVec4 border;
    ImVec4 text;
    ImVec4 textMuted;      // grey text for hints
    ImVec4 primary;        // QuickBite orange (plus hover and pressed shades)
    ImVec4 primaryHover;
    ImVec4 primaryActive;
    ImVec4 accent;         // pink, used in the orange-to-pink gradient
    // Status colours for badges and messages
    ImVec4 success;
    ImVec4 danger;
    ImVec4 warning;
    ImVec4 info;
    ImVec4 purple;
    ImVec4 teal;
    ImVec4 shadow;         // card shadows
};

/** The three Poppins fonts built into the program. */
struct Fonts {
    ImFont* regular = nullptr;
    ImFont* semibold = nullptr;
    ImFont* bold = nullptr;
};

/** Sets up and gives access to the window's fonts, sizes and colours. */
class Theme {
public:
    /** Loads the built-in Poppins fonts. Call once, before the first frame. */
    static void loadFonts();

    /** Sets rounding, padding and spacing. Call once, before scaling for high-DPI screens. */
    static void applySizes();

    /** Switches to the light or dark colours. Safe to call at any time. */
    static void applyColors(bool dark);

    /** True when dark mode is on. */
    static bool isDark();
    /** The current colours. */
    static const Palette& colors();
    /** The loaded fonts. */
    static const Fonts& fonts();

    /** Body text size in pixels, before high-DPI scaling. */
    static float baseSize();
};

}  // namespace gui
}  // namespace quickbite
