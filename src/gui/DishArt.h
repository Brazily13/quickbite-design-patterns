#pragma once

#include <string>

#include "imgui.h"

namespace quickbite {
namespace gui {

/** Draws small food pictures from shapes, one per dish code (B1 burger, P2 pizza, D1 soda...). Only used by the window. */
class DishArt {
public:
    /** Returns a soft background colour for the dish's category (mains, sides, drinks, desserts). */
    static ImVec4 tint(const std::string& code);

    /** Draws the dish centred at `center`, about `size` pixels wide. */
    static void draw(ImDrawList* drawList, ImVec2 center, float size, const std::string& code);

    /** Draws a coloured circle with the dish inside, at the current cursor, and moves the cursor on. */
    static void badge(const std::string& code, float diameter);
};

}  // namespace gui
}  // namespace quickbite
