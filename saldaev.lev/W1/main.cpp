#include <iostream>

namespace saldaev
{
  const size_t Step = 10;
}

int main()
{
  long long **subsequences = new long long *[saldaev::Step];
  size_t capacity = saldaev::Step;
  size_t size = 0;

  size_t k = 0;
  long long reand = 0;
  size_t iteration_count = 0;
  while (std::cin >> k && size < capacity) {
    iteration_count++;
    if (k == 0) {
      continue;
    }

    long long *t = nullptr;
    try {
      t = new long long[k];
    } catch (...) {
      std::cerr << "memory\n";
      return 1;
    }

    for (size_t i = 0; i < k; i++) {
      std::cin >> reand;
      t[i] = reand;
    }
    if (std::cin.fail()) {
      if (std::cin.eof()) {
        std::cerr << "nedopisal\n";
        return 7;
      }
      std::cerr << "bad simbol\n";
      return 2;
    }

    subsequences[size] = t;
		size++;
  }
  if (std::cin.fail()) {
    if (iteration_count == 0) {
      std::cerr << "empty input\n";
      return 6;
    }
    if (size == 0) {
      std::cerr << "all empty\n";
      return 3;
    }
    if (std::cin.eof()) {
      std::clog << "norm\n";
      return 0;
    }
    std::cerr << "bad simbol\n";
    return 2;
  }
}
