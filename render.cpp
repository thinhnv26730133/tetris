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

// Chuyen mot o tren ban choi thanh 2 ky tu de khoi hien thi vuong vuc
static string cell(char c){
    if (c == ' ') return "  ";
    if (c == '#') return "##";
    return "[]";
}

void draw(){
    // Gom toan bo khung hinh vao mot chuoi va dung "\033[H" de chong nhap nhay
    string out = "\033[H";
    for (int i = 0 ; i < H ; i++) {
        for (int j = 0 ; j < W ; j++) out += cell(board[i][j]);
        out += "\033[K\n";
    }
    out += "\033[J";

    cout << out << flush;
}