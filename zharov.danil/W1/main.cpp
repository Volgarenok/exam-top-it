#include <iostream>

int main(int argc, char ** argv)
{
  if (argc != 2) {
    std::cerr << "Not enought args\n";
    return 4;
  }
  size_t len = 0;
  std::cin >> len;
  if (std::cin.eof()) {
    std::cerr << "Empty enter\n";
    return 6;
  }
  if (std::cin.fail()) {
    std::cerr << "Bad enter\n";
    return 2;
  }
  if (len == 0) {
    std::cerr << "Empty array\n";
    return 3;
  }
  size_t n = 0;
  size_t * array = nullptr;
  try {
    array  = new size_t[len];
  } catch (const std::bad_alloc &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  size_t i = 0;
  while (std::cin >> n) {
    array[i] = n;
    ++i;
  }
  if (std::cin.eof() && i != len) {
    std::cerr << "Not enought nums or more than needed\n";
    delete[] array;
    return 7;
  } else if (std::cin.fail() && i != len) {
    std::cerr << "Bad enter\n";
    delete[] array;
    return 2;
  }

  for (size_t i = 0; i < len; ++i) {
    std::cout << array[i] << "\n";
  }
  delete[] array;
}