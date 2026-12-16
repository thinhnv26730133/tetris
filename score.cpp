#include "game.h"

int score = 0;
int level = 1;
int lines = 0;

static const int LINES_PER_LEVEL = 10;

// Points for clearing 1, 2, 3 or 4 lines at once, before the level bonus.
static const int LINE_POINTS[5] = {0, 100, 300, 500, 800};

void addLineScore(int cleared){
    if (cleared < 0 || cleared > 4) return;
    score += LINE_POINTS[cleared] * level;
    lines += cleared;
    level = 1 + lines / LINES_PER_LEVEL;
}

// Drop bonus: 1 point per row for a soft drop, 2 per row for a hard drop.
void addDropScore(int rows, bool hard){
    score += rows * (hard ? 2 : 1);
}
