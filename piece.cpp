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

static int orientation = 0;  // spawn, right, reverse, left

static void activatePiece(int piece){
    b = piece;
    x = (W - 4) / 2;
    y = 1;
    orientation = 0;
    memcpy(blocks[b], shapes[b], sizeof blocks[b]);
}

bool spawnPiece(){
    if (nextB < 0) nextB = nextFromBag();
    activatePiece(nextB);
    nextB = nextFromBag();
    holdUsed = false;
    return canMove(0, 0);
}

// I and O rotate about the centre of the 4x4 box. The other pieces
// occupy its lower-left 3x3 square and pivot on column 1, row 2.
static void rotatedShape(char result[4][4], Turn turn){
    const int size = (b == 0 || b == 1) ? 4 : 3;
    const int top = 4 - size;
    memset(result, ' ', sizeof blocks[b]);
    for (int row = 0; row < size; ++row)
        for (int col = 0; col < size; ++col) {
            if (turn == Turn::Clockwise)
                result[top + col][size - 1 - row] = blocks[b][top + row][col];
            else
                result[top + size - 1 - col][row] = blocks[b][top + row][col];
        }
}

void rotateBlock(){
    char rotated[4][4];
    rotatedShape(rotated, Turn::Clockwise);
    memcpy(blocks[b], rotated, sizeof rotated);
    orientation = (orientation + 1) % 4;
}

struct Kick { int dx, dy; };

// SRS offsets in board coordinates (positive y points down).
// Clockwise transitions in order: 0->R, R->2, 2->L, L->0.
static const Kick standardKicks[4][5] = {
    {{0,0}, {-1,0}, {-1,-1}, {0,2}, {-1,2}},
    {{0,0}, { 1,0}, { 1, 1}, {0,-2}, {1,-2}},
    {{0,0}, { 1,0}, { 1,-1}, {0,2}, { 1,2}},
    {{0,0}, {-1,0}, {-1, 1}, {0,-2}, {-1,-2}}
};

static const Kick lineKicks[4][5] = {
    {{0,0}, {-2,0}, { 1,0}, {-2, 1}, { 1,-2}},
    {{0,0}, {-1,0}, { 2,0}, {-1,-2}, { 2, 1}},
    {{0,0}, { 2,0}, {-1,0}, { 2,-1}, {-1, 2}},
    {{0,0}, { 1,0}, {-2,0}, { 1, 2}, {-2,-1}}
};

bool tryRotate(Turn turn){
    if (b == 1) return true; // O keeps the same four cells.
    char rotated[4][4];
    rotatedShape(rotated, turn);
    const int step = (turn == Turn::Clockwise) ? 1 : -1;
    const int next = (orientation + step + 4) % 4;
    // Reverse transitions try the negated forward offsets in the same order.
    const int forward = (turn == Turn::Clockwise) ? orientation : next;
    const auto &kicks = (b == 0) ? lineKicks[forward] : standardKicks[forward];
    for (Kick kick : kicks) {
        const int left = x + step * kick.dx;
        const int top = y + step * kick.dy;
        if (canPlace(rotated, left, top)) {
            memcpy(blocks[b], rotated, sizeof rotated);
            orientation = next;
            x = left;
            y = top;
            return true;
        }
    }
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
        if (!canPlace(shapes[holdB], (W - 4) / 2, 1)) return false;
        activatePiece(holdB);
        holdB = old;
    }
    holdUsed = true;
    return true;
}
