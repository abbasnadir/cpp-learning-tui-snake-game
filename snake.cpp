// Online C++ compiler (editor)
// Write and run C++ online using this editor.

#include <algorithm>
#include <cctype>
#include <chrono>
#include <iostream>
#include <limits>
#include <string>
#include <thread>
#include <vector>

// Input Code ---------------------------------------------------
static int normalizeKey(unsigned char c) {
  int up = std::toupper(c);
  if (up == 'W' || up == 'A' || up == 'S' || up == 'D' || up == 'Q') {
    return up;
  }
  return -1; // Ignore stray keys so they don't overwrite a valid direction
}

#ifdef _WIN32
#include <conio.h>

void initInput() {}

int getKey() {
  int last = -1;
  while (_kbhit()) {
    int ch = _getch();
    if (ch == 0 || ch == 224) {
      switch (_getch()) {
      case 72:
        last = 'W';
        break; // Up
      case 80:
        last = 'S';
        break; // Down
      case 75:
        last = 'A';
        break; // Left
      case 77:
        last = 'D';
        break; // Right
      }
    } else {
      int k = normalizeKey(static_cast<unsigned char>(ch));
      if (k != -1)
        last = k;
    }
  }
  return last;
}

#else
#include <cstdlib>
#include <termios.h>
#include <unistd.h>

termios origTermios;
void resetInput() { tcsetattr(STDIN_FILENO, TCSAFLUSH, &origTermios); }

void initInput() {
  tcgetattr(STDIN_FILENO, &origTermios);
  atexit(resetInput);
  termios raw = origTermios;
  raw.c_lflag &= ~(ECHO | ICANON);
  raw.c_cc[VMIN] = 0; // Non-blocking without breaking stdout via O_NONBLOCK
  raw.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int getKey() {
  unsigned char buf[256];
  int last = -1;
  int state = 0; // 0 = normal, 1 = ESC, 2 = CSI (\033[...), 3 = SS3 (\033O)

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
            last = k;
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
            last = k;
        }
      } else if (state == 2) {
        if (c >= 0x40 && c <= 0x7E) { // End of CSI sequence
          if (c == 'A')
            last = 'W';
          else if (c == 'B')
            last = 'S';
          else if (c == 'D')
            last = 'A';
          else if (c == 'C')
            last = 'D';
          state = 0;
        }
      } else if (state == 3) {
        if (c == 'A')
          last = 'W';
        else if (c == 'B')
          last = 'S';
        else if (c == 'D')
          last = 'A';
        else if (c == 'C')
          last = 'D';
        state = 0;
      }
    }
  }
  return last;
}
#endif
// --------------------------------------------------------------

using namespace std;

int width, height;
string bottom, top;

void sleep(int milliseconds) {
  std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void display(const std::vector<std::string> &snake) {
  string frame;
  frame.reserve(4096);

  frame.append(60, '\n');
  frame += "\033[H\033[J";
  frame.append(top);

  for (const auto &row : snake) {
    frame += "│";
    for (char cell : row) {
      if (cell == 'S') {
        frame += "██"; // 2-column solid block for the snake
      } else {
        frame += "  "; // 2-column empty cell
      }
    }
    frame += "│\n";
  }

  frame.append(bottom);

  std::cout << frame << std::flush;
}

void setSize(int &width, int &height) {
  cout << "Let's help you set the screen size.\n" << std::flush;

  char choice = 'n';
  while (choice != 'y') {
    cout << "Set the height of the terminal: " << std::flush;
    cin >> height;
    cout << "┌" << std::flush;
    for (int i = 0; i < height; ++i) {
      cout << "\n│" << std::flush;
    }
    cout << "\n└" << std::flush;
    cout << "Is this enough height? (y/n)" << std::flush;
    cin >> choice;
  }
  choice = 'n';
  while (choice != 'y') {
    cout << "Set the width of the terminal: " << std::flush;
    cin >> width;
    cout << "┌" << std::flush;
    for (int i = 0; i < width; ++i) {
      cout << "─" << std::flush;
    }
    cout << "┐" << std::flush;
    cout << "\nIs this enough width? (y/n)" << std::flush;
    cin >> choice;
  }
}

void moveSnake(std::vector<std::string> &snake, int &x, int &y,
               char direction) {
  // Clear the previous position
  snake[y][x] = ' ';

  // Update the position based on the direction
  switch (direction) {
  case 'W':
    y = (y - 1 + static_cast<int>(snake.size())) %
        static_cast<int>(snake.size());
    break; // Up
  case 'S':
    y = (y + 1) % static_cast<int>(snake.size());
    break; // Down
  case 'A':
    x = (x - 1 + static_cast<int>(snake[0].size())) %
        static_cast<int>(snake[0].size());
    break; // Left
  case 'D':
    x = (x + 1) % static_cast<int>(snake[0].size());
    break; // Right
  }

  // Set the new position
  snake[y][x] = 'S';
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  setSize(width, height);

  // Each logical cell is 2 characters wide, so keep displayWidth even
  int gridWidth = std::max(1, width / 2);
  int gridHeight = std::max(1, height - 2);
  int displayWidth = gridWidth * 2;

  string horizontal = "";
  for (int i = 0; i < displayWidth; ++i) {
    horizontal += "─";
  }
  top = "┌" + horizontal + "┐\n";
  bottom = "└" + horizontal + "┘\n";

  cout << top << std::flush;
  cout << "│ Press enter to start..."
       << std::string(std::max(0, displayWidth - 24), ' ') << "│\n"
       << std::flush;
  for (int i = 0; i < gridHeight - 1; ++i) {
    cout << "│" << std::string(displayWidth, ' ') << "│\n" << std::flush;
  }
  cout << bottom << std::flush;

  cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  cin.get();
  std::cout << "\033[?25l" << std::flush;

  std::vector<std::string> snake(gridHeight, std::string(gridWidth, ' '));
  initInput();
  int x = gridWidth / 2;
  int y = gridHeight / 2;
  snake[y][x] = 'S';
  char direction = 'W';

  while (true) {
    display(snake);
    int in = getKey();
    if (in == 'Q')
      break;
    if (in != -1)
      direction = static_cast<char>(in);

    moveSnake(snake, x, y, direction);
    sleep(120); // Equal speed in all directions now that cells are square
  }

  std::cout << "\033[?25h" << std::flush;
  return 0;
}
