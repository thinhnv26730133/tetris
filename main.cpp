#include "game.h"
#include "platform.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cctype>

static const int TICK_MS = 20; // how often keys are read and the screen redrawn
static int fallTimer = 0;      // ms since the piece last fell one row
bool paused = false;
bool clearing = false;

// Lock the current piece, clear lines and bring in the next piece.
static void lockPiece()
{
    block2Board();
    if (markFullRows() > 0)
    { // flash the full rows briefly
        clearing = true;
        draw();
        sleepMs(150);
        clearing = false;
    }
    int cleared = removeLine();
    addLineScore(cleared);
    if (cleared > 0)
    {
        draw();
        sleepMs(200);
    }
    if (!spawnPiece())
    {
        gameOver = true;
        saveHighScore();
    }
}

// Start a fresh game: empty board, zero score, new bag of pieces.
static void resetGame()
{
    initBoard();
    resetScore();
    resetBag();
    gameOver = false;
    paused = false;
    fallTimer = 0;
    spawnPiece();
}

// Apply one key press. Returns false when the player quits.
static bool handleKey(int c)
{
    if (c >= 0 && c < 256)
        c = tolower(c); // A/D/W work with Caps Lock on
    if (c == 'q')
        return false;
    if (gameOver)
    { // only restart or quit now
        if (c == 'r')
            resetGame();
        return true;
    }
    if (c == 'p')
    {
        paused = !paused;
        return true;
    }
    if (paused)
        return true; // ignore moves while paused
    if ((c == 'a' || c == KEY_LEFT) && canMove(-1, 0))
        x--;
    if ((c == 'd' || c == KEY_RIGHT) && canMove(1, 0))
        x++;
    if ((c == 'x' || c == 's' || c == KEY_DOWN) && canMove(0, 1))
    {
        y++;
        addDropScore(1, false);
    }
    if (c == 'w' || c == KEY_UP)
        tryRotate();
    if (c == 'c')
    {
        holdPiece();
        if (!canMove(0, 0))
        { // incoming piece has no room
            gameOver = true;
            saveHighScore();
        }
        fallTimer = 0;
    }
    if (c == ' ')
    {
        addDropScore(hardDrop(), true);
        lockPiece(); // no waiting for gravity after a hard drop
        fallTimer = 0;
    }
    return true;
}

int main()
{
    srand(time(0));
    rawMode(true);
    showCursor(false);
    clearScreen(); // once; draw() overwrites in place
    loadHighScore();

    // Wait on the start screen for any key; q quits straight away.
    drawStartScreen();
    int first;
    while ((first = readKey()) == KEY_NONE)
        sleepMs(TICK_MS);
    bool quit = (first == 'q' || first == 'Q');

    resetGame();
    while (!quit)
    {
        // Handle every key that arrived since the last tick.
        for (int c = readKey(); c != KEY_NONE; c = readKey())
            if (!handleKey(c))
            {
                quit = true;
                break;
            }
        if (quit)
            break;

        // Gravity runs on its own timer, so input stays fast.
        if (!paused && !gameOver)
            fallTimer += TICK_MS;
        if (fallTimer >= fallDelayMs())
        {
            fallTimer = 0;
            if (canMove(0, 1))
                y++;
            else
                lockPiece();
        }
        draw();
        sleepMs(TICK_MS);
    }
    saveHighScore();
    std::cout << "Score: " << score << "  Best: " << highScore << std::endl;
    showCursor(true);
    rawMode(false);
    return 0;
}