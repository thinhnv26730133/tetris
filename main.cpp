#include "game.h"
#include "platform.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main()
{
    srand(time(0));
    rawMode(true);
    loadHighScore();
    initBoard();
    spawnPiece();
    while (!gameOver){
        boardDelBlock();
        if (kbhit()){
            char c = getch();
            if (c == 'a' && canMove(-1,0)) x--;
            if (c == 'd' && canMove( 1,0)) x++;
            if (c == 'x' && canMove( 0,1)) { y++; addDropScore(1, false); }
            if (c == 'w') tryRotate();
            if (c == ' ') addDropScore(hardDrop(), true);
            if (c == 'q') break;
        }
        if (canMove(0,1)) y++;
        else{
            block2Board();
            int cleared = removeLine();
            addLineScore(cleared);
            if (cleared > 0) {
                draw();
                sleepMs(200);
            }
            if (!spawnPiece()) {
                gameOver = true;
                break;
            }
        }
        block2Board();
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
