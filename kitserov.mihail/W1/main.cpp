#include <iostream>
int main(int argc, char* argv[])
{
  if (argc != 1) {
    std::cerr << "incorrect arguments";
    return 4;
  }

  size_t countLine = 0;
  std::cin >> countLine;
  while (!std::cin.eof()) {
    std::cout << countLine;
    int* line = nullptr;
    try {
      line = new int[countLine];
    } catch (...) {
      std::cerr << "bad allocation memory";
      return 1;
    }
    std::cin >> countLine;
  }
}
