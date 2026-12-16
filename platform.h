#pragma once

// Platform layer: keyboard, screen and timing.
// Windows uses conio.h; macOS/Linux use termios (see platform.cpp).

#ifdef _WIN32
  #include <conio.h>   // kbhit(), getch()
#else
  bool kbhit();        // true if a key is waiting
  char getch();        // the key read by the last kbhit()
#endif

// Special keys returned by readKey(). Normal keys come back as their char.
enum Key { KEY_NONE = -1, KEY_LEFT = 1000, KEY_RIGHT, KEY_UP, KEY_DOWN };
int readKey();         // next key press, or KEY_NONE if nothing is waiting

void sleepMs(int ms);
void clearScreen();
void showCursor(bool on); // hide the blinking cursor while playing
void rawMode(bool on); // on: read keys without Enter or echo
