#include "game.h"
#include <fstream>

int score = 0;
int level = 1;
int lines = 0;
int highScore = 0;

static const char *highScoreFile = "highscore.txt";

// Tests point this at a temp file so they never touch the real high score.
void setHighScoreFile(const char *path){ highScoreFile = path; }

void resetScore(){
    score = 0;
    level = 1;
    lines = 0;
}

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

// Read the best score from highscore.txt. A missing or broken file means 0.
void loadHighScore(){
    std::ifstream f(highScoreFile);
    int v;
    if (f >> v && v > 0) highScore = v;
}

// If this game beat the best score, remember it and write it to the file.
void saveHighScore(){
    if (score <= highScore) return;
    highScore = score;
    std::ofstream f(highScoreFile);
    f << highScore << '\n';
}

// How long the piece waits before falling one row: 500 ms at level 1,
// 40 ms faster each level, never faster than 100 ms.
int fallDelayMs(){
    int ms = 500 - (level - 1) * 40;
    return ms < 100 ? 100 : ms;
}
