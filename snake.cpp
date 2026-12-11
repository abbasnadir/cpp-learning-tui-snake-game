// Online C++ compiler (editor)
// Write and run C++ online using this editor.

#include <chrono>
#include <iostream>
#include <string>
#include <thread>
using namespace std;

int width, height;
string bottom, top, emptyRow;

void clear() {
  for (int i = 0; i < 60; ++i) {
    std::cout << '\n';
  }
  std::cout << "\033[3J\033[1;2H" << std::flush;
}

void sleep(int milliseconds) {
  std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void display(bool vertical, int size, int off_x, int off_y) {
  string frame;
  frame.reserve(2048);

  frame += "\033[H\033[J";
  frame.append(off_y, '\n');
  frame.append(top);

  for(int i = 0; i < off_y; ++i) {
    frame.append(emptyRow);
  }

  if (!vertical) {

    frame.append("│");
    frame.append(off_x, ' ');
    frame.append(size, 'O');
    frame.append(width-off_x-size, ' ');
    frame.append("│");
    frame += '\n';

    for(int i = 0; i < height - off_y - 3; ++i) {
      frame.append(emptyRow);
    }
  } else {
    std::string space(off_x, ' ');
    for (int i = 0; i < size; ++i) {
      frame += space;
      frame += "O\n";
    }
    for(int i = 0; i < height - off_y - size; ++i) {
      frame.append(emptyRow);
    }
  }
  
  frame.append(bottom);

  std::cout << frame << std::flush;
}

void setSize(int &width, int &height) {
  cout << "Let's help you set the screen size.\n" << std::flush;

  char choice;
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

int main() {
  // Write C++ code here
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  bool direction = 0;
  int size = 4;
  int off_x = 5;
  int off_y = 4;
  int count = 1;
  setSize(width, height);
  string horizontal = "";
  for (int i = 0; i < width; ++i) {
    horizontal += "─";
  }
  top = "┌" + horizontal + "┐\n";
  bottom = "└" + horizontal + "┘\n";
  emptyRow = "│" + std::string(width, ' ') + "│\n";
  
  cout << top << std::flush;
  cout << "│ Press enter to start..." << std::flush;
  cout << std::string(width - 24, ' ') << "│\n" << std::flush;
  for (int i = 0; i < height - 3; ++i) {
    cout << "│" << std::string(width, ' ') << "│\n" << std::flush;
  }
  cout << bottom << std::flush;
  cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  cin.get();
  std::cout << "\033[?25l" << std::flush;

  while (true) {
    clear();
    display(direction, size, off_x, off_y);
    off_x++;
    sleep(200);
    count++;
    if (count > 80)
      break;
  }

  std::cout << "\033[?25h" << std::flush;
  return 0;
}
