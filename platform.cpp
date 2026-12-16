#include "platform.h"
#include <iostream>
#include <cstdlib>

#ifdef _WIN32
  #include <windows.h>

  void sleepMs(int ms) { Sleep(ms); }
  void clearScreen()   { system("cls"); }
  void rawMode(bool)   {}            // Windows console needs nothing
#else
  #include <unistd.h>
  #include <termios.h>
  #include <fcntl.h>

  void sleepMs(int ms) { usleep(ms * 1000); }
  void clearScreen()   { std::cout << "\033[H\033[2J"; }

  static struct termios oldt;
  void rawMode(bool on) {
      if (on) {
          tcgetattr(STDIN_FILENO, &oldt);
          struct termios t = oldt;
          t.c_lflag &= ~(ICANON | ECHO);
          tcsetattr(STDIN_FILENO, TCSANOW, &t);
          fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
      } else {
          tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
      }
  }

  static char lastKey;
  bool kbhit() { return read(STDIN_FILENO, &lastKey, 1) == 1; }
  char getch() { return lastKey; }
#endif
