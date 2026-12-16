#pragma once

// Platform layer: keyboard, screen and timing.
// Windows uses conio.h; macOS/Linux use termios (see platform.cpp).

#ifdef _WIN32
  #include <conio.h>   // kbhit(), getch()
#else
  bool kbhit();        // true if a key is waiting
  char getch();        // the key read by the last kbhit()
#endif

void sleepMs(int ms);
void clearScreen();
void rawMode(bool on); // on: read keys without Enter or echo
