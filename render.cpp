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

// Ma mau ANSI rieng cho tung loai khoi (khoi L dung mau cam 256-color)
static const char *colorOf(char c){
    switch (c) {
        case 'I': return "\033[96m";        // xanh lo
        case 'O': return "\033[93m";        // vang
        case 'T': return "\033[95m";        // tim
        case 'S': return "\033[92m";        // xanh la
        case 'Z': return "\033[91m";        // do
        case 'J': return "\033[94m";        // xanh duong
        case 'L': return "\033[38;5;208m";  // cam
        default:  return "\033[90m";        // xam: khung vien
    }
}

// Chuyen mot o tren ban choi thanh 2 ky tu co kem ma mau ANSI
static string cell(char c){
    if (c == ' ') return "  ";
    string glyph = (c == '#') ? "##" : "[]";
    return colorOf(c) + glyph + RESET;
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