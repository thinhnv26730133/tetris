#pragma once

#define H 20
#define W 15
#define PIECES 7

extern char board[H][W];
extern int x, y;
extern int b;
extern int nextB;
extern int holdB;
extern bool holdUsed;
extern int score, level, lines;
extern int highScore;
extern bool gameOver;
extern const char shapes[PIECES][4][4];
extern char blocks[PIECES][4][4];
extern bool paused;
extern bool clearing;

void initBoard();
bool canMove(int dx, int dy);
void block2Board();
void boardDelBlock();
int markFullRows();
int removeLine();

int nextFromBag();
void resetBag();  
bool spawnPiece();
void rotateBlock();
bool tryRotate();
int hardDrop();
void holdPiece();

void resetScore();
void addLineScore(int cleared);
int fallDelayMs();
void addDropScore(int rows, bool hard);
void setHighScoreFile(const char *path);
void loadHighScore();   
void saveHighScore();

void draw();
void drawStartScreen();
