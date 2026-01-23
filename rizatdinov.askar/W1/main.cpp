#include <iostream>

namespace rizatdinov
{
  int setSize(size_t & size);
  int * extend(int * array, size_t k, size_t d);
  size_t * extend(size_t * array, size_t k, size_t d);
  int initial(int * array, size_t size);
}

int main(int argc, char ** argv)
{
  if (argc != 1) {
    return 4;
  }
  int what = 0;
  size_t size = 0;
  size_t len_arraySize = 1;
  size_t * arraySize = nullptr;
  int * array = nullptr;

  try {
    arraySize = new size_t[1]{0};
    while (!std::cin.eof()) {
      what = rizatdinov::setSize(size);
      if (what != 0) {
        break;
      }
      arraySize = rizatdinov::extend(arraySize, len_arraySize, len_arraySize + 1);
      arraySize[len_arraySize] = size;
      ++len_arraySize;
      array = rizatdinov::extend(array, arraySize[len_arraySize - 1], arraySize[len_arraySize]);
      what = rizatdinov::initial(array, arraySize[len_arraySize]);
      if (what != 0) {
        break;
      }
    }
  } catch(const std::bad_alloc & e) {
    std::cout << 1 << '\n';
    delete[] arraySize;
    delete[] array;
    return 1;
  }
  if (what != 0) {
    std::cout << what << '\n';
    delete[] arraySize;
    delete[] array;
    return what;
  }

  delete[] array;
  return 0;
}

int rizatdinov::setSize(size_t & size)
{
  size_t result = 0;
  std::cin >> result;
  if (std::cin.fail() && !std::cin.eof()) {
    std::cout << 2 << '\n';
    return 2;
  } else if (std::cin.eof()) {
    std::cout << 6 << '\n';
    return 6;
  }
  size = result;
  return 0;
}

int * rizatdinov::extend(int * array, size_t k, size_t d)
{
  int * new_array = new int[d];
  for (size_t i = 0; i < std::min(k, d); ++i) {
    new_array[i] = array[i];
  }
  delete[] array;
  return new_array;
}

size_t * rizatdinov::extend(size_t * array, size_t k, size_t d)
{
  size_t * new_array = new size_t[d];
  for (size_t i = 0; i < std::min(k, d); ++i) {
    new_array[i] = array[i];
  }
  delete[] array;
  return new_array;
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
