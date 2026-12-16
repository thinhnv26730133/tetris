#include "game.h"

char board[H][W] = {};
int x, y, b;
bool gameOver = false;

bool canPlace(const char shape[4][4], int left, int top){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (shape[i][j] != ' ') {
                int xt = left + j;
                int yt = top + i;
                if (xt < 1 || xt >= W-1 || yt < 1 || yt >= H-1 ) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}
bool canMove(int dx, int dy){
    return canPlace(blocks[b], x + dx, y + dy);
}

void block2Board(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = blocks[b][i][j];
}
void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}
// Paint every full row with '=' so it can flash before it is cleared.
// Returns how many rows are full. removeLine() still sees them as full.
int markFullRows(){
    int full = 0;
    for (int i = 1; i < H-1; i++){
        int j;
        for (j = 1; j < W-1; j++)
            if (board[i][j] == ' ') break;
        if (j == W-1){
            for (j = 1; j < W-1; j++) board[i][j] = '=';
            full++;
        }
    }
    return full;
}

// Clear every full row and return how many were cleared.
int removeLine(){
    int cleared = 0;
    for (int i = H-2 ; i > 0 ; i-- ){
        int j;
        for (j = 1 ; j < W-1 ; j++)
            if (board[i][j] == ' ') break;
        if (j == W-1){
            // Shift rows 1..i-1 down by one. Row 0 is the border and stays put.
            for (int ii = i ; ii > 1 ; ii--)
                for (int jj = 1; jj < W-1; jj++)
                    board[ii][jj] = board[ii-1][jj];
            for (int jj = 1; jj < W-1; jj++)
                board[1][jj] = ' ';
            i++;  // check the same row again: it now holds the row above
            cleared++;
        }
    }
    return cleared;
}
