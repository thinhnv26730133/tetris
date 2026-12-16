# tetris

Console Tetris-style game in C++. Runs on Windows, macOS and Linux.

## Build and run

| OS | Command |
|---|---|
| macOS / Linux | `g++ *.cpp -o tetris && ./tetris` |
| Windows (MinGW) | `g++ *.cpp -o tetris.exe` then `tetris.exe` |

## Controls

| Key | Action |
|---|---|
| `a` / `d` or ←/→ | Move left / right |
| `s`, `x` or ↓ | Move down |
| `w` or ↑ | Rotate |
| Space | Hard drop |
| `c` | Hold piece |
| `p` | Pause / resume |
| `r` | Restart (after game over) |
| `q` | Quit |

## Code layout

| File | What it does |
|---|---|
| `game.h` | Shared state and functions. Agree with the team before renaming anything. |
| `platform.h/.cpp` | Keyboard, screen clear, sleep (Windows and POSIX) |
| `board.cpp` | Board, collision, line clear |
| `piece.cpp` | Piece shapes, spawning |
| `render.cpp` | Drawing |
| `main.cpp` | Game loop |
