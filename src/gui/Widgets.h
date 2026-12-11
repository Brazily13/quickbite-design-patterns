#pragma once

#include <string>

#include "imgui.h"

namespace quickbite {
namespace gui {
namespace ui {

// Small drawing helpers built on Dear ImGui: cards, pills, gradient buttons, icons and the order
// tracker. They only draw; they know nothing about orders, menus or payments.

/** Line icons drawn with shapes (no icon font needed). */
enum class Icon {
    None, User, Kitchen, Scooter, Chart, Bulb, Bell, Bag, Cash, Card, Wallet, Split,
    Plus, Check, Cross, Moon, Sun, Pin, Clock, Sparkle
};

// ---------------- colours and fonts ----------------
ImU32 u32(const ImVec4& color, float alphaScale = 1.0f);
ImVec4 mix(const ImVec4& a, const ImVec4& b, float t);
ImVec4 withAlpha(ImVec4 color, float alpha);
/** Pushes a Poppins weight at a size relative to body text (1.0 = body). Pop with popFont(). */
void pushRegular(float scale = 1.0f);
void pushSemibold(float scale = 1.0f);
void pushBold(float scale = 1.0f);
void popFont();
/** A rounded rectangle filled with a left-to-right gradient. */
void gradientRect(ImDrawList* drawList, ImVec2 min, ImVec2 max, const ImVec4& left, const ImVec4& right, float rounding);

// ---------------- text ----------------
void text(const std::string& value);
void textColored(const ImVec4& color, const std::string& value);
void textMuted(const std::string& value);
void textWrapped(const std::string& value);
void textMutedWrapped(const std::string& value);
void textRight(const std::string& value, const ImVec4* color = nullptr);
/** Like ImGui::SameLine(x), but x is measured from the window's left edge even inside groups/cards. */
void sameLineAt(float localX);
void title(const std::string& value, float scale = 1.3f);
/** Bold title, then an optional count bubble and the design pattern it shows. */
void sectionHeader(const std::string& title, const char* pattern = nullptr, int count = -1);

// ---------------- cards ----------------
/** Starts a rounded white card with a soft shadow; everything until endCard() goes inside it. */
void beginCard(float width = 0.0f, float padding = 16.0f, const ImVec4* background = nullptr);
void endCard(float minHeight = 0.0f);
/** Inside beginCard()/endCard(): the width available for content. */
float cardInnerWidth();
/** A soft shadow for a panel (drawn under it on the current window). */
void panelShadow(ImVec2 min, ImVec2 max, float rounding);

// ---------------- badges ----------------
void pill(const std::string& label, const ImVec4& background, const ImVec4& foreground);
ImVec4 statusColor(const std::string& status);
std::string statusLabel(const std::string& status);
void statusPill(const std::string& status);
void patternTag(const char* pattern);
void countBubble(ImVec2 center, int count, const ImVec4& color);

// ---------------- buttons ----------------
/** The orange-to-pink call-to-action button. size.x < 0 means "fill the width". */
bool primaryButton(const char* label, ImVec2 size = ImVec2(0, 0));
/** A lightly tinted button in one colour (e.g. danger red for Cancel). */
bool softButton(const char* label, const ImVec4& color, ImVec2 size = ImVec2(0, 0));
/** A rounded toggle chip; filled with the brand gradient when selected. */
bool chip(const char* label, bool selected, Icon icon = Icon::None);
/** A full-width selectable row with a radio dot, a title and a value on the right. */
bool optionCard(const char* id, bool selected, const std::string& title, const std::string& value,
                Icon icon = Icon::None);
/** A round button showing only an icon. */
bool iconButton(const char* id, Icon icon, float diameter, const ImVec4& background, const ImVec4& foreground);

// ---------------- pictures ----------------
void drawIcon(ImDrawList* drawList, Icon icon, ImVec2 center, float size, ImU32 color);
/** Draws an icon inline (advances the cursor like a small item). */
void icon(Icon icon, float size, const ImVec4& color);
/** A coloured circle with the person's initials. */
void avatar(const std::string& name, float radius);
/** Placed -> Preparing -> Ready -> On the way -> Delivered, with the current step highlighted. */
void orderTracker(const std::string& status, float width = 0.0f);
/** A friendly placeholder for empty lists. */
void emptyState(Icon icon, const std::string& title, const std::string& hint);

}  // namespace ui
}  // namespace gui
}  // namespace quickbite
