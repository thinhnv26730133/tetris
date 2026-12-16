#include "game.h"
#include "platform.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cctype>

// Lock the current piece, clear lines and bring in the next piece.
static void lockPiece(){
    block2Board();
    int cleared = removeLine();
    addLineScore(cleared);
    if (!spawnPiece()) {
        gameOver = true;
        return;
    }
    if (cleared > 0) {
        draw();
        sleepMs(200);
    }
}

// Apply one key press. Returns false when the player quits.
static bool handleKey(int c){
    if (c >= 0 && c < 256) c = tolower(c);   // A/D/W work with Caps Lock on
    if ((c == 'a' || c == KEY_LEFT)  && canMove(-1,0)) x--;
    if ((c == 'd' || c == KEY_RIGHT) && canMove( 1,0)) x++;
    if ((c == 'x' || c == 's' || c == KEY_DOWN) && canMove(0,1)) { y++; addDropScore(1, false); }
    if (c == 'w' || c == KEY_UP) tryRotate();
    if (c == ' ') addDropScore(hardDrop(), true);
    if (c == 'q') return false;
    return true;
}

int main()
{
    srand(time(0));
    rawMode(true);
    loadHighScore();
    initBoard();
    spawnPiece();
    bool quit = false;
    while (!gameOver && !quit){
        int c = readKey();
        if (c != KEY_NONE && !handleKey(c)) quit = true;
        if (quit) break;
        if (canMove(0,1)) y++;
        else lockPiece();
        draw();
        sleepMs(500);
    }
    draw();
    saveHighScore();
    if (gameOver) std::cout << "GAME OVER" << std::endl;
    std::cout << "Score: " << score << "  Best: " << highScore << std::endl;
    rawMode(false);
    return 0;
}
