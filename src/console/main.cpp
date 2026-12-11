// QuickBite - Food Ordering & Delivery System (console version).
// Run with --no-color if your console shows strange characters like "[32m".

#include <string>

#include "console/ConsoleApp.h"
#include "console/ConsoleUtils.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

/** Lets the Windows console show UTF-8 names and ANSI colours; turns colours off if it can't. */
static void prepareWindowsConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(out, &mode) && !SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
        quickbite::console::colorsOn = false;
    }
}
#endif

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--no-color") {
            quickbite::console::colorsOn = false;
        }
    }
#ifdef _WIN32
    prepareWindowsConsole();
#endif
    quickbite::console::ConsoleApp app;
    app.run();
    return 0;
}
