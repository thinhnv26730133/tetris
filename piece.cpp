#include "game.h"
#include <cstdlib>

// The 7 tetrominoes, one entry each: I, O, T, S, Z, J, L.
char blocks[PIECES][4][4] ={
        {{' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}}
};

bool spawnPiece(){
    x = 5;
    y = 1;          // row 0 is the border; spawning there overwrote it
    b = rand() % PIECES;
    return canMove(0, 0);
}

// Rotate the current piece 90 degrees clockwise inside its 4x4 grid.
void rotateBlock(){
    char t[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t[j][3-i] = blocks[b][i][j];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            blocks[b][i][j] = t[i][j];
}

// Rotate if the rotated piece fits; otherwise undo the rotation.
bool tryRotate(){
    rotateBlock();
    if (canMove(0, 0)) return true;
    for (int r = 0; r < 3; r++) rotateBlock();  // 3 more turns = back to start
    return false;
}
