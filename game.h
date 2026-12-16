#pragma once

// Shared game state and functions. Agreed by the whole team:
// do not rename anything here without telling everyone.

#define H 20   // board height, including the border
#define W 15   // board width, including the border
#define PIECES 7  // number of piece shapes in blocks[]

extern char board[H][W];       // '#' border, ' ' empty, letter = settled block
extern int x, y;               // top-left of the current piece on the board
extern int b;                  // index of the current piece in blocks[]
extern int score, level, lines;  // see score.cpp
extern bool gameOver;           // set when a new piece has no room
extern char blocks[PIECES][4][4]; // piece shapes: I, O, T, S, Z, J, L
extern bool paused;             // true while the game is paused (main.cpp)
extern bool clearing;           // true during the line-clear flash (main.cpp)

// board.cpp
void initBoard();
bool canMove(int dx, int dy);  // can the current piece move by (dx, dy)?
void block2Board();            // draw the current piece into board
void boardDelBlock();          // erase the current piece from board
int removeLine();             // clear full linesl; return hơ many

// piece.cpp
bool spawnPiece();             // new random piece at the top; false if no room


// score.cpp
void addLineScore(int cleared); // points for 1-4 lines, times level
void addDropScore(int rows, bool hard); // 1 point per row soft, 2 per row hard

// render.cpp
void draw();
