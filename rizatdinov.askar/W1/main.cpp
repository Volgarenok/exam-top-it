#include <iostream>

namespace rizatdinov
{
  int * extend(int * array, size_t k, size_t d);
  size_t * extend(size_t * array, size_t k, size_t d);
  int initial(int * array, size_t k, size_t d);
  bool comparison(char * str1, char * str2);
  size_t getSize(size_t * arraySize, size_t len_arraySize);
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
      std::cin >> size;
      if (std::cin.fail() && !std::cin.eof()) {
        what = 2;
      } else if (std::cin.eof() && len_arraySize == 1) {
        what = 6;
      }
      size_t len_array = rizatdinov::getSize(arraySize, len_arraySize);
      arraySize = rizatdinov::extend(arraySize, len_arraySize, len_arraySize + 1);
      arraySize[len_arraySize] = size;
      ++len_arraySize;
      array = rizatdinov::extend(array, len_array, len_array + arraySize[len_arraySize]);
      what = rizatdinov::initial(array, arraySize[len_arraySize - 1] , arraySize[len_arraySize]);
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

  if (rizatdinov::comparison(argv[0], "size")) {
    rizatdinov::getSize(arraySize, len_arraySize);
  }
  
  delete[] arraySize;
  delete[] array;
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

int rizatdinov::initial(int * array, size_t k, size_t d)
{
  size_t i = k;
  for (; i < d && !std::cin.eof(); ++i) {
    if (std::cin.fail()) {
      return 2;
    }
    std::cin >> array[i];
  }
  if (i == 1) {
    return 3;
  } else if (i < d) {
    std::cout << i << ' ' << k << ' ' << d << '\n';
    return 7;
  }
  return 0;
}

bool rizatdinov::comparison(char * str1, char * str2)
{
  bool result = 1;
  size_t i = 0;
  for (; str1[i] != '\0' || str2[i] != '\0'; ++i) {
    result = str1[i] == str2[i];
  }
  result = str1[i] == str2[i];
  return result;
}

size_t rizatdinov::getSize(size_t * arraySize, size_t len_arraySize)
{
  size_t result = 0;
  for (size_t i = 0; i < len_arraySize; ++i) {
    result += arraySize[i];
  }
  return result;
}
