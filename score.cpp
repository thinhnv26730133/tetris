#include "game.h"

int score = 0;
int level = 1;
int lines = 0;

// Points for clearing 1, 2, 3 or 4 lines at once, before the level bonus.
static const int LINE_POINTS[5] = {0, 100, 300, 500, 800};

void addLineScore(int cleared){
    if (cleared < 0 || cleared > 4) return;
    score += LINE_POINTS[cleared] * level;
    lines += cleared;
}
