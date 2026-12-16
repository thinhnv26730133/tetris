#include "game.h"
#include "platform.h"
#include <iostream>
#include <string>

using namespace std;

static const char *RESET = "\033[0m";
static const char GHOST = '.';

// Key help printed under the board, in grey.
static const string CONTROLS =
    string("\033[90m") + "a/d move  w/up rotate CW  z rotate CCW  s down  space drop  c hold  p pause  q quit" + RESET;   // marks ghost cells in the view grid

// ANSI color for each piece letter. L uses a 256-color orange.
static const char *colorOf(char c){
    switch (c) {
        case 'I': return "\033[96m";        // cyan
        case 'O': return "\033[93m";        // yellow
        case 'T': return "\033[95m";        // purple
        case 'S': return "\033[92m";        // green
        case 'Z': return "\033[91m";        // red
        case 'J': return "\033[94m";        // blue
        case 'L': return "\033[38;5;208m";  // orange
        default:  return "\033[90m";        // grey: border
    }
}

// One board cell as 2 characters, so blocks look square in a terminal.
static string cell(char c){
    if (c == ' ') return "  ";
    if (c == GHOST) return string("\033[90m") + "::" + RESET;
    if (c == '=')   return string("\033[97;107m") + "[]" + RESET;  // white flash
    string glyph = (c == '#') ? "##" : "[]";
    return colorOf(c) + glyph + RESET;
}

// A board row that shows text instead of cells, centred between the walls.
static string textRow(const string &text, bool blank){
    const int inner = (W - 2) * 2;         // 2 characters per cell
    string t = text.substr(0, inner);
    int left = (inner - (int)t.size()) / 2;
    string mid = string(left, ' ') + t + string(inner - left - t.size(), ' ');
    if (!blank) mid = "\033[7m" + mid + RESET;  // reverse video: stands out over blocks
    return cell('#') + mid + cell('#');
}

// Draw the whole frame into one string and print it in a single write.
// Moving the cursor home ("\033[H") and overwriting, instead of clearing
// the screen first, is what stops the flicker.
void draw(){
    // board[] holds only settled blocks; the falling piece is drawn on top.
    char view[H][W];
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++) view[i][j] = board[i][j];
    if (!gameOver && !clearing) {
        // Ghost piece: where the piece would land, drawn first so the real
        // piece covers it when they overlap.
        int drop = 0;
        while (canMove(0, drop + 1)) drop++;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (blocks[b][i][j] != ' ') view[y+drop+i][x+j] = GHOST;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (blocks[b][i][j] != ' ') view[y+i][x+j] = blocks[b][i][j];
    }

    // Side panel: one line of text per board row.
    string side[H];
    side[1]  = "SCORE";  side[2]  = to_string(score);
    side[4]  = "LEVEL";  side[5]  = to_string(level);
    side[7]  = "LINES";  side[8]  = to_string(lines);
    side[10] = "BEST";   side[11] = to_string(score > highScore ? score : highScore);
    side[13] = "NEXT";
    if (nextB >= 0)
        for (int r = 1; r <= 2; r++)        // every piece fits in rows 1-2
            for (int j = 0; j < 4; j++) side[13 + r] += cell(shapes[nextB][r][j]);
    side[17] = holdUsed ? "HOLD (used)" : "HOLD";
    if (holdB >= 0)
        for (int r = 1; r <= 2; r++)
            for (int j = 0; j < 4; j++) side[17 + r] += cell(shapes[holdB][r][j]);

    // Rows that show a message instead of the board.
    string message[H];
    if (paused && !gameOver) {
        message[H/2 - 1] = "PAUSED";
        message[H/2 + 1] = "p: resume";
    }
    if (gameOver) {
        message[H/2 - 3] = "";
        message[H/2 - 2] = "GAME OVER";
        message[H/2 - 1] = "";
        message[H/2]     = "score " + to_string(score);
        message[H/2 + 1] = score >= highScore && score > 0 ? "new best!" : "";
        message[H/2 + 2] = "r: restart  q: quit";
        message[H/2 + 3] = "";
    }

    string out = "\033[H";
    for (int i = 0 ; i < H ; i++) {
        bool inside = i > 0 && i < H-1;
        if (paused && !gameOver && inside)     // hide the board while paused
            out += textRow(message[i], true);
        else if (gameOver && i >= H/2 - 3 && i <= H/2 + 3)
            out += textRow(message[i], false); // box over the final board
        else
            for (int j = 0 ; j < W ; j++) out += cell(view[i][j]);
        out += "   " + side[i];
        out += "\033[K\n";          // erase leftovers to the right
    }

    out += "\033[K\n";
    out += CONTROLS;
    out += "\033[K\n\033[J";         // erase anything below the frame

    cout << out << flush;
}

// Screen shown before the first game: empty field, best score and a prompt.
void drawStartScreen(){
    string message[H];
    message[H/2 - 3] = "READY?";
    message[H/2 - 1] = "best " + to_string(highScore);
    message[H/2 + 1] = "press any key";
    message[H/2 + 2] = "to start";

    string out = "\033[H";
    for (int i = 0 ; i < H ; i++) {
        if (i == 0 || i == H-1)
            for (int j = 0 ; j < W ; j++) out += cell('#');
        else
            out += textRow(message[i], true);
        out += "\033[K\n";
    }
    out += "\033[K\n";
    out += CONTROLS;
    out += "\033[K\n\033[J";
    cout << out << flush;
}
