#include "game.h"
#include "platform.h"
#include <iostream>

using namespace std;

void draw(){
    clearScreen();

    for (int i = 0 ; i < H ; i++, cout<<endl)
        for (int j = 0 ; j < W ; j++) cout<<board[i][j];
}
