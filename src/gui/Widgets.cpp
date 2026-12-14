#define IMGUI_DEFINE_MATH_OPERATORS
#include "gui/Widgets.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <memory>
#include <vector>

#include "imgui_internal.h"

#include "gui/Theme.h"

namespace quickbite {
namespace gui {
namespace ui {

namespace {

const float PI = 3.14159265f;

// Short name for the current colours
const Palette& pal() {
    return Theme::colors();
}

/** The visible part of an ImGui label: "Add##B1" gives "Add". */
std::string visible(const char* label) {
    const char* hidden = std::strstr(label, "##");
    return hidden ? std::string(label, hidden) : std::string(label);
}

// White, with optional transparency
ImVec4 white(float a = 1.0f) {
    return ImVec4(1, 1, 1, a);
}

// Shows a hand cursor when the mouse is over the last item
void handOnHover() {
    if (ImGui::IsItemHovered()) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
}

// A card being drawn. Content goes on layer 1 first; the background goes on layer 0
// at the end, once the card's height is known.
struct CardFrame {
    ImDrawListSplitter splitter;
    ImVec2 start;
    float width = 0;
    float padding = 0;
    ImVec4 background;
};
// Open cards, innermost last (cards can be nested)
std::vector<std::unique_ptr<CardFrame>> cardStack;

/** Space from the cursor to the right edge of the current card, or of the window. */
float availableWidth() {
    float window = ImGui::GetContentRegionAvail().x;
    if (cardStack.empty()) return window;
    const CardFrame& frame = *cardStack.back();
    float cardRight = frame.start.x + frame.width - frame.padding;
    return std::min(window, cardRight - ImGui::GetCursorScreenPos().x);
}

}  // namespace

// =============================================================================================
// Colours and fonts
// =============================================================================================

ImU32 u32(const ImVec4& color, float alphaScale) {
    ImVec4 c = color;
    c.w *= alphaScale;
    return ImGui::GetColorU32(c);   // also fades it when the widget is disabled
}

ImVec4 mix(const ImVec4& a, const ImVec4& b, float t) {
    return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}

ImVec4 withAlpha(ImVec4 color, float alpha) {
    color.w = alpha;
    return color;
}

// Draws a white rectangle, then recolours its points from left to right
void gradientRect(ImDrawList* dl, ImVec2 a, ImVec2 b, const ImVec4& left, const ImVec4& right, float rounding) {
    int first = dl->VtxBuffer.Size;
    dl->AddRectFilled(a, b, u32(white()), rounding);
    int last = dl->VtxBuffer.Size;
    ImGui::ShadeVertsLinearColorGradientKeepAlpha(dl, first, last, a, ImVec2(b.x, a.y), u32(left), u32(right));
}

// Font switches; scale is relative to body text
void pushRegular(float scale)  { ImGui::PushFont(Theme::fonts().regular, Theme::baseSize() * scale); }
void pushSemibold(float scale) { ImGui::PushFont(Theme::fonts().semibold, Theme::baseSize() * scale); }
void pushBold(float scale)     { ImGui::PushFont(Theme::fonts().bold, Theme::baseSize() * scale); }
void popFont()                 { ImGui::PopFont(); }

// =============================================================================================
// Text
// =============================================================================================

void text(const std::string& value) {
    ImGui::TextUnformatted(value.c_str());
}

void textColored(const ImVec4& color, const std::string& value) {
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    ImGui::TextUnformatted(value.c_str());
    ImGui::PopStyleColor();
}

void textMuted(const std::string& value) {
    textColored(pal().textMuted, value);
}

void textWrapped(const std::string& value) {
    // Keep a wrap width set by a card; otherwise wrap at the window edge
    bool hasWrap = ImGui::GetCurrentWindow()->DC.TextWrapPos >= 0.0f;
    if (!hasWrap) ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(value.c_str());
    if (!hasWrap) ImGui::PopTextWrapPos();
}

void textMutedWrapped(const std::string& value) {
    ImGui::PushStyleColor(ImGuiCol_Text, pal().textMuted);
    textWrapped(value);
    ImGui::PopStyleColor();
}

// Moves the cursor right so the text ends at the right edge
void textRight(const std::string& value, const ImVec4* color) {
    float space = availableWidth() - ImGui::CalcTextSize(value.c_str()).x;
    if (space > 0) ImGui::SetCursorPosX(ImGui::GetCursorPosX() + space);
    if (color) textColored(*color, value);
    else text(value);
}

void sameLineAt(float localX) {
    ImGui::SameLine();
    ImGui::SetCursorPosX(localX);
}

void title(const std::string& value, float scale) {
    pushBold(scale);
    text(value);
    popFont();
}

void sectionHeader(const std::string& titleText, const char* pattern, int count) {
    pushBold(1.22f);
    text(titleText);
    popFont();
    if (count >= 0) {
        ImGui::SameLine();
        pill(std::to_string(count), withAlpha(pal().primary, 0.15f), pal().primary);
    }
    if (pattern) {
        ImGui::SameLine();
        patternTag(pattern);
    }
    ImGui::Dummy(ImVec2(0, 2));
}

// =============================================================================================
// Cards
// =============================================================================================

// Three faint rectangles, each a bit bigger, make a soft shadow
void panelShadow(ImVec2 min, ImVec2 max, float rounding) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec4& shadow = pal().shadow;
    for (int i = 3; i >= 1; i--) {
        float grow = static_cast<float>(i) * 2.0f;
        dl->AddRectFilled(ImVec2(min.x - grow * 0.5f, min.y + grow * 0.6f), ImVec2(max.x + grow * 0.5f, max.y + grow * 1.4f),
                          u32(shadow, 0.55f / static_cast<float>(i)), rounding + grow);
    }
}

// Remembers where the card starts and moves the cursor inside the padding
void beginCard(float width, float padding, const ImVec4* background) {
    auto frame = std::make_unique<CardFrame>();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    frame->splitter.Split(dl, 2);
    frame->splitter.SetCurrentChannel(dl, 1);
    frame->start = ImGui::GetCursorScreenPos();
    frame->width = width > 0 ? width : ImGui::GetContentRegionAvail().x;
    frame->padding = padding;
    frame->background = background ? *background : pal().surface;

    ImGui::BeginGroup();
    ImGui::SetCursorScreenPos(ImVec2(frame->start.x + padding, frame->start.y + padding));
    // Start a fresh line, or a card placed with SameLine() would line up wrong
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    window->DC.IsSameLine = false;
    window->DC.CurrLineSize = ImVec2(0, 0);
    window->DC.CurrLineTextBaseOffset = 0.0f;
    ImGui::BeginGroup();
    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + frame->width - padding * 2.0f);
    cardStack.push_back(std::move(frame));
}

float cardInnerWidth() {
    if (cardStack.empty()) return availableWidth();
    const CardFrame& frame = *cardStack.back();
    return frame.width - frame.padding * 2.0f;
}

// Measures the content, then draws the shadow, background and border behind it
void endCard(float minHeight) {
    CardFrame& frame = *cardStack.back();
    ImGui::PopTextWrapPos();
    ImGui::EndGroup();
    float height = std::max(ImGui::GetItemRectMax().y + frame.padding - frame.start.y, minHeight);
    ImGui::SetCursorScreenPos(frame.start);
    ImGui::Dummy(ImVec2(frame.width, height));
    ImGui::EndGroup();

    // Draw the background on the layer behind the content
    ImDrawList* dl = ImGui::GetWindowDrawList();
    frame.splitter.SetCurrentChannel(dl, 0);
    ImVec2 min = frame.start;
    ImVec2 max(frame.start.x + frame.width, frame.start.y + height);
    float rounding = ImGui::GetStyle().ChildRounding;
    panelShadow(min, max, rounding);
    dl->AddRectFilled(min, max, u32(frame.background), rounding);
    if (!Theme::isDark()) {
        dl->AddRect(min, max, u32(pal().border, 0.7f), rounding);
    }
    frame.splitter.Merge(dl);
    cardStack.pop_back();
}

// =============================================================================================
// Badges
// =============================================================================================

void pill(const std::string& label, const ImVec4& background, const ImVec4& foreground) {
    pushSemibold(0.78f);
    ImVec2 textSize = ImGui::CalcTextSize(label.c_str());
    ImVec2 size(textSize.x + 20.0f, textSize.y + 6.0f);
    ImVec2 cursor = ImGui::GetCursorScreenPos();
    float lineHeight = ImGui::GetCurrentWindow()->DC.CurrLineSize.y;
    ImVec2 pos = cursor;
    if (lineHeight > size.y) pos.y += (lineHeight - size.y) * 0.5f;   // centre on the current line

    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(pos, pos + size, u32(background), size.y * 0.5f);
    dl->AddText(ImVec2(pos.x + 10.0f, pos.y + 3.0f), u32(foreground), label.c_str());
    popFont();
    ImGui::Dummy(size);
}

ImVec4 statusColor(const std::string& status) {
    const Palette& p = pal();
    if (status == "PLACED")           return p.info;
    if (status == "PREPARING")        return p.warning;
    if (status == "READY_FOR_PICKUP") return p.teal;
    if (status == "OUT_FOR_DELIVERY") return p.purple;
    if (status == "DELIVERED")        return p.success;
    if (status == "CANCELLED")        return p.danger;
    return p.textMuted;
}

std::string statusLabel(const std::string& status) {
    if (status == "PLACED")           return "Placed";
    if (status == "PREPARING")        return "Preparing";
    if (status == "READY_FOR_PICKUP") return "Ready for pickup";
    if (status == "OUT_FOR_DELIVERY") return "On the way";
    if (status == "DELIVERED")        return "Delivered";
    if (status == "CANCELLED")        return "Cancelled";
    return status;
}

void statusPill(const std::string& status) {
    ImVec4 c = statusColor(status);
    pill(statusLabel(status), withAlpha(c, Theme::isDark() ? 0.22f : 0.14f), c);
}

void patternTag(const char* pattern) {
    const ImVec4& c = pal().purple;
    pill(pattern, withAlpha(c, Theme::isDark() ? 0.22f : 0.12f), c);
}

// Nothing is drawn for zero; a thin ring in the card colour separates it from what is behind
void countBubble(ImVec2 center, int count, const ImVec4& color) {
    if (count <= 0) return;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    pushBold(0.66f);
    std::string label = std::to_string(count);
    ImVec2 ts = ImGui::CalcTextSize(label.c_str());
    float radius = std::max(9.0f, ts.x * 0.5f + 5.0f);
    dl->AddCircleFilled(center, radius + 1.5f, u32(pal().surface));
    dl->AddCircleFilled(center, radius, u32(color));
    dl->AddText(ImVec2(center.x - ts.x * 0.5f, center.y - ts.y * 0.5f), u32(white()), label.c_str());
    popFont();
}

// =============================================================================================
// Buttons
// =============================================================================================

// An invisible button handles clicks; the look is drawn on top
bool primaryButton(const char* label, ImVec2 size) {
    const Palette& p = pal();
    std::string shown = visible(label);
    pushSemibold(1.0f);
    ImVec2 ts = ImGui::CalcTextSize(shown.c_str());
    float h = size.y > 0 ? size.y : ImGui::GetFrameHeight() + 6.0f;
    float w = size.x > 0 ? size.x : (size.x < 0 ? availableWidth() : ts.x + 36.0f);
    ImVec2 a = ImGui::GetCursorScreenPos();
    bool pressed = ImGui::InvisibleButton(label, ImVec2(w, h));
    bool hovered = ImGui::IsItemHovered();
    bool held = ImGui::IsItemActive();
    handOnHover();

    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 b(a.x + w, a.y + h);
    float r = std::min(h * 0.5f, 16.0f);
    // Orange glow under the button
    dl->AddRectFilled(ImVec2(a.x + 4, a.y + 5), ImVec2(b.x - 4, b.y + 5), u32(p.primary, hovered ? 0.35f : 0.22f), r);
    ImVec4 left = p.primary;
    ImVec4 right = p.accent;
    // Lighter on hover, darker while pressed
    if (hovered) {
        left = mix(left, white(), 0.12f);
        right = mix(right, white(), 0.12f);
    }
    if (held) {
        left = mix(left, ImVec4(0, 0, 0, 1), 0.10f);
        right = mix(right, ImVec4(0, 0, 0, 1), 0.10f);
    }
    gradientRect(dl, a, b, left, right, r);
    dl->AddText(ImVec2(a.x + (w - ts.x) * 0.5f, a.y + (h - ts.y) * 0.5f), u32(white()), shown.c_str());
    popFont();
    return pressed;
}

bool softButton(const char* label, const ImVec4& color, ImVec2 size) {
    std::string shown = visible(label);
    pushSemibold(0.95f);
    ImVec2 ts = ImGui::CalcTextSize(shown.c_str());
    float h = size.y > 0 ? size.y : ImGui::GetFrameHeight();
    float w = size.x > 0 ? size.x : (size.x < 0 ? availableWidth() : ts.x + 28.0f);
    ImVec2 a = ImGui::GetCursorScreenPos();
    bool pressed = ImGui::InvisibleButton(label, ImVec2(w, h));
    bool hovered = ImGui::IsItemHovered();
    bool held = ImGui::IsItemActive();
    handOnHover();

    // Stronger tint on hover and press
    float strength = held ? 0.30f : (hovered ? 0.22f : 0.13f);
    if (Theme::isDark()) strength += 0.08f;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(a, ImVec2(a.x + w, a.y + h), u32(withAlpha(color, strength)), std::min(h * 0.5f, 12.0f));
    dl->AddText(ImVec2(a.x + (w - ts.x) * 0.5f, a.y + (h - ts.y) * 0.5f), u32(color), shown.c_str());
    popFont();
    return pressed;
}

bool chip(const char* label, bool selected, Icon iconKind) {
    const Palette& p = pal();
    std::string shown = visible(label);
    pushSemibold(0.92f);
    ImVec2 ts = ImGui::CalcTextSize(shown.c_str());
    float iconSpace = iconKind == Icon::None ? 0.0f : 24.0f;
    float h = ImGui::GetFrameHeight() + 4.0f;
    float w = ts.x + 30.0f + iconSpace;
    ImVec2 a = ImGui::GetCursorScreenPos();
    bool pressed = ImGui::InvisibleButton(label, ImVec2(w, h));
    bool hovered = ImGui::IsItemHovered();
    handOnHover();

    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 b(a.x + w, a.y + h);
    float r = h * 0.5f;
    // Selected: gradient fill and white text. Otherwise: outlined.
    ImVec4 fg = p.text;
    if (selected) {
        dl->AddRectFilled(ImVec2(a.x + 3, a.y + 4), ImVec2(b.x - 3, b.y + 4), u32(p.primary, 0.25f), r);
        gradientRect(dl, a, b, p.primary, p.accent, r);
        fg = white();
    } else {
        dl->AddRectFilled(a, b, u32(hovered ? mix(p.surface, p.primary, 0.08f) : p.surface), r);
        dl->AddRect(a, b, u32(hovered ? withAlpha(p.primary, 0.6f) : p.border), r, 0, 1.5f);
    }
    // Optional icon, then the label
    float x = a.x + 15.0f;
    if (iconKind != Icon::None) {
        drawIcon(dl, iconKind, ImVec2(x + 8.0f, a.y + h * 0.5f), 18.0f, u32(selected ? fg : p.primary));
        x += iconSpace;
    }
    dl->AddText(ImVec2(x, a.y + (h - ts.y) * 0.5f), u32(fg), shown.c_str());
    popFont();
    return pressed;
}

bool optionCard(const char* id, bool selected, const std::string& titleText, const std::string& value, Icon iconKind) {
    const Palette& p = pal();
    float w = availableWidth();
    float h = ImGui::GetFrameHeight() + 6.0f;
    ImVec2 a = ImGui::GetCursorScreenPos();
    bool pressed = ImGui::InvisibleButton(id, ImVec2(w, h));
    bool hovered = ImGui::IsItemHovered();
    handOnHover();

    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 b(a.x + w, a.y + h);
    // Background and border
    float r = 12.0f;
    ImVec4 bg = selected ? withAlpha(p.primary, Theme::isDark() ? 0.16f : 0.08f) : (hovered ? p.surfaceAlt : p.surface);
    dl->AddRectFilled(a, b, u32(bg), r);
    dl->AddRect(a, b, u32(selected ? p.primary : p.border), r, 0, selected ? 2.0f : 1.2f);

    // Radio dot
    float mid = a.y + h * 0.5f;
    ImVec2 dot(a.x + 20.0f, mid);
    dl->AddCircle(dot, 8.0f, u32(selected ? p.primary : withAlpha(p.textMuted, 0.6f)), 0, 2.0f);
    if (selected) dl->AddCircleFilled(dot, 4.5f, u32(p.primary));

    // Optional icon, title, and value on the right
    float x = a.x + 38.0f;
    if (iconKind != Icon::None) {
        drawIcon(dl, iconKind, ImVec2(x + 9.0f, mid), 19.0f, u32(selected ? p.primary : p.textMuted));
        x += 28.0f;
    }
    if (selected) pushSemibold(0.95f);
    else pushRegular(0.95f);
    ImVec2 ts = ImGui::CalcTextSize(titleText.c_str());
    dl->AddText(ImVec2(x, mid - ts.y * 0.5f), u32(p.text), titleText.c_str());
    popFont();
    if (!value.empty()) {
        pushBold(0.95f);
        ImVec2 vs = ImGui::CalcTextSize(value.c_str());
        dl->AddText(ImVec2(b.x - 14.0f - vs.x, mid - vs.y * 0.5f), u32(selected ? p.primary : p.text), value.c_str());
        popFont();
    }
    return pressed;
}

bool iconButton(const char* id, Icon iconKind, float diameter, const ImVec4& background, const ImVec4& foreground) {
    ImVec2 a = ImGui::GetCursorScreenPos();
    bool pressed = ImGui::InvisibleButton(id, ImVec2(diameter, diameter));
    bool hovered = ImGui::IsItemHovered();
    handOnHover();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 c(a.x + diameter * 0.5f, a.y + diameter * 0.5f);
    // A bit more solid on hover
    ImVec4 bg = background;
    if (hovered) bg.w = std::min(1.0f, bg.w + 0.15f);
    dl->AddCircleFilled(c, diameter * 0.5f, u32(bg));
    drawIcon(dl, iconKind, c, diameter * 0.55f, u32(foreground));
    return pressed;
}

// =============================================================================================
// Pictures
// =============================================================================================

// Shapes use coordinates from -0.5 to 0.5, scaled by the size s
void drawIcon(ImDrawList* dl, Icon kind, ImVec2 c, float s, ImU32 col) {
    const float t = std::max(1.6f, s * 0.10f);   // line thickness
    auto at = [&](float x, float y) { return ImVec2(c.x + x * s, c.y + y * s); };
    switch (kind) {
        case Icon::None:
            break;
        case Icon::User:      // head and shoulders
            dl->AddCircleFilled(at(0, -0.17f), 0.19f * s, col);
            dl->PathArcTo(at(0, 0.45f), 0.34f * s, PI, 2 * PI);
            dl->PathFillConvex(col);
            break;
        case Icon::Kitchen:   // chef hat
            dl->AddCircleFilled(at(-0.18f, -0.12f), 0.17f * s, col);
            dl->AddCircleFilled(at(0.0f, -0.22f), 0.19f * s, col);
            dl->AddCircleFilled(at(0.18f, -0.12f), 0.17f * s, col);
            dl->AddRectFilled(at(-0.22f, -0.10f), at(0.22f, 0.22f), col, 2.0f);
            dl->AddRectFilled(at(-0.24f, 0.27f), at(0.24f, 0.37f), col, 2.0f);
            break;
        case Icon::Scooter:   // two wheels, a box and handlebars
            dl->AddCircle(at(-0.27f, 0.24f), 0.12f * s, col, 0, t);
            dl->AddCircle(at(0.29f, 0.24f), 0.12f * s, col, 0, t);
            dl->AddRectFilled(at(-0.42f, -0.18f), at(-0.12f, 0.08f), col, 2.0f);   // delivery box
            dl->AddLine(at(-0.27f, 0.12f), at(0.12f, 0.12f), col, t);
            dl->AddLine(at(0.12f, 0.12f), at(0.22f, -0.22f), col, t);
            dl->AddLine(at(0.16f, -0.24f), at(0.34f, -0.24f), col, t);
            dl->AddLine(at(0.22f, -0.10f), at(0.29f, 0.24f), col, t);
            break;
        case Icon::Chart:     // three bars
            dl->AddRectFilled(at(-0.36f, 0.02f), at(-0.16f, 0.36f), col, 2.0f);
            dl->AddRectFilled(at(-0.10f, -0.18f), at(0.10f, 0.36f), col, 2.0f);
            dl->AddRectFilled(at(0.16f, -0.38f), at(0.36f, 0.36f), col, 2.0f);
            break;
        case Icon::Bulb:      // light bulb
            dl->AddCircle(at(0, -0.10f), 0.25f * s, col, 0, t);
            dl->AddRectFilled(at(-0.11f, 0.17f), at(0.11f, 0.30f), col, 2.0f);
            dl->AddLine(at(-0.08f, 0.36f), at(0.08f, 0.36f), col, t);
            break;
        case Icon::Bell:
            dl->PathArcTo(at(0, -0.04f), 0.25f * s, PI, 2 * PI);
            dl->PathLineTo(at(0.25f, 0.18f));
            dl->PathLineTo(at(-0.25f, 0.18f));
            dl->PathFillConvex(col);
            dl->AddLine(at(-0.34f, 0.19f), at(0.34f, 0.19f), col, t * 1.2f);
            dl->AddCircleFilled(at(0, 0.30f), 0.07f * s, col);
            break;
        case Icon::Bag:       // shopping bag with handle
            dl->AddRectFilled(at(-0.30f, -0.10f), at(0.30f, 0.36f), col, 0.08f * s);
            dl->PathArcTo(at(0, -0.10f), 0.15f * s, PI, 2 * PI);
            dl->PathStroke(col, 0, t);
            break;
        case Icon::Cash:      // banknote
            dl->AddRect(at(-0.40f, -0.24f), at(0.40f, 0.24f), col, 3.0f, 0, t);
            dl->AddCircle(at(0, 0), 0.10f * s, col, 0, t);
            break;
        case Icon::Card:      // bank card with stripe
            dl->AddRect(at(-0.40f, -0.26f), at(0.40f, 0.26f), col, 3.0f, 0, t);
            dl->AddLine(at(-0.40f, -0.08f), at(0.40f, -0.08f), col, t * 1.6f);
            dl->AddLine(at(-0.26f, 0.12f), at(-0.06f, 0.12f), col, t);
            break;
        case Icon::Wallet:
            dl->AddRect(at(-0.40f, -0.26f), at(0.36f, 0.28f), col, 4.0f, 0, t);
            dl->AddRectFilled(at(0.08f, -0.08f), at(0.42f, 0.12f), col, 3.0f);
            break;
        case Icon::Split:     // two overlapping circles
            dl->AddCircle(at(-0.13f, 0), 0.24f * s, col, 0, t);
            dl->AddCircle(at(0.15f, 0), 0.24f * s, col, 0, t);
            break;
        case Icon::Plus:
            dl->AddLine(at(-0.28f, 0), at(0.28f, 0), col, t * 1.3f);
            dl->AddLine(at(0, -0.28f), at(0, 0.28f), col, t * 1.3f);
            break;
        case Icon::Check:
            dl->PathLineTo(at(-0.28f, 0.0f));
            dl->PathLineTo(at(-0.08f, 0.20f));
            dl->PathLineTo(at(0.30f, -0.22f));
            dl->PathStroke(col, 0, t * 1.4f);
            break;
        case Icon::Cross:
            dl->AddLine(at(-0.24f, -0.24f), at(0.24f, 0.24f), col, t * 1.4f);
            dl->AddLine(at(0.24f, -0.24f), at(-0.24f, 0.24f), col, t * 1.4f);
            break;
        case Icon::Moon: {
            // Crescent: a circle with a smaller "bite" circle cut out.
            // Collect the outer-circle points outside the bite, then the bite points inside
            // the outer circle, and fill them as one shape.
            ImVec2 o = at(-0.04f, 0.02f);
            ImVec2 bite = at(0.16f, -0.14f);
            float R = 0.34f * s, r = 0.29f * s;
            const int N = 72;
            auto onOuter = [&](int k) {
                float ang = 2 * PI * static_cast<float>(k) / N;
                return ImVec2(o.x + R * std::cos(ang), o.y + R * std::sin(ang));
            };
            auto onBite = [&](int k) {
                float ang = 2 * PI * static_cast<float>(k) / N;
                return ImVec2(bite.x + r * std::cos(ang), bite.y + r * std::sin(ang));
            };
            auto dist = [](ImVec2 a, ImVec2 b) { return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y)); };
            auto outside = [&](int k) { return dist(onOuter((k + N) % N), bite) > r; };
            auto inside = [&](int k) { return dist(onBite((k + N) % N), o) < R; };
            // Find where the visible outer arc starts and collect it
            int first = 0;
            for (int k = 0; k < N; k++) {
                if (outside(k) && !outside(k - 1)) first = k;
            }
            std::vector<ImVec2> points;
            for (int n = 0; n < N && outside(first + n); n++) points.push_back(onOuter((first + n) % N));
            // Same for the inner (bite) edge
            int innerFirst = 0;
            for (int k = 0; k < N; k++) {
                if (inside(k) && !inside(k - 1)) innerFirst = k;
            }
            std::vector<ImVec2> edge;
            for (int n = 0; n < N && inside(innerFirst + n); n++) edge.push_back(onBite((innerFirst + n) % N));
            // Make the inner edge run in the right direction, then join both edges
            if (!points.empty() && !edge.empty() && dist(edge.front(), points.back()) > dist(edge.back(), points.back())) {
                std::reverse(edge.begin(), edge.end());
            }
            points.insert(points.end(), edge.begin(), edge.end());
            if (points.size() >= 3) dl->AddConcavePolyFilled(points.data(), static_cast<int>(points.size()), col);
            break;
        }
        case Icon::Sun:       // circle with eight rays
            dl->AddCircleFilled(at(0, 0), 0.17f * s, col);
            for (int k = 0; k < 8; k++) {
                float ang = static_cast<float>(k) * PI / 4.0f;
                dl->AddLine(at(std::cos(ang) * 0.27f, std::sin(ang) * 0.27f), at(std::cos(ang) * 0.38f, std::sin(ang) * 0.38f),
                            col, t);
            }
            break;
        case Icon::Pin:       // map pin
            dl->AddCircleFilled(at(0, -0.10f), 0.22f * s, col);
            dl->AddTriangleFilled(at(-0.19f, -0.01f), at(0.19f, -0.01f), at(0, 0.38f), col);
            break;
        case Icon::Clock:
            dl->AddCircle(at(0, 0), 0.34f * s, col, 0, t);
            dl->AddLine(at(0, 0), at(0, -0.20f), col, t);
            dl->AddLine(at(0, 0), at(0.15f, 0.08f), col, t);
            break;
        case Icon::Sparkle:   // four-pointed star
            dl->AddQuadFilled(at(0, -0.40f), at(0.10f, 0), at(0, 0.40f), at(-0.10f, 0), col);
            dl->AddQuadFilled(at(-0.40f, 0), at(0, -0.10f), at(0.40f, 0), at(0, 0.10f), col);
            break;
    }
}

