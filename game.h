#pragma once

// Shared game state and functions. Agreed by the whole team:
// do not rename anything here without telling everyone.

#define H 22   // board height: 20 rows + top and bottom border
#define W 12   // board width: 10 columns + left and right border
#define PIECES 7  // number of piece shapes in blocks[]

extern char board[H][W];       // '#' border, ' ' empty, letter = settled block.
                               // The falling piece is NOT in board; draw() adds it.
extern int x, y;               // top-left of the current piece on the board
extern int b;                  // index of the current piece in blocks[]
extern int nextB;              // index of the piece that comes next
extern int holdB;              // piece put aside with hold; -1 = empty
extern bool holdUsed;          // hold already used for this piece
extern int score, level, lines;  // see score.cpp
extern int highScore;            // best score, kept in highscore.txt
extern bool gameOver;           // set when a new piece has no room
extern bool paused;             // true while the game is paused (main.cpp)
extern bool clearing;           // true during the line-clear flash (main.cpp)
extern const char shapes[PIECES][4][4]; // pieces in spawn orientation: I, O, T, S, Z, J, L
extern char blocks[PIECES][4][4];       // working copy; rotation changes this

// board.cpp
void initBoard();
bool canPlace(const char shape[4][4], int left, int top);
bool canMove(int dx, int dy);  // can the current piece move by (dx, dy)?
void block2Board();            // lock the current piece into board
int markFullRows();            // paint full rows with '=' for the flash
int removeLine();              // clear full lines; returns how many

// piece.cpp
void resetBag();               // start a new bag and a new next piece
int nextFromBag();             // next piece from the shuffled 7-bag
bool spawnPiece();             // new random piece at the top; false if no room
void rotateBlock();            // rotate blocks[b] 90 degrees clockwise, no checks
enum class Turn { Clockwise, Counterclockwise };
bool tryRotate(Turn turn = Turn::Clockwise);              // rotate if there is room; false if blocked
bool holdPiece();              // swap with the held piece, once per piece
int hardDrop();                // drop until it lands; returns rows fallen

// score.cpp
void resetScore();             // score 0, level 1, lines 0
void addLineScore(int cleared); // points for 1-4 lines, times level
void addDropScore(int rows, bool hard); // 1 point per row soft, 2 per row hard
int fallDelayMs();             // gravity delay for the current level
void setHighScoreFile(const char *path); // default highscore.txt; for tests
void loadHighScore();          // read highscore.txt
void saveHighScore();          // write highscore.txt if score beat it

// render.cpp
void draw();
void drawStartScreen();        // shown until the first key press
