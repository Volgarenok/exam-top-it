#include <iostream>
#include <cstring>

namespace chernov {
  void extend(int *** numbers, size_t n, int * line_numbers);
  void extend(size_t ** counts, size_t n, size_t count);
  void destroy(int *** numbers, size_t count);
  bool is_in_params(const char * params[], size_t count, const char * param);
  void calculate_characteristic(int ** numbers, size_t count, size_t * counts, const char * param);
  size_t size(size_t * counts, size_t count);
  size_t maxln(size_t * counts, size_t count);
  size_t minln(size_t * counts, size_t count);
  const char * params[] = {
    "size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive",
    "medianln", "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov", "all"
  };
  constexpr size_t count_params = 16;
}

int main(int argc, char ** argv)
{
  using namespace chernov;
  if (argc != 2) {
    std::cerr << "invalid command line arguments\n";
    return 4;
  }
  if (!is_in_params(params, count_params, argv[1])) {
    std::cerr << "the characteristic is not presented in the list of characteristics\n";
    return 5;
  }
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
  if (!result) {
    calculate_characteristic(numbers, count, counts, argv[1]);
  }
  destroy(&numbers, count);
  delete [] counts;
  if (result) {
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

bool chernov::is_in_params(const char * params[], size_t count, const char * param)
{
  for (size_t i = 0; i < count; ++i) {
    if (strcmp(params[i], param) == 0) {
      return true;
    }
  }
  return false;
}

void chernov::calculate_characteristic(int ** numbers, size_t count, size_t * counts, const char * param)
{
  if (strcmp(param, "all") == 0) {
    for (size_t i = 0; i < count_params; ++i) {
      if (strcmp(params[i], "all") != 0) {
        calculate_characteristic(numbers, count, counts, params[i]);
      }
    }
  } else if (strcmp(param, "size") == 0) {
    std::cout << size(counts, count);
  } else if (strcmp(param, "maxln") == 0) {
    std::cout << maxln(counts, count);
  } else if (strcmp(param, "minln") == 0) {
    std::cout << minln(counts, count);
  } else {
    std::cout << "<NOT SUPPORT>";
  }
  std::cout << "\n";
}

size_t chernov::size(size_t * counts, size_t count)
{
  size_t total = 0;
  for (size_t i = 0; i < count; ++i) {
    total += counts[i];
  }
  return total;
}

size_t chernov::maxln(size_t * counts, size_t count)
{
  size_t max = counts[0];
  for (size_t i = 1; i < count; ++i) {
    max = std::max(max, counts[i]);
  }
  return max;
}

size_t chernov::minln(size_t * counts, size_t count)
{
  size_t min = counts[0];
  for (size_t i = 1; i < count; ++i) {
    min = std::min(min, counts[i]);
  }
  return min;
}
