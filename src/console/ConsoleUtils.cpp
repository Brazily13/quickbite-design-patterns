#include "console/ConsoleUtils.h"

#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <iostream>

#include "util/Format.h"

namespace quickbite {
namespace console {

bool colorsOn = true;

namespace {

const char* const RESET  = "\033[0m";
const char* const BOLD   = "\033[1m";
const char* const RED    = "\033[31m";
const char* const GREEN  = "\033[32m";
const char* const YELLOW = "\033[33m";
const char* const CYAN   = "\033[36m";

std::string paint(const char* color, const std::string& text) {
    return colorsOn ? color + text + RESET : text;
}

std::string center(const std::string& text, int width) {
    int left = std::max(0, (width - textWidth(text)) / 2);
    int right = std::max(0, width - textWidth(text) - left);
    return repeat(' ', left) + text + repeat(' ', right);
}

/** 50.0 -> "50", 0.10 -> "0.1" (for messages). */
std::string plain(double value) {
    char buffer[64];
    std::snprintf(buffer, sizeof buffer, "%.10g", value);
    return buffer;
}

}  // namespace

// ---------------- Output ----------------

void banner() {
    std::string edge = "+" + repeat('=', WIDTH - 2) + "+";
    std::cout << "\n";
    std::cout << paint(CYAN, edge) << "\n";
    std::cout << paint(CYAN, "|") << paint(BOLD, center("Q U I C K B I T E", WIDTH - 2)) << paint(CYAN, "|") << "\n";
    std::cout << paint(CYAN, "|") << center("Food Ordering & Delivery System", WIDTH - 2) << paint(CYAN, "|") << "\n";
    std::cout << paint(CYAN, edge) << "\n";
}

void header(const std::string& title) {
    std::string text = " " + title + " ";
    int dashes = std::max(4, WIDTH - 2 - textWidth(text));
    int left = dashes / 2;
    int right = dashes - left;
    std::cout << "\n";
    std::cout << paint(CYAN, "+" + repeat('-', left) + text + repeat('-', right) + "+") << "\n";
}

void line() {
    std::cout << "  " << repeat('-', WIDTH - 4) << "\n";
}

void println(const std::string& text) {
    std::cout << "  " << text << "\n";
}

void blank() {
    std::cout << "\n";
}

void success(const std::string& message) {
    std::cout << paint(GREEN, "  [OK] " + message) << "\n";
}

void error(const std::string& message) {
    std::cout << paint(RED, "  [X] " + message) << "\n";
}

void live(const std::string& message) {
    std::cout << paint(YELLOW, "  [live] " + message) << "\n";
}

std::string bold(const std::string& text) {
    return paint(BOLD, text);
}

// ---------------- Input ----------------

std::string readLine(const std::string& prompt) {
    std::cout << "  " << prompt << " > " << std::flush;
    std::string text;
    if (!std::getline(std::cin, text)) {
        std::cout << "\n  Input closed. Goodbye!" << std::endl;
        std::exit(0);
    }
    return trimmed(text);
}

int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::string text = readLine(prompt);
        if (!text.empty()) {
            errno = 0;
            char* end = nullptr;
            long long value = std::strtoll(text.c_str(), &end, 10);
            bool wholeNumber = *end == '\0' && errno == 0 && value >= INT_MIN && value <= INT_MAX;
            if (wholeNumber && value >= min && value <= max) {
                return static_cast<int>(value);
            }
        }
        error("Please enter a number from " + std::to_string(min) + " to " + std::to_string(max) + ".");
    }
}

double readDouble(const std::string& prompt, double min, double max) {
    while (true) {
        std::string text = readLine(prompt);
        if (!text.empty()) {
            char* end = nullptr;
            double value = std::strtod(text.c_str(), &end);
            if (*end == '\0' && value >= min && value <= max) {
                return value;
            }
        }
        error("Please enter a number from " + plain(min) + " to " + plain(max) + ".");
    }
}

std::string readText(const std::string& prompt, int maxLength) {
    while (true) {
        std::string text = readLine(prompt);
        if (!text.empty() && textWidth(text) <= maxLength) {
            return text;
        }
        error(text.empty() ? "This field cannot be empty."
                           : "Please keep it to " + std::to_string(maxLength) + " characters or fewer.");
    }
}

void pause() {
    readLine("Press Enter to continue");
}

// ---------------- Formatting ----------------

std::string money(double value) {
    return quickbite::money(value);
}

std::string decimal(double value) {
    char buffer[64];
    for (int precision = 1; precision <= 17; precision++) {    // shortest text that reads back exactly
        std::snprintf(buffer, sizeof buffer, "%.*g", precision, value);
        if (std::strtod(buffer, nullptr) == value) break;
    }
    std::string text = buffer;
    if (text.find_first_of(".en") == std::string::npos) {   // 4 -> "4.0"
        text += ".0";
    }
    return text;
}

int textWidth(const std::string& text) {
    int count = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) count++;    // skip UTF-8 continuation bytes
    }
    return count;
}

std::string pad(const std::string& text, int width) {
    return text + repeat(' ', width - textWidth(text));
}

std::string padLeft(const std::string& text, int width) {
    return repeat(' ', width - textWidth(text)) + text;
}

std::string repeat(char c, int count) {
    return count > 0 ? std::string(static_cast<std::size_t>(count), c) : std::string();
}

}  // namespace console
}  // namespace quickbite
