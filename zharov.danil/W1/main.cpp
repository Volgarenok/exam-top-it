#include <iostream>
#include <cstring>

namespace zharov 
{
  void destroy(size_t ** arr, size_t len);
  void extend(size_t *** arr_str, size_t old_size, size_t new_size);
}

int main(int argc, char ** argv)
{
  if (argc != 2) {
  std::cerr << "Not enough args\n";
  return 4;
  }
  size_t start_len = 10;
  if (std::cin.eof()) {
    std::cerr << "Empty enter\n";
    return 6;
  }
  if (std::cin.fail()) {
    std::cerr << "Bad enter\n";
    return 2;
  }
  size_t n = 0;
  size_t ** arrays = nullptr;
  size_t * lens_arrays = nullptr;
  try {
    arrays = new size_t * [start_len];
    lens_arrays = new size_t[start_len];
  } catch (const std::bad_alloc &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  size_t j = 0;
  size_t * array = nullptr;
  size_t len = 0;
  while (std::cin >> len) {
    array = new size_t[len];
    lens_arrays[j] = len;
    for (size_t i = 0; i < len; ++i) {
      size_t n = 0;
      if (std::cin >> n) {
        array[i] = n;
      } else if (std::cin.eof()) {
        std::cerr << "Not enought nums\n";
        delete[] array;
        delete[] lens_arrays;
        zharov::destroy(arrays, start_len);
        return 7;
      } else if (std::cin.fail()) {
        std::cerr << "Bad enter\n";
        delete[] array;
        delete[] lens_arrays;
        zharov::destroy(arrays, start_len);
        return 2;
      }
    }
    arrays[j] = array;
    ++j;
    if (j == start_len) {
      zharov::extend(&arrays, start_len, start_len + 10);
      start_len +=10;
    }
  }

  if (!std::cin.eof() && std::cin.fail()) {
    std::cerr << "Bad enter\n";
    delete[] array;
    delete[] lens_arrays;
    return 2;
  }

  for (size_t i = 0; i < start_len; ++i) {
    for (size_t j = 0; j < lens_arrays[i]; ++j)
      std::cout << arrays[i][j] << "\n";
  }

  zharov::destroy(arrays, start_len);
  delete[] lens_arrays;
}

void zharov::destroy(size_t ** arr, size_t len)
{
  for (size_t i = 0; i < len; ++i) {
    delete[] arr[i];
  }
  delete[] arr;
}

void zharov::extend(size_t*** arr_str, size_t old_size, size_t new_size)
{
  size_t ** new_arr = new size_t * [new_size];
  for (size_t i = 0; i < old_size; ++i) {
    new_arr[i] = (*arr_str)[i];
  }
  delete[] *arr_str;
  *arr_str = new_arr;
}