#include <iostream>

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Invalid arguments\n";
    return 4;
  }
  return 0;
}
