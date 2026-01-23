#include <iostream>

namespace chernov {
  void extend(int *** numbers, size_t n, int * line_numbers);
  void extend(size_t ** counts, size_t n, size_t count);
  void destroy(int *** numbers, size_t count);
}

int main()
{
  using namespace chernov;
  int ** numbers = nullptr;
  size_t count = 0;
  size_t * counts = nullptr;
  int result = 0;
  const char * error = nullptr;
  try {
    while (std::cin) {
      size_t line_count = 0;
      std::cin >> line_count;
      if (!std::cin) {
        if (std::cin.eof()) {
          if (count == 0) {
            result = 6;
            error = "empty enter";
          }
        } else {
          result = 2;
          error = "couldn't find the number";
        }
        break;
      }
      int * line_numbers = new int[line_count];
      for (size_t i = 0; std::cin && (i < line_count); ++i) {
        int n = 0;
        std::cin >> n;
        line_numbers[i] = n;
      }
      if (!std::cin && line_count != 0) {
        if (std::cin.eof()) {
          result = 7;
          error = "missing elements";
        } else {
          result = 2;
          error = "couldn't find the number";
        }
        delete [] line_numbers;
        break;
      }
      extend(&numbers, count, line_numbers);
      extend(&counts, count, line_count);
      ++count;
    }
    if (!result) {
      bool is_empty = true;
      for (size_t i = 0; i < count; ++i) {
        if (counts[i] != 0) {
          is_empty = false;
          break;
        }
      }
      if (is_empty) {
        result = 3;
        error = "there is not a single element";
      }
    }
  } catch (const std::bad_alloc & e) {
    result = 1;
    error = "bad alloc";
  }
  destroy(&numbers, count);
  delete [] counts;
  if (!result) {
    std::cerr << error << "\n";
  }
  return result;
}

void chernov::extend(int *** numbers, size_t n, int * line_numbers)
{
  int ** new_numbers = new int * [n + 1];
  for (size_t i = 0; i < n; ++i) {
    new_numbers[i] = (*numbers)[i];
  }
  new_numbers[n] = line_numbers;
  delete [] (*numbers);
  *numbers = new_numbers;
}

void chernov::extend(size_t ** counts, size_t n, size_t count)
{
  size_t * new_counts = new size_t[n + 1];
  for (size_t i = 0; i < n; ++i) {
    new_counts[i] = (*counts)[i];
  }
  new_counts[n] = count;
  delete [] (*counts);
  *counts = new_counts;
}

void chernov::destroy(int *** numbers, size_t count)
{
  for (size_t i = 0; i < count; ++i) {
    delete [] (*numbers)[i];
  }
  delete [] (*numbers);
}
