#include "game.h"
#include "platform.h"
#include <iostream>

using namespace std;

void draw(){
    clearScreen();

    // board[] holds only settled blocks; the falling piece is drawn on top.
    char view[H][W];
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++) view[i][j] = board[i][j];
    if (!gameOver)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (blocks[b][i][j] != ' ') view[y+i][x+j] = blocks[b][i][j];

    for (int i = 0 ; i < H ; i++, cout<<endl)
        for (int j = 0 ; j < W ; j++) cout<<view[i][j];

    if (gameOver)    cout << "GAME OVER   r: restart   q: quit" << endl;
    else if (paused) cout << "PAUSED      p: resume" << endl;
}
