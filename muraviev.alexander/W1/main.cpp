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
    std::cout << "<NOT SUPPORT>";
    return 5;
  }

  bool anyInput = false;

  while (true) {
    int n;

    if (!(std::cin >> n)) {
      if (!anyInput) {
        std::cerr << "Empty input\n";
        return 6;
      }
      break;
    }

    anyInput = true;
  
    if (n < 0) {
      std::cerr << "Invalid size";
      return 2;
    }

    int* stack = nullptr;
    if (n > 0) {
      try {
        stack = new int[n];
      } catch (const std::bad_alloc& err) {
        std::cerr << "Bad alloc: " << err.what();
        return 1;
      }
    }

    if (!stack) {
      return 1;
    }
  }
  return 0;
}
