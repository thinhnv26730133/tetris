#include "game.h"
#include "platform.h"
#include <iostream>
#include <string>

using namespace std;

// Khai bao tam cac bien trang thai giao dien cho den khi ghep module
static int nextB = 0;
static int score = 0;
static int level = 1;
static int lines = 0;
static int highScore = 0;

void draw(){
    // Gom toan bo khung hinh vao mot chuoi va dung "\033[H" de chong nhap nhay
    string out = "\033[H";
    for (int i = 0 ; i < H ; i++) {
        for (int j = 0 ; j < W ; j++) out += board[i][j];
        out += "\033[K\n";
    }
    out += "\033[J";

    cout << out << flush;
}