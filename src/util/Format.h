#pragma once

#include <string>


/** Rounds to cents: 12.345 -> 12.35. */
double roundToCents(double value);

/** Two decimals: 12.5 -> "12.50". */
std::string fixed2(double value);

/** Money with commas: 1234.5 -> "1,234.50". */
std::string money(double value);

/** Removes spaces and line breaks at both ends: "  B1 " -> "B1". */
std::string trimmed(const std::string& text);

/** Current local time as text: clockTime("%H:%M") -> "14:05". */
std::string clockTime(const char* format);

