#include "gui/DishArt.h"

#include <cmath>

#include "gui/Theme.h"

namespace quickbite {
namespace gui {

namespace {

const float PI = 3.14159265f;

// Turns a hex colour like 0xF2A33A into an ImGui colour
ImU32 rgb(unsigned int hex, float alpha = 1.0f) {
    return ImGui::GetColorU32(ImVec4(((hex >> 16) & 0xFF) / 255.0f, ((hex >> 8) & 0xFF) / 255.0f, (hex & 0xFF) / 255.0f,
                                     alpha));
}

// Where to draw. Shapes use coordinates from -0.5 to 0.5, which at() scales to pixels.
struct Canvas {
    ImDrawList* dl;
    ImVec2 c;
    float s;
    // Turns a shape coordinate into a screen point
    ImVec2 at(float x, float y) const { return ImVec2(c.x + x * s, c.y + y * s); }
    // Turns a shape length into pixels
    float len(float v) const { return v * s; }
};

// Burger; the double one has two patties
void burger(const Canvas& k, bool doubleBurger) {
    float lift = doubleBurger ? -0.06f : 0.0f;
    k.dl->PathArcTo(k.at(0, -0.02f + lift), k.len(0.37f), PI, 2 * PI);
    k.dl->PathFillConvex(rgb(0xF2A33A));                                                 // top bun
    // Sesame seeds
    k.dl->AddEllipseFilled(k.at(-0.15f, -0.20f + lift), ImVec2(k.len(0.035f), k.len(0.02f)), rgb(0xFFF4D6));
    k.dl->AddEllipseFilled(k.at(0.02f, -0.28f + lift), ImVec2(k.len(0.035f), k.len(0.02f)), rgb(0xFFF4D6));
    k.dl->AddEllipseFilled(k.at(0.17f, -0.18f + lift), ImVec2(k.len(0.035f), k.len(0.02f)), rgb(0xFFF4D6));
    k.dl->AddRectFilled(k.at(-0.41f, -0.04f + lift), k.at(0.41f, 0.04f + lift), rgb(0x5BBF4A), k.len(0.04f));   // lettuce
    k.dl->AddRectFilled(k.at(-0.36f, 0.03f + lift), k.at(0.36f, 0.07f + lift), rgb(0xFFCB2E));                  // cheese
    k.dl->AddTriangleFilled(k.at(0.04f, 0.06f + lift), k.at(0.20f, 0.06f + lift), k.at(0.12f, 0.15f + lift), rgb(0xFFCB2E));
    // Patties
    float y = 0.07f + lift;
    int patties = doubleBurger ? 2 : 1;
    for (int i = 0; i < patties; i++) {
        k.dl->AddRectFilled(k.at(-0.38f, y), k.at(0.38f, y + 0.11f), rgb(0x6B3B22), k.len(0.05f));
        y += 0.12f;
    }
    k.dl->AddRectFilled(k.at(-0.36f, y), k.at(0.36f, y + 0.12f), rgb(0xE8952F), k.len(0.06f));                  // bottom bun
}

// Pizza slice, with pepperoni or with tomato and basil
void pizza(const Canvas& k, bool pepperoni) {
    k.dl->AddTriangleFilled(k.at(-0.34f, -0.25f), k.at(0.34f, -0.25f), k.at(0, 0.42f), rgb(0xFFD25C));
    k.dl->AddRectFilled(k.at(-0.38f, -0.37f), k.at(0.38f, -0.22f), rgb(0xD9893A), k.len(0.07f));                 // crust
    // Toppings
    if (pepperoni) {
        k.dl->AddCircleFilled(k.at(-0.13f, -0.10f), k.len(0.075f), rgb(0xD64535));
        k.dl->AddCircleFilled(k.at(0.12f, -0.08f), k.len(0.07f), rgb(0xD64535));
        k.dl->AddCircleFilled(k.at(0.0f, 0.12f), k.len(0.06f), rgb(0xD64535));
    } else {
        k.dl->AddCircleFilled(k.at(0.06f, -0.13f), k.len(0.06f), rgb(0xE5533D));
        k.dl->AddCircleFilled(k.at(-0.04f, 0.14f), k.len(0.05f), rgb(0xE5533D));
        k.dl->AddEllipseFilled(k.at(-0.13f, -0.06f), ImVec2(k.len(0.07f), k.len(0.035f)), rgb(0x3FA34D), 0.6f);
        k.dl->AddEllipseFilled(k.at(0.13f, 0.03f), ImVec2(k.len(0.06f), k.len(0.03f)), rgb(0x3FA34D), -0.5f);
    }
}

// Chicken wrap, tilted, with paper around the bottom half
void wrap(const Canvas& k) {
    // Rotate every point by the tilt angle
    const float c = std::cos(-0.62f), sn = std::sin(-0.62f);
    auto at = [&](float x, float y) { return k.at(x * c - y * sn, x * sn + y * c); };
    // Tortilla
    k.dl->AddQuadFilled(at(-0.14f, -0.36f), at(0.14f, -0.36f), at(0.14f, 0.40f), at(-0.14f, 0.40f), rgb(0xF3E2C3));
    k.dl->AddCircleFilled(at(0.0f, -0.36f), k.len(0.14f), rgb(0xF3E2C3));
    k.dl->AddCircleFilled(at(-0.03f, -0.40f), k.len(0.10f), rgb(0x9C5A2E));      // chicken
    k.dl->AddCircleFilled(at(0.07f, -0.44f), k.len(0.07f), rgb(0x5BBF4A));       // lettuce
    k.dl->AddCircleFilled(at(-0.09f, -0.46f), k.len(0.05f), rgb(0xE5533D));      // tomato
    // Fold line, then the paper with two white stripes
    k.dl->AddLine(at(-0.05f, -0.24f), at(-0.05f, 0.02f), rgb(0xE2C79C), k.len(0.025f));
    k.dl->AddQuadFilled(at(-0.15f, 0.02f), at(0.15f, 0.02f), at(0.15f, 0.42f), at(-0.15f, 0.42f), rgb(0xE8505B));
    k.dl->AddLine(at(-0.15f, 0.14f), at(0.15f, 0.14f), rgb(0xFFFFFF, 0.85f), k.len(0.03f));
    k.dl->AddLine(at(-0.15f, 0.27f), at(0.15f, 0.27f), rgb(0xFFFFFF, 0.85f), k.len(0.03f));
}

// Fries in a red box
void fries(const Canvas& k) {
    // Five fries of different heights
    const float xs[] = {-0.20f, -0.10f, 0.0f, 0.10f, 0.20f};
    const float tops[] = {-0.30f, -0.40f, -0.34f, -0.42f, -0.28f};
    for (int i = 0; i < 5; i++) {
        k.dl->AddRectFilled(k.at(xs[i] - 0.04f, tops[i]), k.at(xs[i] + 0.04f, 0.10f), rgb(0xFFC83D), k.len(0.02f));
    }
    // Box, then a white smile on it
    k.dl->AddQuadFilled(k.at(-0.29f, -0.04f), k.at(0.29f, -0.04f), k.at(0.21f, 0.40f), k.at(-0.21f, 0.40f), rgb(0xE8414F));
    k.dl->PathArcTo(k.at(0, 0.06f), k.len(0.10f), 0.15f * PI, 0.85f * PI);
    k.dl->PathStroke(rgb(0xFFFFFF, 0.9f), 0, k.len(0.035f));
}

// Three overlapping onion rings
void onionRings(const Canvas& k) {
    k.dl->AddCircle(k.at(-0.15f, 0.10f), k.len(0.17f), rgb(0xE9A23B), 0, k.len(0.09f));
    k.dl->AddCircle(k.at(0.15f, 0.12f), k.len(0.17f), rgb(0xD98C2B), 0, k.len(0.09f));
    k.dl->AddCircle(k.at(0.0f, -0.14f), k.len(0.17f), rgb(0xF2B24C), 0, k.len(0.09f));
}

// Salad in a bowl
void salad(const Canvas& k) {
    // Leaves, tomatoes and cucumber
    k.dl->AddCircleFilled(k.at(-0.20f, -0.02f), k.len(0.15f), rgb(0x5BBF4A));
    k.dl->AddCircleFilled(k.at(0.0f, -0.10f), k.len(0.17f), rgb(0x3FA34D));
    k.dl->AddCircleFilled(k.at(0.20f, -0.02f), k.len(0.15f), rgb(0x6FCF5B));
    k.dl->AddCircleFilled(k.at(-0.08f, -0.16f), k.len(0.06f), rgb(0xE5533D));
    k.dl->AddCircleFilled(k.at(0.14f, -0.13f), k.len(0.05f), rgb(0xE5533D));
    k.dl->AddCircleFilled(k.at(0.04f, 0.0f), k.len(0.06f), rgb(0xC5F0A4));
    k.dl->PathArcTo(k.at(0, 0.02f), k.len(0.40f), 0, PI);
    k.dl->PathFillConvex(rgb(0x2BA597));                                                                         // bowl
    k.dl->AddRectFilled(k.at(-0.42f, 0.0f), k.at(0.42f, 0.05f), rgb(0x23897E), k.len(0.025f));
}

// Soda cup with a straw and lid
void soda(const Canvas& k) {
    k.dl->AddLine(k.at(0.05f, -0.28f), k.at(0.17f, -0.46f), rgb(0xEF4444), k.len(0.05f));                     // straw
    // Cup and white label band
    k.dl->AddQuadFilled(k.at(-0.24f, -0.22f), k.at(0.24f, -0.22f), k.at(0.17f, 0.40f), k.at(-0.17f, 0.40f), rgb(0x3B82F6));
    k.dl->AddQuadFilled(k.at(-0.22f, 0.0f), k.at(0.22f, 0.0f), k.at(0.20f, 0.14f), k.at(-0.20f, 0.14f), rgb(0xFFFFFF, 0.9f));
    k.dl->AddRectFilled(k.at(-0.29f, -0.31f), k.at(0.29f, -0.20f), rgb(0xE5E7EB), k.len(0.04f));               // lid
}

// Glass of orange juice with a slice on the rim
void juice(const Canvas& k) {
    // Glass, juice, glass outline
    k.dl->AddQuadFilled(k.at(-0.22f, -0.30f), k.at(0.22f, -0.30f), k.at(0.16f, 0.40f), k.at(-0.16f, 0.40f), rgb(0xFFFFFF, 0.55f));
    k.dl->AddQuadFilled(k.at(-0.205f, -0.14f), k.at(0.205f, -0.14f), k.at(0.155f, 0.38f), k.at(-0.155f, 0.38f), rgb(0xFF9F1C));
    k.dl->AddQuad(k.at(-0.22f, -0.30f), k.at(0.22f, -0.30f), k.at(0.16f, 0.40f), k.at(-0.16f, 0.40f), rgb(0xC9A27A, 0.8f), k.len(0.025f));
    k.dl->AddCircleFilled(k.at(0.22f, -0.30f), k.len(0.14f), rgb(0xFF9F1C));                                   // orange slice
    k.dl->AddCircleFilled(k.at(0.22f, -0.30f), k.len(0.10f), rgb(0xFFC76B));
    // Lines across the slice
    for (int i = 0; i < 4; i++) {
        float a = static_cast<float>(i) * PI / 4.0f;
        k.dl->AddLine(k.at(0.22f - 0.09f * std::cos(a), -0.30f - 0.09f * std::sin(a)),
                      k.at(0.22f + 0.09f * std::cos(a), -0.30f + 0.09f * std::sin(a)), rgb(0xFF9F1C), 1.2f);
    }
}

// Water drop with a shine
void water(const Canvas& k) {
    k.dl->AddCircleFilled(k.at(0, 0.10f), k.len(0.28f), rgb(0x38BDF8));
    k.dl->AddTriangleFilled(k.at(-0.245f, -0.03f), k.at(0.245f, -0.03f), k.at(0, -0.44f), rgb(0x38BDF8));
    k.dl->AddEllipseFilled(k.at(-0.10f, 0.08f), ImVec2(k.len(0.05f), k.len(0.09f)), rgb(0xFFFFFF, 0.7f), -0.4f);
}

// Chocolate cake with cream layers and a cherry
void chocolateCake(const Canvas& k) {
    // Cake and cream layers
    k.dl->AddRectFilled(k.at(-0.36f, -0.08f), k.at(0.36f, 0.36f), rgb(0x5B3420), k.len(0.05f));
    k.dl->AddRectFilled(k.at(-0.36f, 0.06f), k.at(0.36f, 0.10f), rgb(0xF5E1C8));
    k.dl->AddRectFilled(k.at(-0.36f, 0.21f), k.at(0.36f, 0.25f), rgb(0xF5E1C8));
    k.dl->AddRectFilled(k.at(-0.38f, -0.14f), k.at(0.38f, -0.03f), rgb(0x7B4A2D), k.len(0.05f));               // icing
    // Icing drips
    k.dl->AddCircleFilled(k.at(-0.20f, -0.02f), k.len(0.04f), rgb(0x7B4A2D));
    k.dl->AddCircleFilled(k.at(0.12f, -0.01f), k.len(0.05f), rgb(0x7B4A2D));
    k.dl->AddLine(k.at(0.0f, -0.24f), k.at(0.07f, -0.38f), rgb(0x3F8E3A), k.len(0.03f));                      // cherry stem
    k.dl->AddCircleFilled(k.at(0.0f, -0.21f), k.len(0.09f), rgb(0xE11D48));
}

// Cheesecake slice with berries
void cheesecake(const Canvas& k) {
    k.dl->AddTriangleFilled(k.at(-0.40f, 0.26f), k.at(0.40f, 0.26f), k.at(0.40f, -0.14f), rgb(0xFFE8A3));
    k.dl->AddRectFilled(k.at(-0.40f, 0.25f), k.at(0.40f, 0.36f), rgb(0xC98A4B), k.len(0.03f));                 // crust
    k.dl->AddLine(k.at(-0.38f, 0.25f), k.at(0.40f, -0.13f), rgb(0xE23D5B), k.len(0.06f));                     // berry topping
    k.dl->AddCircleFilled(k.at(0.26f, -0.16f), k.len(0.07f), rgb(0xE23D5B));
    k.dl->AddCircleFilled(k.at(0.10f, -0.08f), k.len(0.06f), rgb(0xC81E45));
}

// Empty plate, used for unknown dish codes
void plate(const Canvas& k) {
    k.dl->AddCircleFilled(k.at(0, 0), k.len(0.36f), rgb(0xFFFFFF));
    k.dl->AddCircle(k.at(0, 0), k.len(0.26f), rgb(0xE5E7EB), 0, k.len(0.03f));
}

}  // namespace

// The first letter of the code is the category
ImVec4 DishArt::tint(const std::string& code) {
    char category = code.empty() ? '?' : code[0];
    unsigned int hex = 0xF3F4F6;
    switch (category) {
        case 'B': case 'P': case 'S': hex = 0xFFE2CC; break;   // mains
        case 'F':                     hex = 0xFFF0C2; break;   // sides
        case 'D':                     hex = 0xD9E9FF; break;   // drinks
        case 'K':                     hex = 0xFFDDEA; break;   // desserts
        default: break;
    }
    ImVec4 color(((hex >> 16) & 0xFF) / 255.0f, ((hex >> 8) & 0xFF) / 255.0f, (hex & 0xFF) / 255.0f, 1.0f);
    // Make it see-through in dark mode so it is not too bright
    if (Theme::isDark()) color.w = 0.16f;
    return color;
}

// Picks the drawing for the dish code
void DishArt::draw(ImDrawList* drawList, ImVec2 center, float size, const std::string& code) {
    Canvas k{drawList, center, size};
    if (code == "B1")      burger(k, false);
    else if (code == "B2") burger(k, true);
    else if (code == "P1") pizza(k, false);
    else if (code == "P2") pizza(k, true);
    else if (code == "S1") wrap(k);
    else if (code == "F1") fries(k);
    else if (code == "F2") onionRings(k);
    else if (code == "F3") salad(k);
    else if (code == "D1") soda(k);
    else if (code == "D2") juice(k);
    else if (code == "D3") water(k);
    else if (code == "K1") chocolateCake(k);
    else if (code == "K2") cheesecake(k);
    else                   plate(k);
}

// Reserves space, then draws the tinted circle and the dish on top
void DishArt::badge(const std::string& code, float diameter) {
    ImVec2 a = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(diameter, diameter));
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 c(a.x + diameter * 0.5f, a.y + diameter * 0.5f);
    dl->AddCircleFilled(c, diameter * 0.5f, ImGui::GetColorU32(tint(code)));
    draw(dl, c, diameter * 0.74f, code);
}

}  // namespace gui
}  // namespace quickbite
