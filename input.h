#pragma once

#include <cctype>
#include <vector>

static int normalizeKey(unsigned char c) {
  int up = std::toupper(c);
  if (up == 'W' || up == 'A' || up == 'S' || up == 'D' || up == 'Q') {
    return up;
  }
  return -1;
}

#ifdef _WIN32
#include <conio.h>

inline void initInput() {}

inline std::vector<int> getKeys() {
  std::vector<int> keys;
  while (_kbhit()) {
    int ch = _getch();
    if (ch == 0 || ch == 224) {
      switch (_getch()) {
      case 72: keys.push_back('W'); break;
      case 80: keys.push_back('S'); break;
      case 75: keys.push_back('A'); break;
      case 77: keys.push_back('D'); break;
      }
    } else {
      int k = normalizeKey(static_cast<unsigned char>(ch));
      if (k != -1)
        keys.push_back(k);
    }
  }
  return keys;
}

#else
#include <cstdlib>
#include <termios.h>
#include <unistd.h>

inline termios origTermios;

inline void resetInput() {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &origTermios);
}

inline void initInput() {
  tcgetattr(STDIN_FILENO, &origTermios);
  atexit(resetInput);
  termios raw = origTermios;
  raw.c_lflag &= ~(ECHO | ICANON);
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

inline std::vector<int> getKeys() {
  unsigned char buf[256];
  std::vector<int> keys;
  int state = 0;

  while (true) {
    ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
    if (n <= 0)
      break;

    for (ssize_t i = 0; i < n; ++i) {
      unsigned char c = buf[i];
      if (state == 0) {
        if (c == '\033') {
          state = 1;
        } else {
          int k = normalizeKey(c);
          if (k != -1)
            keys.push_back(k);
        }
      } else if (state == 1) {
        if (c == '[')
          state = 2;
        else if (c == 'O')
          state = 3;
        else if (c == '\033')
          state = 1;
        else {
          state = 0;
          int k = normalizeKey(c);
          if (k != -1)
            keys.push_back(k);
        }
      } else if (state == 2) {
        if (c >= 0x40 && c <= 0x7E) {
          if (c == 'A') keys.push_back('W');
          else if (c == 'B') keys.push_back('S');
          else if (c == 'D') keys.push_back('A');
          else if (c == 'C') keys.push_back('D');
          state = 0;
        }
      } else if (state == 3) {
        if (c == 'A') keys.push_back('W');
        else if (c == 'B') keys.push_back('S');
        else if (c == 'D') keys.push_back('A');
        else if (c == 'C') keys.push_back('D');
        state = 0;
      }
    }
  }
  return keys;
}
#endif
