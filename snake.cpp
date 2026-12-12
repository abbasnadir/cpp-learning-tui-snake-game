// Game settings
constexpr int TICK_SPEED = 140;
constexpr int INPUT_POLLING_SPEED = 10;
constexpr bool WALL_COLLISION = true;

//-------------------------------------------------------------
#include <algorithm>
#include <chrono>
#include <deque>
#include <iostream>
#include <limits>
#include <string>
#include <thread>
#include <vector>

// AI generated code to get buffered keyboard inputs
#include "input.h"

using namespace std;

int width, height, appleX, appleY;
string bottom, top;
deque<int> snakeX, snakeY;

void sleep(int milliseconds) {
  std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void display(const std::vector<std::string> &snake) {
  string frame;
  frame.reserve(4096);

  frame += "\033[H\033[J";
  frame.append(top);

  for (const auto &row : snake) {
    frame += "│";
    for (char cell : row) {
      if (cell == 'A') {
        frame += "🍎"; // 2-column apple
      } else if (cell == 'H') {
        frame += "🟩"; // 2-column head
      } else if (cell == 'S') {
        frame += "⬜"; // 2-column solid block for the snake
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

void summonApple(std::vector<std::string> &snake) {
  // Find a random empty position for the apple
  do {
    appleX = rand() % static_cast<int>(snake[0].size());
    appleY = rand() % static_cast<int>(snake.size());
  } while (snake[appleY][appleX] != ' ');

  // Place the apple on the grid
  snake[appleY][appleX] = 'A';
}

void moveSnake(std::vector<std::string> &snake, int &x, int &y,
               char direction) {
  // Update the position based on the direction
  switch (direction) {
  case 'W':
    y = y - 1;
    break; // Up
  case 'S':
    y = y + 1;
    break; // Down
  case 'A':
    x = x - 1;
    break; // Left
  case 'D':
    x = x + 1;
    break; // Right
  }

  if (WALL_COLLISION && x >= static_cast<int>(snake[0].size()) ||
      y >= static_cast<int>(snake.size()) || x < 0 || y < 0) {
    // If the snake collides with wall, end the game
    std::cout << "\nYour score is: " << snakeX.size() - 1 << "\n";
    std::cout << "Game Over! You collided with the wall.\n";
    exit(0);
  }

  if (snake[y][x] == 'S') {
    // If the snake collides with itself, end the game
    std::cout << "\nYour score is: " << snakeX.size() - 1 << "\n";
    std::cout << "Game Over! You collided with yourself.\n";
    exit(0);
  }

  // Set the new position
  snakeX.push_front(x);
  snakeY.push_front(y);
  snake[snakeY[1]][snakeX[1]] = 'S';
  snake[snakeY.front()][snakeX.front()] = 'H';

  bool appleEaten = (x == appleX && y == appleY);

  if (appleEaten) {
    // If the snake eats the apple, summon a new apple and grow the snake
    summonApple(snake);
  } else {
    // Clear the previous position
    snake[snakeY.back()][snakeX.back()] = ' ';
    snakeX.pop_back();
    snakeY.pop_back();
  }
}

bool isOpposite(char a, char b) {
  return (a == 'W' && b == 'S') || (a == 'S' && b == 'W') ||
         (a == 'A' && b == 'D') || (a == 'D' && b == 'A');
}

void runGameLoop(std::vector<std::string> &snake, int &x, int &y,
                 char &direction, int tickMs = TICK_SPEED,
                 int pollMs = INPUT_POLLING_SPEED) {
  using Clock = std::chrono::steady_clock;
  auto lastTick = Clock::now();

  char turnBuf[2];
  int turnCount = 0;

  display(snake);

  while (true) {
    // Poll all buffered inputs
    for (int key : getKeys()) {
      if (key == 'Q')
        return;

      if (turnCount < 2) {
        char next = static_cast<char>(key);
        char last = (turnCount == 0) ? direction : turnBuf[turnCount - 1];
        if (next != last && !isOpposite(last, next)) {
          turnBuf[turnCount++] = next;
        }
      }
    }

    // Move snake only when tickMs has passed
    auto now = Clock::now();
    auto elapsed =
        std::chrono::duration_cast<std::chrono::milliseconds>(now - lastTick)
            .count();

    if (elapsed >= tickMs) {
      if (turnCount > 0) {
        direction = turnBuf[0];
        turnBuf[0] = turnBuf[1];
        --turnCount;
      }

      moveSnake(snake, x, y, direction);
      display(snake);
      lastTick = now;
    }

    sleep(pollMs);
  }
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
  snake[y][x] = 'H';
  snake[y + 1][x] = 'S';
  snakeX.push_front(x);
  snakeY.push_front(y);
  snakeX.push_back(x);
  snakeY.push_back(y + 1);
  char direction = 'W';
  summonApple(snake);

  runGameLoop(snake, x, y, direction);

  std::cout << "\033[?25h" << std::flush;
  return 0;
}