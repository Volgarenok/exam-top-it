#include <iostream>
int main(int argc, char* argv[])
{
  if (argc != 2) {
    std::cerr << "incorrect arguments";
    return 4;
  }
  int* data[] = {};
  size_t countLine = 0;
  std::cin >> countLine;
  if (std::cin.fail()) {
    std::cerr << "unsucces read count line";
    return 2;
  }
  while (!std::cin.eof()) {
    int* line = nullptr;
    try {
      line = new int[countLine];
    } catch (...) {
      std::cerr << "bad allocation memory";
      return 1;
    }
    for (size_t i = 0; i < countLine; i++) {
      std::cin >> line[i];
      if (std::cin.fail()) {
        std::cerr << "unsucces read number";
        return 2;
      }
    }
    std::cin >> countLine;
  }
  
}
