#include "game.h"
#include "platform.h"
#include <iostream>
#include <string>

using namespace std;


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
    if (c == '=') {
        return string("\033[97;107m") + "[]" + RESET;
    }
    if (c == '.') {
        return string("\033[90m") + ".." + RESET;
    }
    string glyph = "[]";
    if (c == '#') {
        glyph = "##";
    }
    return colorOf(c) + glyph + RESET;
}

// Ham can giua mot dong chu vao ben trong khung ban choi
static string textRow(string text, bool isPaused){
    int innerWidth = (W - 2) * 2;
    if ((int)text.size() > innerWidth) {
        text = text.substr(0, innerWidth);
    }
    int leftSpaces = (innerWidth - (int)text.size()) / 2;
    int rightSpaces = innerWidth - leftSpaces - (int)text.size();

    string middle = "";
    for (int i = 0; i < leftSpaces; i++) {
        middle += " ";
    }
    middle += text;
    for (int i = 0; i < rightSpaces; i++) {
        middle += " ";
    }

    // Neu la hop thoai Game Over thi dao nguoc mau nen cho noi bat
    if (!isPaused) {
        middle = "\033[7m" + middle + RESET;
    }
    return cell('#') + middle + cell('#');
}

void draw(){
    // Tao mang view tam thoi de chep du lieu tu ban choi goc
    char view[H][W];
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            view[i][j] = board[i][j];
        }
    }

    // Tinh toan va ve bong mo (ghost piece) cung khoi dang roi
    if (!gameOver) {
        // Xoa khoi hien tai khoi board truoc khi tinh de tranh tu va cham
        boardDelBlock();
        int drop = 0;
        while (canMove(0, drop + 1)) {
            drop++;
        }

        // Ve bong mo bang ky tu '.' tai vi tri thap nhat
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (blocks[b][i][j] != ' ') {
                    view[y + drop + i][x + j] = '.';
                }
            }
        }

        // Ve khoi dang roi de len tren de che bong mo khi trung nhau
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (blocks[b][i][j] != ' ') {
                    view[y + i][x + j] = blocks[b][i][j];
                }
            }
        }
    }

    // Tao bang thong tin ben phai gom SCORE, LEVEL, LINES, BEST va NEXT
    string side[H];
    side[1] = "SCORE";
    side[2] = to_string(score);
    side[4] = "LEVEL";
    side[5] = to_string(level);
    side[7] = "LINES";
    side[8] = to_string(lines);
    side[10] = "BEST";
    int best = highScore;
    if (score > highScore) {
        best = score;
    }
    side[11] = to_string(best);
    side[13] = "NEXT";
    if (nextB >= 0 && nextB < PIECES) {
        for (int r = 0; r < 4; r++) {
            for (int j = 0; j < 4; j++) {
                side[14 + r] += cell(shapes[nextB][r][j]);
            }
        }
    }

    // Chuan bi noi dung thong bao giua ban choi khi tam dung hoac ket thuc
    string message[H];
    if (paused && !gameOver) {
        message[H / 2 - 1] = "PAUSED";
        message[H / 2 + 1] = "p: tiep tuc";
    }
    if (gameOver) {
        message[H / 2 - 3] = "";
        message[H / 2 - 2] = "GAME OVER";
        message[H / 2 - 1] = "";
        message[H / 2]     = "Diem: " + to_string(score);
        if (score >= highScore && score > 0) {
            message[H / 2 + 1] = "Ky luc moi!";
        } else {
            message[H / 2 + 1] = "";
        }
        message[H / 2 + 2] = "r: choi lai  q: thoat";
        message[H / 2 + 3] = "";
    }

    // Gom toan bo khung hinh vao mot chuoi va dung "\033[H" de chong nhap nhay
    string out = "\033[H";
    for (int i = 0 ; i < H ; i++) {
        bool insideBoard = (i > 0 && i < H - 1);
        if (paused && !gameOver && insideBoard) {
            out += textRow(message[i], true);
        } else if (gameOver && i >= H / 2 - 3 && i <= H / 2 + 3) {
            out += textRow(message[i], false);
        } else {
            for (int j = 0 ; j < W ; j++) {
                out += cell(view[i][j]);
            }
        }
        out += "   " + side[i];
        out += "\033[K\n";
    }

    // Them dong huong dan phim bam ben duoi ban choi
    out += "\033[K\n";
    out += "\033[90ma/d: trai/phai  W/↑: xoay  x/s: xuong  space: tha  p: tam dung  q: thoat";
    out += RESET;
    out += "\033[K\n\033[J";

    cout << out << flush;
}
void drawStartScreen(){
    string out = "\033[H";
    for (int i = 0; i < H; i++) {
        string text = "";
        if (i == H / 2 - 2) text = "TETRIS";
        if (i == H / 2) text = "Nhan phim bat ky";
        if (i == H / 2 + 1) text = "q: thoat";
        if (i == 0 || i == H - 1) {
            for (int j = 0; j < W; j++) out += cell('#');
        } else {
            out += textRow(text, true);
        }
        out += "\033[K\n";
    }
    out += "\033[J";
    cout << out << flush;
}
