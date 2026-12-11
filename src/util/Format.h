#pragma once

#include <string>

namespace quickbite {

/** Rounds to whole cents (half away from zero): 12.345 -> 12.35. */
double roundToCents(double value);

/** Two decimals with a '.' separator, e.g. 12.5 -> "12.50". Used in receipts and messages. */
std::string fixed2(double value);

/** Money for people to read, with thousands separators: 1234.5 -> "1,234.50". */
std::string money(double value);

/** Removes spaces, tabs and line breaks at both ends: "  B1 \r" -> "B1". */
std::string trimmed(const std::string& text);

/** The local time now, e.g. clockTime("%H:%M") -> "14:05". */
std::string clockTime(const char* format);

}  // namespace quickbite
