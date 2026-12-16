#include "../game.h"
#include "check.h"
#include <cstring>

static void placePiece(int piece) {
    initBoard();
    b = piece;
    x = (W - 4) / 2;
    y = 5;
    std::memcpy(blocks[b], shapes[b], sizeof blocks[b]);
}

static void checkFourTurns(int piece) {
    placePiece(piece);
    for (int turn = 0; turn < 4; turn++) {
        char before[4][4];
        std::memcpy(before, blocks[b], sizeof before);
        CHECK(tryRotate());
        for (int row = 0; row < 4; row++)
            for (int col = 0; col < 4; col++)
                CHECK(blocks[b][col][3 - row] == before[row][col]);
        CHECK(x == (W - 4) / 2 && y == 5);
    }
    CHECK(std::memcmp(blocks[b], shapes[b], sizeof blocks[b]) == 0);
}

static void checkWallTurns(int piece, int side) {
    placePiece(piece);
    for (int turn = 0; turn < 4; turn++) {
        while (canMove(side, 0)) x += side;
        CHECK(tryRotate());
        CHECK(canMove(0, 0));
        CHECK(y == 5);
    }
}

int main() {
    for (int piece = 0; piece < PIECES; piece++) {
        checkFourTurns(piece);
        checkWallTurns(piece, -1);
        checkWallTurns(piece, 1);
    }
    return report("Xoay khối");
}
