#include <iostream>

int main(int argc, char ** argv)
{
  if (argc != 1) {
    return 4;
  }
  size_t len = 0;
  std::cin >> len;
  if (std::cin.eof()) {
    std::cerr << "Empty enter\n";
    return 6;
  }
  if (std::cin.bad()) {
    std::cerr << "Bad enter\n";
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
  for (size_t i = 0; i < len; ++i) {
    if (std::cin >> n) {
      array[i] = n;
    } else if (std::cin.eof()) {
      std::cerr << "Not enought nums\n";
      delete[] array;
      return 7;
    } else if (std::cin.bad()) {
      std::cerr << "Bad enter\n";
      delete[] array;
      return 2;
    }

    
  }
  
}