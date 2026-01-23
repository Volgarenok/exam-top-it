#include <iostream>
#include <cstddef>

int main(int argc, char *argv[])
{
  int **sequense_vec = nullptr;
  size_t size = 0;
  size_t len = 0;
  while (std::cin >> len) {
    if (len == 0) {
      continue;
    }
    try {
      int **tmp = new int *[++size];
      for (size_t i = 0; i < size - 1; ++i) {
        tmp[i] = sequense_vec[i];
      }
      delete[] sequense_vec;
      sequense_vec = tmp;
    } catch (...) {
      std::cerr << "bad alloc\n";
      return 1;
    }
    try {
      int *tmp = new int[len];
      sequense_vec[size - 1] = tmp;
    } catch (...) {
      std::cerr << "bad alloc\n";
      return 1;
    }
    for (size_t i = 0; i < len; ++i) {
      std::cin >> sequense_vec[size - 1][i];
      if (std::cin.eof()) {
        std::cerr << "not enought arguments\n";
        return 7;
      }
      if (std::cin.fail()) {
        std::cerr << "not a number\n";
        return 2;
      }
    }
  }
}
