#include "platform.h"
#include <iostream>
#include <cstdlib>

void showCursor(bool on) { std::cout << (on ? "\033[?25h" : "\033[?25l") << std::flush; }

#ifdef _WIN32
  #include <windows.h>

  void sleepMs(int ms) { Sleep(ms); }
  void clearScreen()   { std::cout << "\033[H\033[2J"; }
  #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
    #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
  #endif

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
      if (c == 0 || c == 224) {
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