// Pieces: rotation, wall kicks, hard drop, 7-bag and hold.
#include "../game.h"
#include "check.h"
#include <cstring>
#include <cstdlib>

static int cellCount() {
    int n = 0;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) n += blocks[b][i][j] != ' ';
    return n;
}
static bool insideWalls() {
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++)
        if (blocks[b][i][j] != ' ') {
            int c = x + j, r = y + i;
            if (c < 1 || c > W-2 || r < 1 || r > H-2) return false;
        }
    return true;
}
static void usePiece(int p) {
    initBoard();
    nextB = p;
    CHECK(spawnPiece());
}

int main() {
    srand(1);
    for (int p = 0; p < PIECES; p++) {
        // 4 turns bring every piece back to its start shape.
        usePiece(p);
        for (int r = 0; r < 4; r++) { rotateBlock(); CHECK(cellCount() == 4); }
        CHECK(memcmp(blocks[b], shapes[b], sizeof blocks[b]) == 0);

        // Rotating against either wall, in every orientation, stays inside.
        for (int side = -1; side <= 1; side += 2)
            for (int r = 0; r < 4; r++) {
                initBoard(); y = 5; x = (W - 4) / 2;
                while (canMove(side, 0)) x += side;
                tryRotate();
                CHECK(insideWalls());
                CHECK(canMove(0, 0));
            }

        // Boxed in on all sides: rotation is refused and nothing changes.
        if (p != 1) {                                   // O never changes shape
            initBoard(); usePiece(p); x = 4; y = 5;
            for (int i = 1; i < H-1; i++) for (int j = 1; j < W-1; j++) board[i][j] = 'X';
            for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++)
                if (blocks[b][i][j] != ' ') board[y+i][x+j] = ' ';
            char before[4][4]; memcpy(before, blocks[b], sizeof before);
            CHECK(!tryRotate());
            CHECK(memcmp(before, blocks[b], sizeof before) == 0);
            CHECK(x == 4);
        }

        // Hard drop lands on the floor and reports the rows fallen.
        initBoard(); usePiece(p); x = 4; y = 1;
        int startY = y, rows = hardDrop();
        CHECK(rows == y - startY);
        CHECK(!canMove(0, 1));
        CHECK(insideWalls());
    }

    // 7-bag: every group of 7 deals each piece exactly once.
    resetBag();
    for (int round = 0; round < 20; round++) {
        int seen[PIECES] = {0};
        for (int k = 0; k < PIECES; k++) seen[nextFromBag()]++;
        for (int p = 0; p < PIECES; p++) CHECK(seen[p] == 1);
    }

    // Spawn resets rotation and deals nextB ahead of time.
    initBoard(); resetBag();
    CHECK(spawnPiece());
    CHECK(nextB >= 0 && nextB < PIECES);
    int expectNext = nextB;
    rotateBlock();
    CHECK(spawnPiece());
    CHECK(b == expectNext);
    CHECK(memcmp(blocks[b], shapes[b], sizeof blocks[b]) == 0);

    // Hold: first hold stores the piece, then only once per piece.
    initBoard(); resetBag(); spawnPiece();
    int first = b, second = nextB;
    CHECK(holdPiece());
    CHECK(holdB == first && b == second);
    CHECK(!holdPiece());                       // already used for this piece
    CHECK(spawnPiece());                       // next piece: hold allowed again
    int current = b;
    CHECK(holdPiece());
    CHECK(b == first && holdB == current);     // swapped back

    return report("piece");
}
