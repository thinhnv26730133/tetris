#include "../game.h"
#include "check.h"
#include <cstring>

static void startPiece(int piece){
    initBoard();
    resetBag();
    nextB = piece;
    CHECK(spawnPiece());
}

static void checkPivots(){
    // Each string is one 4x4 box, read by rows after one clockwise turn.
    const char *right[PIECES] = {
        "  I " "  I " "  I " "  I ",
        "    " " OO " " OO " "    ",
        "    " " T  " " TT " " T  ",
        "    " " S  " " SS " "  S ",
        "    " "  Z " " ZZ " " Z  ",
        "    " " JJ " " J  " " J  ",
        "    " " L  " " L  " " LL "
    };
    for (int piece = 0; piece < PIECES; ++piece) {
        startPiece(piece);
        const int startX = x, startY = y;
        CHECK(tryRotate());
        CHECK(std::memcmp(blocks[b], right[piece], 16) == 0);
        CHECK(tryRotate(Turn::Counterclockwise));
        CHECK(std::memcmp(blocks[b], shapes[b], 16) == 0);
        for (int i = 0; i < 4; ++i) CHECK(tryRotate(Turn::Counterclockwise));
        CHECK(std::memcmp(blocks[b], shapes[b], 16) == 0);
        CHECK(x == startX && y == startY);
    }
}

static void checkFloorKick(int piece, Turn turn, int dx, int dy){
    startPiece(piece);
    hardDrop();
    const int startX = x, startY = y;
    CHECK(tryRotate(turn));
    CHECK(x == startX + dx && y == startY + dy);
    CHECK(canMove(0, 0));
}

static void checkWalls(){
    for (int side = -1; side <= 1; side += 2) {
        startPiece(0);
        CHECK(tryRotate());
        while (canMove(side, 0)) x += side;
        const int startX = x, startY = y;
        CHECK(tryRotate());  // R -> 2 needs +2 on the left, -1 on the right.
        CHECK(x == startX + (side < 0 ? 2 : -1) && y == startY);
        CHECK(canMove(0, 0));
    }

    startPiece(0);
    y = 0; // The horizontal I fits in row 1 with its box touching the ceiling.
    const int startX = x;
    CHECK(canMove(0, 0));
    CHECK(!canPlace(shapes[b], x, -2));
    CHECK(tryRotate());
    CHECK(x == startX - 2 && y == 1);
}

static void checkBlockedTurn(){
    startPiece(2);
    hardDrop();
    const int startX = x, startY = y;
    // Cover the only floor kick destination outside the starting T.
    board[y + 1][x] = 'J';
    char before[H][W];
    std::memcpy(before, board, sizeof before);
    CHECK(!tryRotate());
    CHECK(x == startX && y == startY);
    CHECK(std::memcmp(blocks[b], shapes[b], 16) == 0);
    CHECK(std::memcmp(before, board, sizeof before) == 0);
    board[y + 1][x] = ' ';
    CHECK(tryRotate());
    CHECK(x == startX - 1 && y == startY - 1);
}

static void checkHoldResetsOrientation(){
    startPiece(2);
    CHECK(tryRotate());
    CHECK(holdPiece());
    nextB = 0;
    CHECK(spawnPiece());
    CHECK(tryRotate());
    CHECK(holdPiece());
    CHECK(b == 2 && std::memcmp(blocks[b], shapes[b], 16) == 0);
    hardDrop();
    const int startX = x, startY = y;
    CHECK(tryRotate());
    CHECK(x == startX - 1 && y == startY - 1);
}

int main(){
    checkPivots();
    checkFloorKick(2, Turn::Clockwise, -1, -1);
    checkFloorKick(2, Turn::Counterclockwise, 1, -1);
    checkFloorKick(0, Turn::Clockwise, 1, -2);
    checkFloorKick(0, Turn::Counterclockwise, -1, -2);
    checkFloorKick(1, Turn::Clockwise, 0, 0);
    checkWalls();
    checkBlockedTurn();
    checkHoldResetsOrientation();
    return report("rotation");
}
