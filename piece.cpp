#include "game.h"
#include <cstdlib>
#include <cstring>

// The 7 tetrominoes in spawn orientation, one entry each: I, O, T, S, Z, J, L.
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

// Working copy that rotation changes. Reset from shapes[] on every spawn.
char blocks[PIECES][4][4];

// 7-bag randomizer: shuffle all 7 pieces, deal them out one by one,
// then shuffle again. Every piece shows up once per 7, so no long droughts.
static int bag[PIECES];
static int bagPos = PIECES;   // PIECES = bag is empty
int nextB = -1;               // piece after the current one; -1 = not dealt yet
int holdB = -1;               // piece put aside with hold; -1 = empty
bool holdUsed = false;        // hold already used for this piece

// Empty the bag and forget the next piece, for a new game.
void resetBag(){
    bagPos = PIECES;
    nextB = -1;
    holdB = -1;
    holdUsed = false;
}

int nextFromBag(){
    if (bagPos >= PIECES){
        for (int i = 0; i < PIECES; i++) bag[i] = i;
        for (int i = PIECES - 1; i > 0; i--){   // Fisher-Yates shuffle
            int j = rand() % (i + 1);
            int t = bag[i]; bag[i] = bag[j]; bag[j] = t;
        }
        bagPos = 0;
    }
    return bag[bagPos++];
}

bool spawnPiece(){
    x = (W - 4) / 2;  // centre the 4x4 grid
    y = 1;          // row 0 is the border; spawning there overwrote it
    if (nextB < 0) nextB = nextFromBag();
    b = nextB;
    nextB = nextFromBag();
    holdUsed = false;
    memcpy(blocks[b], shapes[b], sizeof blocks[b]);  // always start unrotated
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

// Rotate if the rotated piece fits, with wall kicks; otherwise undo it.
bool tryRotate(){
    rotateBlock();
    // Wall kick: if the turned piece hits something, try nudging it sideways.
    // +-2 is needed for the long I piece next to the right wall.
    const int kicks[] = {0, -1, 1, -2, 2};
    for (int k : kicks)
        if (canMove(k, 0)) {
            x += k;
            return true;
        }
    for (int r = 0; r < 3; r++) rotateBlock();  // 3 more turns = back to start
    return false;
}

// Move the piece straight down until it lands. Returns how many rows it fell.
int hardDrop(){
    int rows = 0;
    while (canMove(0, 1)) { y++; rows++; }
    return rows;
}

// Swap the current piece with the held one (or the next piece if the hold
// is empty). Allowed once per piece, so it cannot be used to stall.
// Returns false if hold was not possible.
bool holdPiece(){
    if (holdUsed) return false;
    int old = b;
    if (holdB < 0) {
        holdB = old;
        if (!spawnPiece()) return false;
    } else {
        b = holdB;
        holdB = old;
        x = (W - 4) / 2;
        y = 1;
        memcpy(blocks[b], shapes[b], sizeof blocks[b]);
        if (!canMove(0, 0)) {               // no room: undo the swap
            holdB = b;
            b = old;
            return false;
        }
    }
    holdUsed = true;
    return true;
}
