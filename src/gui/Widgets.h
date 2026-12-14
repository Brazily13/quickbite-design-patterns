#pragma once

#include <string>

#include "imgui.h"

namespace quickbite {
namespace gui {
namespace ui {

// Small drawing helpers on top of Dear ImGui: cards, pills, buttons, icons and the order tracker.
// They only draw things; they know nothing about orders or payments.

/** Icons drawn from simple lines and shapes, so no icon font is needed. */
enum class Icon {
    None, User, Kitchen, Scooter, Chart, Bulb, Bell, Bag, Cash, Card, Wallet, Split,
    Plus, Check, Cross, Moon, Sun, Pin, Clock, Sparkle
};

// ---------------- colours and fonts ----------------
/** Converts a colour to ImGui's packed format, optionally fading it. */
ImU32 u32(const ImVec4& color, float alphaScale = 1.0f);
/** Blends colour a towards b (t = 0 gives a, t = 1 gives b). */
ImVec4 mix(const ImVec4& a, const ImVec4& b, float t);
/** Returns the colour with a new transparency. */
ImVec4 withAlpha(ImVec4 color, float alpha);
/** Switch to a Poppins font. scale 1.0 = body text size. Undo with popFont(). */
void pushRegular(float scale = 1.0f);
void pushSemibold(float scale = 1.0f);
void pushBold(float scale = 1.0f);
void popFont();
/** Draws a rounded rectangle that fades from one colour on the left to another on the right. */
void gradientRect(ImDrawList* drawList, ImVec2 min, ImVec2 max, const ImVec4& left, const ImVec4& right, float rounding);

// ---------------- text ----------------
// Plain, coloured, grey, wrapped and right-aligned text
void text(const std::string& value);
void textColored(const ImVec4& color, const std::string& value);
void textMuted(const std::string& value);
void textWrapped(const std::string& value);
void textMutedWrapped(const std::string& value);
void textRight(const std::string& value, const ImVec4* color = nullptr);
/** Like ImGui::SameLine(x), but x is from the window's left edge, even inside a card. */
void sameLineAt(float localX);
/** Large bold text. */
void title(const std::string& value, float scale = 1.3f);
/** Bold heading with an optional count bubble and design-pattern tag. */
void sectionHeader(const std::string& title, const char* pattern = nullptr, int count = -1);

// ---------------- cards ----------------
/** Starts a rounded card with a shadow. Everything until endCard() goes inside it. */
void beginCard(float width = 0.0f, float padding = 16.0f, const ImVec4* background = nullptr);
/** Ends the card and draws its background behind the content. */
void endCard(float minHeight = 0.0f);
/** The width free for content inside the current card. */
float cardInnerWidth();
/** Draws a soft shadow under a panel. */
void panelShadow(ImVec2 min, ImVec2 max, float rounding);

// ---------------- badges ----------------
/** A small rounded label. */
void pill(const std::string& label, const ImVec4& background, const ImVec4& foreground);
/** The colour for an order status. */
ImVec4 statusColor(const std::string& status);
/** A friendly name for an order status. */
std::string statusLabel(const std::string& status);
/** A pill showing an order status in its colour. */
void statusPill(const std::string& status);
/** A small tag naming a design pattern. */
void patternTag(const char* pattern);
/** A small circle with a number in it. */
void countBubble(ImVec2 center, int count, const ImVec4& color);

// ---------------- buttons ----------------
/** The main orange-to-pink button. size.x < 0 fills the width. Returns true when clicked. */
bool primaryButton(const char* label, ImVec2 size = ImVec2(0, 0));
/** A lightly coloured button, e.g. red for Cancel. */
bool softButton(const char* label, const ImVec4& color, ImVec2 size = ImVec2(0, 0));
/** A rounded on/off chip; filled orange when selected. */
bool chip(const char* label, bool selected, Icon icon = Icon::None);
/** A full-width row you can pick, with a radio dot, a title and a value on the right. */
bool optionCard(const char* id, bool selected, const std::string& title, const std::string& value,
                Icon icon = Icon::None);
/** A round button showing only an icon. */
bool iconButton(const char* id, Icon icon, float diameter, const ImVec4& background, const ImVec4& foreground);

// ---------------- pictures ----------------
/** Draws an icon at a given point. */
void drawIcon(ImDrawList* drawList, Icon icon, ImVec2 center, float size, ImU32 color);
/** Draws an icon at the cursor and moves the cursor on. */
void icon(Icon icon, float size, const ImVec4& color);
/** A coloured circle with the person's initials. */
void avatar(const std::string& name, float radius);
/** Shows the order steps (Placed to Delivered) with the current step highlighted. */
void orderTracker(const std::string& status, float width = 0.0f);
/** A message shown when a list is empty. */
void emptyState(Icon icon, const std::string& title, const std::string& hint);

}  // namespace ui
}  // namespace gui
}  // namespace quickbite
