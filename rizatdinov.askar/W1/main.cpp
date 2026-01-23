#include <iostream>

namespace rizatdinov
{
  int initial(int * array, size_t size);
}

int main(int argc, char ** argv)
{
  size_t size = 0;
  int * array = nullptr;
  std::cin >> size;
  if (std::cin.fail() && !std::cin.eof()) {
    std::cout << 2 << '\n';
    return 2;
  } else if (std::cin.eof()) {
    std::cout << 6 << '\n';
    return 6;
  }

  try {
    array = new int[size];
  } catch(const std::bad_alloc & e) {
    std::cout << 1 << '\n';
    return 1;
  }
  int what = rizatdinov::initial(array, size);
  if (what != 0) {
    std::cout << what << '\n';
    delete[] array;
    return what;
  }

  delete[] array;
  return 0;
}

int rizatdinov::initial(int * array, size_t size)
{
  size_t i = 0;
  for (; i < size && !std::cin.eof(); ++i) {
    if (std::cin.fail()) {
      return 2;
    }
    std::cin >> array[i];
  }
  if (i == 1) {
    return 3;
  } else if (i < size) {
    return 7;
  }
  return 0;
}
