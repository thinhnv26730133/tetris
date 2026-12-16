#include "game.h"
#include "platform.h"
#include <iostream>
#include <string>

using namespace std;

// One board cell as 2 characters, so blocks look square in a terminal.
static string cell(char c){
    if (c == '#') return "##";
    if (c == ' ') return "  ";
    return "[]";
}

// Draw the whole frame into one string and print it in a single write.
// Moving the cursor home ("\033[H") and overwriting, instead of clearing
// the screen first, is what stops the flicker.
void draw(){
    // board[] holds only settled blocks; the falling piece is drawn on top.
    char view[H][W];
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++) view[i][j] = board[i][j];
    if (!gameOver)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (blocks[b][i][j] != ' ') view[y+i][x+j] = blocks[b][i][j];

    string out = "\033[H";
    for (int i = 0 ; i < H ; i++) {
        for (int j = 0 ; j < W ; j++) out += cell(view[i][j]);
        out += "\033[K\n";          // erase leftovers to the right
    }

    if (gameOver)    out += "GAME OVER   r: restart   q: quit";
    else if (paused) out += "PAUSED      p: resume";
    out += "\033[K\n\033[J";         // erase anything below the frame

    cout << out << flush;
}
