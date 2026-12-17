#include "game.h"
#include <cstdlib>
#include <cstring>

const char shapes[PIECES][4][4] ={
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

char blocks[PIECES][4][4];

static int bag[PIECES];
static int bagPos = PIECES;
int nextB = -1;
int holdB = -1;
bool holdUsed = false;

int nextFromBag(){
    if (bagPos >= PIECES){
        for (int i = 0; i < PIECES; i++) bag[i] = i;
        for (int i = PIECES - 1; i > 0; i--){
            int j = rand() % (i + 1);
            int t = bag[i]; bag[i] = bag[j]; bag[j] = t;
        }
        bagPos = 0;
    }
    return bag[bagPos++];
}

void resetBag(){
    bagPos = PIECES;
    nextB = -1;
    holdB = -1;
}

bool spawnPiece(){
    x = 5;
    y = 1;
    if (nextB < 0) nextB = nextFromBag();
    b = nextB;
    nextB = nextFromBag();
    std::memcpy(blocks[b], shapes[b], sizeof blocks[b]);
    holdUsed = false;
    return canMove(0, 0);
}

void rotateBlock(){
    char t[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t[j][3-i] = blocks[b][i][j];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            blocks[b][i][j] = t[i][j];
}

bool tryRotate(){
    rotateBlock();
    const int offsets[] = {0, -1, 1, -2, 2};
    for (int offset : offsets) {
        if (canMove(offset, 0)) {
            x += offset;
            return true;
        }
    }
    for (int turn = 0; turn < 3; turn++) rotateBlock();
    return false;
}

int hardDrop(){
    int rows = 0;
    while (canMove(0, 1)) {
        y++;
        rows++;
    }
    return rows;
}

void holdPiece(){
    if (holdUsed) return;
    if (holdB < 0) {
        holdB = b;
        spawnPiece();
    } else {
        int t = holdB;
        holdB = b;
        b = t;
        x = 5;
        y = 1;
        std::memcpy(blocks[b], shapes[b], sizeof blocks[b]);
    }
    holdUsed = true;
}
