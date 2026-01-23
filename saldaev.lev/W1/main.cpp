#include <iostream>

namespace saldaev
{
  const size_t Step = 10;

}

int main()
{
  long long **subsequences = nullptr;
  try {
    subsequences = new long long *[saldaev::Step];
  } catch (...) {
    std::cerr << "memory error\n";
    return 1;
  }
  size_t capacity = saldaev::Step;
  size_t size = 0;

  size_t length = 0;
  long long reand = 0;
  size_t iteration_count = 0;
  while (std::cin >> length) {
    iteration_count++;
    if (length == 0) {
      continue;
    }

    if (size == capacity) {
      long long **tmp = nullptr;
      try {
        tmp = new long long *[capacity + saldaev::Step];
      } catch (...) {
        std::cerr << "memory error\n";
        return 1;
      }

      for (size_t i = 0; i < size; i++) {
        tmp[i] = subsequences[i];
      }
      capacity += saldaev::Step;
      delete[] subsequences;
      subsequences = tmp;
    }

    long long *t = nullptr;
    try {
      t = new long long[length];
    } catch (...) {
      std::cerr << "memory error\n";
      return 1;
    }

    for (size_t i = 0; i < length; i++) {
      std::cin >> reand;
      t[i] = reand;
    }
    if (std::cin.fail()) {
      if (std::cin.eof()) {
        std::cerr << "interrupted subsequence\n";
        return 7;
      }
      std::cerr << "bad simbol\n";
      return 2;
    }

    subsequences[size] = t;
    size++;
  }

  if (std::cin.eof()) {
    if (iteration_count == 0) {
      std::cerr << "empty input\n";
      return 6;
    }
    if (size == 0) {
      std::cerr << "all empty\n";
      return 3;
    }
    return 0;
  }
  std::cerr << "bad simbol\n";
  return 2;
}
