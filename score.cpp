#include "game.h"
#include <fstream>

int score = 0;
int level = 1;
int lines = 0;
int highScore = 0;

static const char *HIGHSCORE_FILE = "highscore.txt";

static const int LINES_PER_LEVEL = 10;

static const int LINE_POINTS[5] = {0, 100, 300, 500, 800};

void addLineScore(int cleared){
    if (cleared < 0 || cleared > 4) return;
    score += LINE_POINTS[cleared] * level;
    lines += cleared;
    level = 1 + lines / LINES_PER_LEVEL;
}

void addDropScore(int rows, bool hard){
    score += rows * (hard ? 2 : 1);
}

void loadHighScore(){
    std::ifstream f(HIGHSCORE_FILE);
    int v;
    if (f >> v && v > 0) highScore = v;
}

void saveHighScore(){
    if (score <= highScore) return;
    highScore = score;
    std::ofstream f(HIGHSCORE_FILE);
    f << highScore << '\n';
}
