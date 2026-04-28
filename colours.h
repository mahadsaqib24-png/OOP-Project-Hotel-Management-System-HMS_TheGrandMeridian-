#ifndef COLOURS_H
#define COLOURS_H

#include <iostream>
#include <string>
// For Windows and Linux
#ifdef _WIN32
  #include <windows.h>
  #define SLEEP_MS(ms) Sleep(ms)
#else
  #include <unistd.h>
  #define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

using namespace std;

// ============================================================
//  ColourFonts, BackGrounds and TextStyles
// ============================================================
// Reset
#define RESET           "\033[0m"
// Standard colours 
#define BLACK           "\033[0;30m"
#define RED             "\033[0;31m"
#define GREEN           "\033[0;32m"
#define YELLOW          "\033[0;33m"
#define BLUE            "\033[0;34m"
#define MAGENTA         "\033[0;35m"
#define CYAN            "\033[0;36m"
#define WHITE           "\033[0;37m"
// Bold / Bright colours 
#define BOLD_RED        "\033[1;31m"
#define BOLD_GREEN      "\033[1;32m"
#define BOLD_YELLOW     "\033[1;33m"
#define BOLD_BLUE       "\033[1;34m"
#define BOLD_MAGENTA    "\033[1;35m"
#define BOLD_CYAN       "\033[1;36m"
#define BOLD_WHITE      "\033[1;37m"
// Text styles 
#define UNDERLINE       "\033[4m"
#define BLINK           "\033[5m"
#define DIM             "\033[2m"
// Background colours 
#define BG_BLACK        "\033[40m"
#define BG_RED          "\033[41m"
#define BG_GREEN        "\033[42m"
#define BG_YELLOW       "\033[43m"
#define BG_BLUE         "\033[44m"
#define BG_MAGENTA      "\033[45m"
#define BG_CYAN         "\033[46m"
#define BG_WHITE        "\033[47m"
// Cursor helpers 
#define CLEAR_LINE      "\r\033[K"
#define CURSOR_UP       "\033[1A"

// ============================================================
//  Global Animations Declarations
// ============================================================

void clearLine();
void processingAnimation(int cycles);
void updatingAnimation(int cycles);
void savingAnimation(int cycles);
void loadingAnimation(int cycles);

// ============================================================
//  Global Function Declarations
// ============================================================

void printBanner(const string& title, const string& subtitle = "");
void printSuccess(const string& msg);
void printError(const string& msg);
void printWarn(const string& msg);
void printInfo(const string& msg);
void printSectionHeader(const string& title);
void printDivider(char c = '-', int width = 56);

// ============================================================
//  Inline Animation definitions
// ============================================================

// Clear current terminal line 
inline void clearLine() {
    cout << CLEAR_LINE << flush;
}

// "Processing" Animation
inline void processingAnimation(int cycles) {
    for (int i = 0; i < cycles; i++) {
        clearLine();
        cout << BOLD_CYAN << "  Processing";
        int dots = i % 4;
        for (int j = 0; j < dots; j++) cout << ".";
        cout << RESET << flush;
        SLEEP_MS(260);
    }
    clearLine();
    cout << BOLD_GREEN << "  Done!" << RESET << "\n";
}

// "Updating" Animation
inline void updatingAnimation(int cycles) {
    for (int i = 0; i < cycles; i++) {
        clearLine();
        cout << BOLD_YELLOW << "  Updating";
        int dots = i % 4;
        for (int j = 0; j < dots; j++) cout << ".";
        cout << RESET << flush;
        SLEEP_MS(260);
    }
    clearLine();
    cout << BOLD_GREEN << "  Done!" << RESET << "\n";
}

// "Saving" Animation
inline void savingAnimation(int cycles) {
    for (int i = 0; i < cycles; i++) {
        clearLine();
        cout << BOLD_MAGENTA << "  Saving";
        int dots = i % 4;
        for (int j = 0; j < dots; j++) cout << ".";
        cout << RESET << flush;
        SLEEP_MS(220);
    }
    clearLine();
    cout << BOLD_GREEN << "  Saved!" << RESET << "\n";
}

// "Loading" Animation 
inline void loadingAnimation(int cycles) {
    for (int i = 0; i < cycles; i++) {
        clearLine();
        cout << BOLD_BLUE << "  Loading";
        int dots = i % 4;
        for (int j = 0; j < dots; j++) cout << ".";
        cout << RESET << flush;
        SLEEP_MS(200);
    }
    clearLine();
    cout << BOLD_GREEN << "  Ready!" << RESET << "\n";
}

// ============================================================
//  Inline Function Definitions
// ============================================================

// Full-width divider line 
inline void printDivider(char c, int width) {
    cout << BOLD_BLUE << string(width, c) << RESET << "\n";
}

// Coloured section header 
inline void printSectionHeader(const string& title) {
    const int W = 56;
    cout << "\n" << BOLD_BLUE << string(W, '-') << RESET << "\n";
    int pad = (W - (int)title.size() - 2) / 2;
    cout << BOLD_CYAN
         << string(pad > 0 ? pad : 0, ' ')
         << "  " << title << "\n"
         << RESET;
    cout << BOLD_BLUE << string(W, '-') << RESET << "\n";
}

// Decorative banner (used for main title screens) 
inline void printBanner(const string& title, const string& subtitle) {
    const int W = 56;
    cout << "\n";
    cout << BOLD_YELLOW << string(W, '=') << RESET << "\n";
    int pad = (W - (int)title.size()) / 2;
    cout << BOLD_WHITE
         << string(pad > 0 ? pad : 0, ' ')
         << title << "\n"
         << RESET;
    if (!subtitle.empty()) {
        int pad2 = (W - (int)subtitle.size()) / 2;
        cout << DIM << CYAN
             << string(pad2 > 0 ? pad2 : 0, ' ')
             << subtitle << "\n"
             << RESET;
    }
    cout << BOLD_YELLOW << string(W, '=') << RESET << "\n\n";
}

// Coloured status message helpers 
inline void printSuccess(const string& msg) { cout << BOLD_GREEN << "  [+] " << msg << RESET << "\n"; }
inline void printError(const string& msg) { cout << BOLD_RED   << "  [!] " << msg << RESET << "\n"; }
inline void printWarn(const string& msg) { cout << BOLD_YELLOW << "  [~] " << msg << RESET << "\n"; }
inline void printInfo(const string& msg) { cout << BOLD_CYAN  << "  [i] " << msg << RESET << "\n"; }

#endif
