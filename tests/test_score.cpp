// Score: line points, levels, drop points, speed and the high score file.
#include "../game.h"
#include "check.h"
#include <cstdio>

int main() {
    resetScore();
    addLineScore(1); CHECK(score == 100);
    addLineScore(4); CHECK(score == 900);
    CHECK(lines == 5 && level == 1);

    addLineScore(4); addLineScore(1);           // 10 lines: level 2
    CHECK(lines == 10 && level == 2);
    int before = score;
    addLineScore(2); CHECK(score == before + 300 * 2);   // points times level

    resetScore();
    addDropScore(5, false); CHECK(score == 5);
    addDropScore(5, true);  CHECK(score == 15);

    // Gravity: 500 ms at level 1, faster each level, never below 100 ms.
    level = 1;  CHECK(fallDelayMs() == 500);
    level = 2;  CHECK(fallDelayMs() == 460);
    level = 30; CHECK(fallDelayMs() == 100);

    // High score round trip through a temp file, never the real one.
    const char *path = "build/test_highscore.txt";
    remove(path);
    setHighScoreFile(path);
    highScore = 0;
    loadHighScore(); CHECK(highScore == 0);     // missing file = 0
    resetScore(); score = 1234;
    saveHighScore(); CHECK(highScore == 1234);
    score = 50;
    saveHighScore(); CHECK(highScore == 1234);  // lower score does not overwrite
    highScore = 0;
    loadHighScore(); CHECK(highScore == 1234);
    remove(path);

    return report("score");
}
