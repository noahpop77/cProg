#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <signal.h>
#include <stdlib.h>
#include <time.h>
#include <fcntl.h>

#define TERM_IMPL
#include "termTools.h"

struct curPo {
    int row;
    int col;
};

static struct termios origTerm;
static volatile sig_atomic_t termActive = 0;

// UI Handling Code ============================================================

void clearScreen(void) {
    printf("\033[2J");
}

static void printHelp(void) {
    printf("-- Help Menu ---\r\n");
    printf("--random\r\n");
    printf("\tPrints to screen at random locations\r\n");
    printf("--snake\r\n");
    printf("\tSnakes across the screen from left to right, up to down\r\n");
}

static void enterAnimationMode(void) {
    origTerm = enterCustomTermMode();
    termActive = 1;
}

// Exit Handling Code ==========================================================

static void restoreTerminal(void) {
    if (termActive) {
        exitCustomTermMode(origTerm);
        termActive = 0;
    }
}

static void cleanExit(int code) {
    restoreTerminal();
    printf("\033[0m\r\nExited cleanly.\r\n");
    fflush(stdout);
    exit(code);
}

// Signal handler for Ctrl + C (SIGINT)
void sigintExit(int sig) {
    (void)sig;
    restoreTerminal();
    const char msg[] = "\033[0m\r\nProgram interrupted. Exited cleanly.\r\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    _exit(0);
}

static void checkQuit(void) {
    char key;
    ssize_t n = read(STDIN_FILENO, &key, 1);
    if (n == 1 && (key == 'q' || key == 'Q')) {
        cleanExit(0);
    }
}

// --snake | SNAKE LOCATION CODE HERE ==========================================
void snake(void) {
    struct curPo posi = { 1, 1 };
    struct TermSize termSize = {0};
    termSize = setTermSize(termSize);

    for (;;) {
        clearScreen();
        // \033[%d;%dH - First %d is row, Second is column
        printf("\033[%d;%dH", posi.row, posi.col);
        printf("\033[101m          \033[0m");

        posi.col++; // Moves the cursor along to the right

        if (posi.col == termSize.termWidth - 8) {
            posi.col = 1;   // Resets col when it reaches the right end of term
            posi.row++;
        }
        if (posi.row == termSize.termHeight + 1) {
            posi.row = 1;   // Resets row when it reaches bottom of term
        }

        fflush(stdout);
        checkQuit();
        usleep(8000);
    }
}

// --random | RANDOM LOCATION CODE HERE ========================================
int randomNum(int min, int max) {
    srand(time(NULL));
    return (rand() % (max - min + 1)) + min;
}

void randomLocation(void) {
    srand(time(NULL));
    struct curPo posi = { 1, 1 };

    struct TermSize termSize = {0};
    termSize = setTermSize(termSize);

    for (;;) {
        // clearScreen(); // uncommenting this makes it spazzy AF, kinda funny
        int randRow = (rand() % termSize.termHeight) + 1;
        int maxCol = termSize.termWidth - 1;
        int randCol = (rand() % maxCol) + 1;

        posi.row = randRow;
        posi.col = randCol;
        printf("\033[%d;%dH", posi.row, posi.col);
        printf("\033[101m  \033[0m");

        fflush(stdout);
        checkQuit();
        usleep(3000);
    }
}


// Entry Point =================================================================

int main(int argc, char **argv) {
    signal(SIGINT, sigintExit);

    for (int i = 1; i < argc; i++) {
        if (strcmpr(argv[i], "--random")) {
            enterAnimationMode();
            randomLocation();
            return 0;
        } else if (strcmpr(argv[i], "--snake")) {
            enterAnimationMode();
            snake();
            return 0;
        } else if (strcmpr(argv[i], "--help")) {
            printHelp();
            return 0;
        }
    }

    printHelp();
    return 0;
}