void icon(Icon kind, float size, const ImVec4& color) {
    ImVec2 a = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(size, size));
    drawIcon(ImGui::GetWindowDrawList(), kind, ImVec2(a.x + size * 0.5f, a.y + size * 0.5f), size, u32(color));
}

void avatar(const std::string& name, float radius) {
    const Palette& p = pal();
    // Pick a colour from the name, so the same person always gets the same colour
    const ImVec4 choices[] = {p.primary, p.accent, p.purple, p.teal, p.info, p.success};
    unsigned int hash = 0;
    for (unsigned char ch : name) hash = hash * 31u + ch;
    ImVec4 color = choices[hash % 6u];

    // First letter of up to two words
    std::string initials;
    bool takeNext = true;
    for (char ch : name) {
        if (ch == ' ') {
            takeNext = true;
        } else if (takeNext && initials.size() < 2) {
            initials += static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            takeNext = false;
        }
    }

    ImVec2 a = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(radius * 2, radius * 2));
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 c(a.x + radius, a.y + radius);
    // Circle with a light diagonal gradient, then the initials
    int first = dl->VtxBuffer.Size;
    dl->AddCircleFilled(c, radius, u32(white()), 40);
    ImGui::ShadeVertsLinearColorGradientKeepAlpha(dl, first, dl->VtxBuffer.Size, ImVec2(c.x - radius, c.y - radius),
                                                  ImVec2(c.x + radius, c.y + radius), u32(mix(color, white(), 0.25f)),
                                                  u32(color));
    pushBold(radius / 15.0f);
    ImVec2 ts = ImGui::CalcTextSize(initials.c_str());
    dl->AddText(ImVec2(c.x - ts.x * 0.5f, c.y - ts.y * 0.5f), u32(white()), initials.c_str());
    popFont();
}

