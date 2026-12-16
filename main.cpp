#include "game.h"
#include "platform.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cctype>

static const int TICK_MS = 20;
static int fallTimer = 0;
bool paused = false;
bool clearing = false;

static void lockPiece(){
    block2Board();
    if (markFullRows() > 0) {
        clearing = true;
        draw();
        sleepMs(150);
        clearing = false;
    }
    int cleared = removeLine();
    addLineScore(cleared);
    if (!spawnPiece()) {
        gameOver = true;
        saveHighScore();
    }
}

static void resetGame(){
    initBoard();
    resetScore();
    resetBag();
    gameOver = false;
    paused = false;
    fallTimer = 0;
    spawnPiece();
}

static bool handleKey(int c){
    if (c >= 0 && c < 256) c = tolower(c);
    if (c == 'q') return false;
    if (gameOver) {
        if (c == 'r') resetGame();
        return true;
    }
    if (c == 'p') { paused = !paused; return true; }
    if (paused) return true;
    if ((c == 'a' || c == KEY_LEFT)  && canMove(-1,0)) x--;
    if ((c == 'd' || c == KEY_RIGHT) && canMove( 1,0)) x++;
    if ((c == 'x' || c == 's' || c == KEY_DOWN) && canMove(0,1)) { y++; addDropScore(1, false); }
    if (c == 'w' || c == KEY_UP) tryRotate();
    if (c == 'z') tryRotate(Turn::Counterclockwise);
    if (c == 'c') {
        holdPiece();
        if (!canMove(0, 0)) {
            gameOver = true;
            saveHighScore();
        }
        fallTimer = 0;
    }
    if (c == ' ') {
        addDropScore(hardDrop(), true);
        lockPiece();
        fallTimer = 0;
    }
    return true;
}

int main()
{
    srand(time(0));
    rawMode(true);
    showCursor(false);
    clearScreen();
    loadHighScore();

    drawStartScreen();
    int first;
    while ((first = readKey()) == KEY_NONE) sleepMs(TICK_MS);
    bool quit = (first == 'q' || first == 'Q');

    resetGame();
    while (!quit){
        for (int c = readKey(); c != KEY_NONE; c = readKey())
            if (!handleKey(c)) { quit = true; break; }
        if (quit) break;

        if (!paused && !gameOver) fallTimer += TICK_MS;
        if (fallTimer >= fallDelayMs()) {
            fallTimer = 0;
            if (canMove(0,1)) y++;
            else lockPiece();
        }
        draw();
        sleepMs(TICK_MS);
    }
    saveHighScore();
    std::cout << "Score: " << score << "  Best: " << highScore << std::endl;
    showCursor(true);
    rawMode(false);
    return 0;
}