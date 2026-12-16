# tetris

Console falling-block puzzle game in C++. Runs on Windows, macOS and Linux.

## Build and run

| OS | Command |
|---|---|
| macOS / Linux | `make && ./tetris` |
| Windows (MinGW) | `g++ *.cpp -o tetris.exe` then `tetris.exe` |

No `make`? `g++ *.cpp -o tetris` works everywhere. Windows needs Windows 10 or later for colors.

## Controls

| Key | Action |
|---|---|
| `a` / `d` or ←/→ | Move left / right |
| `s`, `x` or ↓ | Move down |
| `w` or ↑ | Rotate clockwise |
| `z` | Rotate counterclockwise |
| Space | Hard drop |
| `c` | Hold piece |
| `p` | Pause / resume |
| `r` | Restart (after game over) |
| `q` | Quit |

## Features

- 10 x 20 field, 7 pieces, each in its own color
- Rotation follows the [Super Rotation System](https://tetris.wiki/SRS). Near a wall, the floor or a stack, the game tries the allowed offsets in order. If all are blocked, the piece stays in place.
- Ghost piece showing where the piece will land
- Next piece preview and hold
- 7-bag randomizer: every piece appears once in each group of 7
- Levels: one every 10 lines, and the pieces fall faster each level
- High score saved to `highscore.txt`
- Flicker-free drawing, start screen, pause screen, game-over screen

## Scoring

| Action | Points |
|---|---|
| Clear 1 / 2 / 3 / 4 lines | 100 / 300 / 500 / 800 × level |
| Soft drop | 1 per row |
| Hard drop | 2 per row |

## Tests

| Command | What it checks |
|---|---|
| `make test` | Unit tests for board, pieces and scoring (`tests/test_*.cpp`) |
| `make test-terminal` | Plays a short game in a pseudo-terminal (macOS / Linux, needs python3) |

## Code layout

| File | What it does |
|---|---|
| `game.h` | Shared state and functions. Agree with the team before renaming anything. |
| `main.cpp` | Game loop, keys, pause, restart |
| `board.cpp` | Board, collision, line clear |
| `piece.cpp` | Piece shapes, rotation, 7-bag, hold, hard drop |
| `score.cpp` | Score, level, speed, high score file |
| `render.cpp` | Drawing: board, side panel, ghost, overlays |
| `platform.h/.cpp` | Keyboard, screen, timing (Windows and POSIX) |
| `tests/` | Unit tests and the terminal test |
