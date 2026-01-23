#include <iostream>

namespace permyakov
{
  void inArr(std::istream & in, int * arr, const size_t size);
}

int main(int argc, char ** argv)
{
  namespace per = permyakov;
  if (argc != 1) {
    return 4;
  }
  char * treat = argv[0];
  std::cout << treat;
  size_t size = 0;
  std::cin >> size;
  if (std::cin.fail()) {
    return 2;
  }
  int * arr = nullptr;
  try {
    arr = new int[size];
  } catch (...) {
    return 1;
  }
  try {
    per::inArr(std::cin, arr, size);
  } catch (...) {
    return 2;
  }
  delete[] arr;
  return 0;
}

void permyakov::inArr(std::istream & in, int * arr, const size_t size)
{
  return;
}
