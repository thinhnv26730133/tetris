#pragma once

#ifdef _WIN32
  #include <conio.h>
#else
  bool kbhit();
  char getch();
#endif

enum Key { KEY_NONE = -1, KEY_LEFT = 1000, KEY_RIGHT, KEY_UP, KEY_DOWN };
int readKey();

void sleepMs(int ms);
void clearScreen();
void showCursor(bool on);
void rawMode(bool on);