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

static const char *RESET = "\033[0m";

// Ma mau ANSI rieng cho tung loai khoi
static const char *colorOf(char c){
    if (c == 'I') return "\033[96m";        // xanh lo
    if (c == 'O') return "\033[93m";        // vang
    if (c == 'T') return "\033[95m";        // tim
    if (c == 'S') return "\033[92m";        // xanh la
    if (c == 'Z') return "\033[91m";        // do
    if (c == 'J') return "\033[94m";        // xanh duong
    if (c == 'L') return "\033[38;5;208m";  // cam
    return "\033[90m";                      // xam cho khung vien
}

// Chuyen mot o tren ban choi thanh 2 ky tu co kem ma mau ANSI
static string cell(char c){
    if (c == ' ') {
        return "  ";
    }
    string glyph = "[]";
    if (c == '#') {
        glyph = "##";
    }
    return colorOf(c) + glyph + RESET;
}

void draw(){
    // Tao mang view tam thoi de chep du lieu tu ban choi goc
    char view[H][W];
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            view[i][j] = board[i][j];
        }
    }

    // Ve khoi dang roi len mang view neu tro choi chua ket thuc
    if (!gameOver) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (blocks[b][i][j] != ' ') {
                    view[y + i][x + j] = blocks[b][i][j];
                }
            }
        }
    }

    // Gom toan bo khung hinh vao mot chuoi va dung "\033[H" de chong nhap nhay
    string out = "\033[H";
    for (int i = 0 ; i < H ; i++) {
        for (int j = 0 ; j < W ; j++) {
            out += cell(view[i][j]);
        }
        out += "\033[K\n";
    }
    out += "\033[J";

    cout << out << flush;
}