// Board: line clearing, border, spawning and game over.
#include "../game.h"
#include "check.h"

static void fillRow(int r) { for (int j = 1; j < W-1; j++) board[r][j] = 'X'; }

int main() {
    // Clearing 2 rows drops everything above by 2 and keeps the border.
    initBoard();
    fillRow(H-2); fillRow(H-3);
    board[H-4][3] = 'M';
    board[1][5]   = 'T';
    CHECK(removeLine() == 2);
    for (int j = 0; j < W; j++) CHECK(board[0][j] == '#');
    CHECK(board[H-2][0] == '#' && board[H-2][W-1] == '#');
    CHECK(board[H-2][3] == 'M');
    CHECK(board[3][5] == 'T');
    for (int j = 1; j < W-1; j++) CHECK(board[1][j] == ' ' && board[2][j] == ' ');

    // A row with one gap is not cleared.
    initBoard();
    fillRow(H-2); board[H-2][4] = ' ';
    CHECK(removeLine() == 0);

    // markFullRows paints full rows, and removeLine still clears them.
    initBoard();
    fillRow(H-2);
    CHECK(markFullRows() == 1);
    CHECK(board[H-2][1] == '=');
    CHECK(removeLine() == 1);

    // New pieces spawn inside the board, below the top border.
    for (int k = 0; k < 50; k++) {
        initBoard(); resetBag();
        CHECK(spawnPiece());
        CHECK(y >= 1);
        CHECK(canMove(0, 0));
    }

    // Spawning fails when the top is blocked: that is game over.
    initBoard(); resetBag();
    fillRow(2);
    CHECK(!spawnPiece());

    return report("board");
}
