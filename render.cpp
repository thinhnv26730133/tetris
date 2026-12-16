#include "game.h"
#include "platform.h"
#include <iostream>
#include <string>

using namespace std;

static int nextB = 0;
static int score = 0;
static int level = 1;
static int lines = 0;
static int highScore = 0;

void draw(){
    clearScreen();

    for (int i = 0 ; i < H ; i++, cout<<endl)
        for (int j = 0 ; j < W ; j++) cout<<board[i][j];
}