#include "platform.h"
#include <iostream>
#include <cstdlib>

// ANSI escape codes work on both platforms (Windows after rawMode(true)).
void showCursor(bool on) { std::cout << (on ? "\033[?25h" : "\033[?25l") << std::flush; }

#ifdef _WIN32
  #include <windows.h>

  void sleepMs(int ms) { Sleep(ms); }
  void clearScreen()   { std::cout << "\033[H\033[2J"; }   // ANSI, see rawMode()
  #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
    #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004   // missing in old MinGW
  #endif

  // Turn on ANSI escape codes (colors, cursor moves) in the Windows 10+
  // console. Keys already arrive one by one through _getch().
  void rawMode(bool on) {
      static DWORD oldMode = 0;
      HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
      if (on) {
          GetConsoleMode(out, &oldMode);
          SetConsoleMode(out, oldMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
      } else {
          SetConsoleMode(out, oldMode);
      }
  }

  int readKey() {
      if (!_kbhit()) return KEY_NONE;
      int c = _getch();
      if (c == 0 || c == 224) {        // arrow keys arrive as 2 codes
          switch (_getch()) {
              case 72: return KEY_UP;
              case 80: return KEY_DOWN;
              case 75: return KEY_LEFT;
              case 77: return KEY_RIGHT;
              default: return KEY_NONE;
          }
      }
      return c;
  }
#else
  #include <unistd.h>
  #include <termios.h>
  #include <csignal>

  void sleepMs(int ms) { usleep(ms * 1000); }
  void clearScreen()   { std::cout << "\033[H\033[2J"; }

  static struct termios oldt;

  // Ctrl+C: put the terminal back to normal before exiting, otherwise the
  // shell is left with no echo and no cursor. Only signal-safe calls here.
  static void onInterrupt(int) {
      tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
      const char msg[] = "\033[?25h\n";
      (void)!write(STDOUT_FILENO, msg, sizeof msg - 1);
      _exit(130);
  }

  void rawMode(bool on) {
      if (on) {
          tcgetattr(STDIN_FILENO, &oldt);
          signal(SIGINT, onInterrupt);
          struct termios t = oldt;
          t.c_lflag &= ~(ICANON | ECHO);
          // VMIN=0, VTIME=0: read() returns at once, with 0 bytes if no key
          // is waiting. Do NOT use O_NONBLOCK: on a terminal stdin and stdout
          // share one connection, so it makes screen output non-blocking too
          // and cout stops for good the first time the terminal is busy.
          t.c_cc[VMIN] = 0;
          t.c_cc[VTIME] = 0;
          tcsetattr(STDIN_FILENO, TCSANOW, &t);
      } else {
          tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
      }
  }

  static char lastKey;
  bool kbhit() { return read(STDIN_FILENO, &lastKey, 1) == 1; }
  char getch() { return lastKey; }

  int readKey() {
      unsigned char c;
      if (read(STDIN_FILENO, &c, 1) != 1) return KEY_NONE;
      if (c != 27) return c;
      // Arrow keys arrive as ESC [ A/B/C/D.
      unsigned char seq[2];
      if (read(STDIN_FILENO, &seq[0], 1) != 1) return 27;
      if (read(STDIN_FILENO, &seq[1], 1) != 1) return 27;
      if (seq[0] != '[') return KEY_NONE;
      switch (seq[1]) {
          case 'A': return KEY_UP;
          case 'B': return KEY_DOWN;
          case 'C': return KEY_RIGHT;
          case 'D': return KEY_LEFT;
          default:  return KEY_NONE;
      }
  }
#endif
