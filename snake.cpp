// Online C++ compiler (editor)
// Write and run C++ online using this editor.

#include <chrono>
#include <iostream>
#include <thread>
using namespace std;

void clear() {
  for (int i = 0; i < 60; ++i) {
    std::cout << '\n';
  }
  std::cout << "\033[3J\033[1;1H" << std::flush;
}

void sleep(int milliseconds) {
  std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void display(bool vertical, int size, int off_x, int off_y) {
  string frame;
  frame.reserve(1024);

  frame += "\033[H\033[J";
  frame.append(off_y, '\n');

  if (!vertical) {
    frame.append(off_x, ' ');
    frame.append(size, 'O');
    frame += '\n';
  } else {
    std::string space(off_x, ' ');
    for (int i = 0; i < size; ++i) {
      frame += space;
      frame += "O\n";
    }
  }

  std::cout << frame << std::flush;
}

int main() {
  // Write C++ code here
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  bool direction = 1;
  int size = 4;
  int off_x = 5;
  int off_y = 4;
  int count = 1;
  cout << "Press enter to start..." << std::flush;
  cin.get();
  std::cout << "\033[?25l";

  while (true) {
    clear();
    display(direction, size, off_x, off_y);
    off_x++;
    sleep(200);
    count++;
    if (count > 100)
      break;
  }

  std::cout << "\033[?25h" << std::flush;
  return 0;
}
