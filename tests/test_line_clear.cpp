#include "../game.h"
#include "check.h"
#include <cstring>
#include <iostream>

bool paused = false;
bool clearing = false;

static void fillBottomRowExcept(int from, int to) {
    for (int j = 1; j < W - 1; j++)
        board[H - 2][j] = (j >= from && j < to) ? ' ' : 'T';
}

static void lockWithFlash() {
    block2Board();
    if (markFullRows() > 0) {
        clearing = true;
        std::cout.setstate(std::ios::failbit);
        draw();
        std::cout.clear();
        clearing = false;
    }
}

static void checkLockedPieceClearsRow() {
    initBoard();
    b = 0;
    std::memcpy(blocks[b], shapes[b], sizeof blocks[b]);
    x = 5;
    y = 1;
    fillBottomRowExcept(5, 9);
    hardDrop();
    lockWithFlash();
    CHECK(removeLine() == 1);
    for (int j = 1; j < W - 1; j++)
        CHECK(board[H - 2][j] == ' ');
}

static void checkDrawKeepsBoard() {
    initBoard();
    b = 2;
    std::memcpy(blocks[b], shapes[b], sizeof blocks[b]);
    x = 5;
    y = 1;
    block2Board();
    char before[H][W];
    std::memcpy(before, board, sizeof board);
    std::cout.setstate(std::ios::failbit);
    draw();
    std::cout.clear();
    CHECK(std::memcmp(before, board, sizeof board) == 0);
}

int main() {
    checkLockedPieceClearsRow();
    checkDrawKeepsBoard();
    return report("Xoa hang");
}
