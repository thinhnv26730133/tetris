#include "game.h"
#include "platform.h"
#include <cstdlib>
#include <ctime>

int main()
{
    srand(time(0));
    rawMode(true);
    x = 5; y = 0; b = rand()%PIECES;
    initBoard();
    while (1){
        boardDelBlock();
        if (kbhit()){
            char c = getch();
            if (c == 'a' && canMove(-1,0)) x--;
            if (c == 'd' && canMove( 1,0)) x++;
            if (c == 'x' && canMove( 0,1)) y++;
            if (c == 'q') break;
        }
        if (canMove(0,1)) y++;
        else{
            block2Board();
            removeLine();
            x = 5; y = 0; b = rand()%PIECES;
        }
        block2Board();
        draw();
        sleepMs(500);
    }
    rawMode(false);
    return 0;
}