void orderTracker(const std::string& status, float requestedWidth) {
    const Palette& p = pal();
    static const char* const steps[] = {"PLACED", "PREPARING", "READY_FOR_PICKUP", "OUT_FOR_DELIVERY", "DELIVERED"};
    static const char* const labels[] = {"Placed", "Preparing", "Ready", "On the way", "Delivered"};
    // Find which step the order is on
    bool cancelled = status == "CANCELLED";
    int current = 0;
    for (int i = 0; i < 5; i++) {
        if (status == steps[i]) current = i;
    }

    float width = requestedWidth > 0 ? requestedWidth : availableWidth();
    float height = 50.0f;
    ImVec2 a = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(width, height));
    ImDrawList* dl = ImGui::GetWindowDrawList();

    float margin = 30.0f;
    float y = a.y + 12.0f;
    float stepWidth = (width - margin * 2.0f) / 4.0f;
    // x position of step i
    auto xOf = [&](int i) { return a.x + margin + stepWidth * static_cast<float>(i); };
    ImVec4 done = cancelled ? p.danger : p.success;
    ImVec4 idle = withAlpha(p.textMuted, 0.35f);

    // Grey line, with the finished part coloured
    dl->AddLine(ImVec2(xOf(0), y), ImVec2(xOf(4), y), u32(idle), 4.0f);
    if (!cancelled && current > 0) {
        int first = dl->VtxBuffer.Size;
        dl->AddRectFilled(ImVec2(xOf(0), y - 2.0f), ImVec2(xOf(current), y + 2.0f), u32(white()), 2.0f);
        ImGui::ShadeVertsLinearColorGradientKeepAlpha(dl, first, dl->VtxBuffer.Size, ImVec2(xOf(0), y),
                                                      ImVec2(xOf(current), y), u32(p.success), u32(statusColor(status)));
    }

    // Draw each step: a pulsing ring on the current one, a tick on finished ones, and a label
    float pulse = 0.5f + 0.5f * std::sin(static_cast<float>(ImGui::GetTime()) * 4.0f);
    for (int i = 0; i < 5; i++) {
        ImVec2 c(xOf(i), y);
        bool reached = !cancelled && i <= current;
        bool isCurrent = !cancelled && i == current;
        if (isCurrent && i < 4) {
            dl->AddCircleFilled(c, 9.0f + 5.0f * pulse, u32(statusColor(status), 0.25f * (1.0f - pulse) + 0.08f));
        }
        if (reached) {
            dl->AddCircleFilled(c, 9.0f, u32(isCurrent ? statusColor(status) : done));
            drawIcon(dl, Icon::Check, c, 13.0f, u32(white()));
        } else {
            dl->AddCircleFilled(c, 8.0f, u32(p.surface));
            dl->AddCircle(c, 8.0f, u32(cancelled && i == 0 ? p.danger : idle), 0, 2.0f);
        }
        pushSemibold(0.70f);
        ImVec2 ts = ImGui::CalcTextSize(labels[i]);
        ImVec4 labelColor = isCurrent ? statusColor(status) : (reached ? p.text : p.textMuted);
        dl->AddText(ImVec2(c.x - ts.x * 0.5f, y + 15.0f), u32(labelColor), labels[i]);
        popFont();
    }
    // Cancelled orders get a red cross on the first step
    if (cancelled) {
        ImVec2 c(xOf(0), y);
        dl->AddCircleFilled(c, 9.0f, u32(p.danger));
        drawIcon(dl, Icon::Cross, c, 12.0f, u32(white()));
    }
}

void emptyState(Icon kind, const std::string& titleText, const std::string& hint) {
    const Palette& p = pal();
    float width = availableWidth();
    ImVec2 a = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(width, 64.0f));
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 c(a.x + width * 0.5f, a.y + 32.0f);
    // Icon in a soft circle
    dl->AddCircleFilled(c, 28.0f, u32(withAlpha(p.primary, Theme::isDark() ? 0.18f : 0.10f)));
    drawIcon(dl, kind, c, 30.0f, u32(p.primary));

    // Centred title, then the hint (wrapped if too long)
    pushSemibold(1.0f);
    float tw = ImGui::CalcTextSize(titleText.c_str()).x;
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, (width - tw) * 0.5f));
    text(titleText);
    popFont();
    pushRegular(0.9f);
    float hw = ImGui::CalcTextSize(hint.c_str()).x;
    if (hw < width) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (width - hw) * 0.5f);
        textMuted(hint);
    } else {
        textMutedWrapped(hint);
    }
    popFont();
}

}  // namespace ui
}  // namespace gui
}  // namespace quickbite
