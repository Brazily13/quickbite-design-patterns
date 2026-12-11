#pragma once

#include <algorithm>
#include <string>
#include <vector>

namespace quickbite {
namespace console {

/**
 * All console input/output helpers. Only the console and gui folders print or read input; the
 * pattern classes stay free of std::cout (low coupling, easy to explain and test).
 */

constexpr int WIDTH = 56;
extern bool colorsOn;

// ---------------- Output ----------------

void banner();
void header(const std::string& title);
void line();
void println(const std::string& text);
void blank();
void success(const std::string& message);
void error(const std::string& message);
void live(const std::string& message);
std::string bold(const std::string& text);

// ---------------- Input ----------------

/** Reads one trimmed line. If the input ends (Ctrl-D / Ctrl-Z), says goodbye and exits. */
std::string readLine(const std::string& prompt);
int readInt(const std::string& prompt, int min, int max);
/** Decimal input such as a distance or an amount of money, kept within [min, max]. */
double readDouble(const std::string& prompt, double min, double max);
/** Text input that cannot be empty and is at most maxLength characters. */
std::string readText(const std::string& prompt, int maxLength);
void pause();

// ---------------- Formatting ----------------

/** 1234.5 -> "1,234.50" */
std::string money(double value);

/** A distance or similar decimal: 4 -> "4.0", 2.5 -> "2.5". */
std::string decimal(double value);

/** Number of characters on screen (counts UTF-8 letters, not bytes). */
int textWidth(const std::string& text);

/** Spaces kept between two table columns. */
constexpr int COLUMN_GAP = 2;

/**
 * Width of a table column: fits the header and the longest value, plus a gap.
 * Long values (e.g. a long customer name) push the next column right instead of touching it,
 * while short values keep the column as narrow as the header.
 */
template <class Row, class ValueOf>
int columnWidth(const std::string& header, const std::vector<Row>& rows, ValueOf value) {
    int width = textWidth(header);
    for (const Row& row : rows) {
        width = std::max(width, textWidth(value(row)));
    }
    return width + COLUMN_GAP;
}

/** Pads to the right without cutting long text. */
std::string pad(const std::string& text, int width);
std::string padLeft(const std::string& text, int width);
std::string repeat(char c, int count);

}  // namespace console
}  // namespace quickbite
