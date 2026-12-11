#pragma once

#include <string>

#include "imgui.h"

namespace quickbite {
namespace gui {

/**
 * Little food illustrations drawn with shapes, one per dish code (B1 burger, P2 pizza, D1 soda...).
 * Presentation only: the pattern classes never see these.
 */
class DishArt {
public:
    /** The soft background colour for a dish's category (mains, sides, drinks, desserts). */
    static ImVec4 tint(const std::string& code);

    /** Draws the dish centred at `center`, about `size` pixels wide. */
    static void draw(ImDrawList* drawList, ImVec2 center, float size, const std::string& code);

    /** Draws a tinted circle with the dish inside, inline, and advances the cursor. */
    static void badge(const std::string& code, float diameter);
};

}  // namespace gui
}  // namespace quickbite
