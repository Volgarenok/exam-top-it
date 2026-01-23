#include <iostream>
#include <cstring>

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Invalid arguments\n";
    return 4;
  }

  const char* arg = argv[1];

  bool support = (
    strcmp(arg, "size") == 0 || 
    strcmp(arg, "negative") == 0 || 
    strcmp(arg, "positive") == 0
    );

  if (!support) {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }

  long long totalSize = 0;
  long long negativeCount = 0;
  long long positiveCount = 0;

  bool anyInput = false;

  while (true) {
    int n;
    bool is_first = true;

    if (!(std::cin >> n) && is_first) {
      if (!anyInput) {
        std::cerr << "Empty input\n";
        return 6;
      }
      is_first = false;
      break;
    }

    anyInput = true;

    if (n < 0) {
      std::cerr << "Invalid size\n";
      return 2;
    }

    int* stack = nullptr;
    if (n > 0) {
      try {
        stack = new int[n];
      } catch (const std::bad_alloc& err) {
        std::cerr << "Bad alloc: " << err.what() << '\n';
        return 1;
      }
    }

    if (!stack) {
      return 1;
    }

    for (size_t i = 0; i < n; ++i) {
      if (!(std::cin >> stack[i])) {
        delete[] stack;
        return 7;
      }
      ++totalSize;

      if (stack[i] < 0) {
        ++negativeCount;
      }
      if (stack[i] > 0) {
        ++positiveCount;
      }
    }
    delete[] stack;
  }

  if (totalSize == 0) {
    std::cerr << "No elements found\n";
    return 3;
  }

  if (strcmp(arg, "size") == 0) {
    std::cout << totalSize << '\n';
  }
  if (strcmp(arg, "negative") == 0) {
    std::cout << negativeCount << '\n';
  }
  if (strcmp(arg, "positive") == 0) {
    std::cout << positiveCount << '\n';
  }

  return 0;
}
