#include "game.h"
#include "platform.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cctype>

int main()
{
    srand(time(0));
    rawMode(true);
    loadHighScore();
    initBoard();
    spawnPiece();
    while (!gameOver){
        int c = readKey();
        if (c >= 0 && c < 256) c = tolower(c);   // A/D/W work with Caps Lock on
        if ((c == 'a' || c == KEY_LEFT)  && canMove(-1,0)) x--;
        if ((c == 'd' || c == KEY_RIGHT) && canMove( 1,0)) x++;
        if ((c == 'x' || c == 's' || c == KEY_DOWN) && canMove(0,1)) { y++; addDropScore(1, false); }
        if (c == 'w' || c == KEY_UP) tryRotate();
        if (c == ' ') addDropScore(hardDrop(), true);
        if (c == 'q') break;
        if (canMove(0,1)) y++;
        else{
            block2Board();          // lock the piece into the board
            int cleared = removeLine();
            addLineScore(cleared);
            if (!spawnPiece()) {
                gameOver = true;
                break;
            }
            if (cleared > 0) {
                draw();
                sleepMs(200);
            }
        }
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
